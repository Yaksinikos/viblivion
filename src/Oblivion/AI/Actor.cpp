// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/Actor.cpp).
#include "BSShader/GethitShader.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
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
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSTestObjects.h"
#include "BSShared/BSUtilities.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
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
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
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
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSBipNode.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GamePlayFormulas.h"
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
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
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
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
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
#include "Oblivion/Pathfinding/PathAvoider.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "OblivionVersion.h"
#include "BSShader/BSShader.h"


// GLOBAL PC1.2.1 0x00A31E2C XB1.2.1 0x820BD5A0 PC1.2 0x00A31E54 PC1.1 0x00A12D40 PC1.0 0x00A01EF8 XB1.0 ?. Name src: inferred
extern const float g_fTriPointDrawSize = 5.0f;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Actor::CanRunNaturalMagickaRegen() const
{
    return !const_cast<Actor*>(this)->GetCurrentSpell();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Actor::CanRunNaturalHealthRegen() const
{
    return pPlayer->IsSleeping();
}

#include "TESShared/GlobalFunc.h"
float RandomFloat(float max);

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6B40 XB1.2.1 0x82389C78 PC1.2 0x005E6990 PC1.1 0x005D48F0 PC1.0 0x005D4A70 XB1.0 ?.
CPP_INLINE bool Actor::IsinDialogue()
{
    TESPackage* pbasepack = GetCurrentPackage();
    if (pbasepack && pbasepack->GetPackType() == 0x12)
        return true;
    return false;
}

// Ends the current package of the character: runs the package end events, re-equips the default outfit when the
// package changed it and gets the character up from its sit, sleep or mount state.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00601B80 XB1.2.1 0x8238AB88 PC1.2 0x006019C0 PC1.1 0x005EC120 PC1.0 0x005EC210 XB1.0 ?.
void Actor::EvaluatePackage()
{
    if (IsinDialogue())
        return;
    if (IsDead(true))
        return;
    BaseProcess* pProcess;
    if ((pProcess = pCurrentProcess) != 0)
    {
        TESPackage* prunningpack = pProcess->GetPackageThatIsRunning();
        if (prunningpack)
        {
            UInt8 ucType = prunningpack->GetPackType();
            if (ucType == 0x17 || ucType == 0x1E || ucType == 0x18 && GetRider())
                return;
        }
        TESPackage* pPack = 0;
        if (pCurrentProcess->pCurrentPackage)
        {
            pCurrentProcess->ClearPathSystem(this);
            pPack = this->pCurrentProcess->pCurrentPackage;
            if (pPack->GetUnlockDoorsAtEnd())
                pDataHandler->EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 5000.0f, GetLocationOnReference(), 5000.0f, LowProcess::UnLockDoorsatLocation, (intptr_t)this);
            if (pPack->GetLockDoorsAtEnd())
                pDataHandler->EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 5000.0f, GetLocationOnReference(), 5000.0f, LowProcess::LockDoorsatLocation, (intptr_t)this);
        }
        if (pCurrentProcess->IsAFollower() && pCurrentProcess->GetTarget() && (pCurrentProcess->GetTarget())->IsActor())
        {
            TESObjectREFR* ptarget = pCurrentProcess->GetTarget();
            if (ptarget)
                ptarget->GetExtra()->RemoveFollower(this);
        }
        Actor::EndInterruptPackage();
        TESPackage* pcurrentPack = pCurrentProcess->pCurrentPackage;
        if (pcurrentPack && !this->pCurrentProcess->pCurrentPackage->IsScriptPackage())
            pCurrentProcess->pCurrentPackage = 0;
        pCurrentProcess->ClearCurrentDataforProcess(this);
        pCurrentProcess->SetTargetActivated(0);
        pCurrentProcess->CheckforNewPackage(this, true);
        if (pCurrentProcess->pCurrentPackage != pPack)
            Script::SetActionFlag(pPack, &this->m_Extra, 0x800);
        if (pcurrentPack && (pcurrentPack->GetPackType() == 4 || pcurrentPack->GetForceUnequipArmor() || pcurrentPack->GetForceUnequipWeapon()))
        {
            TESBoundObject*pbase = GetObjectReference();
            TESNPC* pnpc = 0;
            TESCreature* pcreature = 0;
            switch (pbase->GetFormType())
            {
            case NPC__ID:
                pnpc = (TESNPC*)pbase;
                break;
            case CREA_ID:
                pcreature = (TESCreature*)pbase;
                break;
            }
            bool abweararmor = true;
            bool abwearweapon = true;
            pcurrentPack = pCurrentProcess->pCurrentPackage;
            if (!pcurrentPack || pcurrentPack->GetForceUnequipArmor())
                abweararmor = false;
            if (!pcurrentPack || pcurrentPack->GetForceUnequipWeapon())
                abwearweapon = false;
            if (pnpc)
                pnpc->InitDefaultWorn(this, abweararmor, abwearweapon, 0, 1);
            else if (pcreature)
                pcreature->InitDefaultWorn(this, abweararmor, abwearweapon, 1);
        }
        EndMovement();
        switch (GetSitSleepState())
        {
        case SIT_SLEEP_NORMAL:
            break;
        case SIT_SLEEP_IS_SITTING:
            if (GetHorse() && !(pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetHorseFlag()))
            {
                if (!GetHorse()->IsMountPointClear())
                    GetHorse()->InitiateClearMountPositionPackage();
                InitiateDisMountHorsePackage();
                break;
            }
        case SIT_SLEEP_IS_SLEEPING:
            InitiateGetUpPackage();
            break;
        default:
        {
            if (GetHorse())
            {
                Actor* pact = GetHorse();
                Animation* panim = pact->GetAnimation();
                if (panim)
                {
                    panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                    panim->SpecialIdleFree(1, 0);
                }
                ReloadTargets(false);
                NiNode* pNode = (NiNode*)Get3D();
                bhkCharacterController* pcon = GetCharController();
                UInt32 uiGroup = GetNewCollisionSystemGroup();
                pcon->SetCollisionGroup(uiGroup);
                bhkWorld::SetGroup(pNode, uiGroup, true, false);
                pact->SetRider(0);
                SetHorse(0);
            }
            SetChaseBip(false);
            pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL, 0, 0x7F);
            SetAnimAction(ANIM_ACTION_NONE, 0);
            Animation* panim = GetAnimation();
            if (panim)
            {
                panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                panim->SpecialIdleFree(1, 0);
            }
            break;
        }
        }
    }
    if (pCurrentProcess && pCurrentProcess->GetProcessLevel())
        pCurrentProcess->SetLastTimeProcessed((float)(appCalendar.GetHour() - 1.0f));
    if (pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetPackageTarget())
        pCurrentProcess->SetNumberOfItemsActivated(pCurrentProcess->pCurrentPackage->GetPackageTarget()->GetTargValue());
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FCF40 XB1.2.1 ? PC1.2 0x009FCC60 PC1.1 0x009CF100 PC1.0 0x009BF350 XB1.0 ?.
// DEST PC1.2.1 0x00A252C0 XB1.2.1 ? PC1.2 0x00A24FE0 PC1.1 0x009F9C60 PC1.0 0x009E85E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B148C4 XB1.2.1 ? PC1.2 0x00B148C4 PC1.1 0x00AFD388 PC1.0 0x00AE3D88 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bTrackAllDeaths("bTrackAllDeaths:General", false);
// INIT PC1.2.1 0x009FCFA0 XB1.2.1 ? PC1.2 0x009FCCC0 PC1.1 0x009CF120 PC1.0 0x009BF370 XB1.0 ?.
// DEST PC1.2.1 0x00A252F0 XB1.2.1 ? PC1.2 0x00A25010 PC1.1 0x009F9C70 PC1.0 0x009E85F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B148CC XB1.2.1 ? PC1.2 0x00B148CC PC1.1 0x00AFD358 PC1.0 0x00AE3D58 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iShowHitVector("iShowHitVector:Combat", 0);
// INIT PC1.2.1 0x009FD000 XB1.2.1 ? PC1.2 0x009FCD20 PC1.1 0x009CF140 PC1.0 0x009BF390 XB1.0 ?.
// DEST PC1.2.1 0x00A25320 XB1.2.1 ? PC1.2 0x00A25040 PC1.1 0x009F9C80 PC1.0 0x009E8600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B148D4 XB1.2.1 ? PC1.2 0x00B148D4 PC1.1 0x00AFD350 PC1.0 0x00AE3D50 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHitVectorDelay("fHitVectorDelay:Combat", 0.4f);
// INIT PC1.2.1 0x009FD060 XB1.2.1 ? PC1.2 0x009FCD80 PC1.1 0x009CF160 PC1.0 0x009BF3B0 XB1.0 ?.
// DEST PC1.2.1 0x00A25350 XB1.2.1 ? PC1.2 0x00A25070 PC1.1 0x009F9C90 PC1.0 0x009E8610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B148DC XB1.2.1 ? PC1.2 0x00B148DC PC1.1 0x00AFD368 PC1.0 0x00AE3D68 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMinBloodDamage("fMinBloodDamage:Combat", 1.0f);
// INIT PC1.2.1 0x009FD0C0 XB1.2.1 ? PC1.2 0x009FCDE0 PC1.1 0x009CF180 PC1.0 0x009BF3D0 XB1.0 ?.
// DEST PC1.2.1 0x00A25380 XB1.2.1 ? PC1.2 0x00A250A0 PC1.1 0x009F9CA0 PC1.0 0x009E8620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B148E4 XB1.2.1 ? PC1.2 0x00B148E4 PC1.1 0x00AFD3CC PC1.0 0x00AE3DCC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMaxHiPerfCombatCount("iMaxHiPerfCombatCount:Combat", 4);
// INIT PC1.2.1 0x009FD120 XB1.2.1 ? PC1.2 0x009FCE40 PC1.1 0x009CF1A0 PC1.0 0x009BF3F0 XB1.0 ?.
// DEST PC1.2.1 0x00A253B0 XB1.2.1 ? PC1.2 0x00A250D0 PC1.1 0x009F9CB0 PC1.0 0x009E8630 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B148EC XB1.2.1 ? PC1.2 0x00B148EC PC1.1 0x00AFD360 PC1.0 0x00AE3D60 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fJumpAnimDelay("fJumpAnimDelay:HAVOK", 0.75f);
// INIT PC1.2.1 0x009FD1E0 XB1.2.1 ? PC1.2 0x009FCF00 PC1.1 0x009CF1E0 PC1.0 0x009BF430 XB1.0 ?.
// DEST PC1.2.1 0x00A25410 XB1.2.1 ? PC1.2 0x00A25130 PC1.1 0x009F9CD0 PC1.0 0x009E8650 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B148FC XB1.2.1 ? PC1.2 0x00B148FC PC1.1 0x00AFD378 PC1.0 0x00AE3D78 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDetectionPicks("iDetectionPicks:GamePlay", 21);
// INIT PC1.2.1 0x009FD240 XB1.2.1 ? PC1.2 0x009FCF60 PC1.1 0x009CF200 PC1.0 0x009BF450 XB1.0 ?.
// DEST PC1.2.1 0x00A25440 XB1.2.1 ? PC1.2 0x00A25160 PC1.1 0x009F9CE0 PC1.0 0x009E8660 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14904 XB1.2.1 ? PC1.2 0x00B14904 PC1.1 0x00AFD318 PC1.0 0x00AE3D18 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDetectionHighNumPicks("iDetectionHighNumPicks", 40);
// INIT PC1.2.1 0x009FD2A0 XB1.2.1 ? PC1.2 0x009FCFC0 PC1.1 0x009CF220 PC1.0 0x009BF470 XB1.0 ?.
// DEST PC1.2.1 0x00A25470 XB1.2.1 ? PC1.2 0x00A25190 PC1.1 0x009F9CF0 PC1.0 0x009E8670 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1490C XB1.2.1 ? PC1.2 0x00B1490C PC1.1 0x00AFD3E4 PC1.0 0x00AE3DE4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bBackgroundLoadLipFiles("bBackgroundLoadLipFiles:BackgroundLoad", false);

// Defined in TESShared/GlobalFunc.cpp, TESShared/Magic/MagicFormulas.cpp and CombatController.cpp.
float RandomFloat(float min, float max);
extern SettingT<GameSettingCollection> iArmorDamageCuirassChance;
extern SettingT<GameSettingCollection> iArmorDamageGreavesChance;
extern SettingT<GameSettingCollection> iArmorDamageGauntletsChance;
extern SettingT<GameSettingCollection> iArmorDamageBootsChance;
extern SettingT<GameSettingCollection> iArmorDamageShieldChance;
extern SettingT<GameSettingCollection> fTorchLightLevelInterior;
extern SettingT<GameSettingCollection> fTorchLightLevelNight;
extern SettingT<GameSettingCollection> fTorchLightLevelMorning;
extern SettingT<INISettingCollection> bEssentialTakeNoDamage;
extern SettingT<GameSettingCollection> iNumberActorsGoThroughLoadDoorInCombat;
extern SettingT<GameSettingCollection> iMerchantRespawnDay1;
extern SettingT<GameSettingCollection> iMerchantRespawnDay2;
extern SettingT<GameSettingCollection> fAIMaxSmileDistance;
extern SettingT<INISettingCollection> bDisableHeadTracking;
extern SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass;
extern SettingT<GameSettingCollection> fWeaponClutterKnockMult;
extern SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass;
extern SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale;
extern SettingT<GameSettingCollection> sBloodParticleDefault;
extern SettingT<GameSettingCollection> sCantEquipGeneric;
extern SettingT<GameSettingCollection> sCantEquipBrokenItem;
extern SettingT<GameSettingCollection> sCanNotEquipWornEnchantment;
extern SettingT<GameSettingCollection> sNoEatQuestItem;
extern SettingT<GameSettingCollection> sCanNotEquipAlchemy;
extern SettingT<GameSettingCollection> iAllowAlchemyDuringCombat;
extern SettingT<GameSettingCollection> sOk;
extern SettingT<GameSettingCollection> sNoMortor;
extern SettingT<GameSettingCollection> sCanNotReadBook;
extern SettingT<GameSettingCollection> iAllowRechargeDuringCombat;
extern SettingT<GameSettingCollection> sCanNotEquipSoulGem;
extern SettingT<GameSettingCollection> sNoSoulInGem;
extern SettingT<GameSettingCollection> iAllowRepairDuringCombat;
extern SettingT<GameSettingCollection> sCanNotEquipRepairHammer;
extern SettingT<GameSettingCollection> sVarlaStoneMessage;
extern SettingT<GameSettingCollection> sNoItemsToRecharge;
extern SettingT<GameSettingCollection> sWelkyndStoneMessage;
extern SettingT<GameSettingCollection> sMagicAlreadyFull;
extern SettingT<INISettingCollection> iDebugTextFont;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fEssentialHealthPercentReGain;
extern SettingT<GameSettingCollection> sEssentialCharacterDown;
extern SettingT<GameSettingCollection> fDyingTimer;
extern SettingT<GameSettingCollection> fAIDefaultSpeechMult;
extern SettingT<GameSettingCollection> fArrowBowTimerBase;
extern SettingT<GameSettingCollection> fArrowSpeedMult;
extern SettingT<GameSettingCollection> fMarksmanFatigueBurnPerShot;
extern SettingT<GameSettingCollection> sCanNotSummonInWater;

// GLOBAL PC1.2.1 0x00B3B788 XB1.2.1 ? PC1.2 0x00B3B788 PC1.1 0x00AFD390 PC1.0 0x00AE3D90 XB1.0 ?. Name src: inferred
NiPoint3 g_akSwimLocations[5];

// GLOBAL PC1.2.1 0x00B3B7C4 XB1.2.1 ? PC1.2 0x00B3B7C4 PC1.1 0x00AFD3FC PC1.0 0x00AE3DFC XB1.0 ?. Name src: inferred
SInt32 g_iSwimLocationIndex;

// GLOBAL PC1.2.1 0x00B38290 XB1.2.1 ? PC1.2 0x00B38290 PC1.1 0x00AF7420 PC1.0 0x00ADE2A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fReflectedAbsorbChanceReduction;

// GLOBAL PC1.2.1 0x00B36898 XB1.2.1 0x82A71864 PC1.2 0x00B36898 PC1.1 0x00AF5E98 PC1.0 0x00ADCEE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSearchPackageDistanceToTarget;

// Touch range of casters that are not actors.
// Armor degradation multipliers by skill mastery.
// Height difference above which actors are measured in 3D.
// GLOBAL PC1.2.1 0x00B37330 XB1.2.1 ? PC1.2 0x00B37330 PC1.1 0x00AF62D8 PC1.0 0x00ADD460 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAICombatSlopeDifference;

// GLOBAL PC1.2.1 0x00B37500 XB1.2.1 ? PC1.2 0x00B37500 PC1.1 0x00AF681C PC1.0 0x00ADE058 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult;

// GLOBAL PC1.2.1 0x00B374F8 XB1.2.1 ? PC1.2 0x00B374F8 PC1.1 0x00AF6C30 PC1.0 0x00ADDDC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult;

// GLOBAL PC1.2.1 0x00B37508 XB1.2.1 ? PC1.2 0x00B37508 PC1.1 0x00AF6E40 PC1.0 0x00ADDC98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult;

// GLOBAL PC1.2.1 0x00B374F0 XB1.2.1 ? PC1.2 0x00B374F0 PC1.1 0x00AF6D98 PC1.0 0x00ADDD38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult;

// Distance between two references.
// GLOBAL PC1.2.1 0x00B36F28 XB1.2.1 ? PC1.2 0x00B36F28 PC1.1 0x00AF6388 PC1.0 0x00ADD510 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatHitConeAngle;

// GLOBAL PC1.2.1 0x00B36CC0 XB1.2.1 0x82A71C8C PC1.2 0x00B36CC0 PC1.1 0x00AF5DC0 PC1.0 0x00ADCFF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCheckDeadBodyTimer;

// GLOBAL PC1.2.1 0x00B37060 XB1.2.1 ? PC1.2 0x00B37060 PC1.1 0x00AF63E0 PC1.0 0x00ADD568 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowBounceBlockPercentage;

// Message shown when the player drops a quest item.
// GLOBAL PC1.2.1 0x00B38A38 XB1.2.1 ? PC1.2 0x00B38A38 PC1.1 0x00AF8084 PC1.0 0x00ADEC38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAnimationCanNotUnequip;

// Item value above which a dropped item keeps its owner.
// GLOBAL PC1.2.1 0x00B373C8 XB1.2.1 ? PC1.2 0x00B373C8 PC1.1 0x00AF6E38 PC1.0 0x00ADDF80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fValueofItemForNoOwnership;

// Resistance factor from skill, willpower, luck and resistances.
// Fraction of a magic effect that gets through the resistances.

// GLOBAL PC1.2.1 0x00B37008 XB1.2.1 ? PC1.2 0x00B37008 PC1.1 0x00AF6634 PC1.0 0x00ADD7BC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueBlockSkillMult;

// GLOBAL PC1.2.1 0x00B37000 XB1.2.1 ? PC1.2 0x00B37000 PC1.1 0x00AF6018 PC1.0 0x00ADD1A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueBlockSkillBase;

// GLOBAL PC1.2.1 0x00B36FF8 XB1.2.1 ? PC1.2 0x00B36FF8 PC1.1 0x00AF6198 PC1.0 0x00ADD320 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueBlockMult;

// GLOBAL PC1.2.1 0x00B36FF0 XB1.2.1 ? PC1.2 0x00B36FF0 PC1.1 0x00AF6068 PC1.0 0x00ADD1F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueBlockBase;

// Shader played on a target that absorbs a spell.

// Shader played on a target that reflects a spell.

// GLOBAL PC1.2.1 0x00B336F4 XB1.2.1 ? PC1.2 0x00B336F4 PC1.1 0x00AEB768 PC1.0 0x00AD5990 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChameleonMaxRefraction;
// GLOBAL PC1.2.1 0x00B336FC XB1.2.1 ? PC1.2 0x00B336FC PC1.1 0x00AEB6A0 PC1.0 0x00AD58C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChameleonMinRefraction;











extern SettingT<GameSettingCollection> sMagicRangeSelf;
extern SettingT<GameSettingCollection> sMagicRangeTouch;
extern SettingT<GameSettingCollection> sMagicRangeTarget;

// GLOBAL PC1.2.1 0x00B14E90 XB1.2.1 ? PC1.2 0x00B14E90 PC1.1 0x00AFDF4C PC1.0 0x00AE47F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bHealthBarShowing;

// Shows the enemy health bar for a target.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E02E0 XB1.2.1 0x82367760 PC1.2 0x005E00D0 PC1.1 0x005D1DE0 PC1.0 0x005D1F70 XB1.0 ?.
CPP_INLINE TESActorBase* Actor::GetActorBase(bool abAllowTemplate)
{
    TESActorBase* pactorbase = 0;
    if (abAllowTemplate)
        pactorbase = GetTemplateActorBase();
    TESForm* pbase = GetObjectReference();
    if (!pactorbase && pbase && IsActor())
        pactorbase = (TESActorBase*)pbase;
    return pactorbase;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00447550 XB1.2.1 0x82393968 PC1.2 0x005E10C0 PC1.1 0x005D5BE0 PC1.0 0x005D5D30 XB1.0 ?.
TESActorBase* Actor::GetTemplateActorBase()
{
    return pTemplateActorBase;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E33F0 XB1.2.1 0x8236BB88 PC1.2 0x005E3250 PC1.1 0x005D22E0 PC1.0 0x005D2470 XB1.0 ?.
bhkCharacterController* Actor::Jump()
{
    return MobileObject::Jump();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E17A0 XB1.2.1 0x82395670 PC1.2 0x005E1630 PC1.1 0x005D61C0 PC1.0 0x005D6310 XB1.0 ?.
void Actor::SetHeading(TESObjectREFR* apTargetObject)
{
    MobileObject::SetHeading(apTargetObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E17B0 XB1.2.1 0x82395618 PC1.2 0x005E1640 PC1.1 0x005D61D0 PC1.0 0x005D6320 XB1.0 ?.
ActorValue::Index Actor::GetSkillAdvanceDelayed()
{
    return ActorValue::ACTOR_VALUE_COUNT;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E17C0 XB1.2.1 ? PC1.2 0x0060CEA0 PC1.1 0x005D61E0 PC1.0 0x007C8D30 XB1.0 ?.
void Actor::StealAlarm(TESObjectREFR* apRef, TESBoundObject* apObj, SInt32 ainumb, SInt32 aiTotal, TESForm* apowner)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E12D0 XB1.2.1 0x82393970 PC1.2 0x005E10D0 PC1.1 0x005D5BF0 PC1.0 0x005D5D40 XB1.0 ?.
void Actor::SetTemplateActorBase(TESActorBase* apTemplate)
{
    pTemplateActorBase = apTemplate;
}

// GLOBAL PC1.2.1 0x00B37B88 XB1.2.1 ? PC1.2 0x00B37B88 PC1.1 0x00AF70FC PC1.0 0x00ADDE88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDifficultyDamageMultiplier;

extern PlayerCharacter* pPlayer;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EAD00 XB1.2.1 0x823665C8 PC1.2 0x005EAB40 PC1.1 0x005DEAF0 PC1.0 0x005DEC10 XB1.0 ?.
float Actor::GetBaseActorFloatValue(ActorValue::Index aiWhich)
{
    float fmult = 1.0f;
    float fmodifier = 0.0f;
    if (ActorValue::IsDerivedAttribute(aiWhich) && IsPc())
    {
        GetDerivedAttributeValues(aiWhich, fmodifier, fmult);
        if (fmult == 0.0f)
            fmult = 1.0f;
    }
    else if (ActorValue::IsVirtue(aiWhich))
    {
        switch (aiWhich)
        {
        case ActorValue::BOUNTY:
            return m_Extra.GetCrimeGold();
        case ActorValue::FAME:
            return (float)GetFame();
        case ActorValue::INFAMY:
            return (float)GetInfamy();
        }
    }
    TESActorBase* base = GetActorBase(false);
    return (base->GetActorValue(aiWhich) + fmodifier) * fmult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 0x006E7C40 PC1.0 0x006E7DA0 XB1.0 ?.
bool Actor::InitiateDialogue(Actor* apTarget, bool bflag, TESTopic* pTopic)
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E1850 XB1.2.1 ? PC1.2 0x0060CEE0 PC1.1 0x005D6250 PC1.0 0x007C8D20 XB1.0 ?.
void Actor::InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* pfurniture, FurnitureMark* aMarker, UInt8 auiIndex)
{
}

// FUNCTION PC1.2.1 F0x0065BE10 XB1.2.1 ? PC1.2 F0x0065B940 PC1.1 F0x006474F0 PC1.0 F0x00647700 XB1.0 ?.
// FUNCTION PC1.2.1 0x005E15E0 XB1.2.1 0x82364618 PC1.2 0x005E1470 PC1.1 0x005D6010 PC1.0 0x005D6160 XB1.0 ?.
Actor::Actor()
{
    SetStillLoading(true);
    pCurrentProcess = new LowProcess;
    g_processManager.AddReference(this, PROCESS_TYPE_LOW, 0, 0, 0);
	fLastUpdate = -1.0f;
	eLifeState = ACTOR_LIFE_STATE_ALIVE;
	bDeadFlag = 0;
	#if OBLIVION_VERSION < OBLIVION_1_2_0214
	bMurderAlarm = 0;
	#endif
	fEmotionValue = 0.0f;
	ePersuasionEmotion = DIALOGUE_EMOTION_COUNT;
	#if OBLIVION_VERSION >= OBLIVION_1_2_0214
	fTargetPriorityTimer = 0.0f;
	#endif
	bProcessMe = 1;
	#if OBLIVION_VERSION >= OBLIVION_1_2_0214
	fHeadTrackTimer = 0.0f;
	bMurderAlarm = 0;
	fUpdateTargetTimer = 0.0f;
	fEditorLocZRot = 0.0f;
	#endif
	bForceSneak = 0;
	bForceRun = 0;
	#if OBLIVION_VERSION < OBLIVION_1_2_0214
	fTargetPriorityTimer = 0.0f;
	#endif
	pMyKiller = 0;
	pDialogueItemTarget = 0;
	pTemplateActorBase = 0;
	pHorseRider = 0;
	bForceUpdateQuestTarget = true;
	pAddMovementBlocked = 0;
	#if OBLIVION_VERSION < OBLIVION_1_2_0214
	fHeadTrackTimer = 0.0f;
	fUpdateTargetTimer = 0.0f;
	#endif
	bWasInFrustum = 1;
	iVisFlags = 0;
	pEditorLocForm = 0;
	#if OBLIVION_VERSION < OBLIVION_1_2_0214
	fEditorLocZRot = 0.0f;
	#endif
	EditorLocCoord = NiPoint3::ZERO;
	bSetOnDeath = 0;
	bContainerReset = 1;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x005E1880 XB1.2.1 0x82364840 PC1.2 0x005E16E0 PC1.1 0x005D6280 PC1.0 0x005D63A0 XB1.0 ?.
Actor::Actor(bool abadd)
{
    SetStillLoading(true);
    pCurrentProcess = new LowProcess;
    if (abadd)
        g_processManager.AddReference(this, PROCESS_TYPE_LOW, 0, 0, 0);
    fLastUpdate = -1.0f;
    pDialogueItemTarget = 0;
    eLifeState = ACTOR_LIFE_STATE_ALIVE;
    bDeadFlag = 0;
    fEmotionValue = 0.0f;
    ePersuasionEmotion = DIALOGUE_EMOTION_COUNT;
    bProcessMe = 1;
    bForceSneak = 0;
    bForceRun = 0;
    fTargetPriorityTimer = 0.0f;
    pMyKiller = 0;
    pTemplateActorBase = 0;
    pHorseRider = 0;
    bForceUpdateQuestTarget = true;
    pAddMovementBlocked = 0;
    bInWater = 0;
    fHeadTrackTimer = 0.0f;
    fUpdateTargetTimer = 0.0f;
    bWasInFrustum = 1;
    iVisFlags = 0;
    pEditorLocForm = 0;
    fEditorLocZRot = 0.0f;
    EditorLocCoord = NiPoint3::ZERO;
    this->pDialogueItemTarget = 0;
    fCheckMyDeadBodyTimer = 0.0f;
    bSetOnDeath = 0;
    bContainerReset = 1;
}

// Scales damage by the game difficulty.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E2560 XB1.2.1 ? PC1.2 0x005E23C0 PC1.1 0x005D73E0 PC1.0 0x005D7500 XB1.0 ?.
float Actor::DifficultyLevelAdjustHealthModifier(float afValue, Actor* apAttacker)
{
    if (apAttacker && pPlayer->GetDifficultyLevel() != 0.0f)
    {
        bool beasy = pPlayer->GetDifficultyLevel() < 0.0f;
        bool bdamage = 0.0f > afValue;
        float fadjustedSlider = pPlayer->GetDifficultyLevel() * fDifficultyDamageMultiplier.uValue.f;
        float fdifficultyMult;
        if (beasy)
        {
            if (fadjustedSlider == 1.0f)
                return afValue;
            fdifficultyMult = 1.0f / fabs(fadjustedSlider - 1.0f);
        }
        else
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fdifficultyMult = fadjustedSlider + 1.0f;
#else
            fdifficultyMult = fadjustedSlider + 1.0;
#endif
        }
        if (fdifficultyMult != 0.0f)
        {
            if (IsPc())
            {
                if (bdamage)
                    return afValue * fdifficultyMult;
                else
                    return afValue / fdifficultyMult;
            }
            else if (apAttacker == pPlayer)
            {
                if (bdamage)
                    return afValue / fdifficultyMult;
                else
                    return afValue * fdifficultyMult;
            }
        }
    }
    return afValue;
}

// FUNCTION PC1.2.1 0x005FA300 XB1.2.1 0x823647E0 PC1.2 0x005FA140 PC1.1 0x005E4D10 PC1.0 0x005E4E50 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E33E0 XB1.2.1 0x8236B9D8 PC1.2 0x005E3240 PC1.1 0x005D8390 PC1.0 0x005D84B0 XB1.0 ?.
bool Actor::IsDying()
{
    return eLifeState == ACTOR_LIFE_STATE_DYING;
}

// Shared with other three-argument virtuals returning -1.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E17D0 XB1.2.1 ? PC1.2 0x0060CE70 PC1.1 0x005D61F0 PC1.0 0x005FCB30 XB1.0 ?.
SInt32 Actor::TrespassAlarm(TESObjectREFR* apRef, TESForm* apOwnership, SInt32 aiCrime)
{
    return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E07B0 XB1.2.1 0x8236E238 PC1.2 0x005E05A0 PC1.1 0x005D2E00 PC1.0 0x005D2F90 XB1.0 ?.
float Actor::GetDetectionTimer()
{
    return pCurrentProcess->GetDetectionTimer();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E07C0 XB1.2.1 0x8236E250 PC1.2 0x005E05B0 PC1.1 0x005D2E10 PC1.0 0x005D2FA0 XB1.0 ?.
void Actor::ReduceDetectionTimer()
{
    pCurrentProcess->ReduceDetectionTimer();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0CD0 XB1.2.1 0x82385900 PC1.2 0x005E0AC0 PC1.1 0x005D44F0 PC1.0 0x005D4670 XB1.0 ?.
float Actor::GetArmorRating()
{
    return GetActorFloatValue(ActorValue::DEFEND_BONUS);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0E50 XB1.2.1 0x8238A428 PC1.2 0x005E0C40 PC1.1 0x005D4A10 PC1.0 0x005D4B90 XB1.0 ?.
void Actor::SetDialoguewithPlayer(bool abFlag)
{
    pCurrentProcess->SetTalkingtoPC(abFlag);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628E40 XB1.2.1 0x8238D2E0 PC1.2 0x00628C00 PC1.1 0x005D5010 PC1.0 0x00616DF0 XB1.0 ?.
NiPoint3 Actor::GetStartingLocation()
{
    return EditorLocCoord;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F0260 XB1.2.1 0x8238D300 PC1.2 0x005F00A0 PC1.1 0x005DB820 PC1.0 0x005DB940 XB1.0 ?.
void Actor::SetStartingPosition()
{
    if (this != (Actor*)pPlayer)
        SetEditorLocation();
}

extern UInt32 weaponToAnimGroupWeapon[6];

// Flag 0x200 of the base form: no low level processing.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1DB0 XB1.2.1 0x823657B8 PC1.2 0x005E1C10 PC1.1 0x005D6730 PC1.0 0x005D6850 XB1.0 ?.
bool Actor::GetRunsInLow()
{
    TESActorBase* base = GetActorBase(false);
    return base->GetRunsInLow();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0270 XB1.2.1 0x82365B28 PC1.2 0x005E0060 PC1.1 0x005D1D20 PC1.0 0x005D1EB0 XB1.0 ?.
void Actor::SetActionComplete(bool abValue)
{
    if (pCurrentProcess)
    {
        this->pCurrentProcess->SetCurrentActionComplete(abValue);
        pCurrentProcess->SetDoneOnce(1);
        pCurrentProcess->ClearMovementStoped();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2010 XB1.2.1 0x82365BA0 PC1.2 0x005E1E70 PC1.1 0x005D1D60 PC1.0 0x005D1EF0 XB1.0 ?.
void Actor::SetMovementComplete(bool abValue)
{
    if (GetHorse() && GetSitSleepState() == SIT_SLEEP_IS_SITTING)
    {
        Actor* phorse = GetHorse();
        BaseProcess* horseProcess = phorse->pCurrentProcess;
        horseProcess->SetCurrentMovementComplete(1);
    }
    if (this->pCurrentProcess)
        pCurrentProcess->SetCurrentMovementComplete(abValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2070 XB1.2.1 0x82365C58 PC1.2 0x005E1ED0 PC1.1 0x005D6AD0 PC1.0 0x005D6BF0 XB1.0 ?.
void Actor::ModifyDispositionTowardActor(Actor* apActor, float afamount)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    BSSimpleList<DispositionModifier*>* plist = &DispModifierList;
    AddChange(CHANGE_ACTOR_DISPOSITION_MODIFIERS);
    while (plist)
    {
        if (!plist->GetItem())
            break;
        DispositionModifier* pmod = plist->m_item;
        if (pmod->pactormodified == apActor)
        {
            double total = GetDisposition(apActor) + afamount;
            if (total < 0)
                afamount -= total;
            else if (total > 100.0)
            {
                float excess = (float)((SInt32)total - 100);
                if (excess < afamount)
                    afamount -= excess;
                else
                    afamount = 0;
            }
            pmod->modifieramount = (SInt32)(afamount + pmod->modifieramount);
            return;
        }
        plist = plist->m_pkNext;
    }
    DispositionModifier* pmod = new DispositionModifier;
    pmod->modifieramount = (SInt32)afamount;
    pmod->pactormodified = apActor;
    this->DispModifierList.AddHead(pmod);
#else
    BSSimpleList<DispositionModifier*>* plist = &DispModifierList;
    AddChange(CHANGE_ACTOR_DISPOSITION_MODIFIERS);
    while (plist)
    {
        if (!plist->GetItem())
            break;
        DispositionModifier* pmod = plist->m_item;
        if (pmod->pactormodified == apActor)
        {
            float total = GetDisposition(apActor) + afamount;
            if (total < 0)
                afamount -= total;
            else if (total > 100.0f)
            {
                float excess = (float)((SInt32)total - 100);
                if (excess < afamount)
                    afamount -= excess;
                else
                    afamount = 0;
            }
            pmod->modifieramount = (SInt32)(afamount + pmod->modifieramount);
            return;
        }
        plist = plist->m_pkNext;
    }
    DispositionModifier* pmod = new DispositionModifier;
    pmod->modifieramount = (SInt32)afamount;
    pmod->pactormodified = apActor;
    this->DispModifierList.AddHead(pmod);
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E21A0 XB1.2.1 0x82365DB8 PC1.2 0x005E2000 PC1.1 0x005D6BD0 PC1.0 0x005D6CF0 XB1.0 ?.
float Actor::GetDispositionModifierTowardActor(Actor* apActor)
{
    for (BSSimpleList<DispositionModifier*>* plist = &DispModifierList; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        DispositionModifier* pmod = plist->m_item;
        if (pmod->pactormodified == apActor)
            return pmod->modifieramount;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EA800 XB1.2.1 0x82365E10 PC1.2 0x005EA640 PC1.1 0x005D6C00 PC1.0 0x005D6D20 XB1.0 ?.
SInt32 Actor::GetDisposition(Actor* apTargetActor)
{
    Actor* pcommand = 0;
    TESNPC* pNPC = 0;
    if (!apTargetActor)
        return 0;
    TESForm* pownerform;
    BaseProcess* pproc = pCurrentProcess;
    if (pproc)
        pcommand = pproc->GetCommandingActor();
    pownerform = GetOwner();
    SInt32 idisp;
    bool bComputed = false;
    bool bUse = (!IsNpc() && (pownerform || pcommand)) || IsReanimated();
    if (bUse)
    {
        if (pownerform && pownerform->GetFormType() == NPC__ID)
            pNPC = (TESNPC*)pownerform;
        else if (pcommand && pcommand->GetObjectReference()->GetFormType() == NPC__ID)
            pNPC = (TESNPC*)pcommand->GetObjectReference();
        if (pNPC && pNPC == apTargetActor->GetObjectReference())
            return 100;
        TESNPC* pnpctarget = (TESNPC*)apTargetActor->GetActorBase(true);
        if (pnpctarget && pnpctarget->GetFactionList()->IsEmpty())
            pnpctarget = (TESNPC*)apTargetActor->GetActorBase(false);
        if (pNPC)
        {
            if (pnpctarget)
            {
                SInt32 iracereaction = 0;
                if (apTargetActor->IsNPC())
                    iracereaction = pNPC->GetFormRace()->GetReaction(pnpctarget->GetFormRace());
                SInt32 factionrank = -1;
                SInt32 ifactionreaction = pNPC->GetFactionReaction(pnpctarget, factionrank);
                CombatController* pcombat;
                UInt32 iweapondrawn = 0;
                if (apTargetActor->IsWeaponDrawn() && (!apTargetActor->IsInCombat(true) || (pcombat = GetCombatController()) && pcombat->IsActoraCombatTarget(this)))
                    iweapondrawn = 1;
                SInt32 iinfamy = apTargetActor->GetInfamy();
                SInt32 ifame = apTargetActor->GetFame();
                Actor* pownerActor;
                if (pNPC == pPlayer->GetObjectReference())
                    pownerActor = pPlayer;
                else
                    pownerActor = g_processManager.GetActorRefInHigh((TESNPC*)pNPC);
                SInt32 targetmod = 0;
                if (pownerActor)
                    targetmod = (SInt32)pownerActor->GetDispositionModifierTowardActor(apTargetActor);
                idisp = AiFormulas::GetActorDispositiontoTarget(GetActorValue((ActorValue::Index)ActorValue::PERSONALITY), apTargetActor->GetActorValue(ActorValue::PERSONALITY), GetActorValue(ActorValue::RESPONSIBILITY), ifame, iinfamy,
                                      (SInt32)apTargetActor->GetCrimeGold(), iracereaction, ifactionreaction, factionrank, iweapondrawn, 0, targetmod, IsCreature());
                bComputed = true;
            }
        }
        else if (pownerform && pownerform->GetFormType() == FACT_ID)
        {
            idisp = pNPC->GetFactionReaction((TESFaction*)pownerform, pnpctarget);
            bComputed = true;
        }
    }
    if (!bComputed)
    {
        if (pownerform && pownerform->GetFormType() == NPC__ID && pownerform == apTargetActor->GetObjectReference())
            return 100;
        TESNPC* pnpctarget = (TESNPC*)apTargetActor->GetActorBase(true);
        if (pnpctarget && pnpctarget->GetFactionList()->IsEmpty())
            pnpctarget = (TESNPC*)apTargetActor->GetActorBase(false);
        TESNPC* thisNPC = (TESNPC*)GetActorBase(true);
        if (thisNPC && thisNPC->GetFactionList()->IsEmpty())
            thisNPC = (TESNPC*)GetActorBase(false);
        if (!pnpctarget || !thisNPC)
            return 0;
        SInt32 iracereaction = 0;
        if (GetRace() && apTargetActor->GetRace())
            iracereaction = GetRace()->GetReaction(apTargetActor->GetRace());
        SInt32 out = -1;
        SInt32 fm = thisNPC->GetFactionReaction(pnpctarget, out);
        SInt32 iweapondrawn = apTargetActor->IsWeaponDrawn();
        SInt32 iinfamy = apTargetActor->GetInfamy();
        SInt32 ifame = apTargetActor->GetFame();
        SInt32 dm = (SInt32)GetDispositionModifierTowardActor(apTargetActor);
        bool isCreature = GetObjectReference()->GetFormType() == CREA_ID;
        idisp = AiFormulas::GetActorDispositiontoTarget(GetActorValue((ActorValue::Index)ActorValue::PERSONALITY), apTargetActor->GetActorValue(ActorValue::PERSONALITY), GetActorValue(ActorValue::RESPONSIBILITY), ifame, iinfamy,
                              (SInt32)apTargetActor->GetCrimeGold(), iracereaction, fm, out, iweapondrawn, 0, dm, isCreature);
    }
    if (idisp > 100)
        idisp = 100;
    else if (idisp < 0)
        idisp = 0;
    return idisp;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E33B0 XB1.2.1 0x8236B990 PC1.2 0x005E3210 PC1.1 0x005D8350 PC1.0 0x005D8470 XB1.0 ?.
bool Actor::IsDead(bool abNotEssential)
{
    if (abNotEssential)
    {
        if (eLifeState == ACTOR_LIFE_STATE_DEAD || eLifeState == ACTOR_LIFE_STATE_DYING)
            return true;
    }
    else if (eLifeState == ACTOR_LIFE_STATE_DEAD || eLifeState == ACTOR_LIFE_STATE_DYING || eLifeState == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E04F0 XB1.2.1 0x8236B9F0 PC1.2 0x005E02E0 PC1.1 0x005D2280 PC1.0 0x005D2410 XB1.0 ?.
bool Actor::IsKnockedOut()
{
    if (pCurrentProcess && pCurrentProcess->GetKnockState())
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0790 XB1.2.1 0x8236E220 PC1.2 0x005E0580 PC1.1 0x005D2DE0 PC1.0 0x005D2F70 XB1.0 ?.
void Actor::EvaluateDetection(float fnumber)
{
    pCurrentProcess->EvaluateDetection(this, fnumber);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0EA0 XB1.2.1 0x8238A7B8 PC1.2 0x005E0C90 PC1.1 0x005D4BD0 PC1.0 0x005D4D50 XB1.0 ?.
void Actor::SetHeading(float afAngle)
{
    if (!eLifeState || eLifeState == ACTOR_LIFE_STATE_REANIMATE)
        MobileObject::SetHeading(afAngle);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E3FC0 XB1.2.1 0x82370510 PC1.2 0x005E3E20 PC1.1 0x005D88C0 PC1.0 0x005D89E0 XB1.0 ?.
void Actor::UpdateRefLight()
{
    REFR_LIGHT* plightdata = m_Extra.GetLight();
    BaseProcess* pproc = pCurrentProcess;
    if (plightdata && plightdata->spLight && pproc)
    {
        ItemChange* ptorch = pproc->GetCurrentTorch(1);
        if (ptorch && ptorch->GetContainerObject() && ptorch->GetContainerObject()->GetFormType() == LIGH_ID)
        {
            TESObjectLIGH* plight = (TESObjectLIGH*)ptorch->GetContainerObject();
            plight->Update(plightdata, 0);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E40A0 XB1.2.1 0x82370DA8 PC1.2 0x005E3F00 PC1.1 0x005D2F40 PC1.0 0x005D30D0 XB1.0 ?.
float Actor::GetReach()
{
    return CombatFormulas::CalcWeaponReach(fHandReachMult.uValue.f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4360 XB1.2.1 0x82374EC8 PC1.2 0x005E41C0 PC1.1 0x005D3220 PC1.0 0x005D33B0 XB1.0 ?.
ItemChange* Actor::GetBestAmmo()
{
    ItemChange* result = 0;
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
    {
        TESActorBase* form = GetActorBase(false);
        result = pinventory->GetBestAmmo(form, false);
    }
    return result;
}

// Best light the actor carries (the torch to equip).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E43B0 XB1.2.1 ? PC1.2 0x005E4210 PC1.1 0x005D3270 PC1.0 0x005D3400 XB1.0 ?.
ItemChange* Actor::GetBestLight()
{
    ItemChange* result = 0;
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
    {
        TESActorBase* form = GetActorBase(false);
        result = pinventory->GetBestLight(form, false);
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E5690 XB1.2.1 0x8237D268 PC1.2 0x005E54E0 PC1.1 0x005D3C60 PC1.0 0x005D3DE0 XB1.0 ?.
UInt16 Actor::GetAnimGroup(ANIM_GROUP_ENUM aeGroup, ItemChange* apWeaponItem, bool abCheckHandToHand)
{
    UInt32 eanimMove;
    Animation* panim = GetAnimation();
    if (!panim)
        return 0xFF;
    ItemChange* picWeapon = apWeaponItem ? (ItemChange*)apWeaponItem : pCurrentProcess->GetCurrentWeapon(true);
    UInt16 smoveMode = this->pCurrentProcess->GetMoveMode();
    eanimMove = 0;
    SInt32 eanimWeapon = 0;
    if (smoveMode & 0x800)
        eanimMove = 2;
    else if (smoveMode & 0x2000)
        eanimMove = 3;
    else if (smoveMode & 0x400)
        eanimMove = 1;
    bool bForce = abCheckHandToHand;
    if ((!GetActorType() && IsInCombat(true)) || (GetActorType() && pCurrentProcess->GetWeaponDrawn())
        || (this == pPlayer && pPlayer->GetInventoryAnimation())
        || (picWeapon && (apWeaponItem || pCurrentProcess->GetWeaponDrawn() || pCurrentProcess->GetWantWeaponDrawn())) || bForce)
    {
        if (picWeapon && !bForce)
            eanimWeapon = weaponToAnimGroupWeapon[(SInt8)((TESObjectWEAP*)picWeapon->GetContainerObject())->GetWeaponType()];
        else
            eanimWeapon = 1;
    }
    if (pCurrentProcess && pCurrentProcess->GetCurrentShield(true))
        switch (aeGroup)
        {
        case ANIM_GROUP_BLOCK_IDLE:
        case ANIM_GROUP_BLOCK_HIT:
            eanimWeapon = 0;
        }
    if (pCurrentProcess && eanimWeapon)
        switch (aeGroup)
        {
        case ANIM_GROUP_CAST_SELF: case ANIM_GROUP_CAST_TOUCH: case ANIM_GROUP_CAST_TARGET: case ANIM_GROUP_CAST_SELF_ALT: case ANIM_GROUP_CAST_TOUCH_ALT: case ANIM_GROUP_CAST_TARGET_ALT:
            if (!pCurrentProcess->GetWeaponDrawn() || pCurrentProcess->IsCurrentWeaponBow())
                eanimWeapon = 0;
        }
    UInt16 sanimGroup = TESAnimGroup::AnimGroup((ANIM_GROUP_MOVE_ENUM)eanimMove, (ANIM_GROUP_WEAPON_ENUM)eanimWeapon, aeGroup);
    return panim->PickBestAnimation(sanimGroup, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E58C0 XB1.2.1 0x8237F208 PC1.2 0x005E5710 PC1.1 0x005D3EC0 PC1.0 0x005D4040 XB1.0 ?.
bool Actor::HasBeenAttacked()
{
    return pCurrentProcess->HasBeenAttacked();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E58D0 XB1.2.1 0x8237F220 PC1.2 0x005E5720 PC1.1 0x005D3ED0 PC1.0 0x005D4050 XB1.0 ?.
void Actor::SetBeenAttacked(bool abFlag)
{
    if (GetCurrentAIProcess())
        GetCurrentAIProcess()->SetBeenAttacked(abFlag);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6110 XB1.2.1 0x82384700 PC1.2 0x005E5F60 PC1.1 0x005D4250 PC1.0 0x005D43D0 XB1.0 ?.
bool Actor::IsInCombat(bool abSittingCheck)
{
    if (!pCurrentProcess)
        return false;
    if (!GetHorse() && abSittingCheck && this->pCurrentProcess->GetSitSleepState())
        return false;
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (ppack && (ppack->GetPackType() == TESPackage::kType_Combat || ppack->GetPackType() == 0x0D))
        return true;
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6160 XB1.2.1 0x823847B8 PC1.2 0x005E5FB0 PC1.1 0x005D42A0 PC1.0 0x005D4420 XB1.0 ?.
UInt32 Actor::IsYielding()
{
    CombatController* pcombatController = GetCombatController();
    if (pcombatController && (pcombatController->GetStrategy() == CombatController::YIELD || pcombatController->GetStrategy() == CombatController::POST_YIELD))
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E6190 XB1.2.1 0x82384820 PC1.2 0x005E5FE0 PC1.1 0x005D42D0 PC1.0 0x005D4450 XB1.0 ?.
CombatController* Actor::GetCombatController()
{
    TESPackage* pbasepack = pCurrentProcess ? pCurrentProcess->pCurrentPackage : 0;
    if (pbasepack && pbasepack->GetPackType() == TESPackage::kType_Combat)
        return static_cast<CombatController*>(pbasepack);
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E0AF0 XB1.2.1 0x82384850 PC1.2 0x005E08E0 PC1.1 0x005D42F0 PC1.0 0x005D4470 XB1.0 ?.
Actor* Actor::GetCombatTarget()
{
    CombatController* pcombatController = GetCombatController();
    if (pcombatController)
        return pcombatController->GetTarget();
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E0B10 XB1.2.1 0x82384EE0 PC1.2 0x005E0900 PC1.1 0x005D4310 PC1.0 0x005D4490 XB1.0 ?.
void Actor::PerformOneRoundofCombat()
{
    if (GetCombatController())
    {
        CombatController::PerformOneRoundofCombat(this);
        return;
    }
    SInt32 iround;
    if (pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
        iround = 1;
    else
        iround = this->pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_MIDDLE_LOW ? 2 : 4;
    pCurrentProcess->PerformOneRoundofCombat(this, iround);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0D40 XB1.2.1 0x82385AB8 PC1.2 0x005E0B30 PC1.1 0x005D45F0 PC1.0 0x005D4770 XB1.0 ?.
bool Actor::IsOverEncumbered()
{
    // Actor values 0 = strength, 0xB = encumbrance.
    float capacity = GamePlayFormulas::GetActorMaxEncumbrance(GetActorFloatValue(ActorValue::STRENGTH));
    return GetActorValue(ActorValue::ENCUMBRANCE) > capacity;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0EC0 XB1.2.1 0x8238B320 PC1.2 0x005E0CB0 PC1.1 0x005D4D60 PC1.0 0x005D4EE0 XB1.0 ?.
SIT_SLEEP_STATE Actor::GetSitSleepState()
{
    if (pCurrentProcess)
        return this->pCurrentProcess->GetSitSleepState();
    return SIT_SLEEP_NORMAL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E10D0 XB1.2.1 0x8238D2C0 PC1.2 0x005E0EC0 PC1.1 0x005D4FD0 PC1.0 0x005D5150 XB1.0 ?.
NiPoint3 Actor::GetStartingAngle()
{
    NiPoint3 angle;
    angle.x = 0.0f;
    angle.y = 0.0f;
    angle.z = fEditorLocZRot;
    return angle;
}

extern SettingT<GameSettingCollection> iArmorDamageHelmChance;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void Actor_AddWornArmorWeight(Actor* apActor, UInt32 auiSlot, UInt32 auiHeavy, SettingT<GameSettingCollection>& arWeight, SInt32& riSum)
{
    InventoryChanges* pChanges = apActor->GetExtra()->GetContainerChanges();
    if (pChanges)
    {
        ItemChange* pItem = pChanges->GetWornItem((BIPED_OBJECT)auiSlot, true);
        if (pItem)
        {
            if (pItem->GetContainerObject() && pItem->GetContainerObject()->GetFormType() == ARMO_ID && ((TESObjectARMO*)pItem->GetContainerObject())->GetArmorWeight() == auiHeavy)
                riSum += arWeight.uValue.i;
            delete pItem;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E2670 XB1.2.1 0x82366F80 PC1.2 0x005E24D0 PC1.1 0x005D74D0 PC1.0 0x005D75F0 XB1.0 ?.
CPP_INLINE void Actor::CheckSkillLevelChange(ActorValue::Index aiWhich, bool abBaseValueModified)
{
    if (ActorValue::IsSkill(aiWhich))
    {
        if (aiWhich == ActorValue::HEAVYARMOR || aiWhich == ActorValue::LIGHTARMOR)
        {
            InventoryChanges* pinventory = m_Extra.GetContainerChanges();
            if (pinventory)
                pinventory->ForceWeightRecalculation();
            ResetArmorRating();
        }
        if (IsPc() && abBaseValueModified)
            pPlayer->ComputeSkillAdvancesInChargen();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2D50 XB1.2.1 0x823676F0 PC1.2 0x005E2BB0 PC1.1 0x005D7B10 PC1.0 0x005D7C30 XB1.0 ?.
void Actor::ModActorBaseValue(ActorValue::Index aiWhich, float afValue)
{
    TESActorBase* actorBase = GetActorBase(false);
    actorBase->ModActorValue(aiWhich, afValue);
    CheckSkillLevelChange(aiWhich, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E4440 XB1.2.1 0x82375000 PC1.2 0x005E42A0 PC1.1 0x005D3300 PC1.0 0x005D3490 XB1.0 ?.
void Actor::CastScroll(TESObjectBOOK* apScroll, MagicTarget* apTarget)
{
    if (apScroll && apScroll->GetScroll() && apScroll->GetFormEnchanting())
    {
        RemoveItem(apScroll, 0, 1, 0, 0, 0, 0, 0, 1, 0);
        QuickKeysMenu::CheckForItemsGone();
        MagicCaster::CastSpell(apScroll->GetFormEnchanting(), apTarget, 0);
        if (this == pPlayer)
            pPlayer->SetSelectedScroll(0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E5C80 XB1.2.1 0x82382020 PC1.2 0x005E5AD0 PC1.1 0x005D3EF0 PC1.0 0x005D4070 XB1.0 ?.
SInt32 Actor::GetWornArmorSum(ENUM_ARMOR_WEIGHT aeArmorWeight)
{
    SInt32 isum = 0;
    Actor_AddWornArmorWeight(this, 0, aeArmorWeight, iArmorDamageHelmChance, isum);
    Actor_AddWornArmorWeight(this, 1, aeArmorWeight, iArmorDamageHelmChance, isum);
    Actor_AddWornArmorWeight(this, 2, aeArmorWeight, iArmorDamageCuirassChance, isum);
    Actor_AddWornArmorWeight(this, 3, aeArmorWeight, iArmorDamageGreavesChance, isum);
    Actor_AddWornArmorWeight(this, 4, aeArmorWeight, iArmorDamageGauntletsChance, isum);
    Actor_AddWornArmorWeight(this, 5, aeArmorWeight, iArmorDamageBootsChance, isum);
    BaseProcess* pProcess = pCurrentProcess;
    if (pProcess)
    {
        ItemChange* parmorItem = pProcess->GetCurrentShield(true);
        if (parmorItem)
        {
            TESObjectARMO* parmorObject = (TESObjectARMO*)parmorItem->GetContainerObject();
            if (parmorObject && parmorObject->GetFormType() == ARMO_ID && parmorObject->GetArmorWeight() == aeArmorWeight)
                isum += iArmorDamageShieldChance.uValue.i;
        }
    }
    if (isum < 0)
        return 0;
    return isum > 100 ? 100 : isum;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6D90 XB1.2.1 0x8238A6F8 PC1.2 0x005E6BE0 PC1.1 0x005D4B50 PC1.0 0x005D4CD0 XB1.0 ?.
void Actor::PayFine()
{
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    pinventory->RemoveGold(this, GetCrimeGold(), 0);
    g_processManager.StopCombatandAlarmonActor(this, 0);
    g_processManager.RemoveAllCrimesforAnActor(this);
    if (IsTresPassing())
        this->m_Extra.RemoveTrespassPackage();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E8B10 XB1.2.1 0x82390678 PC1.2 0x005E8960 PC1.1 0x005DC900 PC1.0 0x005DCA20 XB1.0 ?.
bool Actor::IsInCombatWithGuard()
{
    bool bflag = false;
    if (IsInCombat(true) && GetCombatController())
    {
        for (BSSimpleList<CombatTarget*>* plist = GetCombatController()->pTargetList; plist && plist->GetItem() && !bflag; plist = plist->m_pkNext)
        {
            Actor* pactor = plist->m_item->pTargetActor;
            if (pactor && pactor->IsActoraGuard())
                bflag = true;
        }
    }
    return bflag;
}

extern SettingT<GameSettingCollection> fDetectionNightEyeBonus;
// GLOBAL PC1.2.1 0x00B37A58 XB1.2.1 ? PC1.2 0x00B37A58 PC1.1 0x00AF6D20 PC1.0 0x00ADE168 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fTorchEvaluationTimer;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F1590 XB1.2.1 0x82364DD8 PC1.2 0x005F13D0 PC1.1 0x005DE580 PC1.0 0x005DE6A0 XB1.0 ?.
void Actor::PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsaCreatedPackage)
{
    TESPackage* pPack = apPack;
    if (!pCurrentProcess)
        return;
    TESPackage* pCurrent = GetCurrentPackage();
    if (pCurrent && pCurrent->GetPackType() == PTYPE_DIALOGUE && this->pCurrentProcess->pCurrentPackage != pPack)
        Actor::EndInterruptPackage();
    if (!pCurrentProcess)
        return;
    pCurrentProcess->EndMoveMessage(this);
    if (!GetHorse() && pPack->GetPackType() != PTYPE_DO_NOTHING && pPack->GetPackType() != PTYPE_GET_UP && GetSitSleepState())
    {
        if ((pPack->GetPackType() != PTYPE_ALARM && pPack->GetPackType() != PTYPE_DIALOGUE) || GetSitSleepState() != SIT_SLEEP_IS_SITTING)
            InitiateGetUpPackage();
        if (abTempPack)
        {
            if (abIsaCreatedPackage && pPack->GetPackType() != PTYPE_SPECTATOR && pPack->GetPackType() != PTYPE_DIALOGUE && pPack->GetPackType() != PTYPE_TRESPASS
                && pPack != m_Extra.GetPackageExtra())
                delete pPack;
            return;
        }
    }
    if (pPack && abIsaCreatedPackage)
        pPack->SetIsCreated(true);
    if (!abTempPack)
    {
        if (pCurrentProcess->GetAwarePlayerTimer() > 0.0f)
        {
            pCurrentProcess->ModAwarePlayerTimer(pCurrentProcess->GetAwarePlayerTimer() * -1.0f);
            pCurrentProcess->EndMoveMessage(this);
        }
        if (pCurrentProcess->GetRunOncePackage())
        {
            SInt32 iType = (SInt8)((TESPackage*)pCurrentProcess->GetRunOncePackage())->GetPackType();
            if (iType < 0x15 || iType > 0x17)
            {
                if (ParentIsHorse())
                {
                    GetHorse()->SetRider(0);
                    SetHorse(0);
                }
                pCurrentProcess->SetRunOncePackage(0);
            }
        }
        TESPackage* pOld = pCurrentProcess->pCurrentPackage;
        if (pOld && (pPack->GetPackType() == PTYPE_FOLLOW || pOld->GetPackType() != PTYPE_FOLLOW) && pOld->GetIsCreated())
        {
            if (pPack->GetPackType() == PTYPE_FOLLOW)
            {
                pOld = pCurrentProcess->pCurrentPackage;
                if (pOld != this->m_Extra.GetPackageExtra())
                {
                    if (pOld)
                        delete pOld;
                }
                else
                {
                    delete pPack;
                    pPack = pCurrentProcess->pCurrentPackage;
                }
            }
            else
            {
                pOld = pCurrentProcess->pCurrentPackage;
                if (pOld != m_Extra.GetPackageExtra() && pOld)
                    delete pOld;
            }
        }
        pCurrentProcess->pCurrentPackage = pPack;
        pCurrentProcess->iCurrentProcedureIndex = 0;
        AddChangeFlagsForPackage(pPack);
        if (GetAnimation() && (!GetSitSleepState() || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING || GetSitSleepState() == SIT_SLEEP_IS_SITTING))
            GetAnimation()->SpecialIdleFree(1, 0);
    }
    else
    {
        if (GetHorse() && pCurrentProcess->GetSitSleepState() != SIT_SLEEP_IS_SITTING && pPack->GetPackType() != PTYPE_MOUNT_HORSE && pPack->GetPackType() != PTYPE_DISMOUNT_HORSE)
        {
            GetHorse()->SetRider(0);
            SetHorse(0);
        }
        pCurrentProcess->SetRunOncePackage(pPack);
        pCurrentProcess->SetProcedureIndexRunning(0);
        AddChange(CHANGE_ACTOR_RUNONCE_PACKAGE);
    }
    pCurrentProcess->SetTarget(0);
    AlertAccompanyToPackageChange();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F1970 XB1.2.1 0x82366A50 PC1.2 0x005F17B0 PC1.1 0x005E4D70 PC1.0 0x005E4EB0 XB1.0 ?.
SInt32 Actor::GetActorValue(ActorValue::Index aiWhich)
{
    BaseProcess* proc = pCurrentProcess;
    if (proc)
    {
        if (aiWhich == ActorValue::MAGICKA)
        {
            float fmagickaMult = GetActorFloatValue(ActorValue::MAGICKA_MULTIPLIER) / 10.0f;
            if (fmagickaMult == 0)
                fmagickaMult = 1.0f;
            proc = this->pCurrentProcess;
            TESActorBase* actorBase = GetActorBase(false);
            return proc->GetActorValue(actorBase, ActorValue::MAGICKA, this) * fmagickaMult;
        }
        TESActorBase* actorBase = GetActorBase(false);
        return proc->GetActorValue(actorBase, aiWhich, this);
    }
    return GetBaseActorValue(aiWhich);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F1A60 XB1.2.1 0x82366B60 PC1.2 0x005F18A0 PC1.1 0x005E4E80 PC1.0 0x005E4FC0 XB1.0 ?.
float Actor::GetActorFloatValue(ActorValue::Index aiWhich)
{
    BaseProcess* proc = pCurrentProcess;
    if (proc)
    {
        if (aiWhich == ActorValue::MAGICKA)
        {
            float fmagickaMult = GetActorFloatValue(ActorValue::MAGICKA_MULTIPLIER) / 10.0f;
            if (fmagickaMult == 0)
                fmagickaMult = 1.0f;
            proc = this->pCurrentProcess;
            TESActorBase* actorBase = GetActorBase(false);
            return proc->GetActorFloatValue(actorBase, ActorValue::MAGICKA, this) * fmagickaMult;
        }
        TESActorBase* actorBase = GetActorBase(false);
        return proc->GetActorFloatValue(actorBase, aiWhich, this);
    }
    return GetBaseActorValue(aiWhich);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E03B0 XB1.2.1 ? PC1.2 0x005E01A0 PC1.1 0x005D1ED0 PC1.0 0x005D2060 XB1.0 ?.
bool Actor::IsRunningRunOnce()
{
    return pCurrentProcess->IsRunningRunOnce();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2360 XB1.2.1 0x82366C60 PC1.2 0x005E21C0 PC1.1 0x005D7200 PC1.0 0x005D7320 XB1.0 ?.
void Actor::SetActorValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    BaseProcess* proc = pCurrentProcess;
    if (proc)
    {
        TESActorBase* actorBase = GetActorBase(false);
        proc->SetActorValue(actorBase, aiWhich, (SInt32)aiValue);
    }
    else
    {
        TESActorBase* actorBase = GetActorBase(false);
        actorBase->SetActorValue(aiWhich, (SInt32)aiValue);
    }
    switch (aiWhich)
    {
    case ActorValue::STRENGTH:
    case ActorValue::LUCK:
    case ActorValue::HEAVYARMOR:
    case ActorValue::LIGHTARMOR:
        ResetArmorRating();
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0550 XB1.2.1 0x8236BB90 PC1.2 0x005E0340 PC1.1 0x005D22F0 PC1.0 0x005D2480 XB1.0 ?.
inline bool Actor::IsSneaking()
{
    if (pCurrentProcess && (pCurrentProcess->GetMoveMode() & 0x400) && !(pCurrentProcess->GetMoveMode() & 0x800))
        return true;
    return false;
}

// Moves the actor to the process level it should have.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F23E0 XB1.2.1 0x8236CF18 PC1.2 0x005F2220 PC1.1 0x005E5D90 PC1.0 0x005E5ED0 XB1.0 ?.
bool Actor::ChangeProcessLevel()
{
    if (!GetCurrentAIProcess())
        return false;
    UInt32 eoldLevel = this->pCurrentProcess->GetProcessLevel();
    UInt32 enewLevel = GetDesiredProcessLevel();
    if (eoldLevel == enewLevel)
        return true;
    if (!eoldLevel && pCurrentProcess->GetFadeState())
    {
        if (pCurrentProcess->GetFadeState() == BaseProcess::FADE_OUT_DELETE)
        {
            delete this;
            return false;
        }
        if (pCurrentProcess->GetFadeState() == BaseProcess::FADE_OUT_DISABLE)
        {
            TESObjectREFR::Disable();
            return false;
        }
    }
    switch (enewLevel)
    {
    case 0:
        // Slot 69 replaces the process with a high process.
        MovetoHigh();
        break;
    case 1:
        MovetoMiddleHigh();
        break;
    case 2:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (CheckSummonedActor())
        {
            delete this;
            return false;
        }
#endif
        MovetoMiddleLow();
        break;
    case 3:
        if (GetRefPersists())
        {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            if (CheckSummonedActor())
            {
                delete this;
                return false;
            }
#endif
            MovetoLow();
            break;
        }
        if (!CheckSummonedActor() && GetParentCell())
        {
            Actor::DispelPermanentMagic();
            Dispel();
            CastPermanentMagic(0);
            pSaveLoadGame->UnloadForm(this);
        }
        delete this;
        return false;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2430 XB1.2.1 0x82366D78 PC1.2 0x005E2290 PC1.1 0x005D72D0 PC1.0 0x005D73F0 XB1.0 ?.
void Actor::SetActorValue(ActorValue::Index aiWhich, float afValue)
{
    BaseProcess* proc = pCurrentProcess;
    if (proc)
    {
        TESActorBase* actorBase = GetActorBase(false);
        proc->SetActorValue(actorBase, aiWhich, afValue);
    }
    else
    {
        TESActorBase* actorBase = GetActorBase(false);
        actorBase->SetActorValue(aiWhich, afValue);
    }
    switch (aiWhich)
    {
    case ActorValue::STRENGTH:
    case ActorValue::LUCK:
    case ActorValue::HEAVYARMOR:
    case ActorValue::LIGHTARMOR:
        ResetArmorRating();
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2800 XB1.2.1 0x82367188 PC1.2 0x005E2660 PC1.1 0x005D7640 PC1.0 0x005D7760 XB1.0 ?.
void Actor::MagicModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    if (aiWhich == ActorValue::FATIGUE && afValue < 0 && !HasRagDoll())
        return;
    BaseProcess* proc = pCurrentProcess;
    if (proc)
    {
        TESActorBase* actorBase = GetActorBase(false);
        proc->MagicModActorValue(actorBase, aiWhich, afValue);
    }
    if (aiWhich == ActorValue::HEALTH && afValue < 0.0f)
        HandleHealthDamage(apAttacker, afValue);
    AddChange(CHANGE_ACTOR_MAGIC_MODIFIERS);
    // Skills armorer (0x12) and security (0x1B).
    CheckSkillLevelChange(aiWhich, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2BE0 XB1.2.1 0x823675A8 PC1.2 0x005E2A40 PC1.1 0x005D79C0 PC1.0 0x005D7AE0 XB1.0 ?.
void Actor::GameModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    if (aiWhich == ActorValue::FATIGUE && afValue < 0 && !HasRagDoll())
        return;
    BaseProcess* proc = pCurrentProcess;
    if (proc)
    {
        TESActorBase* actorBase = GetActorBase(false);
        proc->GameModActorValue(actorBase, aiWhich, afValue);
    }
    if (aiWhich == ActorValue::HEALTH && afValue < 0.0f)
        HandleHealthDamage(apAttacker, afValue);
    AddChange(CHANGE_ACTOR_GAME_MODIFIERS);
    // Skills armorer (0x12) and security (0x1B).
    CheckSkillLevelChange((ActorValue::Index)aiWhich, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FB9F0 XB1.2.1 0x82374D68 PC1.2 0x005FB830 PC1.1 0x005E75B0 PC1.0 0x005E76A0 XB1.0 ?.
ItemChange* Actor::GetBestWeapon(WEAPON_TYPE aetype)
{
    ItemChange* pobject = 0;
    TESActorBase* actorBase = GetActorBase(false);
    if (actorBase->GetUseWeaponShield())
    {
        InventoryChanges* pinventory = m_Extra.GetContainerChanges();
        float fvalue = 0.0f;
        if (pinventory)
        {
            TESActorBase* form = GetActorBase(false);
            pobject = pinventory->GetBestWeapon(form, fvalue, aetype, 0);
        }
        pCurrentProcess->SetWeaponScore(fvalue);
        if (pobject && this != pPlayer)
        {
            if (pobject->GetContainerObject() && pobject->GetContainerObject()->GetFormType() == WEAP_ID && (UInt8)(UInt8)((TESObjectWEAP*)pobject->GetContainerObject())->GetWeaponType() == WEAPON_MARKSMAN_BOW
                && !this->pCurrentProcess->GetCurrentAmmo(1))
            {
                ItemChange* pammo = GetBestAmmo();
                if (pammo)
                {
                    TESForm* ammoItem = pammo->GetContainerObject();
                    EquipObject((TESBoundObject*)ammoItem, pammo->GetCount(), 0, 1, 0);
                }
            }
        }
    }
    return pobject;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0990 XB1.2.1 0x82378310 PC1.2 0x005E0780 PC1.1 0x005D3730 PC1.0 0x005D38C0 XB1.0 ?.
bool Actor::AddSpell(SpellItem* apSpellIn)
{
    TESActorBase* actorBase = GetActorBase(false);
    bool bresult = actorBase->AddSpell(apSpellIn);
    if (bresult)
    {
        TESActorBase* actorBase2 = GetActorBase(false);
        actorBase2->TESForm::AddChange(CHANGE_REFR_ALL_EXTRA);
    }
    if (apSpellIn->GetSpellType() == MagicSystem::ABILITY
        || apSpellIn->GetSpellType() == MagicSystem::DISEASE)
    {
        MagicTarget* target = this;
        if (!target->IsSpellTarget(apSpellIn))
        {
            MagicCaster* caster = this;
            bresult = true;
            caster->CastAbility(apSpellIn, 0);
            caster->TransferDisease(apSpellIn, target, 0);
        }
    }
    return bresult;
}

// Inlined; name unknown.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESActorBase* BaseActorOf(Actor* actor)
{
    TESActorBase* actorBase = actor->GetActorBase(false);
    return actorBase;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Actor::IsInCastPowerList(SpellItem* apPower)
{
    return GetCastPowerItem(apPower) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Actor::SetShouldCheckMagicNode(bool abCheck)
{
    if (GetCurrentAIProcess())
        GetCurrentAIProcess()->SetShouldCheckMagicNode(abCheck);
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Actor::RemoveCastPower(SpellItem* apPower)
{
    if (CastPowerItem* pitem = GetCastPowerItem(apPower))
    {
        CastPowers.Remove(pitem);
        ::operator delete(pitem);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F3CC0 XB1.2.1 0x82378410 PC1.2 0x005F3B00 PC1.1 0x005E7E10 PC1.0 0x005E7F00 XB1.0 ?.
bool Actor::RemoveSpell(SpellItem* apSpellIn)
{
    bool bremoved = false;
    if (BaseActorOf(this)->HasSpell(apSpellIn))
    {
        BaseActorOf(this)->RemoveSpell(apSpellIn);
        BaseActorOf(this)->TESForm::AddChange(CHANGE_REFR_ALL_EXTRA);
        bremoved = true;
    }
    if (apSpellIn->GetSpellType() == MagicSystem::ABILITY
        || apSpellIn->GetSpellType() == MagicSystem::DISEASE)
    {
        MagicTarget* target = this;
        if (target->IsSpellTarget(apSpellIn))
        {
            target->Dispel(apSpellIn, 0, 0);
            bremoved = true;
        }
    }
    if (apSpellIn->GetSpellType() == MagicSystem::POWER && IsInCastPowerList(apSpellIn))
    {
        RemoveCastPower(apSpellIn);
        return true;
    }
    return bremoved;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E58F0 XB1.2.1 0x82381B88 PC1.2 0x005E5740 PC1.1 0x005D9E70 PC1.0 0x005D9F90 XB1.0 ?.
bool Actor::DoDamage(float afHealthDamage, float afFatigueDamage, Actor* apSource)
{
    CombatTarget* pcombattarget;
    float ftotalDamage = -DifficultyLevelAdjustHealthModifier(-afHealthDamage, apSource);
    if (apSource && apSource->GetCombatController())
    {
        pcombattarget = apSource->GetCombatController()->GetCombatTarget(this);
        if (pcombattarget)
            pcombattarget->fDamagetaken += ftotalDamage;
    }
    if (GetCombatController())
    {
        pcombattarget = GetCombatController()->GetCombatTarget(apSource);
        if (pcombattarget)
            pcombattarget->fDamageDone += ftotalDamage;
    }
    if (ftotalDamage > 0.0f)
        GameModActorValue(ActorValue::HEALTH, -ftotalDamage, apSource);
    if (afFatigueDamage > 0.0f)
        GameModActorValue(ActorValue::FATIGUE, -afFatigueDamage, apSource);
    return IsDead(false);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E5EC0 XB1.2.1 0x82383850 PC1.2 0x005E5D10 PC1.1 0x005D4130 PC1.0 0x005D42B0 XB1.0 ?.
void Actor::ResetInventory(bool abLeveledOnly)
{
    BaseProcess* phigh = 0;
    if (GetCurrentAIProcess() && !GetCurrentAIProcess()->GetProcessLevel())
        phigh = this->pCurrentProcess;
    if (!pSaveLoadGame->GetLoading())
    {
        if (phigh)
            phigh->Set3DUpdateFlag(1);
        else
            Set3D(0);
    }
    TESObjectREFR::ResetInventory(abLeveledOnly);
    TESForm* pbase = GetObjectReference();
    TESNPC* pnpc = 0;
    TESCreature* pcreature = 0;
    switch (pbase->GetFormType())
    {
    case NPC__ID:
        pnpc = (TESNPC*)pbase;
        break;
    case CREA_ID:
        pcreature = (TESCreature*)pbase;
        break;
    }
    bool abweararmor = true;
    bool abwearweapon = true;
    TESPackage* pPack = GetCurrentPackage();
    if (pPack)
    {
        if (pPack->GetForceUnequipArmor())
            abweararmor = false;
        if (pPack->GetForceUnequipWeapon())
            abwearweapon = 0;
    }
    if (pnpc)
        pnpc->InitDefaultWorn(this, abweararmor, abwearweapon, false, true);
    else if (pcreature)
        pcreature->InitDefaultWorn(this, abweararmor, abwearweapon, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E5FC0 XB1.2.1 0x82383CB8 PC1.2 0x005E5E10 PC1.1 0x005DA3C0 PC1.0 0x005DA4E0 XB1.0 ?.
void Actor::SetAlpha(float afNewAlpha)
{
    NiNode* node = (NiNode*)Get3D();
    if (node)
    {
        if (afNewAlpha >= 1.0f)
        {
            node->RemoveExtraData("MAL");
            return;
        }
        NiExtraData* pdata = node->GetExtraData("MAL");
        FadeNodeMaxAlphaExtraData* palphaExtra = (FadeNodeMaxAlphaExtraData*)NiObject::DynamicCast(
            &FadeNodeMaxAlphaExtraData::ms_RTTI, pdata);
        if (palphaExtra)
        {
            palphaExtra->SetValue(afNewAlpha);
            return;
        }
        node->AddExtraData(new FadeNodeMaxAlphaExtraData(afNewAlpha));
    }
}

// Returns the maximum alpha the "MAL" extra data of the node sets, or 1.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E60B0 XB1.2.1 0x82383DB8 PC1.2 0x005E5F00 PC1.1 0x005DA4A0 PC1.0 0x005DA5C0 XB1.0 ?.
float Actor::GetAlpha()
{
    NiNode* node = (NiNode*)Get3D();
    NiExtraData* pdata = node->GetExtraData("MAL");
    if (!pdata)
        return 1.0f;
    if (FadeNodeMaxAlphaExtraData* data = FadeNodeMaxAlphaExtraData::IsKindOf(pdata) ? (FadeNodeMaxAlphaExtraData*)pdata : 0)
        return data->GetValue();
    return 1.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F7CF0 XB1.2.1 0x8238B5C8 PC1.2 0x005F7B30 PC1.1 0x005E3BF0 PC1.0 0x005E3D50 XB1.0 ?.
void Actor::InitiateMovementBlockedPackage(TESObjectREFR* pBlocker, bool abAddpackage)
{
    if (IsInCombat(true))
        return;
    if (!abAddpackage)
    {
        if (pBlocker)
            pAddMovementBlocked = pBlocker;
        else
            this->pAddMovementBlocked = this;
        return;
    }
    this->pAddMovementBlocked = 0;
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_MOVEMENT_BLOCKED);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(this);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    if (pBlocker)
    {
        PackageTarget* pnew = new PackageTarget;
        ppack->SetPackageTarget(pnew);
        ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
        ppack->GetPackageTarget()->SetTargReference(pBlocker);
        delete pnew;
    }
    ppack->CalculateProcedureType();
    if (pCurrentProcess->pCurrentPackage)
        GetExtra()->SetPackageExtra(this->pCurrentProcess->pCurrentPackage, this->pCurrentProcess->iCurrentProcedureIndex, this->pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    PutCreatedPackage(ppack, 0, 1);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F7EC0 XB1.2.1 0x8238B818 PC1.2 0x005F7D00 PC1.1 0x005E3DD0 PC1.0 0x005E3F30 XB1.0 ?.
void Actor::InitiateGetUpPackage()
{
    TESPackage* pPack = pCurrentProcess->GetPackageThatIsRunning();
    if (GetHorse() || IsRestrained() || eLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS)
        return;
    if (pPack && pPack->GetPackType() == 0x15)
        return;
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_GET_UP);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(this);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_GET_UP;
    this->pCurrentProcess->ComputeLastTimeProcessed();
    PutCreatedPackage(ppack, 1, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E7010 XB1.2.1 0x8238BC58 PC1.2 0x005E6E60 PC1.1 0x005DAE50 PC1.0 0x005DAF70 XB1.0 ?.
void Actor::CombatVocalization(Actor* apTarget, SInt32 aiDialogueTopic, bool abInterrupt)
{
    if (IsSneaking())
        return;
    if (IsUnConscious())
        return;
    if (Main::GetSceneIsComplex() && Random() % 8)
        return;
    if (GetCombatController())
    {
        GetCombatController()->SpeakToTarget(apTarget, aiDialogueTopic, abInterrupt);
        return;
    }
    if (GetCurrentAIProcess())
    {
        TESGameSoundHandle* psound = GetCurrentAIProcess()->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        SpeakCombatTopic(&psound, this, apTarget, aiDialogueTopic, abInterrupt);
    }
}

// Whether the actor wants a torch out given the light level.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E8B80 XB1.2.1 0x82390750 PC1.2 0x005E89D0 PC1.1 0x005D5470 PC1.0 0x005D55C0 XB1.0 ?.
bool Actor::GetShouldUseTorch()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: actors without the torch anim group loaded never want a torch.
    if (!GetAnimation()->GroupLoaded(0x21))
        return false;
#endif
    bool bretVal = false;
    bool bLongerTorch = false;
    if (IsInCombat(true))
    {
        bool bHasTorch = pCurrentProcess->GetCurrentTorch(true) != 0;
        return bHasTorch;
    }
    float fhour = appCalendar.GetHour();
    float fNightEye = GetActorValue(ActorValue::NIGHT_EYE_BONUS) > 0 ? fDetectionNightEyeBonus.uValue.f : 0.0f;
    TESObjectCELL* pparentcell = GetParentCell();
    if (pparentcell && pparentcell->GetInterior())
    {
        if (pparentcell->GetMusicType(0) == CMT_DUNGEON)
        {
            float flight = this->pCurrentProcess->CalculateLightValue(this, 1);
            if (flight > 100.0f)
                flight = 100.0f;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            // 1.2 change: the light level difference is kept in double precision.
            double dLight = flight - fNightEye;
#else
            float dLight = flight - fNightEye;
#endif
            if (dLight < *fTorchLightLevelInterior.GetFloatPtr())
                bretVal = true;
            else if (pCurrentProcess->GetCurrentTorch(true))
            {
                double dDouble = *fTorchLightLevelInterior.GetFloatPtr() * 2.0f;
                if ((float)dLight < *fTorchLightLevelInterior.GetFloatPtr() + dDouble)
                {
                    bretVal = true;
                    bLongerTorch = true;
                }
            }
        }
    }
    else
    {
        NiColor Color = tes->GetSky()->SkyColor[3];
        if (fhour > 20.0f)
        {
            if (Color.r + Color.g + Color.b - fNightEye < fTorchLightLevelNight.uValue.f)
                bretVal = true;
        }
        else if (Color.r + Color.g + Color.b - fNightEye < fTorchLightLevelMorning.uValue.f)
            bretVal = true;
    }
    MiddleHighProcess* pprocess = (MiddleHighProcess*)pCurrentProcess;
    PROCESS_TYPE eLevel;
    if (pprocess && (eLevel = pprocess->GetProcessLevel()) >= PROCESS_TYPE_HIGH && eLevel <= PROCESS_TYPE_MIDDLE_HIGH)
    {
        pprocess = (MiddleHighProcess*)pCurrentProcess;
        if (pprocess)
        {
            if (bLongerTorch)
                pprocess->fTorchEvalTimer = fTorchEvaluationTimer.uValue.f * 5.0f;
            else
                pprocess->fTorchEvalTimer = fTorchEvaluationTimer.uValue.f;
        }
    }
    return bretVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E95D0 XB1.2.1 0x823918E0 PC1.2 0x005E9420 PC1.1 0x005D56F0 PC1.0 0x005D5840 XB1.0 ?.
void Actor::SetRefraction(bool abEnable, float afRefractionPower)
{
    float fpower = afRefractionPower;
    if (abEnable && afRefractionPower <= 0.0f)
    {
        if (GetCurrentAIProcess())
            fpower = GetCurrentAIProcess()->GetScriptRefractionPower();
    }
    bool fade = abEnable;
    if (abEnable && fpower <= 0.0f)
        fade = false;
    BSShaderPPLightingProperty::SetRefractionRecurse((NiNode*)Get3D(), fade, fpower, 0, 0.0f);
    if (ExtraDataList* pextraDataList = &m_Extra)
        pextraDataList->SetRefractionPropertyExtra(fade, afRefractionPower);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E26D0 XB1.2.1 0x82367050 PC1.2 0x005E2530 PC1.1 0x005D7530 PC1.0 0x005D7650 XB1.0 ?.
void Actor::MagicModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    if (aiWhich == ActorValue::FATIGUE && aiValue < 0 && !HasRagDoll())
        return;
    aiValue = (SInt32)FloatFloor((float)aiValue);
    if (BaseProcess* actorProcess = pCurrentProcess)
    {
        TESActorBase* form = GetActorBase(false);
        actorProcess->MagicModActorValue(form, aiWhich, aiValue);
    }
    if (aiWhich == ActorValue::HEALTH && aiValue < 0)
        HandleHealthDamage(apAttacker, (float)aiValue);
    AddChange(CHANGE_ACTOR_MAGIC_MODIFIERS);
    CheckSkillLevelChange(aiWhich, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E28F0 XB1.2.1 0x82367280 PC1.2 0x005E2750 PC1.1 0x005D7720 PC1.0 0x005D7840 XB1.0 ?.
void Actor::ScriptModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    if (aiWhich == ActorValue::FATIGUE && aiValue < 0 && !HasRagDoll())
        return;
    float value = (float)aiValue;
    value = FloatFloor(value);
    aiValue = (SInt32)value;
    value = (float)aiValue;
    pScriptModifiers.AdjustModifier(aiWhich, value, ModifierList::NO_CLAMP);
    if (aiWhich == ActorValue::HEALTH && aiValue < 0)
        HandleHealthDamage(apAttacker, value);
    AddChange(CHANGE_ACTOR_SCRIPT_MODIFIERS);
    CheckSkillLevelChange(aiWhich, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2AB0 XB1.2.1 0x82367470 PC1.2 0x005E2910 PC1.1 0x005D78B0 PC1.0 0x005D79D0 XB1.0 ?.
void Actor::GameModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    if (aiWhich == ActorValue::FATIGUE && aiValue < 0 && !HasRagDoll())
        return;
    float value = (float)aiValue;
    value = FloatFloor(value);
    aiValue = (SInt32)value;
    if (BaseProcess* actorProcess = pCurrentProcess)
    {
        TESActorBase* form = GetActorBase(false);
        actorProcess->GameModActorValue(form, aiWhich, aiValue);
    }
    if (aiWhich == ActorValue::HEALTH && aiValue < 0)
        HandleHealthDamage(apAttacker, (float)aiValue);
    AddChange(CHANGE_ACTOR_GAME_MODIFIERS);
    CheckSkillLevelChange((ActorValue::Index)aiWhich, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E29F0 XB1.2.1 0x823673A0 PC1.2 0x005E2850 PC1.1 0x005D7800 PC1.0 0x005D7920 XB1.0 ?.
void Actor::ScriptModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    if (aiWhich == ActorValue::FATIGUE && afValue < 0.0f && !HasRagDoll())
        return;
    pScriptModifiers.AdjustModifier(aiWhich, afValue, ModifierList::NO_CLAMP);
    if (aiWhich == ActorValue::HEALTH && afValue < 0.0f)
        HandleHealthDamage(apAttacker, afValue);
    AddChange(CHANGE_ACTOR_SCRIPT_MODIFIERS);
    // Heavy and light armor skills change the armor rating of worn items.
    CheckSkillLevelChange(aiWhich, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F10E0 XB1.2.1 0x82393820 PC1.2 0x005F0F20 PC1.1 0x005DDD30 PC1.0 0x005DDE50 XB1.0 ?.
const NiPoint3& Actor::GetLocationOnReference()
{
    if (!IsSwimming())
        return data.Location;
    if (++g_iSwimLocationIndex >= 5)
        g_iSwimLocationIndex = 0;
    memcpy(&g_akSwimLocations[g_iSwimLocationIndex], &data.Location.x, sizeof(NiPoint3));
    if (GetParentCell() && GetParentCell()->HasWater())
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        float waterZ = GetParentCell()->GetWaterHeight() - 5.0f;
        float offset = GetHeight() * 0.75f;
        if (g_akSwimLocations[g_iSwimLocationIndex].z + offset < waterZ)
            g_akSwimLocations[g_iSwimLocationIndex].z = g_akSwimLocations[g_iSwimLocationIndex].z + offset;
        else
            g_akSwimLocations[g_iSwimLocationIndex].z = waterZ;
#else
        float waterZ = GetParentCell()->GetWaterHeight() - 5.0;
        float offset = GetHeight() * 0.75;
        if (waterZ > g_akSwimLocations[g_iSwimLocationIndex].z + offset)
            g_akSwimLocations[g_iSwimLocationIndex].z = g_akSwimLocations[g_iSwimLocationIndex].z + offset;
        else
            g_akSwimLocations[g_iSwimLocationIndex].z = waterZ;
#endif
    }
    return g_akSwimLocations[g_iSwimLocationIndex];
}

// Equipment slots whose enchantments are constant effects.
// GLOBAL PC1.2.1 0x00B1489C XB1.2.1 ? PC1.2 0x00B1489C PC1.1 0x00AD522C PC1.0 0x00ABFC3C XB1.0 ?. Name src: OR PDB
UInt32 WornBodyParts[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 13 };

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline EnchantmentItem* GetItemEnchantment(TESBoundObject* apForm)
{
    TESEnchantableForm* pEnchantable = dynamic_cast<TESEnchantableForm*>(apForm);
    return pEnchantable ? pEnchantable->GetFormEnchanting() : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E03C0 XB1.2.1 ? PC1.2 0x005E01B0 PC1.1 0x005D1EE0 PC1.0 0x005D2070 XB1.0 ?.
void Actor::SetCurrentTarget(TESObjectREFR* apRef)
{
    if (pCurrentProcess)
        pCurrentProcess->SetTarget(apRef);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E2E00 XB1.2.1 ? PC1.2 0x005E2C60 PC1.1 0x005D1F00 PC1.0 0x005D2090 XB1.0 ?.
TESObjectREFR* Actor::GetCurrentPackageTarget()
{
    TESObjectREFR* result = 0;
    if (pCurrentProcess)
    {
        TESPackage* ppack = pCurrentProcess->pCurrentPackage;
        if (ppack && ppack->GetPackageTarget())
            result = ppack->GetPackageTarget()->GetTargReference();
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3270 XB1.2.1 ? PC1.2 0x005E30D0 PC1.1 0x005D21C0 PC1.0 0x005D2350 XB1.0 ?.
bool Actor::IsCreature()
{
    if (GetObjectReference()->GetFormType() == CREA_ID)
        return true;
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E3290 XB1.2.1 0x8236B758 PC1.2 0x005E30F0 PC1.1 0x005D21D0 PC1.0 0x005D2360 XB1.0 ?.
CPP_INLINE bool Actor::IsHorse()
{
    if (IsCreature())
    {
        TESCreature* pCreature = (TESCreature*)GetObjectReference();
        if (pCreature && pCreature->GetData()->eType == 4)
            return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E32F0 XB1.2.1 0x8236B7D8 PC1.2 0x005E3150 PC1.1 0x005D2210 PC1.0 0x005D23A0 XB1.0 ?.
CPP_INLINE TESRace* Actor::GetRace()
{
    if (IsNPC())
    {
        TESNPC* pNpc = (TESNPC*)GetObjectReference();
        if (pNpc)
            return pNpc->GetFormRace();
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E46C0 XB1.2.1 0x823754E8 PC1.2 0x005E4520 PC1.1 0x005D90D0 PC1.0 0x005D91F0 XB1.0 ?.
bool Actor::CheckCastWhenStrikesEnchantment(ItemChange* apWeapon, Actor* apTarget, ArrowProjectile* apArrow, bool& abInsufficientCharge)
{
    abInsufficientCharge = false;
    if (!apWeapon && !apArrow)
        return false;
    TESObjectWEAP* pweapon = 0;
    if (apWeapon && apWeapon->GetContainerObject() && apWeapon->GetContainerObject()->GetFormType() == WEAP_ID)
        pweapon = (TESObjectWEAP*)apWeapon->GetContainerObject();
    else if (!apArrow)
        return false;
    AlchemyItem* ppoison = apArrow ? apArrow->GetPoison() : apWeapon->GetPoison();
    EnchantmentItem* penchantment = apArrow ? apArrow->GetEnchantment() : pweapon->GetFormEnchanting();
    EnchantmentItem* pbowEnchantment;
    if (apArrow)
        pbowEnchantment = apArrow->GetBowEnchantment();
    else
        pbowEnchantment = 0;
    if (!penchantment && !ppoison && !pbowEnchantment)
        return false;
    TESBoundObject* penchantmentSource;
    if (apArrow)
    {
        apArrow->SetDelete(true);
        penchantmentSource = apArrow->GetObjectReference();
    }
    else
    {
        if (penchantment)
        {
            float fcharge = apWeapon->GetItemCharge();
            float fcost = FloorValue(static_cast<EffectItemList*>(penchantment)->GetCost(0));
            if (fcharge >= fcost)
                apWeapon->SetItemCharge(fcharge - fcost, m_Extra.GetContainerChanges(), apWeapon->pExtraObjectList->m_item);
            else
            {
                abInsufficientCharge = true;
                penchantment = 0;
            }
        }
        penchantmentSource = apWeapon->GetContainerObject();
    }
    if (penchantment)
    {
        SetCurrentSpell(penchantment);
        SetDesiredTarget((MagicTarget*)apTarget);
        MagicCaster::ReleaseCast(penchantmentSource);
    }
    if (ppoison)
    {
        SetCurrentSpell(ppoison);
        SetDesiredTarget((MagicTarget*)apTarget);
        MagicCaster::ReleaseCast(penchantmentSource);
        if (apWeapon)
            apWeapon->RemovePoison();
    }
    if (pbowEnchantment)
    {
        SetCurrentSpell(pbowEnchantment);
        SetDesiredTarget((MagicTarget*)apTarget);
        MagicCaster::ReleaseCast(penchantmentSource);
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FBEC0 XB1.2.1 0x82376190 PC1.2 0x005FBD00 PC1.1 0x005E76C0 PC1.0 0x005E77B0 XB1.0 ?.
void Actor::AddObjecttoContainer(TESBoundObject* apObj, ExtraDataList* apExtra, SInt32 aicount)
{
    if (apExtra)
    {
        if (this == pPlayer && apExtra->GetOwner() == pPlayer->GetObjectReference())
            apExtra->RemoveOwnership();
        TESObjectREFR* pref = apExtra->GetReferencePointer();
        if (pref)
        {
            UInt32 id = pref->GetFormID();
            pref->GetExtra()->SetReferencePointer(this);
            pref->AddChange(CHANGE_REFR_ALL_EXTRA);
            BSSimpleList<TESObjectREFR*>* pTemplist = g_processManager.GetActorTargetinganObject(id, this);
            BSSimpleList<TESObjectREFR*>* apactorlist = pTemplist;
            if (pTemplist)
            {
                while (pTemplist)
                {
                    if (!pTemplist->GetItem())
                        break;
                    Actor* apactor = (Actor*)pTemplist->m_item;
                    if (apactor->GetCurrentPackageTarget())
                        apactor->SetCurrentTarget(this);
                    else
                        apactor->SetCurrentTarget(0);
                    pTemplist = pTemplist->m_pkNext;
                }
                apactorlist->RemoveAll();
                delete apactorlist;
            }
        }
    }
    AddBoundObjectItem(apObj, apExtra, aicount);
    if (IsNpc() && apObj->GetFormType() == WEAP_ID)
    {
        ItemChange* pitem = GetBestWeapon(WEAPON_NONE);
        if (pitem)
        {
            if (this != pPlayer && !pPlayer->binBarter)
            {
                EquipObject(pitem->GetContainerObject(), 1, 0, 1, 0);
                if (IsInCombat(true) && apObj->GetFormType() == WEAP_ID)
                {
                    pCurrentProcess->SetWeaponDrawn(1);
                    pCurrentProcess->SetWantWeaponDrawn(1);
                    BaseProcess* proc = pCurrentProcess;
                    proc->ForceWeaponDrawnSheathed(IsWeaponDrawn(), GetBiped(), TESObjectREFR::GetAnimation(), this);
                }
            }
            delete pitem;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005ED860 XB1.2.1 0x823775B8 PC1.2 0x005ED6A0 PC1.1 0x005D9670 PC1.0 0x005D9790 XB1.0 ?.
void Actor::InitPackageLocations()
{
    if (GetDisabled())
        return;
    pCurrentProcess->ComputeLastTimeProcessed();
    if (GetRefPersists())
        this->pCurrentProcess->UpdateMissedPackages(this, 0);
    pCurrentProcess->CheckforNewPackage(this, false);
    TESPackage* pPackage = pCurrentProcess->pCurrentPackage;
    if (pPackage && (SInt8)pPackage->GetPackType() > 2 && !pPackage->IsActorAtLocation(this, false, -1.0f))
    {
        MobileObject* phorse = 0;
        if (pCurrentProcess->pCurrentPackage->GetHorseFlag() && m_Extra.GetTravelHorse())
            phorse = (MobileObject*)this->m_Extra.GetTravelHorse();
        TESObjectCELL* pintcell = pCurrentProcess->pCurrentPackage->GetLocationCell(this);
        TESWorldSpace* pworld = pCurrentProcess->pCurrentPackage->GetLocationWorld(this);
        TESObjectREFR::MoveRefToNewSpace(this, pintcell, pworld);
        SetAngleOnReferenceX(3.402823466e+38f);
        PackageLocation* pLocation = pCurrentProcess->pCurrentPackage->GetPackageLocation();
        if (pLocation && pLocation->GetLocType() == PLT_CELL)
        {
            if (pintcell->GetInterior())
            {
                TESObjectREFR* pref = pintcell->GetFirstRefrType(0x1C, true);
                if (!pref)
                    pref = pintcell->GetFirstRefr();
                if (pref)
                    SetPosition(pref->GetLocationOnReference());
            }
        }
        else
        {
            SetPosition(pCurrentProcess->pCurrentPackage->GetLocationCoord(this));
            if (phorse)
            {
                TESObjectREFR::MoveRefToNewSpace(phorse, pintcell, pworld);
                phorse->SetAngleOnReferenceX(3.402823466e+38f);
                phorse->SetPosition(pCurrentProcess->pCurrentPackage->GetLocationCoord(this));
            }
        }
    }
    UnlockLockDoorsProcedure();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EDA20 XB1.2.1 0x82377860 PC1.2 0x005ED860 PC1.1 0x005E1150 PC1.0 0x005E1270 XB1.0 ?.
void Actor::CastPermanentMagic(bool abWornEnchantmentsOnly)
{
    if (!abWornEnchantmentsOnly)
    {
        TESActorBase* pBase = GetActorBase(false);
        for (BSSimpleList<SpellItem*>* pspells = pBase->GetSpellList(); pspells; pspells = pspells->m_pkNext)
        {
            SpellItem* pspell = pspells->m_item;
            if (pspell)
            {
                MagicCaster* pCaster = this;
                pCaster->CastAbility(pspell, 1);
                pCaster->TransferDisease(pspell, this, 1);
            }
        }
        if (GetBirthSign())
            for (BSSimpleList<SpellItem*>* pspells = ((BirthSign*)GetBirthSign())->GetSpellList(); pspells; pspells = pspells->m_pkNext)
            {
                SpellItem* pspell = pspells->m_item;
                if (pspell)
                {
                    MagicCaster* pCaster = this;
                    pCaster->CastAbility(pspell, 1);
                    pCaster->TransferDisease(pspell, this, 1);
                }
            }
        if (GetRace())
        {
            TESRace* pRace = GetRace();
            for (BSSimpleList<SpellItem*>* pspells = pRace->GetSpellList(); pspells; pspells = pspells->m_pkNext)
            {
                SpellItem* pspell = pspells->m_item;
                if (pspell)
                {
                    MagicCaster* pCaster = this;
                    pCaster->CastAbility(pspell, 1);
                    pCaster->TransferDisease(pspell, this, 1);
                }
            }
        }
        return;
    }
    TESForm* peveryActorAbility = GetObjectReference();
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, (peveryActorAbility && IsActor()) ? (TESContainer*)(TESActorBase*)peveryActorAbility : 0);
    for (UInt32 i = 0; i < 10; i++)
    {
        ItemChange* pitem = pinventory->GetWornItem((BIPED_OBJECT)WornBodyParts[i], false);
        TESEnchantableForm* penchantable = pitem ? dynamic_cast<TESEnchantableForm*>(pitem->GetContainerObject()) : 0;
        EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
        if (penchantment && CanCastWornEnchantment(pitem->GetContainerObject(), pitem->pExtraObjectList ? pitem->pExtraObjectList->m_item : 0))
            ((MagicCaster*)this)->CastWornEnchantment(penchantment, pitem->GetContainerObject(), 1);
        if (pitem)
            delete pitem;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline BSSimpleList<SpellItem*>* Actor_BaseSpellList(Actor* apActor)
{
    TESActorBase* pBase = apActor->GetActorBase(false);
    return pBase->GetSpellList();
}

// Dispels the abilities, birthsign and race spells and worn enchantments of the actor.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4B00 XB1.2.1 0x82377B08 PC1.2 0x005E4960 PC1.1 0x005D9810 PC1.0 0x005D9930 XB1.0 ?.
void Actor::DispelPermanentMagic()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    for (BSSimpleList<SpellItem*>* ptotal = Actor_BaseSpellList(this); ptotal; ptotal = ptotal->m_pkNext)
    {
        if (ptotal->m_item)
        {
            MagicItem* pitem = ptotal->m_item;
            if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                MagicTarget::Dispel(pitem, 0, 0);
        }
    }
#else
    BSSimpleList<SpellItem*>* ptotal = Actor_BaseSpellList(this);
    BSSimpleList<SpellItem*>* pspells = Actor_BaseSpellList(this);
    SInt32 icount = pspells->ItemsInList();
    while (ptotal)
    {
        if (ptotal->m_item)
        {
            MagicItem* pitem = ptotal->m_item;
            if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                MagicTarget::Dispel(pitem, 0, 0);
        }
        if (pspells->CountItems() != icount)
        {
            ptotal = Actor_BaseSpellList(this);
            icount = Actor_BaseSpellList(this)->ItemsInList();
        }
        else
            ptotal = ptotal->m_pkNext;
    }
#endif
    if (GetBirthSign())
        for (BSSimpleList<SpellItem*>* ptotal = ((BirthSign*)GetBirthSign())->GetSpellList(); ptotal; ptotal = ptotal->m_pkNext)
        {
            if (ptotal->m_item)
            {
                MagicItem* pitem = ptotal->m_item;
                if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                    this->MagicTarget::Dispel(pitem, 0, 0);
            }
        }
    if (GetRace())
    {
        TESRace* pRace = GetRace();
        for (BSSimpleList<SpellItem*>* ptotal = pRace->GetSpellList(); ptotal; ptotal = ptotal->m_pkNext)
        {
            if (ptotal->m_item)
            {
                MagicItem* pitem = ptotal->m_item;
                if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                    this->MagicTarget::Dispel(pitem, 0, 0);
            }
        }
    }
    TESForm* peveryActorAbility = GetObjectReference();
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, (peveryActorAbility && IsActor()) ? (TESContainer*)(TESActorBase*)peveryActorAbility : 0);
    for (UInt32 i = 0; i < 10; i++)
    {
        ItemChange* pitem = pinventory->GetWornItem((BIPED_OBJECT)WornBodyParts[i], false);
        if (pitem)
        {
            if (GetItemEnchantment(pitem->GetContainerObject()))
                MagicTarget::Dispel(pitem->GetContainerObject(), false);
            delete pitem;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4DD0 XB1.2.1 0x82377E30 PC1.2 0x005E4C30 PC1.1 0x005D99F0 PC1.0 0x005D9B10 XB1.0 ?.
void Actor::PreloadPermanentMagic()
{
    TESActorBase* pBase = GetActorBase(false);
    for (BSSimpleList<SpellItem*>* pspells = pBase->GetSpellList(); pspells; pspells = pspells->m_pkNext)
    {
        if (pspells->m_item)
        {
            MagicItem* pitem = pspells->m_item;
            if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                pitem->Preload(0);
        }
    }
    if (GetBirthSign())
        for (BSSimpleList<SpellItem*>* pspells = ((BirthSign*)GetBirthSign())->GetSpellList(); pspells; pspells = pspells->m_pkNext)
        {
            if (pspells->m_item)
            {
                MagicItem* pitem = pspells->m_item;
                if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                    pitem->Preload(0);
            }
        }
    if (GetRace())
    {
        TESRace* pRace = GetRace();
        for (BSSimpleList<SpellItem*>* pspells = pRace->GetSpellList(); pspells; pspells = pspells->m_pkNext)
        {
            if (pspells->m_item)
            {
                MagicItem* pitem = pspells->m_item;
                if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                    pitem->Preload(0);
            }
        }
    }
    TESForm* peveryActorAbility = GetObjectReference();
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, (peveryActorAbility && IsActor()) ? (TESContainer*)(TESActorBase*)peveryActorAbility : 0);
    for (UInt32 i = 0; i < 10; i++)
    {
        ItemChange* pitem = pinventory->GetWornItem((BIPED_OBJECT)WornBodyParts[i], false);
        TESEnchantableForm* penchantable = pitem ? dynamic_cast<TESEnchantableForm*>(pitem->GetContainerObject()) : 0;
        EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
        if (penchantment)
            ((MagicItem*)penchantment)->Preload(0);
        if (pitem)
            delete pitem;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4FC0 XB1.2.1 0x823780A0 PC1.2 0x005E4E20 PC1.1 0x005D9BC0 PC1.0 0x005D9CE0 XB1.0 ?.
void Actor::UnloadPermanentMagic()
{
    TESActorBase* pBase = GetActorBase(false);
    for (BSSimpleList<SpellItem*>* pspells = pBase->GetSpellList(); pspells; pspells = pspells->m_pkNext)
    {
        if (pspells->m_item)
        {
            MagicItem* pitem = pspells->m_item;
            if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                pitem->Unload(1);
        }
    }
    if (GetBirthSign())
        for (BSSimpleList<SpellItem*>* pspells = ((BirthSign*)GetBirthSign())->GetSpellList(); pspells; pspells = pspells->m_pkNext)
        {
            if (pspells->m_item)
            {
                MagicItem* pitem = pspells->m_item;
                if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                    pitem->Unload(1);
            }
        }
    if (GetRace())
    {
        TESRace* pRace = GetRace();
        for (BSSimpleList<SpellItem*>* pspells = pRace->GetSpellList(); pspells; pspells = pspells->m_pkNext)
        {
            if (pspells->m_item)
            {
                MagicItem* pitem = pspells->m_item;
                if (pitem->GetSpellType() == MagicSystem::ABILITY || pitem->GetSpellType() == MagicSystem::DISEASE)
                    pitem->Unload(1);
            }
        }
    }
    TESForm* peveryActorAbility = GetObjectReference();
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, (peveryActorAbility && IsActor()) ? (TESContainer*)(TESActorBase*)peveryActorAbility : 0);
    for (UInt32 i = 0; i < 10; i++)
    {
        ItemChange* pitem = pinventory->GetWornItem((BIPED_OBJECT)WornBodyParts[i], false);
        TESEnchantableForm* penchantable = pitem ? dynamic_cast<TESEnchantableForm*>(pitem->GetContainerObject()) : 0;
        EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
        if (penchantment)
            ((MagicItem*)penchantment)->Unload(1);
        if (pitem)
            delete pitem;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EDC40 XB1.2.1 0x823789C8 PC1.2 0x005EDA80 PC1.1 0x005D9D90 PC1.0 0x005D9EB0 XB1.0 ?.
NiNode* Actor::GetMagicNode()
{
    if (!Get3D())
        return 0;
    Animation* panim;
    if (this == pPlayer && pPlayer->Get3D(0) && pPlayer->Get3D(0)->GetAppCulled())
        panim = pPlayer->GetAnimation(1);
    else
        panim = GetAnimation();
    if (panim)
    {
        NiControllerManager* pmanager = panim->GetControllerManager();
        if (pmanager)
        {
            NiAVObjectPalette* ppalette = pmanager->GetObjectPalette();
            if (ppalette)
            {
                NiAVObject* pobj = ppalette->GetAVObject("magicNode");
                if (pobj)
                    return pobj->IsNode();
            }
        }
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F43E0 XB1.2.1 0x82379008 PC1.2 0x005F4220 PC1.1 0x005E84D0 PC1.0 0x005E85C0 XB1.0 ?.
void Actor::UpdateMagic(float afElapsedTime)
{
    if (GetCurrentSpell())
    {
        BSAnimGroupSequence* sequence = pCurrentProcess->GetAnimActionAnimSeq();
        if (sequence)
        {
            switch (sequence->GetAnimGroup()->GetType())
            {
            case ANIM_GROUP_ATTACK_LEFT:
            case ANIM_GROUP_ATTACK_RIGHT:
            case ANIM_GROUP_ATTACK_NORMAL_POWER:
            case ANIM_GROUP_CAST_SELF:
            case ANIM_GROUP_CAST_TOUCH:
            case ANIM_GROUP_CAST_TARGET:
            case ANIM_GROUP_CAST_SELF_ALT:
            case ANIM_GROUP_CAST_TOUCH_ALT:
            case ANIM_GROUP_CAST_TARGET_ALT:
                break;
            default:
                sequence = 0;
                break;
            }
        }
        if (!sequence)
            SetCurrentSpell(0);
    }
    BaseProcess* proc = this->pCurrentProcess;
    if (proc && proc->GetShouldCheckMagicNode())
        CheckMagicNode();
    if (MagicCaster::pLight)
        MagicCaster::UpdateLight(afElapsedTime);
    MagicCaster::UpdateCaster(afElapsedTime);
    MagicTarget::UpdateTarget(afElapsedTime);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E51B0 XB1.2.1 0x823791F8 PC1.2 0x005E5010 PC1.1 0x005D37F0 PC1.0 0x005D3980 XB1.0 ?.
void Actor::CastAbility(SpellItem* apSpell, bool abLoadCast)
{
    if (GetCurrentAIProcess())
        GetCurrentAIProcess()->CastAbility(this, apSpell, abLoadCast);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E51E0 XB1.2.1 0x82379238 PC1.2 0x005E5040 PC1.1 0x005D3820 PC1.0 0x005D39B0 XB1.0 ?.
void Actor::TransferDisease(SpellItem* apSpell, MagicTarget* apDesiredTarget, bool abLoadCast)
{
    if (GetCurrentAIProcess())
        GetCurrentAIProcess()->TransferDisease(this, apSpell, apDesiredTarget, abLoadCast);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E5220 XB1.2.1 0x82379278 PC1.2 0x005E5080 PC1.1 0x005D3850 PC1.0 0x005D39E0 XB1.0 ?.
BSSimpleList<ActiveEffect*>* Actor::GetActiveEffectList()
{
    if (GetCurrentAIProcess())
        return (BSSimpleList<ActiveEffect*>*)GetCurrentAIProcess()->GetActiveEffectList();
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E5240 XB1.2.1 0x823792A0 PC1.2 0x005E50A0 PC1.1 0x005D3870 PC1.0 0x005D3A00 XB1.0 ?.
float Actor::CheckResistance(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect)
{
    if (!apSpell->IsHostile() || apActiveEffect->FromWornEnchantment())
        return 1.0f;
    bool bpoisonPotion;
    AlchemyItem* ppotion;
    if (apSpell->GetSpellType() == MagicSystem::POTION)
        ppotion = dynamic_cast<AlchemyItem*>(apSpell);
    else
        ppotion = 0;
    bpoisonPotion = ppotion && ppotion->CanBePoison();
    if (ppotion && !bpoisonPotion)
        return 1.0f;
    if (apSpell->GetSpellType() == MagicSystem::WORTCRAFT)
    {
        IngredientItem* pingredient = dynamic_cast<IngredientItem*>(apSpell);
        if (pingredient && (pingredient->data.iFlags & 2))
            return 1.0f;
    }
    SInt32 icasterSkill;
    Actor* pcasterActor = dynamic_cast<Actor*>(apCaster);
    if (pcasterActor)
        icasterSkill = pcasterActor->GetActorValue(MagicSystem::MagicSchoolToSkill(apActiveEffect->GetEffectItem()->GetMagicSchool()));
    else
        icasterSkill = 100;
    ActorValue::Index etypeResistanceVariable;
    if (bpoisonPotion || apSpell->GetSpellType() == MagicSystem::POISON)
        etypeResistanceVariable = (ActorValue::Index)0x43;
    else
        etypeResistanceVariable = (ActorValue::Index)0x40;
    Actor* ptargetActor = this;
    float fmagicTypeResist = ptargetActor->GetActorFloatValue(etypeResistanceVariable);
    float feffectResist = 0.0f;
    if (ptargetActor)
    {
        ActorValue::Index eeffectResistVar = (ActorValue::Index)apActiveEffect->GetEffectItem()->GetEffectSetting()->data.iResistVariable;
        if (eeffectResistVar != -1 && eeffectResistVar != etypeResistanceVariable)
            feffectResist = ptargetActor->GetActorFloatValue(eeffectResistVar);
    }
    float fresistance = MagicFormulas::GetMagicTargetResistance(icasterSkill, pcasterActor ? pcasterActor->GetActorValue(ActorValue::LUCK) : 100, ptargetActor->GetActorValue(ActorValue::WILLPOWER), fmagicTypeResist, feffectResist);
    return fresistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E5400 XB1.2.1 0x823795B0 PC1.2 0x005E5260 PC1.1 0x005D3A20 PC1.0 0x005D3BB0 XB1.0 ?.
MagicItem* Actor::GetCurrentSpell()
{
    if (GetCurrentAIProcess())
        return (MagicItem*)GetCurrentAIProcess()->GetCurrentSpell();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E5420 XB1.2.1 0x823795D8 PC1.2 0x005E5280 PC1.1 0x005D3A40 PC1.0 0x005D3BD0 XB1.0 ?.
void Actor::SetCurrentSpell(MagicItem* apCurrentSpell)
{
    if (GetCurrentAIProcess())
        GetCurrentAIProcess()->SetCurrentSpell(apCurrentSpell);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E5440 XB1.2.1 0x823795F8 PC1.2 0x005E52A0 PC1.1 0x005D3A60 PC1.0 0x005D3BF0 XB1.0 ?.
MagicTarget* Actor::GetDesiredTarget()
{
    if (GetCurrentAIProcess())
        return GetCurrentAIProcess()->GetDesiredTarget();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E5460 XB1.2.1 0x82379620 PC1.2 0x005E52C0 PC1.1 0x005D3A80 PC1.0 0x005D3C10 XB1.0 ?.
void Actor::SetDesiredTarget(MagicTarget* apDesiredTarget)
{
    if (GetCurrentAIProcess())
        GetCurrentAIProcess()->SetDesiredTarget(apDesiredTarget);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E54A0 XB1.2.1 0x82379F38 PC1.2 0x005E5300 PC1.1 0x005D3AC0 PC1.0 0x005D3C50 XB1.0 ?.
bool Actor::CheckAbsorb(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abReducedChance)
{
    SInt32 idieRoll = Random() % 100;
    SInt32 ichance = GetActorValue(ActorValue::ABSORB_CHANCE);
    if (abReducedChance)
        ichance = (SInt32)(ichance * fReflectedAbsorbChanceReduction.uValue.f);
    if (idieRoll < ichance)
    {
        GameModActorValue(ActorValue::MAGICKA, apActiveEffect->GetEffectItem()->GetCost(0), 0);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E5520 XB1.2.1 0x8237A058 PC1.2 0x005E5380 PC1.1 0x005D3B40 PC1.0 0x005D3CD0 XB1.0 ?.
bool Actor::CheckReflect(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect)
{
    Actor* pcasterActor = dynamic_cast<Actor*>(apCaster);
    if (pcasterActor && pcasterActor != this)
    {
        SInt32 idieRoll = Random() % 100;
        if (idieRoll < GetActorValue(ActorValue::REFLECT_CHANCE))
        {
            apActiveEffect->SetCaster(this);
            if (((MagicTarget*)pcasterActor)->CheckAbsorb(this, apSpell, apActiveEffect, true))
                ((MagicTarget*)pcasterActor)->EffectAbsorbed(this, apActiveEffect);
            else
                pcasterActor->GetMagicTarget()->CheckAddEffect(this, apSpell, apActiveEffect);
            return true;
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F5170 XB1.2.1 0x8237D628 PC1.2 0x005F4FB0 PC1.1 0x005E1510 PC1.0 0x005E1630 XB1.0 ?.
void Actor::InitiateFindWeaponorArrow(bool baArrow, SInt32 aiNumber)
{
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_EXPLORE);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(false);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(this);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_AQUIRE;
    ppack->GetPackageTarget()->SetTargType(PTT_TYPE);
    ppack->GetPackageTarget()->SetTargValue(aiNumber);
    delete pnew;
    if (!baArrow)
        ppack->GetPackageTarget()->SetTargObjectType(POTYPE_WEAP);
    else
        ppack->GetPackageTarget()->SetTargObjectType(POTYPE_AMMO);
    pCurrentProcess->ComputeLastTimeProcessed();
    if (this->pCurrentProcess->pCurrentPackage)
        GetExtra()->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    PutCreatedPackage(ppack, 1, 1);
    pCurrentProcess->ResetSearchChatterTimer();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006034B0 XB1.2.1 0x8237E300 PC1.2 0x006032F0 PC1.1 0x005F0B30 PC1.0 0x005F0C20 XB1.0 ?.
void Actor::HandleHealthDamage(Actor* apAttacker, float afDamage)
{
#ifdef VIBLIVION_OBSE
    if (IsDead(false))
        return;
    OBSEHooks::HealthDamage(this, apAttacker, afDamage);
    if (GetActorFloatValue(ActorValue::HEALTH) < 1.0f)
        Kill(apAttacker, afDamage);
#else
    if (!IsDead(false) && GetActorFloatValue(ActorValue::HEALTH) < 1.0f)
        Kill(apAttacker, afDamage);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2CD0 XB1.2.1 0x823676A0 PC1.2 0x005E2B30 PC1.1 0x005D7AA0 PC1.0 0x005D7BC0 XB1.0 ?.
void Actor::ModActorBaseValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    TESActorBase* base = GetActorBase(false);
    base->ModActorValue(aiWhich, aiValue);
    CheckSkillLevelChange(aiWhich, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F5B70 XB1.2.1 0x8237F240 PC1.2 0x005F59B0 PC1.1 0x005E9430 PC1.0 0x005E9520 XB1.0 ?.
void Actor::HandleBlockedAttack(float afFullDamage, float afPercentageBlocked, Actor* apBlockingActor, ArrowProjectile* apArrow)
{
    ItemChange* pshieldItem = apBlockingActor->pCurrentProcess->GetCurrentShield(1);
    ItemChange* pblockItem;
    if (pshieldItem)
        pblockItem = pshieldItem;
    else
        pblockItem = apBlockingActor->pCurrentProcess->GetCurrentWeapon(1);
    float fabsorbedDamage = afFullDamage * afPercentageBlocked;
    if (CombatController::GetShowVerboseMessages())
        Interface::PrintLine("%.20s blocks %.0f%% of %.20s's blow!",
            apBlockingActor->GetFullName(), afPercentageBlocked * 100.0f, GetFullName());
    if (afPercentageBlocked > 0.0f || !pblockItem)
        apBlockingActor->UseSkill(ActorValue::BLOCK, SA_BLOCK, 0.0f);
    SInt32 result = SkillLevel::GetSkillLevel(apBlockingActor->GetBaseActorValue(ActorValue::BLOCK));
    if (result == 0)
    {
        float ffatigueModifier = CombatFormulas::CalcFatigueBlocking(apBlockingActor->GetActorValue(ActorValue::BLOCK), afFullDamage, afPercentageBlocked);
        apBlockingActor->DrainFatigue(-ffatigueModifier);
    }
#ifdef VIBLIVION_OBSE
    if ((result <= 1 || !OBSEHooks::SkillPerkEnabled(ActorValue::BLOCK, 2)) && pblockItem && apBlockingActor->DamageEquipment(pblockItem, fabsorbedDamage, false))
#else
    if (result <= 1 && pblockItem && apBlockingActor->DamageEquipment(pblockItem, fabsorbedDamage, false))
#endif
    {
        apBlockingActor->SetBlock(0);
        if (CombatController::GetShowVerboseMessages())
        {
            const char* kind = pshieldItem ? "shield" : "weapon";
            Interface::PrintLine("%.20s's %s shatters under the blow and is now useless!",
                apBlockingActor->GetFullName(), kind, afPercentageBlocked * 100.0f, GetFullName());
        }
    }
    if (apArrow && afPercentageBlocked >= fArrowBounceBlockPercentage.uValue.f)
        apArrow->Bounce(NiPoint3::ZERO, NiPoint3::ZERO);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F6330 XB1.2.1 0x82384FA0 PC1.2 0x005F6170 PC1.1 0x005EA7F0 PC1.0 0x005EA8E0 XB1.0 ?.
void Actor::StopCombat(Actor* apAttacker)
{
    if (IsActoraGuard() && pPlayer->bBeingChased && IsInCombat(true)
        && pCurrentProcess->GetTarget() == pPlayer)
        pPlayer->pCurrentProcess->ModNumberGuardsArresting(-1);
    if (!apAttacker || apAttacker == pPlayer)
        pPlayer->RemoveActorFromPlayercombatList(this);
    Actor::SetBlock(0);
    SetBeenAttacked(0);
    BSSimpleList<SpectatorEventActor*>* pallies = SpectatorEventsRunning.GetActorsOnTeam(this, PROCESS_TYPE_COUNT);
    BSSimpleList<SpectatorEventActor*>* palliesHead = pallies;
    if (pallies)
    {
        do
        {
            SpectatorEventActor* pspectator = pallies->m_item;
            pallies = pallies->m_pkNext;
            if (pspectator && ((Actor*)pspectator->pActor) && ((Actor*)pspectator->pActor)->GetCombatController())
                ((Actor*)pspectator->pActor)->GetCombatController()->CheckRemoveAlly(this);
        } while (pallies);
        palliesHead->RemoveAll();
        delete palliesHead;
    }
    BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, this);
    BSSimpleList<SpectatorEvent*>* phead = peventlist;
    while (peventlist && peventlist->GetItem())
    {
        SpectatorEvent* pevent = peventlist->GetItem();
        peventlist = peventlist->m_pkNext;
        pevent->RemoveActorforEvent(this);
    }
    phead->RemoveAll();
    delete phead;
    if (GetCurrentAIProcess() && GetCurrentAIProcess()->GetRunOncePackage())
        pCurrentProcess->SetRunOncePackage(0);
    if (pCurrentProcess)
        pCurrentProcess->SetMoveMode(0);
    if (GetCombatController())
    {
        bool bcombatEnded = GetCombatController()->StopCombat(apAttacker);
        if (!IsDead(false) && bcombatEnded)
        {
            if (CombatController::GetShowVerboseMessages())
                Interface::PrintLine("%.20s stops combat.", GetFullName());
            Actor::EndInterruptPackage();
        }
    }
    if (GetCurrentAIProcess())
    {
        GetCurrentAIProcess()->SetIsAggressor(0);
        pCurrentProcess->ClearCombatHeadTrackTarget();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EE3A0 XB1.2.1 0x823852B0 PC1.2 0x005EE1E0 PC1.1 0x005DA7A0 PC1.0 0x005DA8C0 XB1.0 ?.
bool Actor::AddTarget(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget)
{
    if (m_Extra.GetGhost() && apSpell->GetSpellType() != MagicSystem::ABILITY)
        return false;
    bool badded = MagicTarget::AddTarget(apCaster, apSpell, apActiveEffect, false);
    if (apSpell->IsHostile() && apSpell->GetSpellType() != MagicSystem::DISEASE
        && apSpell->GetSpellType() != MagicSystem::ABILITY)
    {
        Actor* pcasterActor = dynamic_cast<Actor*>(apCaster);
        if (pcasterActor && pcasterActor->GetObjectReference() != GetObjectReference())
        {
            Script::SetActionFlag(pcasterActor, &this->m_Extra, 0x80);
            bool bdoAlarm = true;
            if (apSpell->GetSpellType() == MagicSystem::ENCHANTMENT)
            {
                EnchantmentItem* pench = dynamic_cast<EnchantmentItem*>(apSpell);
                if (pench && pench->data.eCastingType == MagicSystem::WHEN_STRIKES
                    && !(apActiveEffect->GetEnchantmentSource() && apActiveEffect->GetEnchantmentSource()->GetFormType() == AMMO_ID && (UInt8)abAreaTarget))
                    bdoAlarm = false;
            }
            if (apSpell->GetSpellType() != MagicSystem::POTION && bdoAlarm)
                AttackedBy(pcasterActor, apActiveEffect);
            if (pcasterActor == pPlayer)
                HUDReticle::SetEnemyActor(this);
        }
    }
    return badded;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EE510 XB1.2.1 0x823854F8 PC1.2 0x005EE350 PC1.1 0x005E2490 PC1.0 0x005E25B0 XB1.0 ?.
void Actor::EffectAdded(ActiveEffect* apEffect)
{
    if (!apEffect)
        return;
    if (!GetCurrentAIProcess())
        return;
    {
        MagicSystem::FlareType etype = MagicSystem::CheckEffectFlares((MagicSystem::EffectID)apEffect->GetEffectItem()->GetEffectSetting()->GetEffectID());
        if (etype && !this->pCurrentProcess->ShouldCheckFlare(GetActiveEffectList(), etype))
            pCurrentProcess->SetRefreshFlareFlags();
        etype = MagicSystem::CheckEffectTriggersFlare((MagicSystem::EffectID)apEffect->GetEffectItem()->GetEffectSetting()->GetEffectID());
        if (etype && pCurrentProcess->ShouldCheckFlare(GetActiveEffectList(), etype)
            && g_processManager.FlareHitEffect(this, etype))
            apEffect->ForceNoHitEffect();
        UInt8 food = 0;
        if (IngredientItem* pingredient = dynamic_cast<IngredientItem*>(apEffect->GetSpell()))
            food = pingredient->IsFood();
        else if (AlchemyItem* ppotion = dynamic_cast<AlchemyItem*>(apEffect->GetSpell()))
            food = ppotion->IsFood();
        if (apEffect->GetEffectItem()->IsHostile() && apEffect->GetSpellType() != MagicSystem::ABILITY && !food)
        {
            bool bfood = true;
            if (apEffect->GetEffectItem()->GetEffectSetting()->GetEffectID() != MagicSystem::SILENCE)
                bfood = food;
            TriggerPain(bfood, true);
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6570 XB1.2.1 0x82385720 PC1.2 0x005E63C0 PC1.1 0x005D4370 PC1.0 0x005D44F0 XB1.0 ?.
void Actor::EffectRemoved(ActiveEffect* apEffect)
{
    if (apEffect && pCurrentProcess)
    {
        UInt32 etype = apEffect->GetEffectItem()->GetEffectSetting()->GetEffectID();
        if (MagicSystem::CheckEffectFlares((MagicSystem::EffectID)etype))
            this->pCurrentProcess->SetRefreshFlareFlags();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E0B70 XB1.2.1 0x82385780 PC1.2 0x005E0960 PC1.1 0x005D43B0 PC1.0 0x005D4530 XB1.0 ?.
void Actor::EffectAbsorbed(MagicCaster* apCaster, ActiveEffect* apEffect)
{
    TESEffectShader* preflectEffect = MagicSystem::GetReflectShaderEffect();
    MagicShaderHitEffect* peffect = new MagicShaderHitEffect(this, preflectEffect, 0.0f);
    if (peffect->Init())
        g_processManager.AddTempEffect(peffect);
    else
        delete peffect;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E0C20 XB1.2.1 0x82385840 PC1.2 0x005E0A10 PC1.1 0x005D4450 PC1.0 0x005D45D0 XB1.0 ?.
void Actor::EffectReflected(MagicCaster* apCaster, ActiveEffect* apEffect)
{
    TESEffectShader* pabsorbEffect = MagicSystem::GetAbsorbShaderEffect();
    MagicShaderHitEffect* peffect = new MagicShaderHitEffect(this, pabsorbEffect, 0.0f);
    if (peffect->Init())
        g_processManager.AddTempEffect(peffect);
    else
        delete peffect;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0DA0 XB1.2.1 ? PC1.2 0x005E0B90 PC1.1 0x005D4640 PC1.0 0x005D47C0 XB1.0 ?.
bool Actor::IsWeaponDrawn()
{
    if (pCurrentProcess)
        return pCurrentProcess->GetWeaponDrawn();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EE660 XB1.2.1 0x82386E10 PC1.2 0x005EE4A0 PC1.1 0x005DA9F0 PC1.0 0x005DAB10 XB1.0 ?.
NiPoint3 Actor::GetLookingAtLocation()
{
    BipedAnim* pbiped = GetBiped();
    NiPoint3 pt = NiPoint3::ZERO;
    NiAVObject* phead = 0;
    if (pbiped)
        phead = pbiped->GetParentBone(BIPED_BONE_HEAD);
    if (!phead)
    {
        NiAVObject* pobj = Get3D();
        if (pobj)
        {
            NiTimeController* pcontroller = pobj->GetController(&NiControllerManager::ms_RTTI);
            if (pcontroller)
            {
                NiAVObjectPalette* pobjPalette = ((NiControllerManager*)pcontroller)->GetObjectPalette();
                if (pobjPalette)
                {
                    phead = pobjPalette->GetAVObject("Bip01 Head");
                    if (!phead)
                        phead = pobjPalette->GetAVObject("Bip02 Head");
                }
            }
        }
    }
    if (phead)
    {
        pt += phead->GetWorldTransform().m_Translate;
        return pt;
    }
    pt.z += GetHeight() * 0.9f;
    pt += GetLocationOnReference();
    return pt;
}

// Ticks the greater power cooldowns and drops the expired ones.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E7A60 XB1.2.1 0x8238D840 PC1.2 0x005E78B0 PC1.1 0x005DB830 PC1.0 0x005DB950 XB1.0 ?.
void Actor::UpdateCastPowers(float afElapsedTime)
{
    BSSimpleList<CastPowerItem*>* plist = &CastPowers;
    BSSimpleList<CastPowerItem*>* pRemoveList = new BSSimpleList<CastPowerItem*>;
    while (plist)
    {
        CastPowerItem* pitem = plist->m_item;
        plist = plist->m_pkNext;
        if (!pitem)
            continue;
        if (pitem->fTimeRemaining <= 0.0f)
            pRemoveList->AddHead(pitem);
        else
            pitem->fTimeRemaining -= afElapsedTime;
    }
    plist = pRemoveList;
    while (plist && plist->m_item)
    {
        CastPowers.Remove(plist->m_item);
        plist = plist->m_pkNext;
    }
    pRemoveList->RemoveAll();
    delete pRemoveList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E7D00 XB1.2.1 0x8238DF00 PC1.2 0x005E7B50 PC1.1 0x005DBA60 PC1.0 0x005DBB80 XB1.0 ?.
UInt16 Actor::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = MobileObject::GetSaveSize(aiFlags);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 7;
    if (aiFlags & CHANGE_ACTOR_LIFESTATE)
        isize += 1;
    if (IsHorse())
    {
        isize += 1;
        if (pHorseRider)
            isize += 4;
    }
    if (aiFlags & CHANGE_ACTOR_DISPOSITION_MODIFIERS)
    {
        isize += 2;
        for (BSSimpleList<DispositionModifier*>* pmodlist = &DispModifierList; pmodlist; pmodlist = pmodlist->m_pkNext)
        {
            if (pmodlist->IsEmpty())
                break;
            if (pmodlist->m_item->pactormodified)
                isize += 8;
        }
    }
    if (aiFlags & CHANGE_ACTOR_EQUIPMENT)
        isize += 4;
    isize += 2;
    isize += CastPowers.ItemsInList() * 8;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3C)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x44 && (aiFlags & CHANGE_ACTOR_SCRIPT_MODIFIERS))
        isize += pScriptModifiers.GetSaveSize();
    if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
        isize += 5;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x61)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x65)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        isize += 0xE;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x73)
        isize += 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x7B)
        isize += 1;
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0x4323, 0x4290, 0x427F), ".\\AI\\Actor.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E7EF0 XB1.2.1 0x8238E190 PC1.2 0x005E7D40 PC1.1 0x005DBC10 PC1.0 0x005DBD30 XB1.0 ?.
void Actor::SaveGame(UInt32 aiFlags)
{
    MobileObject::SaveGame(aiFlags);
    SAVE_BLOCK_BEGIN_LOG();
    SaveGameData(&fLastUpdate, 4);
    SaveGameData(&bForceRun, 1);
    SaveGameData(&bForceSneak, 1);
    SaveGameData(&bProcessMe, 1);
    if (aiFlags & CHANGE_ACTOR_LIFESTATE)
    {
        UInt8 clifestate = eLifeState;
        SaveGameData(&clifestate, 1);
    }
    if (IsHorse())
    {
        bool bhasRider = 0;
        if (pHorseRider)
            bhasRider = 1;
        SaveGameData(&bhasRider, 1);
        if (bhasRider)
        {
            UInt32 iriderID = this->pHorseRider->GetFormID();
            SaveNumericID(&iriderID, 4);
        }
    }
    if (aiFlags & CHANGE_ACTOR_DISPOSITION_MODIFIERS)
    {
        UInt16 icount = 0;
        UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
        pSaveLoadGame->SaveGameData(&icount, 2);
        for (BSSimpleList<DispositionModifier*>* pmodlist = &DispModifierList; pmodlist; pmodlist = pmodlist->m_pkNext)
        {
            if (pmodlist->IsEmpty())
                break;
            DispositionModifier* pmod = pmodlist->m_item;
            if (pmod->pactormodified)
            {
                UInt32 iactorID = pmod->pactormodified->GetFormID();
                SaveNumericID(&iactorID, 4);
                SaveGameData(pmod, 4);
                icount++;
            }
        }
        *pcount = icount;
    }
    if (aiFlags & CHANGE_ACTOR_EQUIPMENT)
    {
        UInt32 ihash = pSaveLoadGame->ComputeArmorHash(this);
        SaveGameData(&ihash, 4);
    }
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<CastPowerItem*>* plist = &CastPowers; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        CastPowerItem* pcastPower = plist->m_item;
        UInt32 ipowerID = 0;
        if (pcastPower->pPower)
            ipowerID = pcastPower->pPower->GetFormID();
        SaveNumericID(&ipowerID, 4);
        SaveGameData(&pcastPower->fTimeRemaining, 4);
        icount++;
    }
    *pcount = icount;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
    {
        UInt32 imyKillerID = 0;
        if (pMyKiller)
            imyKillerID = this->pMyKiller->GetFormID();
        SaveNumericID(&imyKillerID, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3C)
    {
        UInt32 itemplateActorBaseID = 0;
        if (pTemplateActorBase)
            itemplateActorBaseID = this->pTemplateActorBase->GetFormID();
        SaveNumericID(&itemplateActorBaseID, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x44 && (aiFlags & CHANGE_ACTOR_SCRIPT_MODIFIERS))
        pScriptModifiers.SaveGame();
    if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
    {
        pSaveLoadGame->SaveGameData(&bMurderAlarm, 1);
        UInt32 iaddMovementBlockedID = 0;
        if (pAddMovementBlocked)
            iaddMovementBlockedID = this->pAddMovementBlocked->GetFormID();
        pSaveLoadGame->SaveNumericID(&iaddMovementBlockedID, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x61)
    {
        UInt32 idialogueItemTargetID = 0;
        if (pDialogueItemTarget)
            idialogueItemTargetID = this->pDialogueItemTarget->GetFormID();
        pSaveLoadGame->SaveNumericID(&idialogueItemTargetID, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x65)
        SaveGameData(&fCheckMyDeadBodyTimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        SaveGameData(&fTargetPriorityTimer, 4);
        SaveGameData(&bForceUpdateQuestTarget, 1);
        SaveGameData(&bInWater, 1);
        SaveGameData(&fHeadTrackTimer, 4);
        SaveGameData(&fUpdateTargetTimer, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x73)
        SaveGameData(&bSetOnDeath, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x7B)
        SaveGameData(&bDeadFlag, 1);
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x43C2, 0x432F, 0x431E), ".\\AI\\Actor.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F85E0 XB1.2.1 0x8238EE40 PC1.2 0x005F8420 PC1.1 0x005E4240 PC1.0 0x005E43A0 XB1.0 ?.
void Actor::Revert(UInt32 aiFlags)
{
    if (pSaveLoadGame->GetRevertBefore())
        GetOffHorseQuick();
    if (pSaveLoadGame->GetRevertBefore())
    {
        Animation* animData;
        if (this == pPlayer)
        {
            {
                Animation* panimation = pPlayer->GetAnimation(true);
                if (panimation)
                {
                    NiControllerManager* pManager = panimation->GetControllerManager();
                    if (pManager)
                    {
                        NiAVObject* pobj = pManager->GetObjectPalette()->GetAVObject("magicNode");
                        if (pobj)
                        {
                            NiNode* pnode = pobj->IsNode();
                            if (pnode)
                                pnode->m_kChildren.RemoveAll();
                        }
                    }
                }
            }
            animData = pPlayer->GetAnimation(false);
        }
        else
            animData = GetAnimation();
        {
            Animation* panimation = animData;
            if (panimation)
            {
                NiControllerManager* pManager = panimation->GetControllerManager();
                if (pManager)
                {
                    NiAVObject* pobj = pManager->GetObjectPalette()->GetAVObject("magicNode");
                    if (pobj)
                    {
                        NiNode* pnode = pobj->IsNode();
                        if (pnode)
                            pnode->m_kChildren.RemoveAll();
                    }
                }
            }
        }
        if (MagicCaster::pLight)
            delete MagicCaster::pLight;
        MagicCaster::pLight = 0;
    }
    MobileObject::Revert(aiFlags);
    if (aiFlags & CHANGE_ACTOR_DISPOSITION_MODIFIERS)
    {
        BSSimpleList<DispositionModifier*>* pmodlist = &DispModifierList;
        while (pmodlist && !pmodlist->IsEmpty())
        {
            delete pmodlist->m_item;
            pmodlist->RemoveHead();
        }
    }
    if (aiFlags & CHANGE_ACTOR_SCRIPT_MODIFIERS)
        pScriptModifiers.Revert();
    if (pSaveLoadGame->GetRevertBefore())
    {
        ResetFaceData();
        if (GetCurrentAIProcess())
        {
            BSFaceGenAnimationData* panimData = this->pCurrentProcess->GetFaceAnimationData(this);
            if (panimData)
                panimData->SetDead(0, 1);
        }
        DeleteCastPowers();
        bMurderAlarm = 0;
        pAddMovementBlocked = 0;
        iVisFlags = 0;
        bWasInFrustum = 1;
        bSetOnDeath = 0;
        bInWater = 0;
        bDeadFlag = 0;
    }
}

// Resolves the form IDs loaded from the save.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E83A0 XB1.2.1 0x8238F140 PC1.2 0x005E81F0 PC1.1 0x005DC0D0 PC1.0 0x005DC1F0 XB1.0 ?.
void Actor::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    MobileObject::InitLoadGame(aiFlags, aiOldFlags);
    if (aiFlags & CHANGE_ACTOR_DISPOSITION_MODIFIERS)
    {
        BSSimpleList<DispositionModifier*>* plastList = 0;
        for (BSSimpleList<DispositionModifier*>* pmodlist = &DispModifierList; pmodlist; )
        {
            if (pmodlist->IsEmpty())
                break;
            DispositionModifier* pmod = pmodlist->m_item;
            UInt32 uiTargetID = (UInt32)pmod->pactormodified;
            pmod->pactormodified = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(uiTargetID));

            if (!pmod->pactormodified)
            {
                if (!plastList)
                {
                    pmodlist->RemoveHead();
                    delete pmod;
                }
                else
                {
                    plastList->Remove(pmod);
                    pmodlist = plastList->m_pkNext;
                    delete pmod;
                }
            }
            else
            {
                plastList = pmodlist;
                pmodlist = pmodlist->m_pkNext;
            }
        }
    }
    TESCreature* creature = GetObjectReference()->GetFormType() == CREA_ID ? (TESCreature*)GetObjectReference() : 0;
    if (creature && creature->GetData()->eType == 4 && pHorseRider)
    {
        this->pHorseRider = dynamic_cast<Character*>(TESForm::GetFormByNumericID((UInt32)this->pHorseRider));
        if (pHorseRider)
        {
            bool briderHigh = GetCurrentAIProcess() ? pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_HIGH : false;
            BaseProcess* horseProcess = pHorseRider->pCurrentProcess;
            bool bhorseHigh = horseProcess ? horseProcess->GetProcessLevel() == PROCESS_TYPE_HIGH : false;
            TESObjectCELL* pparentcell;
            if (briderHigh == bhorseHigh || (pparentcell = pHorseRider->GetParentCell()) == GetParentCell())
                pHorseRider->SetHorse(static_cast<Creature*>(this));
            else
                pHorseRider = 0;
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x14)
    {
        BSSimpleList<CastPowerItem*>* plastList = 0;
        for (BSSimpleList<CastPowerItem*>* plist = &CastPowers; plist; )
        {
            if (plist->IsEmpty())
                break;
            CastPowerItem* pcastPower = plist->m_item;
            UInt32 ipowerID = (UInt32)pcastPower->pPower;
            if (ipowerID)
                pcastPower->pPower = dynamic_cast<SpellItem*>(TESForm::GetFormByNumericID(ipowerID));
            if (!pcastPower->pPower)
            {
                if (!plastList)
                {
                    plist->RemoveHead();
                    delete pcastPower;
                }
                else
                {
                    plastList->Remove(pcastPower);
                    plist = plastList->m_pkNext;
                    delete pcastPower;
                }
            }
            else
            {
                plastList = plist;
                plist = plist->m_pkNext;
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
    {
        UInt32 imyKillerID = (UInt32)this->pMyKiller;
        if (imyKillerID)
            this->pMyKiller = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(imyKillerID));
        else
            this->pMyKiller = 0;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
    {
        UInt32 iaddMovementBlockedID = (UInt32)this->pAddMovementBlocked;
        if (iaddMovementBlockedID)
            this->pAddMovementBlocked = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(iaddMovementBlockedID));
        else
            this->pAddMovementBlocked = 0;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x61)
    {
        UInt32 idialogueItemTargetID = (UInt32)this->pDialogueItemTarget;
        if (idialogueItemTargetID)
            this->pDialogueItemTarget = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(idialogueItemTargetID));
        else
            this->pDialogueItemTarget = 0;
    }
    if (this->GetCurrentAIProcess() && this->pCurrentProcess->GetProcessLevel())
    {
        if (GetParentCell())
        {
            if (GetParentCell()->GetState() == 6)
                MovetoHigh();
        }
        else if (GetRefPersists())
        {
            TESWorldSpace* pworld = GetWorldSpace();
            if (pworld)
            {
                NiPoint3 loc = GetLocationOnReference();
                SInt32 icellx = FastFloatToInt(loc.x) >> 12;
                SInt32 icelly = FastFloatToInt(loc.y) >> 12;
                TESObjectCELL* cell = pDataHandler->GetCellFromCellCoord(icellx, icelly, pworld, 0);
                if (cell && cell->GetState() == 6)
                {
                    MovetoHigh();
                    bool flag = pSaveLoadGame->GetIniting();
                    pSaveLoadGame->m_iSaveLoadStates &= ~2;
                    cell->AddReference(this);
                    pSaveLoadGame->AllowChanges(flag);
                }
            }
        }
    }
    if (!GetCurrentAIProcess() && !(((GetFormFlags() >> 5) & 1) ? true : false) && !(((GetFormFlags() >> 11) & 1) ? true : false))
    {
        pCurrentProcess = new LowProcess();
        PROCESS_TYPE enewLevel = GetDesiredProcessLevel();
        switch (enewLevel)
        {
        case PROCESS_TYPE_HIGH:
            MovetoHigh();
            break;
        case PROCESS_TYPE_MIDDLE_HIGH:
            MovetoMiddleHigh();
            break;
        case PROCESS_TYPE_MIDDLE_LOW:
            MovetoMiddleLow();
            break;
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82389480 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Actor::ResetFaceData()
{
    if (pCurrentProcess)
    {
        BSFaceGenAnimationData* panimdata = this->pCurrentProcess->GetFaceAnimationData(this);
        if (panimdata)
            panimdata->ResetCurrentMorphs(0.75f, 0, 1, 1, 1, 0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F94B0 XB1.2.1 0x82391E08 PC1.2 0x005F92F0 PC1.1 0x005E4750 PC1.0 0x005E48B0 XB1.0 ?.
void Actor::InitiateSearchForAttacker(Actor* apAttacker)
{
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_SEARCH_FOR_ATTACKER);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(false);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(this);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    ppack->SetAlwaysRun(true);
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_SEARCH;
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference(apAttacker);
    ppack->GetPackageTarget()->SetTargValue((SInt32)fSearchPackageDistanceToTarget.uValue.f);
    pCurrentProcess->ResetSearchChatterTimer();
    this->pCurrentProcess->ComputeLastTimeProcessed();
    pCurrentProcess->ResetSearchTimer();
    PutCreatedPackage(ppack, 1, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F9EB0 XB1.2.1 0x823947C8 PC1.2 0x005F9CF0 PC1.1 0x005E48C0 PC1.0 0x005E4A20 XB1.0 ?.
void Actor::InitiateDeadReaction(Actor* apTarget)
{
    if (!apTarget || !apTarget->IsDead(false))
        return;
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_GREET);
    ppack->PackData.iPackFlags |= 0x400006;
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(apTarget);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_TALK_TO_DEAD;
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference(apTarget);
    ppack->GetPackageTarget()->SetTargValue(100);
    ppack->SetIsCreated(true);
    pCurrentProcess->ComputeLastTimeProcessed();
    if (this->pCurrentProcess->pCurrentPackage)
        GetExtra()->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    PutCreatedPackage(ppack, 1, 1);
    if (apTarget->GetCurrentAIProcess())
        apTarget->pCurrentProcess->SetGreetingFlag(1);
    apTarget->fCheckMyDeadBodyTimer = fCheckDeadBodyTimer.uValue.f;
}

// Voice volume.
// GLOBAL PC1.2.1 0x00B161E0 XB1.2.1 ? PC1.2 0x00B161E0 PC1.1 0x00AFFEDC PC1.0 0x00AE63F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDBVoiceAttenuationIn2D;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F70F0 XB1.2.1 0x82386218 PC1.2 0x005F6F30 PC1.1 0x005EB670 PC1.0 0x005EB760 XB1.0 ?.
float Actor::VoiceSoundFunction(TESTopic* apTopic, Actor* apTarget, bool abPlayerhead,
                                bool abNeverSubtitle, bool abForceCorrectDuration)
{
    char wavFileName[0x200];
    DialogueItem* pVoice = apTopic->CreateDialogueItem(this, apTarget, 0, 0);
    float ftime = 0.0f;
    StopCurrentDialogue();
    if (pVoice)
    {
        TESTopicInfo* ptopicinfo = pVoice->GetInfo();
        if (ptopicinfo)
        {
            ptopicinfo->AddTopicList();
            ptopicinfo->RunResult(this);
        }
        AudioManager* pAudioManager = appMain->GetAudioManager();
        if (pAudioManager)
        {
            pVoice->FirstResponse();
            DialogueResponse* pResponse = pVoice->GetCurrentResponse();
            if (pResponse)
            {
#ifdef VIBLIVION
                // A response can carry no voice name when no candidate path could be built. Retail always left the
                // last tried name there, so this read saw a string; guard the missing case instead of copying null.
                if (!pResponse->GetVoice().m_data)
                    wavFileName[0] = 0;
                else
                    BSstrcpy(wavFileName, pResponse->GetVoice().m_data);
#else
                BSstrcpy(wavFileName, pResponse->GetVoice().m_data);
#endif
                TESGameSoundHandle* sound;
                if (abPlayerhead)
                    sound = pAudioManager->GetSoundHandle(wavFileName, 0x105, 0, 0.0f);
                else
                    sound = pAudioManager->GetSoundHandle(wavFileName, 0x106, 0, 0.0f);
                if (sound)
                {
                    if (!abPlayerhead)
                    {
                        NiPoint3 loc = GetLocationOnReference();
                        pAudioManager->SetMinMaxDistanceExact(sound->GetID(), AudioManager::fDialogAttenuationMin.uValue.f, AudioManager::fDialogAttenuationMax.uValue.f);
                        sound->SetPosition(loc.x, loc.y, loc.z);
                        pAudioManager->RegisterMovingSound(sound->GetID(), this);
                    }
                    else
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
                        sound->SetStaticAttenuation(fDBVoiceAttenuationIn2D.uValue.f * 100.0f);
#else
                        sound->SetStaticAttenuation(*fDBVoiceAttenuationIn2D.GetFloatPtr() * 100.0);
#endif
                    sound->Play(false);
                    pCurrentProcess->SetSoundHandle(ACTOR_SOUND_HANDLE_VOICE, sound);
                    ftime = (UInt16)sound->GetDuration();
                }
                if (bGeneralSubtitles.uValue.b && !abNeverSubtitle)
                    Interface::ShowText(pResponse->GetText().m_data, sound, 0, -1.0f);
            }
        }
        delete pVoice;
    }
    return ftime;
}

// Fatigue cost of a magicka cost.
// GLOBAL PC1.2.1 0x00B37F48 XB1.2.1 ? PC1.2 0x00B37F48 PC1.1 0x00AF7480 PC1.0 0x00ADE298 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueCastMult;

// GLOBAL PC1.2.1 0x00B37F40 XB1.2.1 ? PC1.2 0x00B37F40 PC1.1 0x00AF7168 PC1.0 0x00ADE3C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueCastBase;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005FC6D0 XB1.2.1 0x82377100 PC1.2 0x005FC510 PC1.1 0x005E7C50 PC1.0 0x005E7D40 XB1.0 ?.
bool Actor::PutItemInReference(TESBoundObject* apObject, ExtraDataList* apExtra, TESObjectREFR* apRef, SInt32 aiNumber, UInt32 aId)
{
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (!aiNumber)
        aiNumber = 1;
    if (pinventory)
    {
        for (; aiNumber; aiNumber--)
        {
            ItemChange* pitem = pinventory->GetInventoryObject(apObject, aId);
            if (!pitem)
                break;
            ExtraDataList* pextra = 0;
            if (pitem->pExtraObjectList && (pextra = pitem->pExtraObjectList->m_item) != 0)
            {
                TESObjectREFR* pref = pextra->GetReferencePointer();
                if (pref)
                {
                    pref->GetExtra()->SetReferencePointer(apRef);
                    pref->AddChange(CHANGE_REFR_ALL_EXTRA);
                }
            }
            RemoveItem(apObject, pextra, aiNumber, 0, 0, apRef, 0, 0, 1, 0);
        }
        if (pinventory->pListofChanges->IsEmpty())
            this->m_Extra.RemoveContainerChanges();
    }
    if (this == pPlayer)
        Interface::UpdateInventory(0);
    else
    {
        ItemChange* pchange = GetBestWeapon(WEAPON_NONE);
        if (pchange && !pchange->GetWorn(false))
        {
            ExtraDataList* pextra = 0;
            if (pchange->pExtraObjectList)
                pextra = pchange->pExtraObjectList->m_item;
            EquipObject(pchange->GetContainerObject(), 1, pextra, 1, false);
            delete pchange;
        }
    }
    if (this != pPlayer)
    {
        TESIdleManager::SetUsedItem(apRef->GetObjectReference());
        TESIdleManager::SetUsedItemActivate(true);
        float factz = GetEyeLevel();
        float fitemz = apRef->GetLocationOnReference().z;
        SInt32 ilevel = 0;
        if (apRef->IsNPC() || fitemz - factz > 50.0f)
            ilevel = 1;
        TESIdleManager::SetUsedItemLevel(ilevel);
        pCurrentProcess->SetupSpecialIdle(this);
        TESIdleManager::SetUsedItem(0);
        TESIdleManager::SetUsedItemActivate(false);
        TESIdleManager::SetUsedItemLevel(-1);
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FC890 XB1.2.1 0x82379CA8 PC1.2 0x005FC6D0 PC1.1 0x005EF110 PC1.0 0x005EF200 XB1.0 ?.
void Actor::SpellCast(MagicItem* apSpellCast, bool abSuccess)
{
    if (!apSpellCast)
        return;
    if (GetActorValue(ActorValue::INVISIBILITY) > 0)
        MagicTarget::Dispel(MagicSystem::INVISIBILITY, apSpellCast);
    if (GetCombatController())
        GetCombatController()->SpellCast(apSpellCast);
    EffectItemList* effects = apSpellCast;
    float fcost = effects->GetCost(this);
    float fmagickaModifier = 0.0f;
    float fatigue = 0.0f;
    SKILL_ACTION eaction = MAX_SKILL_ACTION;
    ActorValue::Index eskill = ActorValue::INT_END;
    IngredientItem* pingredient = dynamic_cast<IngredientItem*>(apSpellCast);
    switch (apSpellCast->GetSpellType())
    {
    case MagicSystem::SPELL:
    case MagicSystem::POISON:
        eaction = SA_CAST;
        eskill = effects->GetAssociatedSkill();
        fmagickaModifier = abSuccess ? fcost : 0.0f;
        fatigue = MagicFormulas::CalcFatigueCasting(fcost);
        break;
    case MagicSystem::POWER:
        if (abSuccess)
            AddCastPower(dynamic_cast<SpellItem*>(apSpellCast));
    case MagicSystem::LESSER_POWER:
        fmagickaModifier = abSuccess ? fcost : 0.0f;
        fatigue = MagicFormulas::CalcFatigueCasting(fcost);
        break;
    case MagicSystem::WORTCRAFT:
        if (pingredient && (pingredient->data.iFlags & IngredientItem::kFlag_IsFood))
            return;
        eaction = SA_INGREDIENT_USE;
        eskill = ActorValue::ALCHEMY;
        break;
    }
    if (!abSuccess)
        return;
    if (eaction != MAX_SKILL_ACTION && eskill != ActorValue::INT_END)
        UseSkill(eskill, eaction, 0.0f);
    if (fmagickaModifier > 0.0f)
        GameModActorValue(ActorValue::MAGICKA, -fmagickaModifier, 0);
    if (fatigue > 0.0f)
        DrainFatigue(-fatigue);
}

// GLOBAL PC1.2.1 0x00B37230 XB1.2.1 0x82A721FC PC1.2 0x00B37230 PC1.1 0x00AF6564 PC1.0 0x00ADD6EC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkBlockDisarmChance;

// GLOBAL PC1.2.1 0x00B37228 XB1.2.1 0x82A721F4 PC1.2 0x00B37228 PC1.1 0x00AF6358 PC1.0 0x00ADD4E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkAttackDisarmChance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F23B0 XB1.2.1 0x8236B688 PC1.2 0x005F21F0 PC1.1 0x005E5D30 PC1.0 0x005E5E70 XB1.0 ?.
SkillLevel::Value Actor::GetSkillLevel(ActorValue::Index aiWhich)
{
    SInt32 result = 0;
    if (ActorValue::IsSkill(aiWhich))
        result = SkillLevel::GetSkillLevel(GetBaseActorValue(aiWhich));
    return (SkillLevel::Value)result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F3870 XB1.2.1 0x82374778 PC1.2 0x005F36B0 PC1.1 0x005E6FB0 PC1.0 0x005E70A0 XB1.0 ?.
bool Actor::DamageEquipment(ItemChange* apEquipment, float afDamage, bool abIgnoreArmorSkill)
{
    bool bresult = false;
    if (!apEquipment || !(afDamage > 0.0f))
        return bresult;
    float fuseDamage = afDamage;
    TESObjectARMO* parmor = 0;
    if (apEquipment->GetContainerObject() && apEquipment->GetContainerObject()->GetFormType() == ARMO_ID)
    {
        parmor = (TESObjectARMO*)apEquipment->GetContainerObject();
        if (abIgnoreArmorSkill == bresult)
        {
            Setting* setting = 0;
            if (parmor->GetArmorWeight() == true)
            {
                if (GetSkillLevel(ActorValue::HEAVYARMOR) >= 2)
                    setting = &fPerkHeavyArmorJourneymanDamageMult;
                else if (GetSkillLevel(ActorValue::HEAVYARMOR) == SkillLevel::NOVICE)
                    setting = &fPerkHeavyArmorNoviceDamageMult;
            }
            else if (!parmor->GetArmorWeight())
            {
                if (GetSkillLevel(ActorValue::LIGHTARMOR) >= 2)
                    setting = &fPerkLightArmorJourneymanDamageMult;
                else if (GetSkillLevel(ActorValue::LIGHTARMOR) == SkillLevel::NOVICE)
                    setting = &fPerkLightArmorNoviceDamageMult;
            }
            if (setting)
                fuseDamage = *setting->GetFloatPtr() * afDamage;
        }
    }
    float fhealth = apEquipment->GetItemHealth(false) - fuseDamage;
    if (fhealth < 1.0f)
        fhealth = 0.0f;
    if (CombatController::GetShowVerboseMessages() && parmor)
    {
        const char* name = parmor->GetFullName();
        Interface::PrintLine("%.20s's %s takes %.2f points of damage (%.2f/%.2f)!", GetFullName(), name,
            fuseDamage, fhealth, apEquipment->GetItemHealth(false));
    }
    apEquipment->SetItemHealth(fhealth, m_Extra.GetContainerChanges(), apEquipment->pExtraObjectList->GetItem(), true);
    if (parmor)
        ResetArmorRating();
    if (fhealth <= 0.0f)
    {
        if ((apEquipment->GetContainerObject() && apEquipment->GetContainerObject()->GetFormType() == WEAP_ID && pCurrentProcess && pCurrentProcess->GetWeaponDrawn())
            || (parmor && parmor->FillsBipedSlot(BO_SHIELD, false) && pCurrentProcess->GetCurrentShield(1)))
        {
            if (this != pPlayer && !apEquipment->GetContainerObject()->GetQuestObject())
            {
                NiAVObject* node;
                if (parmor)
                    node = this->pCurrentProcess->GetShieldBone(GetBiped());
                else
                    node = pCurrentProcess->GetWeaponBone(GetBiped());
                NiPoint3 pos = node ? node->GetWorldTransform().m_Translate : GetLocationOnReference();
                NiPoint3 rot;
                node->GetWorldTransform().m_Rotate.ToEulerAnglesZXY(rot.z, rot.x, rot.y);
                TESObjectREFR::SetDroppedItemData(this, DropObject(apEquipment->GetContainerObject(), apEquipment->pExtraObjectList->GetItem(), 1, &pos, &rot));
                return true;
            }
            UnEquipObject(apEquipment->GetContainerObject(), 1, apEquipment->pExtraObjectList->GetItem(), false, true, false);
        }
        return true;
    }
    return bresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FBB10 XB1.2.1 0x82375BA8 PC1.2 0x005FB950 PC1.1 0x005EE950 PC1.0 0x005EEA40 XB1.0 ?.
void Actor::PickUpObject(TESObjectREFR* apobjREFR, SInt32 aicount, bool abflag)
{
    apobjREFR->RemoveChange(CHANGEFLAG_OBJECT_DROPPED_NON_QUEST_ITEM);
    bhkWorld::Activate(apobjREFR->Get3D(), true, true, false);
    TESBoundObject* pref = apobjREFR->GetObjectReference();
    UInt32 eformType = pref ? pref->GetFormType() : 0;
    BSSimpleList<TESObjectREFR*>* pTemp = g_processManager.GetActorTargetinganObject(apobjREFR->GetFormID(), this);
    BSSimpleList<TESObjectREFR*>* apactorlist = pTemp;
    PlayPickUpSound(pref, 1, 0);
    if (pTemp)
    {
        while (pTemp)
        {
            Actor* apactor = (Actor*)pTemp->m_item;
            if (!apactor)
                break;
            if (apactor->GetCurrentPackageTarget() == apobjREFR)
                apactor->SetCurrentTarget(this);
            else
                apactor->SetCurrentTarget(0);
            pTemp = pTemp->m_pkNext;
        }
        apactorlist->RemoveAll();
        delete apactorlist;
    }
    if (IsNpc())
    {
        if (apobjREFR->GetOwner() && !apobjREFR->IsAnOwner(this, true) && !pCurrentProcess->GetProcessLevel())
        {
            StealAlarm(apobjREFR, pref, aicount, 0, apobjREFR->GetOwner());
            if (IsInCombat(true) && this != pPlayer)
                apobjREFR->GetExtra()->RemoveOwnership();
            else
                apobjREFR->GetExtra()->SetOwnership(apobjREFR->GetObjectReference());
        }
        else
            apobjREFR->GetExtra()->RemoveOwnership();
    }
    bool bwearit = false;
    if (this->pCurrentProcess->GetCurrentAmmo(1) && pref == this->pCurrentProcess->GetCurrentAmmo(1)->GetContainerObject())
    {
        SInt32 icount = apobjREFR->GetExtra()->GetCount();
        icount += pCurrentProcess->GetCurrentAmmo(1)->GetCount();
        pCurrentProcess->GetCurrentAmmo(1)->SetCountDelta(icount);
        bwearit = true;
    }
    if (pref->GetFormType() == AMMO_ID)
        abflag = false;
    if (!(apobjREFR->GetMaster()) && !apobjREFR->GetFile(-1) && !apobjREFR->GetRefPersists())
    {
        if (apobjREFR->GetAction(OBJECT_ACTION_ACTIVATE))
        {
            AddReferenceItem(apobjREFR, aicount, 0, bwearit);
            apobjREFR->MarkAsPickedUp();
        }
        else
        {
            AddReferenceItem(apobjREFR, aicount, 0, bwearit);
            delete apobjREFR;
        }
    }
    else
    {
        AddReferenceItem(apobjREFR, aicount, abflag, bwearit);
        apobjREFR->MarkAsPickedUp();
    }
    if (bwearit)
        AdjustArrowsInQuiver(GetBiped(), 0);
    if (eformType == WEAP_ID)
    {
        TESActorBase* base = GetActorBase(false);
        if (base->GetUseWeaponShield())
        {
            ItemChange* pitem = GetBestWeapon(WEAPON_NONE);
            if (pitem)
            {
                ExtraDataList* pextra = 0;
                if (pitem->pExtraObjectList)
                    pextra = pitem->pExtraObjectList->m_item;
                EquipObject(pitem->GetContainerObject(), 1, pextra, 1, 0);
                if (IsInCombat(true))
                {
                    pCurrentProcess->SetWeaponDrawn(1);
                    pCurrentProcess->SetWantWeaponDrawn(1);
                    BaseProcess* proc = pCurrentProcess;
                    bool bDrawn = IsWeaponDrawn();
                    proc->ForceWeaponDrawnSheathed(bDrawn, GetBiped(), TESObjectREFR::GetAnimation(), this);
                }
                delete pitem;
            }
        }
    }
}

// Power attack disarm: knocks the target's weapon out of their hands when this
// actor's skill mastery and the disarm chance allow it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FC090 XB1.2.1 0x823765A8 PC1.2 0x005FBED0 PC1.1 0x005EECC0 PC1.0 0x005EEDB0 XB1.0 ?.
bool Actor::CheckAttackDisarm(Actor* apTarget, ActorValue::Index aeWeaponSkill)
{
    if (GetObjectReference()->GetFormType() == CREA_ID)
        return false;
    if (!GetAnimation())
        return false;
    UInt32 group = TESAnimGroup::GetType(GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    if (group != 0x19 && group != 0x1A)
        return false;
    ItemChange* pweaponItem = apTarget->CanBeDisarmed();
    if (!pweaponItem)
        return false;
    if (GetSkillLevel(aeWeaponSkill) < 2)
        return false;
    if (Random() % 100 > iPerkAttackDisarmChance.uValue.i)
        return false;
    TESBoundObject* pweapon = 0;
    if (pweaponItem->GetContainerObject() && pweaponItem->GetContainerObject()->GetFormType() == WEAP_ID)
        pweapon = pweaponItem->GetContainerObject();
    if (pweapon && (pweapon->GetQuestObject() || !IsWeaponDrawn()))
        return false;
    BaseProcess* pProcess = apTarget->pCurrentProcess;
    if (!pProcess)
        return false;
    NiAVObject* pnode;
    if ((UInt8)((TESObjectWEAP*)pweaponItem->GetContainerObject())->GetWeaponType() == WEAPON_MARKSMAN_BOW)
        pnode = apTarget->GetCurrentAIProcess()->GetTorchBone(apTarget->GetBiped());
    else
        pnode = apTarget->GetCurrentAIProcess()->GetWeaponBone(apTarget->GetBiped());
    TESObjectREFR* pdropref;
    if (pnode)
    {
        NiPoint3 point = pnode->GetWorldTransform().m_Translate;
        NiPoint3 rotate;
        pnode->GetWorldTransform().m_Rotate.ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
        pdropref = apTarget->DropObject(pweapon, pweaponItem->pExtraObjectList->GetItem(), 1, &point, &rotate);
    }
    else
        pdropref = apTarget->DropObject(pweapon, pweaponItem->pExtraObjectList->GetItem(), 1, 0, 0);
    TESObjectREFR::SetDroppedItemData(apTarget, pdropref);
    SInt32 action = apTarget->GetAnimAction();
    if (action >= 0)
    {
        if (action <= 5 || (action == 6 && pweapon && !apTarget->pCurrentProcess->GetCurrentShield(1) && !apTarget->SetBlock(0)))
            apTarget->SetAnimAction(ANIM_ACTION_NONE, 0);
    }
    if (apTarget->GetCombatController())
        apTarget->GetCombatController()->Disarmed(this);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005FC2B0 XB1.2.1 0x823768D0 PC1.2 0x005FC0F0 PC1.1 0x005EEEB0 PC1.0 0x005EEFA0 XB1.0 ?.
bool Actor::CheckBlockDisarm(Actor* apAttacker)
{
    if (GetObjectReference()->GetFormType() == CREA_ID)
        return false;
    ItemChange* pWeapon = apAttacker->CanBeDisarmed();
    if (!pWeapon)
        return false;
    if (GetCurrentAIProcess() && (GetCurrentAIProcess()->GetCurrentWeapon(1) || this->pCurrentProcess->GetCurrentShield(1)))
    {
        if (SkillLevel::GetSkillLevel(GetBaseActorValue(ActorValue::BLOCK)) < 4 || !GetCurrentAIProcess() || !GetCurrentAIProcess()->GetCurrentShield(1))
            return false;
    }
    else if (SkillLevel::GetSkillLevel(GetBaseActorValue(ActorValue::HANDTOHAND)) < 4)
        return false;
    if (Random() % 100 > iPerkBlockDisarmChance.uValue.i)
        return false;
    TESBoundObject* pWeaponForm = 0;
    if (pWeapon->GetContainerObject() && pWeapon->GetContainerObject()->GetFormType() == WEAP_ID)
        pWeaponForm = pWeapon->GetContainerObject();
    if (pWeaponForm && (pWeaponForm->GetQuestObject() || !IsWeaponDrawn()))
        return false;
    ExtraDataList* pExtra = pWeapon->pExtraObjectList->m_item;
    TESObjectREFR::SetDroppedItemData(apAttacker, apAttacker->DropObject(pWeaponForm, pExtra, 1, 0, 0));
    switch (apAttacker->GetAnimAction())
    {
    case ANIM_ACTION_EQUIP_WEAPON:
    case ANIM_ACTION_UNEQUIP_WEAPON:
    case ANIM_ACTION_ATTACK:
    case ANIM_ACTION_ATTACK_FOLLOW_THROUGH:
    case ANIM_ACTION_ATTACK_BOW:
    case ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED:
        apAttacker->SetAnimAction(ANIM_ACTION_NONE, 0);
        break;
    case ANIM_ACTION_BLOCK:
        if (pWeaponForm && !apAttacker->pCurrentProcess->GetCurrentShield(1) && !apAttacker->SetBlock(0))
            apAttacker->SetAnimAction(ANIM_ACTION_NONE, 0);
        break;
    }
    if (apAttacker->GetCombatController())
        apAttacker->GetCombatController()->Disarmed(this);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FC440 XB1.2.1 0x82376CB0 PC1.2 0x005FC280 PC1.1 0x005E79E0 PC1.0 0x005E7AD0 XB1.0 ?.
TESObjectREFR* Actor::DropObject(TESObject* apobject, ExtraDataList* apExtra, SInt32 ainumber, NiPoint3* apPoint, NiPoint3* apRotate)
{
    ExtraDataList* pextra = (ExtraDataList*)apExtra;
    ExtraDataList* list = pextra;
    bool bworn = list ? list->GetWorn(false) : false;
    if (this == pPlayer && pCurrentProcess && pCurrentProcess->GetAnimAction() != ANIM_ACTION_NONE && bworn)
    {
        Interface::ShowText(sAnimationCanNotUnequip.uValue.str, 0, 1, -1.0f);
        return 0;
    }
    TESObjectCELL* pparentcell = GetParentCell();
    if (IsFormHeapMemoryLow() && pparentcell)
    {
        TESObjectREFR* plootbag = pparentcell->GetLootBag();
        if (plootbag || (plootbag = pparentcell->CreateLootBagAtRef(this)) != 0)
        {
            RemoveItem((TESBoundObject*)apobject, apExtra, ainumber, 0, 0, plootbag, 0, 0, 1, 0);
            return 0;
        }
    }
    if (!list || !list->GetOwner() || (list->GetOwner() && IsDead(false)))
    {
        if (list && IsDead(false))
            list->RemoveOwnership();
        if (GetParentCell() && GetParentCell()->GetOwner())
        {
            if (TESValueForm::GetFormValue(apobject) <= fValueofItemForNoOwnership.uValue.f || IsDead(false))
                list->SetOwnership(pPlayer->GetObjectReference());
        }
    }
    TESObjectREFR* pdroppedref = RemoveItem((TESBoundObject*)apobject, apExtra, ainumber, 0, 1, 0, apPoint, apRotate, 1, 0);
    if (this != pPlayer && IsNpc() && !IsDead(false))
    {
        UInt32 type = apobject->GetFormType();
        switch (type)
        {
        case 0x14:
            ResetArmorRating();
            break;
        case WEAP_ID:
            if (!IsInCombat(true))
            {
                ItemChange* pitem = GetBestWeapon(WEAPON_NONE);
                if (pitem)
                {
                    ExtraDataList* entryList = 0;
                    if (pitem->pExtraObjectList)
                        entryList = pitem->pExtraObjectList->m_item;
                    EquipObject(pitem->GetContainerObject(), 1, entryList, 1, 0);
                    delete pitem;
                }
            }
            break;
        }
    }
    if (pdroppedref)
    {
        bhkNiCollisionObject::ResetSim(pdroppedref->Get3D(), 1);
        if (!IsDead(false))
            PlayPickUpSound(pdroppedref->GetObjectReference(), 0, 0);
    }
    return pdroppedref;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F3E00 XB1.2.1 0x82378598 PC1.2 0x005F3C40 PC1.1 0x005E7F40 PC1.0 0x005E8030 XB1.0 ?.
void Actor::StartCast()
{
    Animation* panim = this == pPlayer ? pPlayer->GetAnimation(false) : GetAnimation();
    MagicItem::CannotCastReason ereason;
    if (!CheckCast((MagicItem*)GetCurrentSpell(), 0, &ereason, 0))
    {
        if (this != pPlayer)
            return;
        pPlayer->PlayMagicFailureSound(MagicSystem::MagicSkillToSchool(GetCurrentSpell()->GetAssociatedSkill()));
        Interface::ShowText(GetCurrentSpell()->GetCannotCastString((MagicItem::CannotCastReason)ereason).String(), 0, 1, -1.0f);
        return;
    }
#ifdef VIBLIVION_OBSE
    OBSEHooks::SpellCast(this);
#endif
    Actor* pThis = this;
    pThis->SetShouldCheckMagicNode(true);
    if (!panim || !GetCurrentSpell())
        return;
    UInt16 sanimGroup;
    UInt32 ecastType;
    if (GetCurrentSpell()->HasTargetEffect())
        ecastType = 0x24;
    else
        ecastType = GetCurrentSpell()->HasTouchEffect() ? 0x23 : 0x22;
    if (pCurrentProcess->GetCurrentShield(1) || pCurrentProcess->GetCurrentTorch(1) || (pCurrentProcess->IsCurrentWeaponBow() && pThis->IsWeaponDrawn()))
        ecastType += 3;
    sanimGroup = pThis->GetAnimGroup((ANIM_GROUP_ENUM)ecastType, 0, 0);
    if (TESAnimGroup::GetType(sanimGroup) != ecastType)
    {
        Warning("%s doesn't have a casting animation.", pThis->GetFullName());
        ecastType = 0x14;
        sanimGroup = pThis->GetAnimGroup((ANIM_GROUP_ENUM)ecastType, 0, 0);
    }
    if (TESAnimGroup::GetType(sanimGroup) != ecastType)
    {
        Warning("%s doesn't have a LEFT attack animation to use for casting.", pThis->GetFullName());
        ecastType = 0x16;
        sanimGroup = pThis->GetAnimGroup((ANIM_GROUP_ENUM)ecastType, 0, 0);
    }
    if (TESAnimGroup::GetType(sanimGroup) != ecastType)
    {
        Warning("%s doesn't have a NORMAL power attack animation to use for casting.", pThis->GetFullName());
        return;
    }
    panim->PlayGroup(sanimGroup, ACTION_START, -1);
    pThis->StartAnimOn1stPerson(sanimGroup, ACTION_START);
    BSAnimGroupSequence* pseq = panim->GetSequence(animGroupInfo[ecastType]);
    if (!pseq)
        return;
    pThis->SetAnimAction(ANIM_ACTION_ATTACK, pseq);
    EffectSetting* pavEffect = GetCurrentSpell()->GetAVEffect((MagicSystem::Range)0);
    if (!pavEffect || !pavEffect->data.pCastSound)
        return;
    if (GetCombatController())
    {
        GetCombatController()->PlayMagicSound(pavEffect->data.pCastSound->GetFormID(), 0);
        return;
    }
    if (IsPc())
    {
        pPlayer->PlayMagicCastSound(pavEffect->data.pCastSound->GetFormID());
        return;
    }
    TESGameSoundHandle* phandle = PlaySoundA(pavEffect->data.pCastSound->GetFormID(), 0, 0x102, 1);
    if (phandle)
    {
        delete phandle;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E61B0 XB1.2.1 0x823848A0 PC1.2 0x005E6000 PC1.1 0x005DA4F0 PC1.0 0x005DA610 XB1.0 ?.
void Actor::UpdateCombat(float afElapsedTime)
{
    if (pFaderManager->GetFaderAlpha(FADER_TO_BLACK) > 0.0f)
        return;
    if (!IsInCombat(true) || !GetCombatController() || IsRestrained() || !GetCombatController()->GetTarget()
        || (GetCombatController()->GetTarget() == pPlayer && pPlayer->GetControlsDisabled()))
    {
        if (GetCombatController() && !GetCombatController()->GetTarget())
            StopCombat(0);
        return;
    }
    int itargprocess = -1;
    int iprocess = pCurrentProcess->GetProcessLevel();
    NiAVObject* ptarg3d = 0;
    if (GetCombatController() && GetCombatController()->GetTarget() && GetCombatController()->GetTarget()->GetCurrentAIProcess())
    {
        itargprocess = GetCombatController()->GetTarget()->GetCurrentAIProcess()->GetProcessLevel();
        ptarg3d = GetCombatController()->GetTarget()->Get3D();
    }
    if (!GetCombatController()->GetTarget() || GetCombatController()->GetTarget()->IsDead(false)
        || GetCombatController()->GetTarget()->GetDisabled() || GetCombatController()->GetTarget()->GetDelete())
    {
        StopCombat(GetCombatController()->GetTarget());
        return;
    }
    if (GetCombatTarget() == pPlayer)
        pPlayer->AddActorToPlayerCombatList(this);
    if (!iprocess && Get3D() && !itargprocess && ptarg3d)
    {
        BaseProcess* pProcess = this->pCurrentProcess;
        pProcess->SetCombatHeadTrackTarget(GetCombatController()->GetTarget());
        float timer = fTargetPriorityTimer - appTimer.GetSeconds();
        this->fTargetPriorityTimer = timer;
        if (timer <= 0.0f)
        {
            GetCombatController()->CalculateTargetPriorities((Actor*)iprocess);
            this->fTargetPriorityTimer = 5.0f;
        }
        GetCombatController()->Update(afElapsedTime);
        return;
    }
    if (GetCombatController() && GetCombatController()->GetTarget())
    {
        if (GetCombatController()->GetTarget()->GetCurrentAIProcess()->GetProcessLevel() != pCurrentProcess->GetProcessLevel())
        {
            pCurrentProcess->SetRunOncePackage(0);
            pCurrentProcess->ProcessFollow(this, 0, 0x201, 1);
            pCurrentProcess->ComputeLastTimeProcessed();
            if (GetCurrentProccesType() == PROCESS_TYPE_MIDDLE_HIGH)
            {
                g_processManager.RemoveReference(this, PROCESS_TYPE_MIDDLE_HIGH);
                g_processManager.AddReference(this, PROCESS_TYPE_MIDDLE_HIGH, 1, 0, 0);
            }
        }
    }
}

// Encumbrance fatigue drain multipliers.
// GLOBAL PC1.2.1 0x00B375F0 XB1.2.1 ? PC1.2 0x00B375F0 PC1.1 0x00AF70E0 PC1.0 0x00ADE220 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fPerkAthleticsNoviceFatigueMult;

// GLOBAL PC1.2.1 0x00B375F8 XB1.2.1 ? PC1.2 0x00B375F8 PC1.1 0x00AF6920 PC1.0 0x00ADDC50 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fPerkAthleticsApprenticeFatigueMult;

// GLOBAL PC1.2.1 0x00B37600 XB1.2.1 ? PC1.2 0x00B37600 PC1.1 0x00AF6AB0 PC1.0 0x00ADDC40 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fPerkAthleticsJourneymanFatigueMult;

// GLOBAL PC1.2.1 0x00B37608 XB1.2.1 ? PC1.2 0x00B37608 PC1.1 0x00AF7094 PC1.0 0x00ADE010 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fPerkAthleticsExpertFatigueMult;

// GLOBAL PC1.2.1 0x00B37610 XB1.2.1 ? PC1.2 0x00B37610 PC1.1 0x00AF68BC PC1.0 0x00ADD848 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fPerkAthleticsMasterFatigueMult;

// Sprinting fatigue drain.
// GLOBAL PC1.2.1 0x00B37010 XB1.2.1 ? PC1.2 0x00B37010 PC1.1 0x00AF64F8 PC1.0 0x00ADD680 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMarksmanFatigueBurnPerSecond;

// Whether both references are in the same parent cell.
// Moves the actor to low process.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EB520 XB1.2.1 0x82369218 PC1.2 0x005EB360 PC1.1 0x005DED90 PC1.0 0x005DEEB0 XB1.0 ?.
bool Actor::MovetoLow()
{
    if (pCurrentProcess && pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_LOW)
        return true;
    if (pCurrentProcess && !pCurrentProcess->GetProcessLevel())
    {
        BSShaderAccumulator* result = BSShaderManager::GetAccumulator();
        if (result)
            result->RemoveBoundVolume(GetFormID());
    }
    TESPackage* pPack;
    if (pCurrentProcess && (pPack = pCurrentProcess->GetPackageThatIsRunning()) && pPack->GetPackType() == 0x12 && pCurrentProcess->GetTalkingtoPC())
        Actor::EndInterruptPackage();
    g_processManager.RemoveActorCloseToPlayer(this);
    if (eLifeState == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
    {
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
        pCurrentProcess->SetEssentialDownTimer(0.0f);
    }
    if (pCurrentProcess && pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetPackType() == 0x12 && pCurrentProcess->GetTarget() != pPlayer)
        Actor::EndInterruptPackage();
    if (IsAlarmed()
        && !IsActoraGuard()
        && (!pPlayer->GetParentCell() || !pPlayer->GetParentCell()->GetInterior()))
        Actor::EndInterruptPackage();
    UInt32 aeCurrentList = pCurrentProcess->GetProcessLevel();
    Actor::DispelPermanentMagic();
    if (aeCurrentList == 1 || aeCurrentList == 0)
        UnloadPermanentMagic();
    MagicTarget::Dispel();
    if (!pDataHandler->GetClearingData() && !pSaveLoadGame->GetLoading())
        g_processManager.RemoveActorInDetectionLists(this);
    if (IsDying())
    {
        DoDeathStuff();
        pCurrentProcess->FinishDying(this);
        RunScript();
    }
    else if (IsDead(false) && !pCurrentProcess->GetProcessLevel())
        SetHavokDeath(true);
    g_processManager.RemoveReference(this, (PROCESS_TYPE)aeCurrentList);
    bool baddcombat = false;
    TESForm* ptarget = 0;
    UInt8 bevalflag;
    bevalflag = IsContinuingPackageforPC();
    bool startCombat = false;
    if (pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->IsInterruptPackage())
    {
        if (IsFleeing(0))
        {
            baddcombat = true;
            startCombat = baddcombat;
            ptarget = GetCombatTarget();
        }
        if ((!pCurrentProcess->pCurrentPackage || pCurrentProcess->pCurrentPackage->GetPackType() != 0xF) && !GetCombatController())
            Actor::EndInterruptPackage();
    }
    LowProcess* pNewProcess = new LowProcess;
    pNewProcess->Copy(pCurrentProcess);
    delete pCurrentProcess;
    pCurrentProcess = pNewProcess;
    pNewProcess->ClearPathSystem(this);
    g_processManager.AddReference(this, PROCESS_TYPE_LOW, 1, 0, 0);
    if (baddcombat)
        pCurrentProcess->EnterCombat(this, (Actor*)ptarget, 0, startCombat, 0, pCurrentProcess->GetIsAggressor(), 0, 0, 0, 1);
    else if (bevalflag)
        pCurrentProcess->CheckforNewPackage(this, 0);
    if (!pDataHandler || pDataHandler->GetClearingData())
        return true;
    if (bevalflag)
        pCurrentProcess->CheckforNewPackage(this, 0);
    if (IsInCombat(true))
    {
        if (pCurrentProcess->GetCommandingActor()->IsPc())
            pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 0.5f);
        else if (IsFleeing(0) || (UInt8)IsYielding() || !GetCombatTarget())
        {
            if (!GetCombatController())
                Actor::EndInterruptPackage();
            else
                GetCombatController()->RemoveTarget(pPlayer);
        }
        else if (GetCombatTarget() == pPlayer && pPlayer->iCombatPersue <= iNumberActorsGoThroughLoadDoorInCombat.uValue.i
            && PathAvoider::GetActorUsesSmartAvoidance(this)
            && GetCombatTarget()->GetCurrentAIProcess()
            && !GetCombatTarget()->GetCurrentProccesType())
        {
            pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 1.0f);
            GetCombatTarget();
            float ftime = 3.0f;
            pPlayer->iCombatPersue++;
            TESObjectREFR*& rTarget = pPlayer->pLastDoorActivated;
            if (rTarget)
            {
                TESObjectCELL* pCell = GetParentCell();
                if (pCell == rTarget->GetParentCell())
                {
                    NiPoint3 ppoint = (*((NiPoint3*)&GetLocationOnReference()) - pPlayer->pLastDoorActivated->GetLocationOnReference());
                    ftime = ppoint.Length() / 300.0f;
                }
            }
            pCurrentProcess->SetCombatDelayFadeTimer(ftime);
        }
        else
        {
            StopCombat(0);
            Actor::EndInterruptPackage();
        }
    }
    else if ((GetQuestObject() && bForceUpdateQuestTarget) || ((IsFollowing() || IsEscorterBehind()) && pCurrentProcess->GetTarget() == pPlayer))
    {
        pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 1.0f);
        g_processManager.RemoveReference(this, PROCESS_TYPE_LOW);
        g_processManager.AddReference(this, PROCESS_TYPE_LOW, 0, 0, 0);
    }
    this->bForceUpdateQuestTarget = true;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EBB30 XB1.2.1 0x82369BE8 PC1.2 0x005EB970 PC1.1 0x005DF320 PC1.0 0x005DF440 XB1.0 ?.
bool Actor::MovetoMiddleLow()
{
    g_processManager.RemoveActorCloseToPlayer(this);
    if (pCurrentProcess && pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_MIDDLE_LOW)
        return true;
    if (pCurrentProcess && !pCurrentProcess->GetProcessLevel())
    {
        BSShaderAccumulator* result = BSShaderManager::GetAccumulator();
        if (result)
            result->RemoveBoundVolume(GetFormID());
    }
    TESPackage* pPack;
    if (GetCurrentAIProcess() && (pPack = pCurrentProcess->GetPackageThatIsRunning()) && pPack->GetPackType() == 0x12 && pCurrentProcess->GetTalkingtoPC())
        Actor::EndInterruptPackage();
    PROCESS_TYPE aeCurrentList = pCurrentProcess->GetProcessLevel();
    Actor::DispelPermanentMagic();
    if (aeCurrentList == PROCESS_TYPE_MIDDLE_HIGH || aeCurrentList == PROCESS_TYPE_HIGH)
        UnloadPermanentMagic();
    MagicTarget::Dispel();
    if (IsDying())
    {
        DoDeathStuff();
        pCurrentProcess->FinishDying(this);
        RunScript();
    }
    else if (IsDead(false) && !pCurrentProcess->GetProcessLevel())
        SetHavokDeath(true);
    g_processManager.RemoveReference(this, aeCurrentList);
    if (!pDataHandler->GetClearingData())
    {
        if (!pSaveLoadGame->GetLoading())
            g_processManager.RemoveActorInDetectionLists(this);
        if (pCurrentProcess && pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetPackType() == 5)
            pCurrentProcess->iCurrentProcedureIndex = 0;
    }
    if (eLifeState == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
    {
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
        pCurrentProcess->SetEssentialDownTimer(0.0f);
    }
    UInt8 bevalflag;
    if (pCurrentProcess)
        bevalflag = pCurrentProcess->ContinuingPackageforPC();
    else
        bevalflag = false;
    bool baddcombat = false;
    TESForm* ptarget = 0;
    MiddleLowProcess* pNewProcess = new MiddleLowProcess;
    bool bfleeing = false;
    if (pCurrentProcess && pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->IsInterruptPackage())
    {
        if (pCurrentProcess->GetCommandingActor() == pPlayer)
            pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 0.5f);
        else if (!IsFleeing(0) && !IsInCombat(true))
        {
            if (!IsAlarmed())
                Actor::EndInterruptPackage();
        }
        else
        {
            if (!GetCombatController())
                baddcombat = true;
            ptarget = (TESForm*)pCurrentProcess->GetTarget();
            if (IsFleeing(0))
            {
                bfleeing = true;
                if (!ptarget)
                {
                    TESPackage* ppack = pCurrentProcess->GetPackageThatIsRunning();
                    if (ppack && ppack->GetPackType() == 0x10 && ((FleePackage*)ppack)->GetKnowsTarget())
                        ptarget = ((FleePackage*)ppack)->GetClosesActor(this);
                }
            }
            if (!ptarget && GetCombatTarget())
                ptarget = GetCombatTarget();
        }
    }
    pNewProcess->Copy(pCurrentProcess);
    delete pCurrentProcess;
    pCurrentProcess = pNewProcess;
    g_processManager.AddReference(this, PROCESS_TYPE_MIDDLE_LOW, 1, 0, 0);
    if (baddcombat && ptarget)
        pCurrentProcess->EnterCombat(this, (Actor*)ptarget, 0, bfleeing, 0, pCurrentProcess->GetIsAggressor(), 0, 0, 0, 1);
    else if (bevalflag)
        pCurrentProcess->CheckforNewPackage(this, 0);
    if (!pDataHandler || pDataHandler->GetClearingData())
        return true;
    if (bevalflag)
        pCurrentProcess->CheckforNewPackage(this, 0);
    if (IsInCombat(true))
    {
        if (!IsFleeing(0) && !(UInt8)IsYielding() && GetCombatTarget())
        {
            if (GetCombatTarget()->GetCurrentAIProcess() && !GetCombatTarget()->GetCurrentProccesType())
            {
                if (GetCombatTarget() == pPlayer && pPlayer->iCombatPersue <= iNumberActorsGoThroughLoadDoorInCombat.uValue.i
                    && PathAvoider::GetActorUsesSmartAvoidance(this))
                {
                    pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 0.5f);
                    pCurrentProcess->EndMoveMessage(this);
                    GetCombatTarget();
                    float ftime = 3.0f;
                    pPlayer->iCombatPersue++;
                    if (pPlayer->pLastDoorActivated)
                    {
                        TESObjectCELL* pCell = pPlayer->pLastDoorActivated->GetParentCell();
                        if (GetParentCell() == pCell)
                        {
                                NiPoint3 ppoint = (*((NiPoint3*)&GetLocationOnReference()) - pPlayer->pLastDoorActivated->GetLocationOnReference());
                                ftime = ppoint.Length() / 300.0f;
                        }
                    }
                    pCurrentProcess->SetCombatDelayFadeTimer(ftime);
                }
                else
                {
                    StopCombat(0);
                    Actor::EndInterruptPackage();
                }
            }
            else if (GetCombatController())
                GetCombatController()->RemoveTarget(pPlayer);
        }
    }
    else if ((GetQuestObject() && bForceUpdateQuestTarget) || ((IsFollowing() || IsEscorterBehind()) && pCurrentProcess->GetTarget() == pPlayer))
    {
        pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 0.5f);
        g_processManager.RemoveReference(this, PROCESS_TYPE_MIDDLE_LOW);
        g_processManager.AddReference(this, PROCESS_TYPE_MIDDLE_LOW, 0, 0, 0);
    }
    this->bForceUpdateQuestTarget = true;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0530 XB1.2.1 0x8236BA90 PC1.2 0x005E0320 PC1.1 0x005D22C0 PC1.0 0x005D2450 XB1.0 ?.
CPP_INLINE bool Actor::IsSwimming()
{
    if (pCurrentProcess && (pCurrentProcess->GetMoveMode() & 0x800))
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E05B0 XB1.2.1 0x8236BC60 PC1.2 0x005E03A0 PC1.1 0x005D2350 PC1.0 0x005D24E0 XB1.0 ?.
CPP_INLINE bool Actor::IsMoving()
{
    if (pCurrentProcess && (pCurrentProcess->GetMoveMode() & 0xF))
        return true;
    return false;
}

// Per-frame update.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00605770 XB1.2.1 0x8236D148 PC1.2 0x006055B0 PC1.1 0x005F5D30 PC1.0 0x005F5E20 XB1.0 ?.
void Actor::Process(float afDelta)
{
    if (GetDisabled())
        return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (!bProcessMe)
        return;
#else
    if (!bProcessMe && !pSaveLoadGame->GetLoading())
    {
        float afClockTime = g_processManager.GetSystemTimeClock();
        afDelta = afClockTime - fLastUpdate;
        if (this->fLastUpdate > afClockTime || this->fLastUpdate < 0.0f)
        {
            fLastUpdate = afClockTime;
            afDelta = 0.0f;
            if (afClockTime > 0.0f && afClockTime < 0.3f)
            {
                fLastUpdate = 0.0f;
                afDelta = afClockTime;
            }
        }
        pCurrentProcess->ComputeLastTimeProcessed();
        MagicTarget::UpdateTarget(afDelta);
        fLastUpdate = afClockTime;
        return;
    }
#endif
    if (GetCurrentAIProcess())
    {
#if OBLIVION_VERSION >= OBLIVION_1_1_425 && OBLIVION_VERSION < OBLIVION_1_2_0214
        SInt32 iday = pCurrentProcess->GetProcessedDay();
        if (iday != appCalendar.GetDay())
#else
        if (pCurrentProcess->GetProcessedDay() != appCalendar.GetDay())
#endif
        {
            if (!bContainerReset)
            {
                UInt32 month = appCalendar.GetDayOfTheWeek();
                if (month == iMerchantRespawnDay1.uValue.u || month == iMerchantRespawnDay2.uValue.u)
                {
                    TESObjectREFR* pcont = m_Extra.GetMerchantContainer();
                    if (pcont)
                        pcont->ResetInventory(!pcont->GetRespawn());
                }
            }
            this->bContainerReset = 1;
        }
        else
            this->bContainerReset = 0;
    }
    if (IsParalyzed() && (GetHorse() || GetRider()))
        GetOffHorseQuick();
    if (!IsDead(false) && !bDeadFlag && g_processManager.bRunScheduals && eLifeState != ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
    {
        if (GetRider())
        {
            if (!GetCurrentPackage() || (GetCurrentPackage()->GetPackType() != 0x18 && GetCurrentPackage()->GetPackType() != 0x1E))
                InitiateDoNothingPackage();
        }
        if (pAddMovementBlocked)
            InitiateMovementBlockedPackage(this->pAddMovementBlocked, 1);
        SInt8 day = pCurrentProcess->GetProcessedDay();
        if (appCalendar.GetDay() != day)
            this->m_Extra.RemoveInfoGeneral();
        if (!IsKnockedOut() && (g_processManager.bProcessSche || (pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->IsInterruptPackage()))
            && (!pCurrentProcess->pCurrentPackage || pCurrentProcess->pCurrentPackage->GetPackType() != 0x18))
        {
            if (afDelta != 0.0f && this != pPlayer)
                pCurrentProcess->Update(this, afDelta);
            else
                pCurrentProcess->Update(this);
        }
        m_Extra.CheckRemoveRunOnceDayPackage(appCalendar.GetDay());
    }
    else if (IsDead(false))
    {
        if (eLifeState != ACTOR_LIFE_STATE_DYING)
        {
            pCurrentProcess->ComputeLastTimeProcessed();
            fCheckMyDeadBodyTimer -= appTimer.GetSeconds();
        }
        else if (bEssentialTakeNoDamage.uValue.b && GetEssential())
            Resurrect(false, false, true);
        if (!GetEssential() && GetRespawn() && !tes->IsCellLoaded(GetParentCell(), false)
            && GetCurrentAIProcess() && pCurrentProcess->GetDeathTime() != 0.0f)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fdelta = pCurrentProcess->GetDeathTime() + (float)(TESObjectCELL::GetHoursToRespawnCell());
#else
            double fdelta = pCurrentProcess->GetDeathTime() + (float)(TESObjectCELL::GetHoursToRespawnCell());
#endif
            if ((float)appCalendar.GetDaysPassed() * 24.0f + appCalendar.GetHour() > fdelta)
                g_processManager.AddActorToTempChangeList(this);
        }
    }
    if (!pSaveLoadGame->GetLoading())
        UpdateTimedSystems(g_processManager.GetSystemTimeClock());
    if (this->bDeadFlag && GetCurrentAIProcess() && !pCurrentProcess->GetProcessLevel() && m_spData3D)
    {
        NiAVObject* p3dObj = (NiAVObject*)m_spData3D;
        NiNode* node = (NiNode*)p3dObj;
        bool bshouldHaveRagDoll = true;
        if (GetObjectReference()->GetFormType() == CREA_ID && !HasRagDoll())
            bshouldHaveRagDoll = false;
        SetLifeState(ACTOR_LIFE_STATE_DYING);
        DetachCharController();
        if (bshouldHaveRagDoll)
        {
            NiMatrix3 rot;
            rot.MakeZRotation(GetHeading());
            NiPoint3 dr;
            dr.x = 0.0f;
            dr.y = 1.0f;
            dr.z = 0.0f;
            dr = rot * dr;
            bhkBlendController::DoKnockDown(node, dr, true, 0.0f, 0);
            pCurrentProcess->ComputeLastTimeProcessed();
        }
        else if (GetAnimation() && GetAnimation()->GroupLoaded(0x20))
        {
            Animation* panim = GetAnimation();
            panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
            panim->ForceSection(AGS_LOWER_BODY, 0x20, AGA_NONE, 0.0f, -1);
            NiControllerSequence* pseq = (NiControllerSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY);
            if (pseq)
            {
                pseq->SetOffset(pseq->GetEndKeyTime());
                panim->Update(this, 0.0f, pseq->GetEndKeyTime());
                panim->UpdateMovement(this);
            }
            DropAddOnObjects();
        }
        this->bDeadFlag = 0;
    }
    Actor* prider = GetRider();
    if (!prider || prider->GetSitSleepState() != SIT_SLEEP_IS_SITTING)
        Actor::Update(afDelta);
    if (this != pPlayer && GetObjectReference())
    {
        TESObjectCELL* pcurrentcell = GetParentCell();
        NiPoint3 point = GetLocationOnReference();
        if (pcurrentcell && !pcurrentcell->GetInterior() && !pcurrentcell->IsPointInCellExterior(point))
            TESObjectREFR::MoveRefToNewSpace(this, 0, pcurrentcell->GetWorldSpace());
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FAAE0 XB1.2.1 0x8236DB40 PC1.2 0x005FA920 PC1.1 0x005EE450 PC1.0 0x005EE540 XB1.0 ?.
void Actor::UpdateTimedSystems(float afClockTime)
{
    float fdelta = afClockTime - fLastUpdate;
    if (this->fLastUpdate > afClockTime || this->fLastUpdate < 0.0f)
    {
        fLastUpdate = afClockTime;
        fdelta = 0.0f;
        if (afClockTime > 0.0f && afClockTime < 0.3f)
        {
            fLastUpdate = 0.0f;
            fdelta = afClockTime;
        }
    }
    UpdateMagic(fdelta);
    if (!IsDead(false))
    {
        if (GetCombatController() && (!pPlayer->GetInChargen() || !pPlayer->IsSleepingorResting()))
        {
            UpdateCombat(fdelta);
            m_Extra.IncrementFriendHitTimer(this);
        }
        if ((pCurrentProcess->GetMoveMode() & 0x200) && pCurrentProcess && (pCurrentProcess->GetMoveMode() & 0xF))
        {
            float maxEncumbrance = GamePlayFormulas::GetActorMaxEncumbrance(GetActorFloatValue(ActorValue::STRENGTH));
            float ffatigueMod = CalcFatigueRun(GetActorValue(ActorValue::ENCUMBRANCE) / maxEncumbrance) * fdelta;
            double mult;
            switch (SkillLevel::GetSkillLevel(GetBaseActorValue(ActorValue::ATHLETICS)))
            {
            case 1: mult = *gs_fPerkAthleticsApprenticeFatigueMult.GetFloatPtr(); break;
            case 2: mult = *gs_fPerkAthleticsJourneymanFatigueMult.GetFloatPtr(); break;
            case 3: mult = *gs_fPerkAthleticsExpertFatigueMult.GetFloatPtr(); break;
            case 4: mult = *gs_fPerkAthleticsMasterFatigueMult.GetFloatPtr(); break;
            default: mult = gs_fPerkAthleticsNoviceFatigueMult.uValue.f; break;
            }
            ffatigueMod *= mult;
            if (ffatigueMod > 0.0f)
                DrainFatigue(-ffatigueMod);
        }
        if (IsPc() && this->pCurrentProcess && this->pCurrentProcess->GetAnimAction() == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED && !SkillLevel::GetSkillLevel(GetBaseActorValue(ActorValue::MARKSMAN)))
        {
            float ffatigueMod = fMarksmanFatigueBurnPerSecond.uValue.f * fdelta;
            DrainFatigue(-ffatigueMod);
        }
        RestoreFatigue(fdelta);
        if (CanRunNaturalMagickaRegen())
        {
            float maxMagicka = 0.0f;
            if (IsPc())
                maxMagicka = pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::MAGICKA);
            else if (pCurrentProcess)
                maxMagicka = pCurrentProcess->GetMagicModifier(ActorValue::MAGICKA);
            maxMagicka = GetBaseActorValue(ActorValue::MAGICKA) + maxMagicka;
            float magicka = GetActorFloatValue(ActorValue::MAGICKA);
            float whole = (int)magicka;
            if (!(magicka - whole >= 0.0))
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                whole = whole - 1.0f;
#else
                whole = whole - 1.0;
#endif
            if (maxMagicka > whole)
            {
                float regen = MagicFormulas::CalcMagickaReturn(GetActorValue((ActorValue::Index)ActorValue::WILLPOWER), GetActorValue(ActorValue::STUNTED_MAGICKA), maxMagicka) * fdelta;
                if (regen > 0.0f)
                    GameModActorValue(ActorValue::MAGICKA, regen, 0);
            }
        }
        UpdateCastPowers(fdelta);
        if (CanRunNaturalHealthRegen())
            RestoreHealth(fdelta);
        UpdateWornEnchantments(fdelta);
    }
    fLastUpdate = afClockTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F44A0 XB1.2.1 0x82379640 PC1.2 0x005F42E0 PC1.1 0x005E8580 PC1.0 0x005E8670 XB1.0 ?.
bool Actor::CheckCast(MagicItem* apSpell, float* afEffectStrength, MagicItem::CannotCastReason* apReason, bool abUseBaseMagicka)
{
    if (apReason)
        *apReason = MagicItem::NOCAST_OK;
    if (!apSpell && !GetCurrentSpell())
        return false;
    MagicItem* puseSpell = apSpell ? (MagicItem*)apSpell : GetCurrentSpell();
    bool benoughMagicka = true;
    bool bskillCheck = true;
    bool brangedUnderwater = false;
    bool bsilenced = false;
    if (this != pPlayer || !pPlayer->IsGodMode())
    {
        bsilenced = GetActorValue(ActorValue::SILENCE) > 0;
        brangedUnderwater = (IsSwimming() && puseSpell) ? puseSpell->HasTargetEffect() : false;
        float cost = GetSpellCost(puseSpell);
        benoughMagicka = cost <= (abUseBaseMagicka ? (double)GetBaseActorValue(ActorValue::MAGICKA) : (double)GetActorValue(ActorValue::MAGICKA));
        if (this == pPlayer && puseSpell->GetSpellType() != MagicSystem::POWER && puseSpell->GetSpellType() != MagicSystem::LESSER_POWER)
            bskillCheck = GetSkillLevel(puseSpell->GetAssociatedSkill()) >= (SInt32)puseSpell->GetLevel();
    }
    SpellItem* pspell = dynamic_cast<SpellItem*>(puseSpell);
    if (pspell && (pspell->data.iFlags & 8))
        bsilenced = false;
    bool bmultipleBoundEffects = false;
    EnchantmentItem* penchantment = dynamic_cast<EnchantmentItem*>(puseSpell);
    bool bNotConstant = true;
    if (penchantment)
        bNotConstant = penchantment->data.eCastingType != MagicSystem::CONSTANT_EFFECT;
    if (bNotConstant && puseSpell)
    {
        for (EffectItemList* pspellEffects = puseSpell; pspellEffects; pspellEffects = static_cast<EffectItemList*>(pspellEffects->m_pkNext))
        {
            if (pspellEffects->IsEmpty())
                break;
            if (bmultipleBoundEffects)
                break;
            EffectItem* peffect = pspellEffects->m_item;
            if (peffect && peffect->GetEffectSetting()->IsFlagSetAny(0x30000))
            {
                for (BSSimpleList<ActiveEffect*>* pactiveEffects = GetActiveEffectList();
                     pactiveEffects; pactiveEffects = pactiveEffects->m_pkNext)
                {
                    if (pactiveEffects->IsEmpty())
                        break;
                    if (bmultipleBoundEffects)
                        break;
                    ActiveEffect* pactiveEffect = pactiveEffects->m_item;
                    if (pactiveEffect && pactiveEffect->GetEffectItem()->GetEffectSetting()->IsFlagSetAny(0x30000))
                        bmultipleBoundEffects = MagicSystem::CheckBoundItemEffects(peffect, pactiveEffect->GetEffectItem());
                }
            }
        }
    }
    if (apReason)
    {
        if (bsilenced)
            *apReason = MagicItem::NOCAST_SILENCED;
        else if (brangedUnderwater)
            *apReason = MagicItem::NOCAST_RANGEDUNDERWATER;
        else if (!benoughMagicka)
            *apReason = MagicItem::NOCAST_MAGICKA;
        else if (!bskillCheck)
            *apReason = MagicItem::NOCAST_SKILLCHECK;
        else if (bmultipleBoundEffects)
            *apReason = MagicItem::NOCAST_MULTIPLEBOUNDEFFECTS;
    }
    switch (puseSpell->GetSpellType())
    {
    case MagicSystem::POWER:
        if (IsInCastPowerList(dynamic_cast<SpellItem*>(puseSpell)))
        {
            if (apReason)
                *apReason = MagicItem::NOCAST_POWERUSED;
            return false;
        }
    case MagicSystem::LESSER_POWER:
        return benoughMagicka && !bsilenced && !bmultipleBoundEffects && !brangedUnderwater;
    case MagicSystem::SPELL:
    case MagicSystem::POISON:
        return benoughMagicka && bskillCheck && !bsilenced && !bmultipleBoundEffects && !brangedUnderwater;
    case MagicSystem::ENCHANTMENT:
        return !bmultipleBoundEffects && !brangedUnderwater;
    case MagicSystem::WORTCRAFT:
    {
        IngredientItem* pingredient = dynamic_cast<IngredientItem*>(puseSpell);
        if (pingredient && (pingredient->data.iFlags & 2))
        {
            *afEffectStrength = 0.0f;
            return true;
        }
        float falchemyskill = GetLuckModifiedSkillValue(ActorValue::ALCHEMY);
        if (afEffectStrength)
            *afEffectStrength = MagicFormulas::GetWortcraftEffectStrength(falchemyskill);
        return true;
    }
    default:
        return true;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F5320 XB1.2.1 0x8237D8A8 PC1.2 0x005F5160 PC1.1 0x005E16C0 PC1.0 0x005E17E0 XB1.0 ?.
void Actor::InitiateFlee(Actor* apActor, bool abrunonce, bool abknows, TESObjectCELL* apcell, TESObjectREFR* apRef)
{
    if (IsHorse() && GetRider())
        return;
    TESPackage* pbasepack = GetCurrentPackage();
    if (pbasepack && pbasepack->GetPackType() == 0x10)
    {
        ((FleePackage*)pbasepack)->AddPursuingActor(apActor);
        return;
    }
    FleePackage* ppack = new FleePackage(apActor, 0, 0);
    pCurrentProcess->ComputeLastTimeProcessed();
    if (pCurrentProcess->pCurrentPackage && !pCurrentProcess->pCurrentPackage->GetIsCreated())
        GetExtra()->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    pCurrentProcess->ComputeLastTimeProcessed();
    if (!pCurrentProcess->GetCurrentPackageSpell())
    {
        FindASpellToUse(POTYPE_SPELL_SELF, (MagicSystem::EffectID)('IVNI'), 1);
        if (!pCurrentProcess->GetCurrentPackageSpell())
            FindASpellToUse(POTYPE_SPELL_SELF, (MagicSystem::EffectID)('LMHC'), 1);
        if (pCurrentProcess->GetCurrentPackageSpell())
            pCurrentProcess->GetCurrentPackageSpell()->Preload(0);
    }
    PackageLocation* ploc = new PackageLocation;
    TESObjectCELL* pcell = GetParentCell();
    TESWorldSpace* pworld = GetWorldSpace();
    NiPoint3 point;
    if (apRef)
    {
        ploc->SetLocType(PLT_REFERENCE);
        ploc->SetLocReference(apRef);
        ppack->bevaluatepoint = 0;
        ppack->SetPackageLocation(ploc);
    }
    else if (apcell)
    {
        ploc->SetLocType(PLT_CELL);
        ploc->SetLocCell(apcell);
        ppack->bevaluatepoint = 0;
        ppack->SetPackageLocation(ploc);
    }
    else
    {
        bool bdoor = false;
        if (GetParentCell() && GetParentCell()->GetInterior())
            bdoor = true;
        if (GetCrimeGold() == 0.0f)
            ppack->FindGuardFriend(this);
        Actor* pactorflee = (Actor*)ppack->pActorRunTo;
        if (!pactorflee)
        {
            bool bflag = false;
            if (pCurrentProcess->GetEssentialDownTimer() <= 0.0f)
            {
                bflag = true;
                pCurrentProcess->SetEssentialDownTimer(20.0f);
            }
            if (bdoor)
                ppack->CalculateFleePointInterior(this, apActor, bflag);
            else
                ppack->CalculateFleePointExterior(this, apActor, bflag);
            point = ppack->GetFleePoint();
        }
        else
        {
            point = pactorflee->GetLocationOnReference();
            pcell = pactorflee->GetParentCell();
            pworld = pactorflee->GetWorldSpace();
        }
    }
    delete ploc;
    if (pCurrentProcess->pCurrentPackage)
        GetExtra()->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    if (GetSitSleepState())
        abrunonce = false;
    PutCreatedPackage(ppack, abrunonce, 1);
    ppack->bknowstarget = abknows;
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_FLEE;
    if (pCurrentProcess->SetupPathFinding(this, point, pcell, pworld))
    {
        ppack->bFleeSucceeded = 0;
        ppack->ModFleeTimer(-ppack->GetFleeTimer());
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006010B0 XB1.2.1 0x82383E40 PC1.2 0x00600EF0 PC1.1 0x005EA280 PC1.0 0x005EA370 XB1.0 ?.
void Actor::StartCombat(Actor* apTarget, bool abForceCombat, bool abIsAggressor, bool abfleeing, SInt32 iPriority, bool bCastSpell)
{
    if (IsRestrained() || eLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS || apTarget == this || IsDead(false) || GetRider() || bDeadFlag)
        return;
    if (!abForceCombat)
    {
        UInt32 state = GetSitSleepState();
        if (state && state != 4 && state != 9)
            return;
    }
    if (!GetActorValue(ActorValue::SPEED))
    {
        float fdistance = GetDistanceFromReference(apTarget, 0);
        float ffudge = GetReach() * 0.25;
        if (fdistance > GetReach() + ffudge)
            return;
    }
    bool bhighPriority = iPriority > 0;
    if (GetSitSleepState())
        InitiateGetUpPackage();
    SInt32 icombatLevel = 0;
    if (!iPriority)
    {
        Actor* pthreatenedActor = this;
        if (GetCurrentAIProcess() && pCurrentProcess->GetCommandingActor())
            pthreatenedActor = pCurrentProcess->GetCommandingActor();
        BaseProcess* targetProcess = apTarget->pCurrentProcess;
        if (targetProcess)
            icombatLevel = (SInt32)targetProcess->GetPotentialThreatDamage(apTarget, pthreatenedActor);
    }
    else
        icombatLevel = iPriority;
    if (!IsInCombat(true))
    {
        ExtraDataList* ffudge = &m_Extra;
        Script::SetActionFlag(apTarget, ffudge, 0x8000);
        TESForm* base = GetObjectReference();
        TESNPC* pnpc = 0;
        TESCreature* pcreature = 0;
        switch (base->GetFormType())
        {
        case NPC__ID:
            pnpc = (TESNPC*)base;
            break;
        case CREA_ID:
            pcreature = (TESCreature*)base;
            break;
        }
        if (Interface::GetActivateREFR() == this)
            Interface::SetCrosshairTargetType((TESObjectREFR*)0);
        TESPackage* pPack = pCurrentProcess->pCurrentPackage;
        if (pPack && pPack->GetForceUnequipArmor())
        {
            if (pnpc)
                pnpc->InitDefaultWorn(this, true, true, false, true);
            else if (pcreature)
                pcreature->InitDefaultWorn(this, true, true, 1);
        }
        else if (pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetForceUnequipWeapon())
        {
            {
                ItemChange* pchange = GetBestWeapon(WEAPON_NONE);
                if (pchange)
                {
                    TESForm* item = pchange->GetContainerObject();
                    TESObjectWEAP* pweap = 0;
                    if (item && item->GetFormType() == WEAP_ID)
                        pweap = (TESObjectWEAP*)item;
                    TESBoundObject* pbase = (TESBoundObject*)item;
                    EquipObject(pbase, 1, 0, 1, 0);
                    if ((UInt8)pweap->GetWeaponType() == WEAPON_MARKSMAN_BOW)
                    {
                        pchange = GetBestAmmo();
                        EquipObject(pchange->GetContainerObject(), pchange->GetCount(), 0, 1, 0);
                    }
                    delete pchange;
                }
            }
        }
        if (!abForceCombat && bCastSpell)
        {
            if (apTarget && !apTarget->IsInCombat(true) && !pCurrentProcess->GetCurrentPackageSpell())
            {
                FindASpellToUse(POTYPE_SPELL_SELF, (MagicSystem::EffectID)('IVNI'), 1);
                if (!pCurrentProcess->GetCurrentPackageSpell())
                    FindASpellToUse(POTYPE_SPELL_SELF, (MagicSystem::EffectID)('LMHC'), 1);
                if (pCurrentProcess->GetCurrentPackageSpell())
                    pCurrentProcess->GetCurrentPackageSpell()->Preload(0);
            }
            if (pCurrentProcess->GetCurrentPackageSpell())
            {
                if (pCurrentProcess->GetCurrentPackageSpell()->IsLoaded())
                {
                    MagicCaster::CastSpell((MagicItem*)pCurrentProcess->GetCurrentPackageSpell(), static_cast<MagicTarget*>(this), 0);
                    pCurrentProcess->GetCurrentPackageSpell()->Unload(0);
                    pCurrentProcess->SetCurrentPackageSpell(0);
                }
                else
                {
                    if (!pCurrentProcess->GetCurrentPackageSpell()->IsLoading())
                        pCurrentProcess->GetCurrentPackageSpell()->Preload(0);
                    return;
                }
            }
        }
        Actor::EndInterruptPackage();
        pCurrentProcess->SetRunOncePackage(0);
        if (pCurrentProcess->pCurrentPackage && !pCurrentProcess->pCurrentPackage->GetIsCreated())
        {
            ffudge->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(), pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
        }
        CombatController* ppack = new CombatController(this, apTarget, icombatLevel, bhighPriority);
        if (abfleeing)
            ppack->SetStrategy(CombatController::FLEE);
        if (abForceCombat)
            ppack->bForceCombat = 1;
        if (GetCurrentAIProcess() && pCurrentProcess->pCurrentPackage && (pCurrentProcess->pCurrentPackage->GetForceUnequipArmor() || pCurrentProcess->pCurrentPackage->GetForceUnequipWeapon()))
        {
            if (pnpc)
                pnpc->InitDefaultWorn(this, true, true, false, true);
            else if (pcreature)
                pcreature->InitDefaultWorn(this, true, true, 1);
        }
        pCurrentProcess->ComputeLastTimeProcessed();
        PutCreatedPackage(ppack, false, true);
    }
    else if (GetCombatController())
    {
        if (!apTarget)
            return;
        if (GetCombatController()->GetTarget() != apTarget)
        {
            fTargetPriorityTimer = 5.0f;
            GetCombatController()->AddTarget(apTarget, icombatLevel, bhighPriority, 0, 0);
            GetCombatController()->RecalculateTargetPriority(apTarget);
        }
    }
    if (apTarget && CombatController::GetShowVerboseMessages())
        Interface::PrintLine("%.20s is entering combat with %.20s!", GetFullName(), apTarget->GetFullName());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0D20 XB1.2.1 0x82385A68 PC1.2 0x005E0B10 PC1.1 0x005D45D0 PC1.0 0x005D4750 XB1.0 ?.
float Actor::GetMaxEncumbrance()
{
    float fMax = GamePlayFormulas::GetActorMaxEncumbrance(GetActorFloatValue(ActorValue::STRENGTH));
    return fMax;
}

// Turns the actor to the player and plays a dialogue line.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00601790 XB1.2.1 0x823894F8 PC1.2 0x006015D0 PC1.1 0x005F3090 PC1.0 0x005F3180 XB1.0 ?.
void Actor::UpdateActorInDialogue(float afDelta, DialogueResponse* pResponse)
{
    NiPoint3* pos = (NiPoint3*)&GetLocationOnReference();
    NiPoint3* playerPos = (NiPoint3*)&pPlayer->GetLocationOnReference();
    NiPoint3 movedir = *playerPos - *pos;
    float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
    Animation* panim = GetAnimation();
    DialoguePackage* pdia = 0;
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (ppack && ppack->GetPackType() == 0x12)
        pdia = (DialoguePackage*)ppack;
    bool bPlayIdle = false;
    TESGameSoundHandle* phan;
    if (!panim)
        return;
    float diff = GetHeading() - ftargetangle;
    diff = (float)fabs(diff);
    if (diff > 0.0f && !GetSitSleepState())
    {
        PathHigh::RotateActor(this, ftargetangle, 1);
    }
    else
    {
        ClearMoveMode(0x30);
        bPlayIdle = true;
    }
    bool btalkflag = false;
    if (pResponse && GetCurrentAIProcess())
    {
        float fdelay = SpeakSoundFunction(pResponse->GetVoice().String(), phan, pResponse->GetEmotion(), pResponse->GetEmotionValue(), pResponse->GetText().Length(), 1, 1, 0, 1);
        pCurrentProcess->SetSoundDelay(fdelay);
        btalkflag = true;
        panim->SpecialIdleFree(1, 0);
    }
    IsinDialogue();
    PickAnimations(1.0f, 1.0f);
    panim->Update(this, appTimer.GetSeconds(), -1.0f);
    if (GetCurrentAIProcess())
    {
        TESGameSoundHandle* phandle = (TESGameSoundHandle*)GetCurrentAIProcess()->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        BSFaceGenAnimationData* pfaceAnimdata = pCurrentProcess ? pCurrentProcess->GetFaceAnimationData(this) : 0;
        Tile* ptile;
        if (phandle && phandle->IsPlaying())
        {
            if (pfaceAnimdata && ePersuasionEmotion == DIALOGUE_EMOTION_COUNT)
            {
                ptile = Tile::GetMenuByClass(Interface::ePersuasionMenu);
                pfaceAnimdata = GetFaceAnimationData();
                if (pfaceAnimdata)
                {
                    if (BSFaceGenManager::GetUseEmotions())
                    {
                        if ((!GetCurrentAIProcess() || ptile || !GetCurrentAIProcess()->GetLastSpeakingEmotion()) && Interface::InDialog())
                            pfaceAnimdata->SetExpressionTargetFromDisposition(pCurrentProcess->GetEmotionsDispostion(this, pPlayer), IsTalking());
                    }
                    else
                        pfaceAnimdata->ResetCurrentMorphs(0.0f, 1, 0, 0, 0, 0);
                }
            }
        }
        else
        {
            ptile = Tile::GetMenuByClass(Interface::ePersuasionMenu);
            if (pdia && pdia->pTalkingActor && !phandle)
            {
                pdia->pTalkingActor = 0;
                panim->SpecialIdleFree(1, 0);
            }
            if (pfaceAnimdata)
            {
                if (this->ePersuasionEmotion == DIALOGUE_EMOTION_COUNT)
                {
                    if (BSFaceGenManager::GetUseEmotions())
                    {
                        if ((!GetCurrentAIProcess() || ptile || !GetCurrentAIProcess()->GetLastSpeakingEmotion()) && Interface::InDialog())
                            pfaceAnimdata->SetExpressionTargetFromDisposition(pCurrentProcess->GetEmotionsDispostion(this, pPlayer), IsTalking());
                    }
                    else
                        pfaceAnimdata->ResetCurrentMorphs(0.0f, 1, 0, 0, 0, 0);
                }
                else
                {
                    switch (this->ePersuasionEmotion)
                    {
                    case DE_ANGER:
                        pfaceAnimdata->SetExpressionTarget(BS_FG_EXPRESSION_DISP_ANGER_4, fEmotionValue);
                        break;
                    case DE_HAPPY:
                        pfaceAnimdata->SetExpressionTarget(BS_FG_EXPRESSION_DISP_HAPPY_4, this->fEmotionValue);
                        break;
                    }
                }
            }
        }
    }
    appMain->GetAudioManager()->UpdateAudio(1, 1);
    Update(afDelta);
    if (btalkflag && pdia)
        pdia->pTalkingActor = this;
    TESPackage* pbasepack = pCurrentProcess->GetPackageThatIsRunning();
    if (bPlayIdle && pbasepack && pbasepack->GetPackType() == 0x12 && panim->SpecialIdleDonePlaying())
        pCurrentProcess->SetupSpecialIdle(this);
    TESObjectCELL* pcell = GetParentCell();
    if (pcell)
        pcell->UpdateLights();
    UpdateRefLight();
}

// GLOBAL PC1.2.1 0x00B35588 XB1.2.1 ? PC1.2 0x00B35588 PC1.1 0x00AF1C04 PC1.0 0x00AD9FEC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMaxArrowsInQuiver;

// Model of the casting effect of a magic effect.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F3140 XB1.2.1 0x82372C80 PC1.2 0x005F2F80 PC1.1 0x005E01A0 PC1.0 0x005E02C0 XB1.0 ?.
bool Actor::AddWornItem(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool abForceEquip)
{
    BipedAnim* pBipedAnim = (BipedAnim*)(this == pPlayer ? pPlayer->GetBiped(false) : GetBiped());
    TESBipedModelForm* pmodel = TESBipedModelForm::GetFormAsBipedModel(apObject);
    TESForm* pform;
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, GetActorBase(false));
    bool bleft = false;
    bool bDoReturn = false;
    if (pmodel)
    {
        bool bRing = pmodel->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, false) || pmodel->FillsBipedSlot(BO_RIGHT_RING, false);
        if (bRing)
        {
            if (pmodel->FillsBipedSlot(BO_LEFT_RING, false))
                bleft = true;
            bool hasFirst = false;
            if (pinventory->WearingRing(false))
                hasFirst = true;
            bool abright = false;
            if (pinventory->WearingRing(true))
                abright = true;
            if (hasFirst && abright)
            {
                if (pBipedAnim)
                {
                    ItemChange* pchangeItem;
                    TESForm* pform;
                    if (bleft)
                    {
                        pchangeItem = pinventory->GetWornItem(BO_LEFT_RING, false);
                        pform = pBipedAnim->GetParent(BO_LEFT_RING);
                    }
                    else
                    {
                        pchangeItem = pinventory->GetWornItem(BO_RIGHT_RING, false);
                        pform = pBipedAnim->GetParent(BO_RIGHT_RING);
                    }
                    ExtraDataList* pextra = 0;
                    if (pchangeItem && pchangeItem->GetExtraDataList())
                        pextra = pchangeItem->GetExtraDataList()->GetItem();
                    if (pform)
                        UnEquipObject((TESBoundObject*)pform, 1, pextra, bleft, false, true);
                }
            }
            else if (bleft && abright)
                bleft = false;
            else if (hasFirst && !bleft)
                bleft = true;
        }
        else
        {
            if (pBipedAnim)
            {
                for (SInt32 slot = 0; slot < 16; slot++)
                {
                    if (!pmodel->FillsBipedSlot((BIPED_OBJECT)slot, false))
                        continue;
                    BIPOBJECT* skinSlot = pBipedAnim->object;
                    for (SInt32 i = 16; i; i--, skinSlot++)
                    {
                        TESForm* psearchForm = skinSlot->pParent;
                        TESBipedModelForm* psearchModel = dynamic_cast<TESBipedModelForm*>(psearchForm);
                        if (!psearchModel || !psearchModel->FillsBipedSlot((BIPED_OBJECT)slot, false) || psearchForm->GetFormType() == RACE_ID)
                            continue;
                        ItemChange* pchange = this->m_Extra.GetContainerChanges()->GetWornItem((BIPED_OBJECT)slot, false);
                        ExtraDataList* pextra = 0;
                        if (pchange && pchange->GetExtraDataList() && pchange->GetExtraDataList()->GetItem())
                        {
                            if (pchange->IsFirstExtraLeveledCreature())
                                bDoReturn = true;
                            pextra = pchange->GetExtraDataList()->GetItem();
                        }
                        if (!bDoReturn)
                            UnEquipObject((TESBoundObject*)psearchForm, 1, pextra, false, false, true);
                        if (pchange)
                            delete pchange;
                    }
                }
                if (bDoReturn && !pSaveLoadGame->GetLoading())
                    return false;
            }
        }
    }
    if (pCurrentProcess)
    {
        switch (apObject->GetFormType())
        {
        case WEAP_ID:
        {
            ItemChange* weapon = pCurrentProcess->GetCurrentWeapon(0);
            if (weapon)
            {
                UInt8 breloadTargets = pCurrentProcess->IsCurrentWeaponBow();
                bool bDoReturn = false;
                if (weapon->GetItemChangeObject() != apObject && weapon->GetExtraDataList() && weapon->GetExtraDataList()->GetItem()
                    && weapon->IsFirstExtraLeveledCreature())
                    bDoReturn = true;
                UnEquipObject(weapon->GetItemChangeObject(), 1, weapon->GetExtraDataList()->GetItem(), false, false, true);
                if (bDoReturn && !pSaveLoadGame->GetLoading())
                    return false;
                if (breloadTargets)
                    ReloadTargets(false);
            }
            TESObjectWEAP* pWeapon = (TESObjectWEAP*)apObject;
            if (pCurrentProcess->GetCurrentTorch(1) && pCurrentProcess->GetWeaponDrawn()
                && (pWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW || pCurrentProcess->GetCurrentShield(0)))
                RemoveTorch();
            break;
        }
        case LIGH_ID:
        {
            ItemChange* torch = pCurrentProcess->GetCurrentTorch(0);
            if (torch)
                UnEquipObject(torch->GetItemChangeObject(), 1, torch->GetExtraDataList()->GetItem(), false, false, true);
            if (this == pPlayer)
            {
                if (apExtra && ((ExtraDataList*)apExtra)->GetExtraData(EXTRA_TIMELEFT))
                    break;
                if (((TESObjectLIGH*)apObject)->data.time < 0)
                    break;
                InventoryChanges* pchanges = this->m_Extra.GetContainerChanges();
                if (!apExtra)
                {
                    ExtraDataList* newList = new ExtraDataList();
                    apExtra = newList;
                    ItemChange* pchange = pchanges->GetObjectInList((TESBoundObject*)apObject, true, 0);
                    bool badd = false;
                    if (!pchange)
                    {
                        pchange = new ItemChange(apObject, 1);
                        badd = true;
                    }
                    if (!pchange->GetExtraDataList())
                        pchange->pExtraObjectList = new BSSimpleList<ExtraDataList*>();
                    pchange->GetExtraDataList()->AddHead(newList);
                    if (badd)
                        pchanges->AddChangeItem(pchange, true);
                }
                ((ExtraDataList*)apExtra)->SetTimeLeft(((TESObjectLIGH*)apObject)->data.time);
            }
            break;
        }
        case ARMO_ID:
        {
            if (!pmodel->FillsBipedSlot(BO_SHIELD, false))
                break;
            ItemChange* shield = pCurrentProcess->GetCurrentShield(0);
            if (!shield)
                break;
            bool bDoReturn = false;
            if (shield->GetItemChangeObject() != apObject && shield->GetExtraDataList() && shield->GetExtraDataList()->GetItem()
                && shield->IsFirstExtraLeveledCreature())
                bDoReturn = true;
            UnEquipObject(shield->GetItemChangeObject(), 1, shield->GetExtraDataList()->GetItem(), false, false, true);
            if (bDoReturn && !pSaveLoadGame->GetLoading())
                return false;
            break;
        }
        case AMMO_ID:
        {
            ItemChange* pAmmoChange = pCurrentProcess->GetCurrentAmmo(1);
            if (pAmmoChange && pAmmoChange->pContainerObj != apObject)
                UnEquipObject(pAmmoChange->GetItemChangeObject(), 1, pAmmoChange->GetExtraDataList()->GetItem(), false, false, true);
            break;
        }
        }
    }
    pform = GetObjectReference();
    InventoryChanges::GetInventoryChanges(this, (pform && IsActor()) ? static_cast<TESContainer*>((TESActorBase*)pform) : 0)
        ->AddWorn((TESBoundObject*)apObject, aiNumber, this, (ExtraDataList*)apExtra, bleft, abForceEquip);
    switch (apObject->GetFormType())
    {
    case ARMO_ID:
        if (!((TESBipedModelForm*)(TESObjectARMO*)apObject)->FillsBipedSlot(BO_SHIELD, false))
            break;
    case LIGH_ID:
    case WEAP_ID:
        CheckShieldTorch((TESBoundObject*)apObject, 0);
    }
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>((TESForm*)apObject);
    EnchantmentItem* penchant = enchantable ? enchantable->GetFormEnchanting() : 0;
    if (penchant)
    {
        ((MagicItem*)penchant)->Preload(0);
        if (this == pPlayer)
            pPlayer->ReviseTelekinesisSelected();
    }
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2)
    {
        ExtraDataList* list = &this->m_Extra;
        if (list && list->GetRefractionPropertyExtra())
            SetRefraction(true, list->GetRefractionPropertyExtra()->fRefractionPower);
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00602A70 XB1.2.1 0x8238F7C0 PC1.2 0x006028B0 PC1.1 0x005F36D0 PC1.0 0x005F37C0 XB1.0 ?.
void Actor::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    if (pCurrentProcess)
        pCurrentProcess->Update3dModel(this);
    MobileObject::FinishInitLoadGame(aiFlags, aiOldFlags);
    TESCreature* creature = GetObjectReference()->GetFormType() == CREA_ID ? (TESCreature*)GetObjectReference() : 0;
    UInt8 creatureType = creature ? creature->GetData()->eType : 0;
    if (creature && creatureType == 4)
    {
        Actor* prider = GetRider();
        if (prider)
        {
            if (((prider->GetFormFlags() & kFlags_Disabled) ? true : false) || ((prider->GetFormFlags() & kFormFlags_Deleted) ? true : false)
                || ((this->GetFormFlags() & kFlags_Disabled) ? true : false) || ((this->GetFormFlags() & kFormFlags_Deleted) ? true : false))
            {
                prider->SetHorse(0);
                SetRider(0);
            }
            else
            {
                UInt32 restoreState = prider->GetSitSleepState();
                if (restoreState == 3 || restoreState == 4 || restoreState == 5)
                    prider->PlaceActorOnHorse((Creature*)this);
                BaseProcess* riderProcess = prider->pCurrentProcess;
                if (riderProcess)
                    riderProcess->SetSitSleepState(this, (SIT_SLEEP_STATE)restoreState, 0, 0x7F);
            }
        }
    }
    if (pCurrentProcess)
    {
        WeaponObject* pweaponObject = SetHavokWeapon(pCurrentProcess->GetWeaponDrawn());
        bhkCharacterController* pcon = GetCharController();
        if (pweaponObject)
        {
            ahkWorld* worldObject = 0;
            if (pcon)
            {
                hkCharacterProxy* hkObject = (hkCharacterProxy*)((bhkRefObject*)pcon)->GethkObject();
                worldObject = (ahkWorld*)(hkObject ? hkObject->getShapePhantom() : 0)->getWorld();
            }
            if (!worldObject || !worldObject->getUserData())
            {
                if (GetParentCell())
                {
                    TESObjectCELL* cell = GetParentCell();
                    bhkWorld* world;
                    if (cell->GetInterior())
                        world = (bhkWorld*)cell->GetExtra()->GetBHKWorld();
                    else
                        world = TESObjectCELL::spExteriorWorld;
                    if (world)
                        GetParentCell()->GetBHKWorld()->AddWorldObject(pweaponObject->GetWorldObject());
                }
            }
            if (!pCurrentProcess->GetSheathedWeaponBone(0) && !GetActorType())
            {
                pCurrentProcess->SetWantWeaponDrawn(1);
                if (IsDead(false))
                    pCurrentProcess->SetWeaponDrawn(1);
            }
        }
    }
    if (GetCurrentSpell() && m_spData3D)
    {
        EffectSetting* pavEffectSetting = GetCurrentSpell()->GetAVEffect((MagicSystem::Range)0);
        if (pavEffectSetting && pavEffectSetting->cModel.Length() > 0)
        {
            NiAVObject* pdata3D = MagicProjectile::Clone3D(pavEffectSetting);
            Animation* panimation;
            if (this == pPlayer)
                panimation = pPlayer->Is3rdPerson() ? pPlayer->GetAnimation(false) : pPlayer->GetAnimation(true);
            else
                panimation = GetAnimation();
            NiControllerManager* pControllerManager;
            if (panimation && (pControllerManager = panimation->GetControllerManager()) != 0)
            {
                NiAVObject* pobj = pControllerManager->GetObjectPalette()->GetAVObject("magicNode");
                NiNode* pnode = pobj ? pobj->IsNode() : 0;
                if (pdata3D && pnode)
                {
                    pnode->AttachChild(pdata3D, true);
                    if (pavEffectSetting->GetLight() && !Main::GetSceneIsComplex())
                    {
                        MagicLight* plight = new MagicLight(pavEffectSetting->GetLight()->GetFormID(), pobj);
                        MagicCaster::pLight = plight;
                    }
                }
            }
        }
    }
    if (m_spData3D && pCurrentProcess && pCurrentProcess->GetAnimAction() != ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED)
    {
        BipedAnim* pbiped = this == pPlayer ? pPlayer->GetBiped(false) : GetBiped();
        SInt32 ibipedCount = 1;
        if (this == pPlayer)
            ibipedCount = 2;
        do
        {
            Animation* panim = GetAnimation();
            if (this == pPlayer && ibipedCount == 1)
            {
                pbiped = pPlayer->GetBiped(true);
                panim = pPlayer->GetAnimation(true);
            }
            NiNode* parrow = pCurrentProcess->GetArrowBone(pbiped);
            if (parrow)
            {
                if (panim)
                {
                    UInt32 I = 0;
                    while (parrow->GetArrayCount() > I)
                    {
                        panim->RemoveObject(parrow->GetAt(I));
                        I++;
                    }
                }
                parrow->m_kChildren.RemoveAll();
            }
        } while (--ibipedCount);
    }
    if (m_spData3D && pCurrentProcess && pCurrentProcess->GetAnimAction() == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED)
    {
        BipedAnim* pbiped = this == pPlayer ? pPlayer->GetBiped(false) : GetBiped();
        SInt32 ibipedCount = 1;
        if (this == pPlayer)
            ibipedCount = 2;
        do
        {
            if (this == pPlayer && ibipedCount == 1)
                pbiped = pPlayer->GetBiped(true);
            NiAVObject* pquiver = pCurrentProcess->GetQuiverBone(pbiped);
            NiNode* parrow = pCurrentProcess->GetArrowBone(pbiped);
            if (pquiver && parrow)
            {
                NiAVObject* parrowObj = pquiver->GetObjectByName("Arrow:0");
                if (parrowObj)
                {
                    NiAVObject* parrowClone = (NiAVObject*)parrowObj->Clone();
                    parrow->m_kChildren.RemoveAll();
                    parrow->AttachChild(parrowClone, true);
                }
                if (this == pPlayer && !pPlayer->IsGodMode())
                {
                    SInt32 count = GetItemCountinContainer(pCurrentProcess->GetCurrentAmmo(1)->GetItemChangeObject());
                    NiAVObject* parrowToCull;
                    if (count == 1)
                        parrowToCull = parrowObj;
                    else if (count <= iMaxArrowsInQuiver.uValue.i)
                    {
                        BSStringT<char> arrowName;
                        arrowName.SPrintF("Arrow%d", count - 1);
                        parrowToCull = pquiver->GetObjectByName(arrowName.m_data);
                    }
                    else
                        continue;
                    if (parrowToCull)
                        parrowToCull->m_uFlags |= 1;
                }
            }
        } while (--ibipedCount);
    }
    UpdateAlpha();
    if (pCurrentProcess)
    {
        float frefract = pCurrentProcess->GetScriptRefractionPower();
        if (frefract > 0.0f)
            SetRefraction(true, frefract);
    }
    if ((GetSitSleepState() == SIT_SLEEP_IS_SLEEPING || eLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS || IsDead(false)) && pCurrentProcess)
    {
        BSFaceGenAnimationData* panimData = pCurrentProcess->GetFaceAnimationData(this);
        if (panimData)
            panimData->SetDead(1, 1);
    }
    CleanOrphanedMagicModifiers();
    if (this != pPlayer && eLifeState != ACTOR_LIFE_STATE_DEAD && eLifeState != ACTOR_LIFE_STATE_DYING)
    {
        Animation* panimation = GetAnimation();
        if (panimation && !panimation->GroupLoaded(3))
            InitAnimation();
    }
}

// Replaces the process with a new high process.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005FA320 XB1.2.1 0x823686F0 PC1.2 0x005FA160 PC1.1 0x005E4F90 PC1.0 0x005E50D0 XB1.0 ?.
bool Actor::MovetoHigh()
{
    if (GetCurrentAIProcess() && !pCurrentProcess->GetProcessLevel())
        return true;
    if (pCurrentProcess && !pSaveLoadGame->GetLoading())
        pCurrentProcess->CheckforNewPackage(this, 1);
    bool abInCombat = IsInCombat(true);
    Actor* pact = 0;
    if (GetCurrentAIProcess() && pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetPackageTarget())
        pact = (Actor*)pCurrentProcess->pCurrentPackage->GetPackageTarget()->GetTargReference();
    bool bfleeflag = false;
    if (IsFleeing(0))
        bfleeflag = true;
    PROCESS_TYPE aeCurrentList = PROCESS_TYPE_LOW;
    if (GetCurrentAIProcess())
    {
        aeCurrentList = (PROCESS_TYPE)pCurrentProcess->GetProcessLevel();
        g_processManager.RemoveReference(this, aeCurrentList);
    }
    if (data.Angle.x == 3.402823466e+38F)
    {
        SetAngleOnReferenceX(0.0f);
        if (!MoveToSafePoint())
            HandleInvalidPosition();
    }
    else if (data.Location == NiPoint3::ZERO)
    {
        if (!MoveToSafePoint())
            HandleInvalidPosition();
    }
    else if (!pSaveLoadGame->GetLoading())
    {
        switch (aeCurrentList)
        {
        case 2:
        case 3:
            if (!MoveToSafePoint())
                HandleInvalidPosition();
            break;
        default:
            HandleInvalidPosition();
        }
    }
    else
        HandleInvalidPosition();
    HighProcess* pNewProcess = new HighProcess;
    pNewProcess->Copy(GetCurrentAIProcess());
    delete pCurrentProcess;
    pCurrentProcess = pNewProcess;
    if (pNewProcess->GetAlert() && GetCurrentAIProcess())
        pCurrentProcess->SetWantWeaponDrawn(1);
    g_processManager.AddReference(this, PROCESS_TYPE_HIGH, 0, 0, 0);
    pNewProcess->InitBoneLOD(this);
    pNewProcess->ClearFaceAnimationData();
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory && aeCurrentList != 1)
    {
        pCurrentProcess->SetCurrentWeapon(pinventory->GetWornItem(BO_WEAPON, false), 0);
        pCurrentProcess->SetCurrentAmmo(pinventory->GetWornItem(BO_QUIVER, false));
        pCurrentProcess->SetCurrentShield(pinventory->GetWornItem(BO_SHIELD, false));
        pCurrentProcess->SetCurrentTorch(pinventory->GetWornItem(BO_TORCH, false));
        ItemChange* pchange = pinventory->GetWornItem(BO_WEAPON, false);
        float fRefVal = CombatController::CalcWeaponScore(this, pchange);
        if (pchange)
            delete pchange;
        pCurrentProcess->SetWeaponScore(fRefVal);
        pCurrentProcess->GetCurrentTorch(1);
    }
    pCurrentProcess->SetLastSeenLocation();
    UnlockLockDoorsProcedure();
    if (abInCombat && !GetCombatController())
    {
        Actor::EndInterruptPackage();
        pCurrentProcess->EnterCombat(this, pact, 0, bfleeflag, 0, pCurrentProcess->GetIsAggressor(), 0, pCurrentProcess->GetIsAggressor(), 1, 1);
    }
    NiAVObject* p3dObj = (NiAVObject*)m_spData3D;
    NiNode* node = (NiNode*)p3dObj;
    bool bshouldHaveRagDoll = true;
    if (GetObjectReference()->GetFormType() == CREA_ID && node && !HasRagDoll())
        bshouldHaveRagDoll = false;
    if (bDeadFlag || (IsDead(false) && bshouldHaveRagDoll && !this->m_Extra.GetRagDollData() && !this->m_Extra.GetSavedHavokData()))
    {
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
        this->bDeadFlag = 1;
    }
    MoveHavok(0);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (node && aeCurrentList == 1 && pCurrentProcess->GetSitSleepState() && !GetHorse())
        bhkWorld::AdjustForceAddCount(node, 1, 1, 0);
#endif
    if (this->bDeadFlag && node)
    {
        DetachCharController();
        if (GetAnimation() && GetAnimation()->GroupLoaded(0x20))
        {
            Animation* panim = GetAnimation();
            panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
            panim->ForceSection(AGS_LOWER_BODY, 0x20, AGA_NONE, 0.0f, -1);
            BSAnimGroupSequence* pseq = (BSAnimGroupSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
            SetLifeState(ACTOR_LIFE_STATE_DEAD);
#endif
            if (pseq)
            {
                if (!HasRagDoll())
                {
                    pseq->SetOffset(pseq->GetEndKeyTime());
                    panim->Update(this, 0.0f, pseq->GetEndKeyTime());
                    panim->UpdateMovement(this);
                }
                else
                {
                    panim->Update(this, 0.0f, pseq->GetAnimGroup()->GetTime(AGA_STOP));
                    panim->UpdateMovement(this);
                    NiMatrix3 rot;
                    rot.MakeZRotation(data.Angle.z);
                    NiPoint3 dr;
                    dr.x = 0.0f;
                    dr.y = 1.0f;
                    dr.z = 0.0f;
                    dr = rot * dr;
                    bhkBlendController::DoKnockDown(m_spData3D, dr, true, 0.0f, 0);
                }
            }
            DropAddOnObjects();
        }
        else if (this->bDeadFlag)
        {
            SetLifeState(ACTOR_LIFE_STATE_DYING);
            NiMatrix3 rot;
            rot.MakeZRotation(GetHeading());
            NiPoint3 dr;
            dr.x = 0.0f;
            dr.y = 1.0f;
            dr.z = 0.0f;
            dr = rot * dr;
            bhkBlendController::DoKnockDown(node, dr, true, 0.0f, 1);
        }
        pCurrentProcess->ComputeLastTimeProcessed();
        this->bDeadFlag = 0;
    }
    if (node)
        UpdateAlpha();
    CheckShieldTorch(0, 0);
    BaseProcess* pproc = pCurrentProcess;
    TESPackage* ppack;
    if (pproc && (ppack = pproc->GetPackageThatIsRunning()) && ppack->GetPackType() == 6)
        pproc->SetProcedureIndexRunning(0);
    if (!IsDead(false) && (aeCurrentList == 3 || aeCurrentList == 2))
        CastPermanentMagic(0);
    MobileObject* other;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    if (pproc && pproc->IsAFollower()
        && (other = (pproc->GetTarget() && (pproc->GetTarget())->IsActor()) ? (MobileObject*)pproc->GetTarget() : 0) != 0
        && other->GetCurrentProccesType())
    {
        pproc->SetFollower(0);
        g_processManager.RemoveReference(this, PROCESS_TYPE_HIGH);
        pproc->SetFollower(1);
    }
    if (Get3D())
        BSShaderManager::GetShadowSceneNode(0)->AddShadowLight(Get3D());
    return true;
}

// GLOBAL PC1.2.1 0x00B3B77D XB1.2.1 ? PC1.2 0x00B3B77D PC1.1 0x00AFD314 PC1.0 0x00AE3D14 XB1.0 ?. Name src: OR PDB
bool bBreathMenuShown;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006022F0 XB1.2.1 0x8238E6D8 PC1.2 0x00602130 PC1.1 0x005EC890 PC1.0 0x005EC980 XB1.0 ?.
void Actor::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    if ((aiCurrentFlags & 0x28000000) && !(aiFlags & (CHANGE_REFR_INVENTORY | CHANGE_ACTOR_EQUIPMENT)))
    {
        TESForm* pform = GetObjectReference();
        TESNPC* pnpc = 0;
        TESCreature* pcreature = 0;
        switch (pform->GetFormType())
        {
        case NPC__ID:
            pnpc = (TESNPC*)pform;
            break;
        case CREA_ID:
            pcreature = (TESCreature*)pform;
            break;
        }
        bool abweararmor = true;
        bool abwearweapon = true;
        TESPackage* pPack = GetCurrentPackage();
        if (pPack)
        {
            if (pPack->GetForceUnequipArmor())
                abweararmor = false;
            if (pPack->GetForceUnequipWeapon())
                abwearweapon = false;
        }
        if (pnpc)
            pnpc->InitDefaultWorn(this, abweararmor, abwearweapon, false, true);
        else if (pcreature)
            pcreature->InitDefaultWorn(this, abweararmor, abwearweapon, 1);
    }
    if (!(aiFlags & CHANGE_ACTOR_LIFESTATE) && (aiCurrentFlags & 0x40))
    {
        TESActorBase* pbase = GetActorBase(false);
        bool bRagdoll = ((((TESForm*)pbase)->GetFormFlags() >> 19) & 1) != 0;
        if (!bRagdoll)
        {
            SetLifeState(ACTOR_LIFE_STATE_ALIVE);
            bDeadFlag = 0;
            ClearDeathState();
        }
        else
            RestoreRagDollData(0);
    }
    ACTOR_LIFE_STATE eprevLifeState = eLifeState;
    bool brestoreDeadFlag = this->bDeadFlag;
    pDataHandler->SetSaveLoad(true);
    MobileObject::LoadGame(aiFlags, aiCurrentFlags);
    pDataHandler->SetSaveLoad(false);
    {
        LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x4403, 0x4370, 0x435F), ".\\AI\\Actor.cpp");
        eLifeState = eprevLifeState;
        this->bDeadFlag = brestoreDeadFlag;
        LoadGameData(&fLastUpdate, 4);
        LoadGameData(&bForceRun, 1);
        LoadGameData(&bForceSneak, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x25)
            LoadGameData(&bProcessMe, 1);
        if (aiFlags & CHANGE_ACTOR_LIFESTATE)
        {
            UInt8 clifestate;
            LoadGameData(&clifestate, 1);
            if (eLifeState != clifestate)
            {
                eLifeState = (ACTOR_LIFE_STATE)clifestate;
                if (clifestate != 2 && clifestate != 1 && clifestate != 6
                    && (eprevLifeState == ACTOR_LIFE_STATE_DEAD || eprevLifeState == ACTOR_LIFE_STATE_DYING || eprevLifeState == ACTOR_LIFE_STATE_ESSENTIAL_DOWN))
                {
                    ClearDeathState();
                    this->bDeadFlag = 0;
                }
            }
        }
        if (IsHorse())
        {
            bool bhasRider;
            UInt32 iriderID = 0;
            LoadGameData(&bhasRider, 1);
            if (bhasRider)
                LoadNumericID(&iriderID, 4);
            pHorseRider = (Actor*)iriderID;
        }
        if (aiFlags & CHANGE_ACTOR_DISPOSITION_MODIFIERS)
        {
            UInt16 icount;
            pSaveLoadGame->LoadGameData(&icount, 2);
            for (UInt32 i = 0; i < icount; i++)
            {
                DispositionModifier* pmod = new DispositionModifier;
                UInt32 iactorID;
                LoadNumericID(&iactorID, 4);
                pmod->pactormodified = (Actor*)iactorID;
                LoadGameData(pmod, 4);
                DispModifierList.AddHead(pmod);
            }
        }
        if (aiFlags & CHANGE_ACTOR_EQUIPMENT)
        {
            UInt32 ihash;
            LoadGameData(&ihash, 4);
            UInt32 icurrenthash = pSaveLoadGame->ComputeArmorHash(this);
            if (ihash != icurrenthash && pCurrentProcess)
                pCurrentProcess->Set3DUpdateFlag(1);
        }
        else if ((aiCurrentFlags & 0x20000000) && pCurrentProcess)
            pCurrentProcess->Set3DUpdateFlag(1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x14)
        {
            UInt16 icount;
            pSaveLoadGame->LoadGameData(&icount, 2);
            for (UInt32 i = 0; i < icount; i++)
            {
                CastPowerItem* pcastPower = new CastPowerItem;
                UInt32 ipowerID;
                LoadNumericID(&ipowerID, 4);
                pcastPower->pPower = (SpellItem*)ipowerID;
                LoadGameData(&pcastPower->fTimeRemaining, 4);
                CastPowers.AddHead(pcastPower);
            }
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
        {
            UInt32 imyKillerID;
            LoadNumericID(&imyKillerID, 4);
            pMyKiller = (Actor*)imyKillerID;
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x3C)
        {
            UInt32 itemplateActorBaseID;
            LoadNumericID(&itemplateActorBaseID, 4);
            if (itemplateActorBaseID)
                pTemplateActorBase = dynamic_cast<TESActorBase*>(TESForm::GetFormByNumericID(itemplateActorBaseID));
            else
                this->pTemplateActorBase = 0;
        }
        if (this == pPlayer)
            bBreathMenuShown = false;
        if (pSaveLoadGame->GetCurrentVersion() >= 0x44 && (aiFlags & CHANGE_ACTOR_SCRIPT_MODIFIERS))
            pScriptModifiers.LoadGame();
        if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
        {
            pSaveLoadGame->LoadGameData(&bMurderAlarm, 1);
            UInt32 iaddMovementBlockedID;
            pSaveLoadGame->LoadNumericID(&iaddMovementBlockedID, 4);
            pAddMovementBlocked = (TESObjectREFR*)iaddMovementBlockedID;
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x61)
        {
            UInt32 idialogueItemTargetID;
            pSaveLoadGame->LoadNumericID(&idialogueItemTargetID, 4);
            pDialogueItemTarget = (Actor*)idialogueItemTargetID;
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x65)
            LoadGameData(&fCheckMyDeadBodyTimer, 4);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        {
            LoadGameData(&fTargetPriorityTimer, 4);
            LoadGameData(&bForceUpdateQuestTarget, 1);
            LoadGameData(&bInWater, 1);
            LoadGameData(&fHeadTrackTimer, 4);
            LoadGameData(&fUpdateTargetTimer, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x73)
            LoadGameData(&bSetOnDeath, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x7B)
            LoadGameData(&this->bDeadFlag, 1);
        LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x44B8, 0x4425, 0x4414), ".\\AI\\Actor.cpp");
    }
}

// Procedure tables of the package types, indexed by procedure step.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F1B50 XB1.2.1 0x8236A5C8 PC1.2 0x005F1990 PC1.1 0x005E5610 PC1.0 0x005E5750 XB1.0 ?.
bool Actor::MovetoMiddleHigh()
{
    g_processManager.RemoveActorCloseToPlayer(this);
    if (GetCurrentAIProcess() && pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
        return true;
    if (GetCurrentAIProcess() && !pCurrentProcess->GetProcessLevel())
    {
        BSShaderAccumulator* result = BSShaderManager::GetAccumulator();
        if (result)
            result->RemoveBoundVolume(GetFormID());
    }
    TESPackage* pPack;
    if (GetCurrentAIProcess() && (pPack = pCurrentProcess->pCurrentPackage))
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (pPack->GetPackType() == 0x12 && pCurrentProcess->GetTarget() != pPlayer)
            Actor::EndInterruptPackage();
#else
        if ((Procedure_Action[pPack->GetProcedureType()][pCurrentProcess->GetProcedureIndexPackingRunning()] == 0x2B && pCurrentProcess->GetTarget() == pPlayer)
            || (pPack->GetPackType() == 0x12 && pCurrentProcess->GetTarget() != pPlayer))
            Actor::EndInterruptPackage();
#endif
    }
    if (GetCurrentAIProcess() && (pPack = pCurrentProcess->GetPackageThatIsRunning()) && pPack->GetPackType() == 0x12 && pCurrentProcess->GetTalkingtoPC())
        Actor::EndInterruptPackage();
    TESPackage* prun = (TESPackage*)pCurrentProcess->GetRunOncePackage();
    if (prun && prun->GetIsCreated() && (pPack = pCurrentProcess->pCurrentPackage) && pPack->GetPackType() != 0xF
        && pPack->GetPCContinue() && pPack->GetServicesEnabled()
        && GetParentCell() && GetParentCell()->IsActorCellOwner(this))
        Actor::EndInterruptPackage();
    PROCESS_TYPE aeCurrentList = pCurrentProcess->GetProcessLevel();
    if (IsDying())
    {
        DoDeathStuff();
        pCurrentProcess->FinishDying(this);
        RunScript();
    }
    else if (IsDead(false) && !pCurrentProcess->GetProcessLevel())
        SetHavokDeath(true);
    while (!GetHorse() && GetSitSleepState() && GetSitSleepState() != SIT_SLEEP_IS_SITTING && GetSitSleepState() != SIT_SLEEP_IS_SLEEPING
        && pCurrentProcess->GetCurrentFurniture())
        pCurrentProcess->ProcessGetUpOneHour(this);
    if (!GetHorse() && GetSitSleepState() && GetSitSleepState() != SIT_SLEEP_IS_SITTING && GetSitSleepState() != SIT_SLEEP_IS_SLEEPING
        && !pCurrentProcess->GetCurrentFurniture())
        pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL, 0, 0x7F);
    if (!pDataHandler->GetClearingData() && !pSaveLoadGame->GetLoading())
        g_processManager.RemoveActorInDetectionLists(this);
    g_processManager.RemoveReference(this, aeCurrentList);
    if (eLifeState == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
    {
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
        pCurrentProcess->SetEssentialDownTimer(0.0f);
    }
    bool bevalflag;
    if (GetCurrentAIProcess())
        bevalflag = pCurrentProcess->ContinuingPackageforPC();
    else
        bevalflag = false;
    MiddleHighProcess* pNewProcess = new MiddleHighProcess;
    pNewProcess->Copy(GetCurrentAIProcess());
    delete pCurrentProcess;
    pCurrentProcess = pNewProcess;
    if (pNewProcess->GetAlert() && GetCurrentAIProcess())
        pCurrentProcess->SetWantWeaponDrawn(1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    NiNode* node = (NiNode*)Get3D();
    if (node && aeCurrentList == 1 && pCurrentProcess->GetSitSleepState() && !GetHorse())
        bhkWorld::AdjustForceAddCount(node, 0, aeCurrentList, 0);
#endif
    g_processManager.AddReference(this, PROCESS_TYPE_MIDDLE_HIGH, 1, 0, 0);
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory && aeCurrentList)
    {
        pCurrentProcess->SetCurrentWeapon(pinventory->GetWornItem(BO_WEAPON, false), 0);
        pCurrentProcess->SetCurrentAmmo(pinventory->GetWornItem(BO_QUIVER, false));
        pCurrentProcess->SetCurrentShield(pinventory->GetWornItem(BO_SHIELD, false));
        pCurrentProcess->SetCurrentTorch(pinventory->GetWornItem(BO_TORCH, false));
        ItemChange* pchange = pinventory->GetWornItem(BO_WEAPON, false);
        float fRefVal = CombatController::CalcWeaponScore(this, pchange);
        pCurrentProcess->SetWeaponScore(fRefVal);
        if (pchange)
            delete pchange;
    }
    if (pDataHandler && !pDataHandler->GetClearingData())
    {
        if (bevalflag)
            pCurrentProcess->CheckforNewPackage(this, 0);
        if (IsInCombat(true))
        {
            if (pCurrentProcess->GetCommandingActor() == (Actor*)pPlayer)
                pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 0.5f);
            else if (!IsFleeing(0) && !(UInt8)IsYielding() && GetCombatTarget())
            {
                if (GetCombatTarget()->pCurrentProcess
                    && !GetCombatTarget()->GetCurrentProccesType())
                {
                    if (GetCombatTarget() == pPlayer && pPlayer->iCombatPersue < iNumberActorsGoThroughLoadDoorInCombat.uValue.i
                        && PathAvoider::GetActorUsesSmartAvoidance(this))
                    {
                        pCurrentProcess->EndMoveMessage(this);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 0.3f);
#else
                        pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 0.30000001192092896f);
#endif
                        float ftime = 3.0f;
                        pPlayer->iCombatPersue++;
                        if (pPlayer->pLastDoorActivated)
                        {
                            NiPoint3 ppoint = (*((NiPoint3*)&GetLocationOnReference()) - pPlayer->pLastDoorActivated->GetLocationOnReference());
                            ftime = ppoint.Length() / 300.0f;
                        }
                        pCurrentProcess->SetCombatDelayFadeTimer(ftime);
                    }
                    else
                    {
                        StopCombat(0);
                        Actor::EndInterruptPackage();
                    }
                }
                else if (GetCombatController())
                    GetCombatController()->RemoveTarget(pPlayer);
            }
        }
        else if ((GetQuestObject() && bForceUpdateQuestTarget) || ((IsFollowing() || IsEscorterBehind()) && pCurrentProcess->GetTarget() == pPlayer))
        {
            pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 3.0f);
            g_processManager.RemoveReference(this, PROCESS_TYPE_MIDDLE_HIGH);
            g_processManager.AddReference(this, GetCurrentProccesType(), 0, 0, 0);
        }
        this->bForceUpdateQuestTarget = true;
        TESObjectREFR* ptargref;
        if (IsProcessingTresPassAlarm() && (ptargref = pCurrentProcess->GetTarget()) && ptargref->IsActor() && !((Actor*)ptargref)->IsTresPassing())
        {
            Actor::EndInterruptPackage();
            pDataHandler->EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 5000.0f, GetLocationOnReference(), 5000.0f, LowProcess::LockDoorsatLocation, (intptr_t)this);
        }
    }
    if (!IsDead(false) && (aeCurrentList == 3 || aeCurrentList == 2))
        CastPermanentMagic(0);
    return true;
}

// GLOBAL PC1.2.1 0x00B36888 XB1.2.1 ? PC1.2 0x00B36888 PC1.1 0x00AF5F6C PC1.0 0x00ADCDF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIFriendlyHitMinDisposition;

// GLOBAL PC1.2.1 0x00B368A8 XB1.2.1 ? PC1.2 0x00B368A8 PC1.1 0x00AF59B8 PC1.0 0x00ADCBF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iFriendHitAllowed;

// GLOBAL PC1.2.1 0x00B368E0 XB1.2.1 ? PC1.2 0x00B368E0 PC1.1 0x00AF5B38 PC1.0 0x00ADCF78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAllyHitAllowed;

// GLOBAL PC1.2.1 0x00B36778 XB1.2.1 ? PC1.2 0x00B36778 PC1.1 0x00AF5FA4 PC1.0 0x00ADD118 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fSneakSeenMin;

// GLOBAL PC1.2.1 0x00B376C0 XB1.2.1 ? PC1.2 0x00B376C0 PC1.1 0x00AF6D60 PC1.0 0x00ADDD88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeDispAttack;

// Reacts to being hit by a hostile effect.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FE380 XB1.2.1 0x8237E3B0 PC1.2 0x005FE1C0 PC1.1 0x005F0B70 PC1.0 0x005F0C60 XB1.0 ?.
void Actor::AttackedBy(Actor* apAttacker, ActiveEffect* apHostileEffect)
{
    if (IsDead(false))
        return;
    if (m_Extra.GetGhost())
        return;
    if (IsHorse())
    {
        Actor* prider = GetRider();
        if (prider)
        {
            return prider->AttackedBy(apAttacker, apHostileEffect);
        }
    }
    if (eLifeState == ACTOR_LIFE_STATE_REANIMATE && pCurrentProcess->GetCommandingActor() == (Actor*)apAttacker)
        return;
    MagicTarget::Dispel(MagicSystem::CHARM, apAttacker);
    bool bsendalarm = false;
    CombatController* pcombat = GetCombatController();
    bool bfriendhit = GetIgnoreFriendlyHits();
    SInt32 adisp = GetDisposition(apAttacker);
    if (adisp < iAIFriendlyHitMinDisposition.uValue.i)
        bfriendhit = false;
    bool isCreature = GetObjectReference()->GetFormType() == CREA_ID;
    SInt32 iCombatLevel = AiFormulas::WantsEngageCombat(adisp, 0, GetActorValue(ActorValue::AGGRESSION), GetDistanceFromReference(apAttacker), 0, isCreature, 0, 100);
    if (!pcombat && !bfriendhit)
    {
        if (pCurrentProcess->GetCommandingActor() == (Actor*)apAttacker)
        {
            if (apAttacker != pPlayer)
                return;
            this->m_Extra.AddFriendHit(apAttacker);
            if (m_Extra.GetFriendHitCount(apAttacker) < iFriendHitAllowed.uValue.i)
                return;
        }
    }
    else
    {
        bool bDetect = false;
        bool hit = GetIgnoreFriendlyHits()
            || (pcombat && !pcombat->IsActoraCombatTarget(apAttacker) && !GetActorBase(false)->IsInEvilFactionsOnly() && iCombatLevel <= 0
                && (apAttacker == pPlayer || (apAttacker->GetCombatController() && !apAttacker->GetCombatController()->IsActoraCombatTarget(this))));
        if (hit)
        {
            bool bVocal = true;
            if (apAttacker == pPlayer && (!GetIgnoreFriendlyHits() || !pcombat))
            {
                m_Extra.AddFriendHit(apAttacker);
                SInt32 ihitsAllowed = iFriendHitAllowed.uValue.i;
                if (pcombat && pcombat->GetCurrentAllies()->IsInList(apAttacker))
                    ihitsAllowed = iAllyHitAllowed.uValue.i;
                if (m_Extra.GetFriendHitCount(apAttacker) > ihitsAllowed)
                {
                    bVocal = false;
                    if (!pcombat)
                        bDetect = true;
                    else
                    {
                        pcombat->AddTarget(apAttacker, 0, 0, 0.0f, 0.0f);
                        if (!bfriendhit)
                            pcombat->TakeHit(apAttacker, apHostileEffect);
                    }
                }
            }
            if (bVocal)
            {
                CombatVocalization(apAttacker, 1, 1);
                bfriendhit = true;
            }
        }
        else
        {
            m_Extra.RemoveFriendHit(apAttacker);
            if (!bfriendhit)
            {
                if (!pcombat)
                    bDetect = true;
                else
                    pcombat->TakeHit(apAttacker, apHostileEffect);
            }
        }
        if (!bDetect)
        {
            if (pcombat && pcombat->IsActoraCombatTarget(apAttacker))
                return;
            if (bfriendhit)
                return;
        }
    }
    bool blinesight;
    SInt32 idetection = GetDetectionLevelAgainstActor(0, apAttacker, blinesight, 0, 0, 0);
    SInt32 icurrentdetection = GetDetectionLevelAgainstActor(1, apAttacker, blinesight, 1, 1, 0);
    UInt32 elevel = 0;
    if (gs_fSneakSeenMin.uValue.f < (float)icurrentdetection)
        elevel = 3;
    if (!pCurrentProcess->GetProcessLevel())
    {
        DetectionState* pstate = pCurrentProcess->GetDetectionState(apAttacker);
        if (!pstate)
            pstate = pCurrentProcess->InsertIntoDetectionList(apAttacker, (DETECTION_LEVEL)elevel, blinesight, icurrentdetection);
        pstate->iLevel = icurrentdetection;
        pstate->eDetectionLevel = (DETECTION_LEVEL)elevel;
        pstate->bLineofSight = blinesight;
    }
    if (icurrentdetection > 0)
    {
        if (IsActoraGuard() && !pcombat && apAttacker->IsNPC() && apAttacker->IsNPC() && apAttacker->GetRace()
            && apAttacker->GetRace()->GetPlayable())
        {
            if (apAttacker == pPlayer && pPlayer->bBeingChased)
            {
                StartCombat(pPlayer, 0, 0, 0, 0, 1);
                return;
            }
            AttackAlarm(apAttacker, true);
            return;
        }
        if (apAttacker == pPlayer || apAttacker->GetCombatTarget() == this
            || (apAttacker->GetCommandingActor() == pPlayer && apAttacker->GetCombatTarget() == pPlayer))
        {
            if (this != pPlayer)
            {
                bool baggressor = false;
                if (GetActorBase(false)->IsInEvilFactionsOnly() || iCombatLevel > 0)
                    baggressor = true;
                bool bcastspell = true;
                if (idetection <= 0)
                    bcastspell = false;
                pCurrentProcess->EnterCombat(this, apAttacker, 1, 0, 0, baggressor, 0, 0, baggressor, bcastspell);
                if (!pcombat)
                {
                    if (GetCombatController())
                        GetCombatController()->TakeHit(apAttacker, apHostileEffect);
                    if (!apAttacker->IsActoraGuard())
                    {
                        if (GetCombatController() || IsFleeing(0))
                        {
                            float amount = *fCrimeDispAttack.GetFloatPtr();
                            ModifyDispositionTowardActor(apAttacker, amount);
                            bsendalarm = true;
                        }
                        else if (IsCreature())
                        {
                            if (m_Extra.GetOwner() && !IsAnOwner(apAttacker, true))
                                apAttacker->StealAlarm(this, 0, 1, 0, m_Extra.GetOwner());
                        }
                        else
                            AttackAlarm(apAttacker, true);
                    }
                }
            }
        }
        if (this != pPlayer || apAttacker->IsInCombat(true))
            SetBeenAttacked(1);
        TESActorBase* pactorbase = GetActorBase(true);
        if (pactorbase && pactorbase->listFactions.IsEmpty())
            pactorbase = GetActorBase(false);
        if (apAttacker == pPlayer)
            pactorbase->SetPCFactionFlags(PC_FACTIONFLAG_ATTACK);
        if (!bsendalarm || !apAttacker->IsNPC() || !apAttacker->GetRace() || !apAttacker->GetRace()->GetPlayable())
            return;
        if (IsInCombat(true))
        {
            BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, apAttacker);
            for (BSSimpleList<SpectatorEvent*>* phead = peventlist; phead; )
            {
                SpectatorEvent* group = phead->m_item;
                if (!group)
                    break;
                phead = phead->m_pkNext;
                SpectatorEventActor* peventact = group->IsActorInEvent(apAttacker, 0);
                if (peventact && (peventact->bBadGuy || GetActorBase(false)->IsInEvilFactionsOnly()) && peventact->pActor->IsNPC())
                {
                    TESForm* pownerform = GetOwner();
                    if (IsNPC())
                        AttackAlarm(apAttacker, true);
                    else if (pownerform)
                    {
                        Actor* powner;
                        if (pownerform->GetFormType() == NPC__ID)
                            powner = g_processManager.GetActorRefInHigh((TESNPC*)pownerform);
                        else if (pownerform->GetFormType() == FACT_ID)
                        {
                            TESFaction* pfaction = (TESFaction*)GetOwner();
                            powner = g_processManager.GetActorRefInHigh(pfaction);
                        }
                        else
                            continue;
                        if (powner)
                            powner->AttackAlarm(apAttacker, true);
                    }
                }
            }
            peventlist->RemoveAll();
            delete peventlist;
            return;
        }
        if (IsCreature())
        {
            if (m_Extra.GetOwner())
                pPlayer->StealAlarm(this, 0, 1, 0, m_Extra.GetOwner());
            return;
        }
        AttackAlarm(apAttacker, true);
        return;
    }
    if (!IsAlarmed() && GetActorFloatValue(ActorValue::AGGRESSION) < 30.0)
        InitiateFlee(apAttacker, 0, 0, 0, 0);
    else
        InitiateSearchForAttacker(apAttacker);
    TESActorBase* pactorbase = GetActorBase(true);
    if (pactorbase && pactorbase->listFactions.IsEmpty())
        pactorbase = GetActorBase(false);
    if (IsNPC() && pactorbase && apAttacker == pPlayer)
        pactorbase->SetPCFactionFlags(PC_FACTIONFLAG_ATTACK);
}

// GLOBAL PC1.2.1 0x00B148CC XB1.2.1 ? PC1.2 0x00B148CC PC1.1 0x00AFD358 PC1.0 0x00AE3D58 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iShowHitVector;

// GLOBAL PC1.2.1 0x00B148D4 XB1.2.1 ? PC1.2 0x00B148D4 PC1.1 0x00AFD350 PC1.0 0x00AE3D50 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHitVectorDelay;

// GLOBAL PC1.2.1 0x00B372F0 XB1.2.1 0x82A722BC PC1.2 0x00B372F0 PC1.1 0x00AF61C0 PC1.0 0x00ADD348 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAICombatMinDetection;

// GLOBAL PC1.2.1 0x00B37208 XB1.2.1 ? PC1.2 0x00B37208 PC1.1 0x00AF65E4 PC1.0 0x00ADD76C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNormalWeaponsResisted;

// GLOBAL PC1.2.1 0x00B38F08 XB1.2.1 ? PC1.2 0x00B38F08 PC1.1 0x00AF7DF4 PC1.0 0x00ADEE58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSuccessfulSneakAttackMain;

// GLOBAL PC1.2.1 0x00B38F10 XB1.2.1 ? PC1.2 0x00B38F10 PC1.1 0x00AF78E0 PC1.0 0x00ADF260 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSuccessfulSneakAttackEnd;

// GLOBAL PC1.2.1 0x00B36EA0 XB1.2.1 ? PC1.2 0x00B36EA0 PC1.1 0x00AF6360 PC1.0 0x00ADD4E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArmorRatingMax;

// GLOBAL PC1.2.1 0x00B37240 XB1.2.1 ? PC1.2 0x00B37240 PC1.1 0x00AF66A4 PC1.0 0x00ADD82C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance;

// GLOBAL PC1.2.1 0x00B37248 XB1.2.1 ? PC1.2 0x00B37248 PC1.1 0x00AF60BC PC1.0 0x00ADD244 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance;

// GLOBAL PC1.2.1 0x00B37250 XB1.2.1 ? PC1.2 0x00B37250 PC1.1 0x00AF663C PC1.0 0x00ADD7C4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance;

// GLOBAL PC1.2.1 0x00B36FC8 XB1.2.1 ? PC1.2 0x00B36FC8 PC1.1 0x00AF65F4 PC1.0 0x00ADD77C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockbackForceMax;

// GLOBAL PC1.2.1 0x00B36FD0 XB1.2.1 ? PC1.2 0x00B36FD0 PC1.1 0x00AF617C PC1.0 0x00ADD304 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockbackTime;

// GLOBAL PC1.2.1 0x00B36F58 XB1.2.1 ? PC1.2 0x00B36F58 PC1.1 0x00AF6380 PC1.0 0x00ADD508 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatSpeakHitThreshold;

// GLOBAL PC1.2.1 0x00B36F50 XB1.2.1 ? PC1.2 0x00B36F50 PC1.1 0x00AF6334 PC1.0 0x00ADD4BC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatSpeakHitChance;

// Combat helpers. Names unknown.

// Reports a blocked attack.

// Sound of a blocked weapon type.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline const char* BlockSound_GetName(SInt32 aiType, bool abEnchanted)
{
    switch (aiType)
    {
    case -1:
        return "WPNBlockHand";
    case 0:
    case 1:
        return abEnchanted ? "WPNHitBladeEnchanted" : "WPNBlockBlade";
    case 2:
    case 3:
        return abEnchanted ? "WPNHitBluntEnchanted" : "WPNBlockBlunt";
    case 4:
        return "WPNBlockStaff";
    case 5:
        return "WPNBlockBow";
    }
    return 0;
}

// Weapon swing size thresholds. Names unknown.

// Sound volume settings. Names unknown.

SInt32 RandomInt(SInt32 max);

// GLOBAL PC1.2.1 0x00B36E20 XB1.2.1 ? PC1.2 0x00B36E20 PC1.1 0x00AF6428 PC1.0 0x00ADD5B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDamagePowerAttackBonus;

// GLOBAL PC1.2.1 0x00B36E28 XB1.2.1 ? PC1.2 0x00B36E28 PC1.1 0x00AF61E0 PC1.0 0x00ADD368 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDamagePowerAttackStandBonus;

// GLOBAL PC1.2.1 0x00B36E30 XB1.2.1 ? PC1.2 0x00B36E30 PC1.1 0x00AF65EC PC1.0 0x00ADD774 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDamagePowerAttackSideBonus;

// GLOBAL PC1.2.1 0x00B36E38 XB1.2.1 ? PC1.2 0x00B36E38 PC1.1 0x00AF6624 PC1.0 0x00ADD7AC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDamagePowerAttackBackBonus;

// GLOBAL PC1.2.1 0x00B36E40 XB1.2.1 ? PC1.2 0x00B36E40 PC1.1 0x00AF6190 PC1.0 0x00ADD318 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDamagePowerAttackForwardBonus;

// GLOBAL PC1.2.1 0x00B37338 XB1.2.1 ? PC1.2 0x00B37338 PC1.1 0x00AF630C PC1.0 0x00ADD494 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> fPerkSneakAttackMeleeNoviceMult;

// GLOBAL PC1.2.1 0x00B37340 XB1.2.1 ? PC1.2 0x00B37340 PC1.1 0x00AF6500 PC1.0 0x00ADD688 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMarksmanNoviceMult;

// GLOBAL PC1.2.1 0x00B37348 XB1.2.1 ? PC1.2 0x00B37348 PC1.1 0x00AF62A0 PC1.0 0x00ADD428 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMeleeApprenticeMult;

// GLOBAL PC1.2.1 0x00B37350 XB1.2.1 ? PC1.2 0x00B37350 PC1.1 0x00AF61C8 PC1.0 0x00ADD350 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMarksmanApprenticeMult;

// GLOBAL PC1.2.1 0x00B37358 XB1.2.1 ? PC1.2 0x00B37358 PC1.1 0x00AF6574 PC1.0 0x00ADD6FC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMeleeJourneymanMult;

// GLOBAL PC1.2.1 0x00B37360 XB1.2.1 ? PC1.2 0x00B37360 PC1.1 0x00AF64A8 PC1.0 0x00ADD630 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMarksmanJourneymanMult;

// GLOBAL PC1.2.1 0x00B37368 XB1.2.1 ? PC1.2 0x00B37368 PC1.1 0x00AF6188 PC1.0 0x00ADD310 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMeleeExpertMult;

// GLOBAL PC1.2.1 0x00B37370 XB1.2.1 ? PC1.2 0x00B37370 PC1.1 0x00AF62B8 PC1.0 0x00ADD440 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMarksmanExpertMult;

// GLOBAL PC1.2.1 0x00B37378 XB1.2.1 ? PC1.2 0x00B37378 PC1.1 0x00AF6040 PC1.0 0x00ADD1C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMeleeMasterMult;

// GLOBAL PC1.2.1 0x00B37380 XB1.2.1 ? PC1.2 0x00B37380 PC1.1 0x00AF61D0 PC1.0 0x00ADD358 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkSneakAttackMarksmanMasterMult;

// GLOBAL PC1.2.1 0x00B36E10 XB1.2.1 ? PC1.2 0x00B36E10 PC1.1 0x00AF5FF8 PC1.0 0x00ADD180 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> fDamageToWeaponPercentage;

// GLOBAL PC1.2.1 0x00B36E18 XB1.2.1 ? PC1.2 0x00B36E18 PC1.1 0x00AF62B0 PC1.0 0x00ADD438 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDamageToArmorPercentage;

// GLOBAL PC1.2.1 0x00B36EF0 XB1.2.1 ? PC1.2 0x00B36EF0 PC1.1 0x00AF6660 PC1.0 0x00ADD7E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBlockSkillMult;

// GLOBAL PC1.2.1 0x00B36EE8 XB1.2.1 ? PC1.2 0x00B36EE8 PC1.1 0x00AF63A0 PC1.0 0x00ADD528 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBlockSkillBase;

// GLOBAL PC1.2.1 0x00B36F00 XB1.2.1 ? PC1.2 0x00B36F00 PC1.1 0x00AF6144 PC1.0 0x00ADD2CC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBlockAmountWeaponMult;

// GLOBAL PC1.2.1 0x00B36F08 XB1.2.1 ? PC1.2 0x00B36F08 PC1.1 0x00AF64E0 PC1.0 0x00ADD668 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBlockAmountHandToHandMult;

// GLOBAL PC1.2.1 0x00B36EF8 XB1.2.1 ? PC1.2 0x00B36EF8 PC1.1 0x00AF63C0 PC1.0 0x00ADD548 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBlockMax;

// GLOBAL PC1.2.1 0x00B36F98 XB1.2.1 ? PC1.2 0x00B36F98 PC1.1 0x00AF62A8 PC1.0 0x00ADD430 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockdownDamageMult;

// GLOBAL PC1.2.1 0x00B36F90 XB1.2.1 ? PC1.2 0x00B36F90 PC1.1 0x00AF6408 PC1.0 0x00ADD590 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockdownDamageBase;

// GLOBAL PC1.2.1 0x00B36F88 XB1.2.1 ? PC1.2 0x00B36F88 PC1.1 0x00AF612C PC1.0 0x00ADD2B4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockdownAgilMult;

// GLOBAL PC1.2.1 0x00B36F80 XB1.2.1 ? PC1.2 0x00B36F80 PC1.1 0x00AF662C PC1.0 0x00ADD7B4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockdownAgilBase;

// GLOBAL PC1.2.1 0x00B36FA0 XB1.2.1 ? PC1.2 0x00B36FA0 PC1.1 0x00AF6104 PC1.0 0x00ADD28C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockdownChance;

// GLOBAL PC1.2.1 0x00B36FC0 XB1.2.1 ? PC1.2 0x00B36FC0 PC1.1 0x00AF65C0 PC1.0 0x00ADD748 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockbackDamageMult;

// GLOBAL PC1.2.1 0x00B36FB8 XB1.2.1 ? PC1.2 0x00B36FB8 PC1.1 0x00AF65A0 PC1.0 0x00ADD728 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockbackDamageBase;

// GLOBAL PC1.2.1 0x00B36FB0 XB1.2.1 ? PC1.2 0x00B36FB0 PC1.1 0x00AF6050 PC1.0 0x00ADD1D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockbackAgilMult;

// GLOBAL PC1.2.1 0x00B36FA8 XB1.2.1 ? PC1.2 0x00B36FA8 PC1.1 0x00AF64A0 PC1.0 0x00ADD628 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fKnockbackAgilBase;

// GLOBAL PC1.2.1 0x00B371F0 XB1.2.1 ? PC1.2 0x00B371F0 PC1.1 0x00AF60A0 PC1.0 0x00ADD228 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDeathForceDamageMin;

// GLOBAL PC1.2.1 0x00B371F8 XB1.2.1 ? PC1.2 0x00B371F8 PC1.1 0x00AF66AC PC1.0 0x00ADD834 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDeathForceDamageMax;

// GLOBAL PC1.2.1 0x00B371E8 XB1.2.1 ? PC1.2 0x00B371E8 PC1.1 0x00AF6134 PC1.0 0x00ADD2BC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDeathForceForceMax;

// GLOBAL PC1.2.1 0x00B371E0 XB1.2.1 ? PC1.2 0x00B371E0 PC1.1 0x00AF6520 PC1.0 0x00ADD6A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDeathForceForceMin;

// Paralysis spell.

// GLOBAL PC1.2.1 0x00B2D91C XB1.2.1 ? PC1.2 0x00B287CC PC1.1 0x00AE7BB0 PC1.0 0x00AD25A0 XB1.0 ?. Name src: inferred
bool g_bGethitEnabled = true;

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EB010 XB1.2.1 ? PC1.2 0x007FA220 PC1.1 0x008910B0 PC1.0 0x00890E20 XB1.0 ?.
void TriggerGethitEffect(bool abBlocked)
{
    if (!g_bGethitEnabled)
        return;
    float value;
    float scale;
    if (abBlocked)
    {
        value = g_fGethitBlockIntensity;
        scale = 0.3f;
    }
    else
    {
        value = g_fGethitHitIntensity;
        scale = 1.0f;
    }
    // Original is a max with the inverted compare (jnp): !(g > v), not v >= g.
    if (!(g_fGethitIntensity > value))
        g_fGethitIntensity = value;
    g_afGethitBlurParams[3] = scale;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x005FEBF0 XB1.2.1 0x8237F7B8 PC1.2 0x005FEA30 PC1.1 0x005F1410 PC1.0 0x005F1500 XB1.0 ?.
void Actor::AttackHandling(bool useAnimMult, ArrowProjectile* arrow, Actor* target)
{
    if (target && target->GetExtra()->GetGhost())
    {
        BaseProcess* pProcess = pCurrentProcess;
        ItemChange* pEntry = pProcess ? pProcess->GetCurrentWeapon(1) : 0;
        TESObjectWEAP* pWeapon = pEntry ? (TESObjectWEAP*)pEntry->GetContainerObject() : 0;
        ImpactMixer::PlayHitSound(this, 0.0f, 0.0f, 0, pWeapon ? (SInt8)pWeapon->GetWeaponType() : -1, -1, -1, 0, 0);
        return;
    }
    bool staggered = false;
    if (iShowHitVector.uValue.i > 1 && !arrow)
    {
        NiColorA color;
        if (IsPc())
        {
            color = NiColorA(0.0f, 0.0f, 1.0f, 1.0f);
        }
        else
        {
            color = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);
        }
        NiPoint3 start;
        NiPoint3 end;
        NiNode* node = (NiNode*)Get3D();
        if (node)
        {
            start = node->m_kWorld * *pCurrentProcess->GetWeaponLastPos();
            end = node->m_kWorld * GetWeaponPosition();
        }
        float dirX = end.x - start.x;
        float dirY = end.y - start.y;
        float dirZ = end.z - start.z;
        NiPoint3 dir;
        dir = NiPoint3(dirX, dirY, dirZ);
        dir.Unitize();
        NiPoint3 line = dir * 800.0;
        NiPoint3 point = line * 0.1;
        NiAVObject* lines = BSTestObjects::CreateDirArrow(point, &color);
        lines->m_kLocal.m_Translate = end;
        NiVertexColorProperty* vertexColor = new NiVertexColorProperty;
        vertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
        vertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
        lines->AttachProperty(vertexColor);
        NiZBufferProperty* zBuffer = new NiZBufferProperty;
        zBuffer->SetZBufferTest(false);
        zBuffer->SetZBufferWrite(true);
        lines->AttachProperty(zBuffer);
        tes->AddTempDebugObject(lines, fHitVectorDelay.uValue.f);
    }
    ItemChange* weaponEntry = pCurrentProcess ? pCurrentProcess->GetCurrentWeapon(1) : 0;
    TESObjectWEAP* weapon = weaponEntry ? (TESObjectWEAP*)weaponEntry->pContainerObj : 0;
    float reach;
    if (weapon)
        reach = CombatFormulas::CalcWeaponReach(weapon->GetData()->fReach);
    else
        reach = GetReach();
    reach *= GetScale();
    if (arrow)
        weaponEntry = 0;
    target = target ? target : (Actor*)CombatController::GetFacingTarget(this, reach);
    if (!target)
    {
        if (IsPc() && ObjectHit())
            return;
        if (arrow)
            return;
        ImpactMixer::PlayHitSound(this, 0.0f, 0.0f, 0, weapon ? (SInt8)weapon->GetWeaponType() : -1, -1, -1, 0, 0);
        return;
    }
    if (target->GetExtra()->GetGhost())
    {
        BaseProcess* pProcess = pCurrentProcess;
        ItemChange* pEntry = pProcess ? pProcess->GetCurrentWeapon(1) : 0;
        TESObjectWEAP* pWeapon = pEntry ? (TESObjectWEAP*)pEntry->GetContainerObject() : 0;
        ImpactMixer::PlayHitSound(this, 0.0f, 0.0f, 0, pWeapon ? (SInt8)pWeapon->GetWeaponType() : -1, -1, -1, 0, 0);
        return;
    }
    if (target->IsDead(false))
        return;
    if (!arrow && GetCombatController())
        GetCombatController()->CheckDiseaseTransfer(target);
    bool outOfCharge = false;
    bool hit = CheckCastWhenStrikesEnchantment(weaponEntry, target, arrow, outOfCharge);
    bool blocked = !hit;
    if (blocked)
    {
        if (arrow)
        {
            if (arrow->GetObjectReference()->GetFormType() == AMMO_ID)
            {
                TESAmmo* ammo = (TESAmmo*)arrow->GetObjectReference();
                if (ammo)
                    blocked = !ammo->GetIgnoreResist();
            }
            if (blocked)
                blocked = arrow->bBowIgnoresWeaponsResist == 0;
        }
        else if (weapon)
            blocked = !weapon->GetIgnoreResist();
    }
    if (!weapon && !arrow)
    {
        blocked = GetSkillLevel(ActorValue::HANDTOHAND) < 2;
    }
    SInt32 resist = target->GetActorValue(ActorValue::RESIST_NORMAL_WEAPONS);
    if (blocked && resist >= 100)
    {
        if (IsPc())
        {
            Interface::ShowText(sNormalWeaponsResisted.uValue.str, 0, 1, -1.0f);
            if (outOfCharge)
                outOfCharge = false;
        }
        if (CombatController::GetShowVerboseMessages())
            Interface::PrintLine("%.20s's normal weapons have no effect on %.20s!", GetFullName(), target->GetFullName());
        target->AttackedBy(this, 0);
        return;
    }
    if (outOfCharge && IsPc())
        pPlayer->ShowInsufficientChargeMessage();
    float sneakMult = 1.0f;
    bool critical = false;
    if (GetObjectReference()->GetFormType() != CREA_ID && IsSneaking())
    {
        SInt32 detection = target->pCurrentProcess->GetDetectionActor(this);
        if (target->GetCombatController() && target->GetCombatController()->IsActoraCombatTarget(this)
            && detection > iAICombatMinDetection.uValue.i)
            detection = 1;
        else if (detection <= 0)
        {
            sneakMult = GetSneakAttackMult(GetSkillLevel(ActorValue::SNEAK), weapon ? (SInt8)weapon->GetWeaponType() : -1);
            if (1.0f < sneakMult && GetSkillLevel(ActorValue::SNEAK) == SkillLevel::MASTER)
                critical = true;
            if (IsPc())
            {
                char buffer[300];
                sprintf(buffer, "%s%d%s", sSuccessfulSneakAttackMain.uValue.str, (SInt32)sneakMult,
                    sSuccessfulSneakAttackEnd.uValue.str);
                Interface::ShowText(buffer, 0, 1, -1.0f);
            }
        }
        if (CombatController::GetShowVerboseMessages())
            Interface::PrintLine("%.20s attempts a Sneak Attack on %.20s. Detection: %d, %s", GetFullName(),
                target->GetFullName(), detection, detection > 0 ? "FAILURE" : "SUCCESS");
    }
    float damage = 0.0f;
    float fatigue = 0.0f;
    float animMult = 1.0f;
    UInt32 skill = 0x48;
    UInt32 animGroup = TESAnimGroup::GetType(GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    if (!weaponEntry && !arrow)
    {
        if (!IsNPC())
            damage = GetAttackDamage();
        else
        {
            CombatFormulas::CalcHandToHandDamage(GetActorValue((ActorValue::Index)ActorValue::HANDTOHAND), GetActorValue(ActorValue::LUCK), GetActorValue(ActorValue::STRENGTH), GetFatiguePercentage(),
                target->IsKnockedOut(), damage, fatigue);
            skill = 0x11;
            if (!IsCreature())
                animMult = useAnimMult ? GetPowerAttackBonus(GetActorValue(ActorValue::HANDTOHAND), animGroup) : 1.0f;
            if (!IsSneaking())
            {
                damage *= animMult;
                fatigue *= animMult;
            }
        }
    }
    else
    {
        if (arrow)
            skill = 0x1C;
        else
            skill = weapon->GetWeaponSkill();
        if (GetObjectReference()->GetFormType() != CREA_ID && !IsSneaking())
            animMult = useAnimMult ? GetPowerAttackBonus(GetActorValue((ActorValue::Index)skill), animGroup) : 1.0f;
        if (arrow)
            damage = arrow->GetArrowDamage();
        else
            damage = weaponEntry->GetModifiedAttackDamage(this, animMult);
    }
    damage *= sneakMult;
    fatigue *= sneakMult;
    SetAdvanceNumber(GetAdvanceNumber() + 1);
    SetSkillAdvanceDelayed((ActorValue::Index)skill);
    if (blocked && resist >= 1 && resist <= 99 && (weaponEntry || arrow))
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        damage *= 1.0f - resist / 100.0f;
#else
        damage *= 1.0 - resist / 100.0;
#endif
    float baseDamage = damage;
    if (weaponEntry && !arrow)
    {
        DamageEquipment(weaponEntry, CombatFormulas::CalcDamageToWeapon(((TESAttackDamageForm*)weapon)->GetAttackDamage()), false);
        Script::SetActionFlag(weapon, target->GetExtra(), 0x100);
        Script::SetActionFlag(weaponEntry->pContainerObj, target->GetExtra(), 0x100);
    }
    else if (arrow)
        Script::SetActionFlag(arrow->GetObjectReference(), target->GetExtra(), 0x100);
    Script::SetActionFlag(this, target->GetExtra(), 0x80);
    if (!arrow && target->GetActorValue(ActorValue::REFLECT_DAMAGE) > 0)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float reflectPercent = target->GetActorFloatValue(ActorValue::REFLECT_DAMAGE) / 100.0f;
#else
        float reflectPercent = target->GetActorFloatValue(ActorValue::REFLECT_DAMAGE) / 100.0;
#endif
        float reflected = reflectPercent * damage;
        if (reflected > 0.0f)
        {
            DoDamage(reflected, 0.0f, target);
            damage -= reflected;
            if (CombatController::GetShowVerboseMessages())
                Interface::PrintLine("%.20s reflected %.1f points of %s damage to %.20s!", GetFullName(), ActorValue::GetActorValueName(ActorValue::HEALTH),
                    target->GetFullName());
        }
    }
    float armor;
    if (critical)
        armor = 0.0f;
    else
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float rating = target->GetArmorRating() < 100.0f ? target->GetArmorRating() : 100.0f;
        armor = rating / 100.0f;
#else
        float rating = target->GetArmorRating() < 100.0 ? target->GetArmorRating() : 100.0f;
        armor = rating / 100.0;
#endif
    }
    if (fArmorRatingMax.uValue.f < armor)
        armor = fArmorRatingMax.uValue.f;
    float armorDamage = 0.0f < fatigue ? 0.0f : CombatFormulas::CalcDamageToArmor(damage, armor);
    damage *= 1.0f - armor;
    float blockMult = 0.0f;
    TESObjectREFR* attacker = arrow;
    if (!arrow)
        attacker = this;
    bool blocking = !target->IsParalyzed() && !critical ? target->GetBlocked() : false;
    bool handToHand = !target->pCurrentProcess->GetCurrentShield(1) && !target->pCurrentProcess->GetCurrentWeapon(1) && blocking;
    bool blockReported = false;
    if (blocking && CombatController::IsTargetWithinStrikeAngle(target, attacker, (float*)0))
    {
        bool weaponBlock = !target->pCurrentProcess->GetCurrentShield(1) && target->pCurrentProcess->GetCurrentWeapon(1);
        if (handToHand && (weapon || arrow))
            blockMult = 0.0f;
        else
            blockMult = CombatFormulas::CalcBlock(target->GetActorValue((ActorValue::Index)ActorValue::BLOCK), target->GetActorValue(ActorValue::LUCK), target->GetFatiguePercentage(),
                weaponBlock, handToHand);
        HandleBlockedAttack(damage, blockMult, target, arrow);
        if (blockMult > 0.0f)
            damage *= 1.0f - blockMult;
        SInt32 weaponType = weapon ? (SInt8)weapon->GetWeaponType() : -1;
        if (weaponBlock)
        {
            if (target->pCurrentProcess && target->pCurrentProcess->GetCurrentWeapon(1))
                ImpactMixer::PlayWeaponBlock(weaponType, (SInt8)((TESObjectWEAP*)target->pCurrentProcess->GetCurrentWeapon(1)->pContainerObj)->GetWeaponType(),
                    GetLocationOnReference(), target->GetLocationOnReference(), hit);
            else
                ImpactMixer::PlayWeaponBlock(weaponType, -1, GetLocationOnReference(), target->GetLocationOnReference(), blocked);
            blockReported = true;
        }
        else if (handToHand && target->GetSkillLevel(ActorValue::BLOCK) >= 2)
        {
            if (target->pCurrentProcess && target->pCurrentProcess->GetCurrentWeapon(1))
                ImpactMixer::PlayWeaponBlock(-1, (SInt8)((TESObjectWEAP*)target->pCurrentProcess->GetCurrentWeapon(1)->pContainerObj)->GetWeaponType(),
                    GetLocationOnReference(), target->GetLocationOnReference(), hit);
            else
                ImpactMixer::PlayWeaponBlock(-1, -1, GetLocationOnReference(), target->GetLocationOnReference(), hit);
            blockReported = true;
        }
        else if (target->pCurrentProcess && target->pCurrentProcess->GetCurrentShield(1) && target->pCurrentProcess->GetCurrentShield(1)->pContainerObj)
        {
            ImpactMixer::PlayHitSound(this, damage, blockMult, target, weapon ? (SInt8)weapon->GetWeaponType() : -1,
                -1, ((TESObjectARMO*)target->pCurrentProcess->GetCurrentShield(1)->pContainerObj)->GetArmorWeight(), 0, hit);
            blockReported = true;
        }
        if (!handToHand)
        {
            float absorbed = (1.0f - blockMult) * armorDamage;
            armorDamage -= absorbed;
            if (armorDamage < 0.0f)
                armorDamage = 0.0f;
            if (blockMult >= 1.0f)
                armorDamage = 0.0f;
        }
    }
    if (target->GetObjectReference()->GetFormType() != CREA_ID && armor != 0.0f && 0.0f < armorDamage)
    {
        ItemChange* armorEntry = target->GetRandomWornArmor();
        if (armorEntry)
        {
            if (!((TESObjectARMO*)armorEntry->pContainerObj)->FillsBipedSlot(BO_SHIELD, false)
                || (GetBlocked() && GetSkillLevel(ActorValue::BLOCK) < 2))
                target->DamageEquipment(armorEntry, armorDamage, false);
            if (!blockReported)
            {
                if (armorEntry->pContainerObj && armorEntry->pContainerObj->GetFormType() == ARMO_ID)
                    target->UseSkill(((TESObjectARMO*)armorEntry->pContainerObj)->GetArmorWeight() ? ActorValue::HEAVYARMOR : ActorValue::LIGHTARMOR, SA_HIT_BY_OPPONENT, 0.0f);
                ImpactMixer::PlayHitSound(this, damage, armorDamage, target, weapon ? (SInt8)weapon->GetWeaponType() : -1,
            ((TESObjectARMO*)armorEntry->pContainerObj)->GetArmorWeight(), -1, 0, hit);
            }
            delete armorEntry;
        }
        else if (!blockReported)
            ImpactMixer::PlayHitSound(this, damage, 0.0f, target, weapon ? (SInt8)weapon->GetWeaponType() : -1, -1, -1, 0, hit);
    }
    else if (!blockReported)
        ImpactMixer::PlayHitSound(this, damage, 0.0f, target, weapon ? (SInt8)weapon->GetWeaponType() : -1, -1, -1, 0, hit);
    ItemChange* entry = pCurrentProcess ? pCurrentProcess->GetCurrentWeapon(1) : 0;
    if ((weapon && entry) || arrow)
    {
        MagicItem* item;
        if (arrow)
            item = arrow->GetEnchantment();
        else
            item = weapon->GetFormEnchanting();
        if (!item)
        {
            if (arrow)
            {
                item = arrow->GetBowEnchantment();
                if (!item)
                    item = arrow->GetPoison();
            }
            else
                item = entry->GetPoison();
        }
        if (item)
        {
            if (hit)
            {
                if (!arrow && entry->GetItemCharge() < item->GetCost(this))
                    pCurrentProcess->RefreshMagicShaderEffects(this, 1, 0, 0);
            }
            else if (IsPc())
                pPlayer->PlayMagicFailureSound(MagicSystem::MagicSkillToSchool(item->GetAssociatedSkill()));
            else if (GetCombatController())
            {
                TESSound* sound = MagicSystem::GetMagicFailureSound(MagicSystem::MagicSkillToSchool(item->GetAssociatedSkill()));
                if (sound)
                    GetCombatController()->PlayMagicSound(sound->GetFormID(), 0);
            }
        }
    }
    if (damage > 0.0f || fatigue > 0.0f)
    {
        if (fatigue > 0.0f)
        {
            float ratio = damage / baseDamage;
            fatigue *= ratio;
        }
        if (CombatController::GetShowVerboseMessages())
        {
            if (damage > 0.0f)
                Interface::PrintLine("%.20s hits %.20s for %.1f/%.1f %s damage!", GetFullName(), target->GetFullName(),
                    damage, target->GetActorFloatValue(ActorValue::HEALTH), ActorValue::GetActorValueName(ActorValue::HEALTH));
            if (0.0f < fatigue)
                Interface::PrintLine("%.20s hits %.20s for %.1f/%.1f %s damage!", GetFullName(), target->GetFullName(),
                    fatigue, target->GetActorFloatValue(ActorValue::FATIGUE), ActorValue::GetActorValueName(ActorValue::FATIGUE));
        }
        if (IsPc() && arrow)
            HUDReticle::SetEnemyActor(target);
        bool wasAlive = !target->IsDead(false);
        bool killed = target->DoDamage(damage, fatigue, this);
        if (wasAlive && killed && !arrow && target->GetBaseActorValue(ActorValue::SPEED) > 0)
            DoWeaponKillForce(target, damage);
        if (!killed)
        {
            bool stagger;
            if (0.0f < fatigue && target->GetActorValue(ActorValue::FATIGUE) <= 0.0f)
                stagger = true;
            else
                stagger = CombatFormulas::CheckKnockdown(target->GetActorValue((ActorValue::Index)ActorValue::AGILITY), target->GetActorValue(ActorValue::LUCK), target->GetFatiguePercentage(),
                    (SInt32)baseDamage);
            UInt32 group = GetAnimation() ? TESAnimGroup::GetType(GetAnimation()->GetGroup(AGS_RIGHT_ARM)) : 0xFF;
            bool knockdown = arrow || group == 0x18;
            bool paralyze = arrow || group == 0x17;
            if (GetSkillLevel((ActorValue::Index)skill) >= 3 && target->GetBaseActorValue(ActorValue::SPEED) > 0)
            {
                SInt32 roll = Random() % 100;
                if (knockdown && roll < iPerkMarksmanKnockdownChance.uValue.i)
                    stagger = true;
                if (paralyze && GetSkillLevel((ActorValue::Index)skill) == 4 && roll < iPerkMarksmanParalyzeChance.uValue.i)
                {
                    stagger = false;
                    SpellItem* spell = MagicSystem::GetDefaultMarksmanParalyzeSpell();
                    if (spell)
                    {
                        MagicCaster* caster = target;
                        MagicItem* active = caster->GetCurrentSpell();
                        caster->SetCurrentSpell(spell);
                        caster->FindTargets(1.0f, 0, 0);
                        caster->SetCurrentSpell(active);
                    }
                }
                if (knockdown && stagger)
                {
                    float force = CombatFormulas::GetDeathForce(50.0f);
                    TESObjectREFR* source = arrow ? (TESObjectREFR*)arrow : this;
                    target->pCurrentProcess->KnockExplosion(target, source->GetLocationOnReference(), force);
                    stagger = false;
                }
            }
            float ratio = damage / target->GetActorValue(ActorValue::HEALTH);
            bool recoil = Actor::CheckAttackDisarm(target, (ActorValue::Index)skill);
            if (stagger || *fCombatSpeakHitThreshold.GetFloatPtr() < ratio
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                || Random() / 32767.0f <= *fCombatSpeakHitChance.GetFloatPtr())
#else
                || Random() / 32767.0 <= *fCombatSpeakHitChance.GetFloatPtr())
#endif
            {
                if (target == pPlayer)
                    pPlayer->CombatVocalization(this, 1, 1);
                else
                    target->CombatVocalization(this, 1, 1);
                if (stagger && !target->IsKnockedOut())
                {
                    if (CombatController::IsTargetWithinStrikeAngle(target, this, (float*)0))
                    {
                        recoil = true;
                        staggered = true;
                    }
                    if (CombatController::GetShowVerboseMessages())
                        Interface::PrintLine("%.20s is staggered down by %.20s's %.1f total point blow!", target->GetFullName(),
                            GetFullName(), baseDamage);
                }
            }
            if (recoil)
                target->Stagger();
        }
    }
    if (blockMult > 0.0f || (handToHand && target->GetSkillLevel(ActorValue::HANDTOHAND) >= 2))
    {
        bool held = arrow ? false : target->CheckBlockStagger();
        target->BlockHit(held);
        if (!held)
        {
            bool bResult = target->CheckBlockDisarm(this);
            if (!arrow || bResult)
                Recoil();
        }
        if (target == pPlayer)
            TriggerGethitEffect(true);
    }
    else
    {
        if (!arrow && blocking && handToHand && weapon && target->GetSkillLevel(ActorValue::BLOCK) >= 2
            && Random() % 100 <= iPerkHandToHandBlockRecoilChance.uValue.i)
            Recoil();
        if (!staggered)
        {
            NiPoint3 weaponPos = GetWeaponPosition();
            target->HitMe(this, damage, blockMult, *pCurrentProcess->GetWeaponLastPos(), weaponPos);
            if (target->GetActorValue(ActorValue::SPEED) > 0)
            {
                float force = CombatFormulas::GetKnockbackSpeed(target->GetActorValue((ActorValue::Index)ActorValue::AGILITY), target->GetActorValue(ActorValue::LUCK), target->GetFatiguePercentage(),
                    (SInt32)baseDamage);
                NiPoint3 dir = target->GetLocationOnReference() - GetLocationOnReference();
                if (*fKnockbackForceMax.GetFloatPtr() < force)
                    force = *fKnockbackForceMax.GetFloatPtr();
                dir.Unitize();
                NiPoint3 push = dir * force;
                bhkCharacterController* controller = target->GetCharController();
                if (controller)
                    controller->SetVelocityModifier(push, *fKnockbackTime.GetFloatPtr());
            }
        }
        if (target == pPlayer)
            TriggerGethitEffect(false);
    }
    if (target->pCurrentProcess && target->pCurrentProcess->ShouldCheckFlare(target->GetActiveEffectList(), MagicSystem::FLARE_WEAPON))
        g_processManager.FlareHitEffect(target, MagicSystem::FLARE_WEAPON);
    target->AttackedBy(this, 0);
}

// GLOBAL PC1.2.1 0x00B148DC XB1.2.1 ? PC1.2 0x00B148DC PC1.1 0x00AFD368 PC1.0 0x00AE3D68 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMinBloodDamage;

// GLOBAL PC1.2.1 0x00B148E4 XB1.2.1 ? PC1.2 0x00B148E4 PC1.1 0x00AFD3CC PC1.0 0x00AE3DCC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMaxHiPerfCombatCount;

// Havok ragdoll helpers. Names unknown.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0260 XB1.2.1 ? PC1.2 0x005E0050 PC1.1 0x005D1D10 PC1.0 0x005D1EA0 XB1.0 ?.
bool Actor::HasEditorLocation()
{
    if (pEditorLocForm != 0)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0CE0 XB1.2.1 ? PC1.2 0x005E0AD0 PC1.1 0x005D4500 PC1.0 0x005D4680 XB1.0 ?.
void Actor::EndMovement(Actor* actor)
{
    pCurrentProcess->Move(this, NiPoint3::ZERO);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F1910 XB1.2.1 0x82366578 PC1.2 0x005F1750 PC1.1 0x005E4D30 PC1.0 0x005E4E70 XB1.0 ?.
SInt32 Actor::GetBaseActorValue(ActorValue::Index aiWhich)
{
    return (SInt32)FloatFloor(GetBaseActorFloatValue(aiWhich));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E04E0 XB1.2.1 ? PC1.2 0x005E02D0 PC1.1 0x005D2270 PC1.0 0x005D2400 XB1.0 ?.
bool Actor::IsPc()
{
    return this == (Actor*)pPlayer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0660 XB1.2.1 0x8236BE80 PC1.2 0x005E0450 PC1.1 0x005D2450 PC1.0 0x005D25E0 XB1.0 ?.
float Actor::GetHeight()
{
    return (GetBoundMax().z - GetBoundMin().z) * GetScale();
}

// Sprays blood from a hit: while the damage left is above the minimum, blood decals and spray effects
// around the hit position, then blood decals on the ground under the actor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EC400 XB1.2.1 0x82373758 PC1.2 0x005EC240 PC1.1 0x005D8910 PC1.0 0x005D8A30 XB1.0 ?.
void Actor::CreateBlood(float afDamage, NiPoint3 aDamageSourcePoint, NiPoint3 aDamageTargetPoint, NiPoint3 aDirectionBias, Actor* apAttacker)
{
    if (!HasBlood())
        return;
    float fmindamage = (1.0f > fMinBloodDamage.uValue.f) ? 1.0f : fMinBloodDamage.uValue.f;
    if (!(afDamage > fmindamage))
        return;
    float flocaldamagemag = afDamage;
    while (flocaldamagemag > fmindamage)
    {
        NiPoint3 randomvector;
        randomvector.x = RandomFloat(-0.8f, 0.8f);
        randomvector.y = RandomFloat(-0.8f, 0.8f);
        randomvector.z = RandomFloat(-0.8f, 0.8f);
        NiPoint3 bloodvector;
        bloodvector = aDirectionBias + randomvector + (aDamageTargetPoint - aDamageSourcePoint) * 2.0f;
        bloodvector.Unitize();
        if (GetBloodDecalTexture() && *GetBloodDecalTexture())
            GetParentCell()->AddDecal(aDamageTargetPoint, bloodvector, GetBloodDecalTexture(), 0, -1, 0);
        if (GetBloodSprayModel() && *GetBloodSprayModel())
        {
            SInt32 quad = GetParentCell()->GetQuadForRef(this);
            NiAVObject* ptarget = GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
            BSTempEffectParticle* pparticle = new BSTempEffectParticle(GetParentCell(), 1.0f, (NiNode*)ptarget,
                GetBloodSprayModel(), bloodvector, aDamageTargetPoint, 1.0f, 1);
            g_processManager.AddTempEffect((BSTempEffect*)pparticle);
        }
        flocaldamagemag *= 0.25f;
    }
    SInt32 iindex = -1;
    NiNode* pparentnode = (NiNode*)Get3D();
    flocaldamagemag = afDamage;
    if (!pparentnode || !(fmindamage < flocaldamagemag))
        return;
    NiPoint3 bloodorigin = GetLocationOnReference();
    bloodorigin.x += 20.0f;
    bloodorigin.y += 20.0f;
    bloodorigin.z += 20.0f;
    while (flocaldamagemag > fmindamage)
    {
        NiPoint3 randomvector;
        randomvector.x = RandomFloat(-0.4f, 0.4f);
        randomvector.y = RandomFloat(0.8f);
        randomvector.z = RandomFloat(-0.4f, 0.4f);
        NiPoint3 havokhitspot = ((bloodorigin - aDamageTargetPoint) + randomvector * 10.0f) * 0.5f + aDamageTargetPoint;
        UInt8 csubtex = (UInt8)floor(RandomFloat(4.0f));
        NiPoint3 bloodvector = havokhitspot - aDamageSourcePoint;
        bloodvector.Unitize();
        bloodvector = aDirectionBias - bloodvector * 0.25f;
        bloodvector.Unitize();
        NiPoint3 bloodpos = havokhitspot - bloodvector * 32.0f;
        float frotation = RandomFloat(6.2831855f);
        if (GetBloodDecalTexture() && *GetBloodDecalTexture())
            GetParentCell()->AddDecal(bloodpos, bloodvector, GetBloodDecalTexture(), pparentnode, iindex, 0, frotation, csubtex);
        flocaldamagemag *= 0.25f;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0DC0 XB1.2.1 ? PC1.2 0x005E0BB0 PC1.1 0x005D4660 PC1.0 0x005D47E0 XB1.0 ?.
ACTOR_LIFE_STATE Actor::GetLifeState()
{
    return eLifeState;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E5640 XB1.2.1 0x8237A660 PC1.2 0x005E5490 PC1.1 0x005D9E20 PC1.0 0x005D9F40 XB1.0 ?.
bool Actor::IsAttacking()
{
    if (pCurrentProcess)
    {
        SInt32 eaction = pCurrentProcess->GetAnimAction();
        if (eaction < 2)
            return false;
        if (eaction <= 5)
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E5670 XB1.2.1 0x8237AA70 PC1.2 0x005E54C0 PC1.1 0x005D9E50 PC1.0 0x005D9F70 XB1.0 ?.
bool Actor::GetBlocked()
{
    bool blocked = pCurrentProcess && pCurrentProcess->GetAnimAction() == ANIM_ACTION_BLOCK;
    if (!blocked)
        return false;
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x005E14C0 XB1.2.1 ? PC1.2 0x005E1350 PC1.1 0x005D1AE0 PC1.0 0x005D1C70 XB1.0 ?.
void DebugString(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    MessageHandler::VSend(M_DEBUGSTRING, format, args);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EE760 XB1.2.1 0x82388420 PC1.2 0x005EE5A0 PC1.1 0x005E25E0 PC1.0 0x005E2700 XB1.0 ?.
void Actor::HitMe(Actor* apAttacker, float afDamage, float afBlocked, const NiPoint3& arStartPos, const NiPoint3& arStopPos)
{
    NiNode* root = (NiNode*)(NiAVObject*)m_spData3D;
    if (m_Extra.GetGhost())
        return;
    NiAVObject* pspine = BSUtilities::GetObjectByName(root, BlendHit::sHitStart.uValue.str);
    NiPoint3 from;
    NiPoint3 stopPos;
    NiNode* attackerNode = (NiNode*)apAttacker->Get3D();
    if (attackerNode)
    {
        from = attackerNode->m_kWorld * arStartPos;
        stopPos = attackerNode->m_kWorld * arStopPos;
    }
    NiPoint3 dir = stopPos - from;
    dir.Unitize();
    if (pspine)
    {
        if (afDamage > 100.0)
            afDamage = 100.0f;
        float frange = BlendHit::fHitForceMax.uValue.f - BlendHit::fHitForceMin.uValue.f;
        float fhitForce = BlendHit::fHitForceMin.uValue.f + frange * afDamage * 0.01f;
        float fblockForce = BlendHit::fBlockForceMin.uValue.f + (BlendHit::fBlockForceMax.uValue.f - BlendHit::fBlockForceMin.uValue.f) * afBlocked;
        if (afBlocked > 75.0f)
            fhitForce = 0.0f;
        if (fhitForce != 0.0f || fblockForce != 0.0f)
        {
            bool b3rd = true;
            if (IsPc())
                b3rd = pPlayer->b3rdPerson;
            if (!IsKnockedOut() && b3rd)
            {
                bool bquad = false;
                bhkCharacterController* pcon = GetCharController();
                if (pcon)
                    bquad = pcon->QQuadruped();
                bhkBlendController::DoHit(pspine, 0.0f, bquad);
            }
            if (fhitForce != 0.0f)
            {
                NiPoint3 hkHitForce = dir * fhitForce;
                if (iShowHitVector.uValue.i > 0)
                {
                    NiColorA arcl;
                    if (apAttacker == pPlayer)
                        arcl = NiColorA(0.0f, 0.0f, 1.0f, 1.0f);
                    else
                        arcl = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);
                    NiPoint3 point = hkHitForce * 0.1;
                    NiAVObject* parrow = BSTestObjects::CreateDirArrow(point, &arcl);
                    parrow->m_kLocal.m_Translate = stopPos;
                    NiVertexColorProperty* pvp = new NiVertexColorProperty;
                    pvp->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
                    pvp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
                    parrow->AttachProperty(pvp);
                    NiZBufferProperty* pzp = new NiZBufferProperty;
                    pzp->SetZBufferTest(false);
                    pzp->SetZBufferWrite(true);
                    parrow->AttachProperty(pzp);
                    tes->AddTempDebugObject(parrow, fHitVectorDelay.uValue.f);
                }
                if (b3rd)
                {
                    NiPoint3 havokhitspot = stopPos * 0.1428767293691635;
                    hkSphere hitSphere;
                    hitSphere.getPositionAndRadius()(0) = havokhitspot.x;
                    hitSphere.getPositionAndRadius()(1) = havokhitspot.y;
                    hitSphere.getPositionAndRadius()(2) = havokhitspot.z;
                    hitSphere.getPositionAndRadius()(3) = 30.0f;
                    NiAVObject* pspot;
                    bhkCollisionObject* pcol;
                    bhkRigidBody* pbody = bhkUtilFunctions::GetClosestBody((NiNode*)pspine, hitSphere, 0);
                    if ((pbody && (pcol = bhkCollisionObject::Getbhk((hkRigidBody*)pbody->phkObject)) != 0 && (pspot = pcol->GetSceneGraphObject()) != 0)
                        || (pspot = (NiAVObject*)BSUtilities::GetObjectByName(root, BlendHit::sHitSpot.uValue.str)) != 0)
                        DebugString("Hit At %s\r\n", pspot->m_pcName);
                    bhkForceController::TestForce(pspine, *(hkVector4*)&hkHitForce, pspot);
                }
            }
            if (fblockForce != 0.0f && b3rd)
            {
                dir.x += 1.0f;
                dir.y += 1.0f;
                dir.Unitize();
                NiPoint3 hkBlockForce = dir * fhitForce;
                bhkForceController::TestForce(pspine, *(hkVector4*)&hkBlockForce, GetActorBone(root, "Bip01 L Forearm"));
            }
        }
    }
    if (!HasBlood())
        return;
    float fdamagemag = afDamage;
    float fmindamage = fMinBloodDamage.uValue.f;
    if (fmindamage < 1.0)
        fmindamage = 1.0f;
    if (!(fmindamage < afDamage))
        return;
    if (!((!Main::bSceneIsComplex && CombatController::GetCombatantCount() <= iMaxHiPerfCombatCount.uValue.i) || IsPc() || apAttacker == pPlayer))
        return;
    if (!Get3D() || !apAttacker->Get3D())
        return;
    NiPoint3 bloodorigin = NiPoint3::UNIT_Z * (float)(GetHeight() * 0.5) + Get3D()->m_kWorld.m_Translate;
    NiPoint3 attackerCenter = NiPoint3::UNIT_Z * (float)(apAttacker->GetHeight() * 0.5)
        + apAttacker->Get3D()->m_kWorld.m_Translate;
    if (fmindamage < afDamage)
    {
        NiPoint3 bloodvector = (bloodorigin - attackerCenter) * 2.0;
        do
        {
            NiPoint3 randomvector;
            randomvector.x = RandomFloat(-0.8f, 0.8f);
            randomvector.y = RandomFloat(-0.8f, 0.8f);
            randomvector.z = RandomFloat(-0.8f, 0.8f);
            dir = bloodvector + randomvector;
            dir.Unitize();
            if (GetBloodDecalTexture() && *GetBloodDecalTexture())
                GetParentCell()->AddDecal(bloodorigin, dir, GetBloodDecalTexture(), 0, -1, 0);
            if (GetBloodSprayModel() && *GetBloodSprayModel())
            {
                SInt32 quad = GetParentCell()->GetQuadForRef(this);
                NiNode* pparentnode = GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
                BSTempEffectParticle* pparticle = new BSTempEffectParticle(GetParentCell(), 1.0f, pparentnode, GetBloodSprayModel(), dir,
                    bloodorigin + ((stopPos - bloodorigin) / 6.0f), 1.0f, 0);
                g_processManager.AddTempEffect((BSTempEffect*)pparticle);
            }
            fdamagemag *= 0.25;
        } while (fmindamage < fdamagemag);
    }
    SInt32 iindex = -1;
    BaseProcess* pprocess = apAttacker->pCurrentProcess;
    NiNode* pspot = (NiNode*)Get3D();
    fdamagemag = afDamage;
    if (pspot)
    {
        NiPoint3 bloodpos = GetLocationOnReference();
        bloodpos.x += 20.0;
        bloodpos.y += 20.0;
        bloodpos.z += 20.0;
        if (fmindamage < afDamage)
        {
            NiPoint3 localBloodvector = bloodpos - bloodorigin;
            do
            {
                NiPoint3 randomvector;
                randomvector.x = RandomFloat(-0.4f, 0.4f);
                randomvector.y = RandomFloat(0.8f);
                randomvector.z = RandomFloat(-0.4f, 0.4f);
                NiPoint3 point = (localBloodvector + randomvector * 10.0) * 0.5 + bloodorigin;
                float size = RandomFloat(4.0f);
                NiPoint3 normal = (attackerCenter - point) * 0.25;
                normal.Unitize();
                NiPoint3 start = point - normal * 32.0;
                float frotation = RandomFloat(6.2831855f);
                if (GetBloodDecalTexture() && *GetBloodDecalTexture())
                    GetParentCell()->AddDecal(start, normal, GetBloodDecalTexture(), pspot, iindex, 0, frotation,
                        (UInt8)(int)floor((double)size));
                fdamagemag *= 0.25;
            } while (fmindamage < fdamagemag);
        }
    }
    if (!GetBloodDecalTexture() || !*GetBloodDecalTexture())
        return;
    if (pprocess->IsCurrentWeaponBow())
        return;
    NiAVObject* weapon = pprocess->GetWeaponBone(apAttacker->GetBiped());
    if (!(fmindamage < afDamage) || !weapon)
        return;
    UInt8 size = (UInt8)(int)FloorF(RandomFloat(4.0f));
    float frotation = RandomFloat(6.2831855f);
    NiPoint3 mid;
    NiAVObject* first;
    NiAVObject* second;
    if (apAttacker == pPlayer)
    {
        NiAVObject* p1stweapon = ((BipedAnim*)pPlayer->GetBiped(true))->GetParentBone(BIPED_BONE_WEAPON);
        mid = (weapon->m_kWorld.m_Translate + ((stopPos - p1stweapon->m_kWorld.m_Translate) / 2.0f));
        first = weapon;
        second = p1stweapon;
        if (!pPlayer->b3rdPerson)
        {
            first = p1stweapon;
            second = weapon;
        }
    }
    else
    {
        mid = (weapon->m_kWorld.m_Translate + ((stopPos - weapon->m_kWorld.m_Translate) / 2.0f));
        first = weapon;
        second = 0;
    }
    apAttacker->GetParentCell()->AddDecal(mid, -dir, GetBloodDecalTexture(), first, iindex, (NiNode*)second, frotation, size);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0F30 XB1.2.1 0x8238B9D0 PC1.2 0x005E0D20 PC1.1 0x005D4DD0 PC1.0 0x005D4F50 XB1.0 ?.
CPP_INLINE bool Actor::IsSleeping()
{
    if (pCurrentProcess)
    {
        if (pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            return true;
        return false;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0F50 XB1.2.1 ? PC1.2 0x005E0D40 PC1.1 0x005D4E60 PC1.0 0x005D4FE0 XB1.0 ?.
TESCombatStyle* Actor::GetCombatStyle()
{
    TESActorBase* actorBase = GetActorBase(true);
    TESCombatStyle* pstyle = actorBase->GetCombatStyle();
    if (!pstyle)
        return TESCombatStyle::GetDefaultCombatStyle();
    return pstyle;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E8EB0 XB1.2.1 ? PC1.2 0x005E8D00 PC1.1 0x005D56D0 PC1.0 0x005D5820 XB1.0 ?.
bool Actor::GetGhost()
{
    return m_Extra.GetGhost();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E1360 XB1.2.1 ? PC1.2 0x005E1160 PC1.1 0x005D5C80 PC1.0 0x005D5DD0 XB1.0 ?.
void Actor::SetForceUpdateQuest(bool abvalue)
{
    bForceUpdateQuestTarget = abvalue;
}

namespace SkillLevel { Value GetSkillLevel(SInt32 value); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EA6B0 XB1.2.1 0x82365968 PC1.2 0x005EA4F0 PC1.1 0x005D6910 PC1.0 0x005D6A30 XB1.0 ?.
const char* Actor::GetClassFullName()
{
    if (!IsNPC())
        return 0;
    TESNPC* pNpc = (TESNPC*)GetObjectReference();
    TESFullName* fullName = pNpc ? pNpc->pCl : 0;
    if (!fullName || !fullName->GetFullNameLength())
        return 0;
    return fullName->GetFullName();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EA720 XB1.2.1 0x82365A48 PC1.2 0x005EA560 PC1.1 0x005D6980 PC1.0 0x005D6AA0 XB1.0 ?.
const char* Actor::GetRaceFullName()
{
    if (!IsNPC())
        return 0;
    TESNPC* pNpc = (TESNPC*)GetObjectReference();
    TESFullName* fullName = pNpc ? pNpc->GetFormRace() : 0;
    if (!fullName || !fullName->GetFullNameLength())
        return 0;
    return fullName->GetFullName();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EA790 XB1.2.1 ? PC1.2 0x005EA5D0 PC1.1 0x005D69F0 PC1.0 0x005D6B10 XB1.0 ?.
void Actor::SetEditorLocation()
{
    EditorLocCoord = data.Location;
    fEditorLocZRot = GetHeading();
    if (GetParentCell() && GetParentCell()->GetInterior())
        pEditorLocForm = GetParentCell();
    else
        this->pEditorLocForm = (TESForm*)GetWorldSpace();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E06C0 XB1.2.1 0x8236BF18 PC1.2 0x005E04B0 PC1.1 0x005D24A0 PC1.0 0x005D2630 XB1.0 ?.
bool Actor::IsPointDeepUnderwater(const NiPoint3& aPoint, TESObjectCELL* apCell, float afHeight)
{
    bool bdeepwater = false;
    if (apCell)
    {
        float fheight = GetHeight() * afHeight;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        double z = aPoint.z + fheight;
#else
        float z = aPoint.z + fheight;
#endif
        if (z < apCell->GetWaterHeight())
            bdeepwater = true;
    }
    return bdeepwater;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2510 XB1.2.1 ? PC1.2 0x005E2370 PC1.1 0x005D73A0 PC1.0 0x005D74C0 XB1.0 ?.
SInt32 Actor::DifficultyLevelCheckModHealth(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    return (SInt32)FloatFloor((float)aiValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E40C0 XB1.2.1 0x82370DC0 PC1.2 0x005E3F20 PC1.1 0x005D2F50 PC1.0 0x005D30E0 XB1.0 ?.
float Actor::GetEyeLevel()
{
    if (!GetActorType())
        return (GetBoundMax().z - GetBoundMin().z) * 0.75f;
    float height = pPlayer->GetEyeHeight();
    return GetScale() * height;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F4FD0 XB1.2.1 0x8237AD80 PC1.2 0x005F4E10 PC1.1 0x005E92A0 PC1.0 0x005E9390 XB1.0 ?.
void Actor::Stagger()
{
    Animation* panim = TESObjectREFR::GetAnimation();
    if (panim && pCurrentProcess && !GetSitSleepState())
    {
        UInt16 group = GetAnimGroup(ANIM_GROUP_STAGGER, 0, 0);
        if (TESAnimGroup::GetType(group) == 0x1F)
        {
            panim->PlayGroup(group, ACTION_START, -1);
            SetAnimAction(ANIM_ACTION_STAGGER, panim->GetCurrentSequence(AGS_LOWER_BODY));
            StartAnimOn1stPerson(group, ACTION_START);
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EF930 XB1.2.1 0x823893D0 PC1.2 0x005EF770 PC1.1 0x005E35C0 PC1.0 0x005E3720 XB1.0 ?.
void Actor::StopCurrentDialogue()
{
    BaseProcess* pproc = pCurrentProcess;
    if (pproc && pproc->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE))
    {
        pproc->StopSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        pproc->SetGreetingFlag(0);
        pPlayer->ResetPlayerGreetFlag();
    }
    ResetFaceData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E6C60 XB1.2.1 0x8238A440 PC1.2 0x005E6AB0 PC1.1 0x005D4A20 PC1.0 0x005D4BA0 XB1.0 ?.
bool Actor::IsActoraGuard()
{
    if (!IsNPC())
        return false;
    TESNPC* npc = IsNPC() ? (TESNPC*)GetObjectReference() : 0;
    if (!npc || !npc->pCl)
        return false;
    npc = IsNPC() ? (TESNPC*)GetObjectReference() : 0;
    return (npc ? npc->pCl : 0)->IsGuard();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0F00 XB1.2.1 0x8238B978 PC1.2 0x005E0CF0 PC1.1 0x005D4DA0 PC1.0 0x005D4F20 XB1.0 ?.
SInt32 Actor::GetItemCountinContainer(TESBoundObject* apObject)
{
    SInt32 count = 0;
    TESContainer* pCont = HasContainer();
    if (pCont)
    {
        InventoryChanges* pchange = InventoryChanges::GetInventoryChanges(this, pCont);
        if (pchange)
            count = pchange->GetObjectCount(apObject);
    }
    return count;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E1030 XB1.2.1 0x8238CE30 PC1.2 0x005E0E20 PC1.1 0x005D4F30 PC1.0 0x005D50B0 XB1.0 ?.
bool Actor::ParentIsHorse()
{
    Actor* phorse = GetHorse();
    if (phorse && pCurrentProcess)
    {
        switch ((SInt32)pCurrentProcess->GetSitSleepState())
        {
        case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
            if (!phorse->pCurrentProcess || phorse->pCurrentProcess->GetAnimAction() != ANIM_ACTION_WAIT_FOR_SPECIAL_IDLE || !phorse->GetAnimation()->SpecialIdlePlaying())
                break;
        case SIT_SLEEP_IS_SITTING:
        case SIT_SLEEP_WANT_TO_STAND:
            return true;
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F8300 XB1.2.1 0x8238D998 PC1.2 0x005F8140 PC1.1 0x005EC5E0 PC1.0 0x005EC6D0 XB1.0 ?.
void Actor::AdjustArrowsInQuiver(BipedAnim* apBiped, NiNode* apQuiverBone)
{
    if (!pCurrentProcess)
        return;
    ItemChange* pammo = pCurrentProcess->GetCurrentAmmo(true);
    if (!pammo)
        return;
    TESBoundObject* pType = pammo->pContainerObj;
    SInt32 n = GetItemCountinContainer(pType);
    if (!pCurrentProcess->GetQuiverBone(apBiped))
        return;
    NiAVObject* pquiver = apQuiverBone;
    if (!pquiver)
        pquiver = pCurrentProcess->GetQuiverBone(apBiped);
    NiAVObject* pArrow = pquiver->GetObjectByName("Arrow:0");
    if (pArrow)
        pArrow->SetBit(false, NiAVObject::APP_CULLED_MASK);
    for (SInt32 i = 1; i < iMaxArrowsInQuiver.Int(); i++)
    {
        BSStringT<char> arrowName;
        arrowName.SPrintF("Arrow%d", i);
        NiAVObject* pchild = pquiver->GetObjectByName(arrowName.m_data);
        if (pchild)
            pchild->SetBit(i >= n, NiAVObject::APP_CULLED_MASK);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F8460 XB1.2.1 0x8238DB18 PC1.2 0x005F82A0 PC1.1 0x005EC730 PC1.0 0x005EC820 XB1.0 ?.
void Actor::StopAttack()
{
    if (!pCurrentProcess)
        return;
    SInt32 ibipedCount = pCurrentProcess->GetAnimAction();
    if (ibipedCount < 2 || ibipedCount > 5)
        return;
    if (this == pPlayer)
    {
        pPlayer->GetAnimation(true)->ClearGroup(AGS_RIGHT_ARM, 0.0f);
        pPlayer->GetAnimation(false)->ClearGroup(AGS_RIGHT_ARM, 0.0f);
        pPlayer->GetAnimation(true)->ClearGroup(AGS_LEFT_ARM, 0.0f);
        pPlayer->GetAnimation(false)->ClearGroup(AGS_LEFT_ARM, 0.0f);
    }
    else
    {
        GetAnimation()->ClearGroup(AGS_RIGHT_ARM, 0.0f);
        GetAnimation()->ClearGroup(AGS_LEFT_ARM, 0.0f);
    }
    pCurrentProcess->SetAnimAction(ANIM_ACTION_NONE, 0);
    if (pCurrentProcess->IsCurrentWeaponBow())
    {
        BipedAnim* pbiped;
        if (this == pPlayer)
            pbiped = pPlayer->GetBiped(false);
        else
            pbiped = GetBiped();
        SInt32 passes = 1;
        if (this == pPlayer)
            passes = 2;
        do
        {
            if (this == pPlayer && passes == 1)
                pbiped = pPlayer->GetBiped(true);
            NiNode* parrow = pCurrentProcess->GetArrowBone(pbiped);
            if (parrow)
                parrow->m_kChildren.RemoveAll();
            if (this != pPlayer || passes == 2)
                AdjustArrowsInQuiver(pbiped, 0);
        } while (--passes);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E8A90 XB1.2.1 0x82390590 PC1.2 0x005E88E0 PC1.1 0x005DC880 PC1.0 0x005DC9A0 XB1.0 ?.
bool Actor::IsInCombatantFaction()
{
    TESActorBase* pactorbase = GetActorBase(true);
    if (pactorbase && !pactorbase->listFactions.m_pkNext && !pactorbase->listFactions.m_item)
    {
        pactorbase = GetActorBase(false);
    }
    return pactorbase->IsInCombatantFaction();
}

// GLOBAL PC1.2.1 0x00B37390 XB1.2.1 ? PC1.2 0x00B37390 PC1.1 0x00AF6FA8 PC1.0 0x00ADE0D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fActorLuckSkillMult;

// GLOBAL PC1.2.1 0x00B37388 XB1.2.1 ? PC1.2 0x00B37388 PC1.1 0x00AF6FB0 PC1.0 0x00ADE0E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActorLuckSkillBase;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0430 XB1.2.1 0x8236B6E0 PC1.2 0x005E0220 PC1.1 0x005D2120 PC1.0 0x005D22B0 XB1.0 ?.
float Actor::GetLuckModifiedSkillValue(ActorValue::Index aiWhich)
{
    TESActorBase* luckBase = GetActorBase(false);
    TESActorBase* skillBase = GetActorBase(false);
    return GamePlayFormulas::GetLuckModifiedSkill(skillBase->GetActorValue((ActorValue::Index)aiWhich), luckBase->GetActorValue(ActorValue::LUCK));
}

// GLOBAL PC1.2.1 0x00B36E50 XB1.2.1 ? PC1.2 0x00B36E50 PC1.1 0x00AF664C PC1.0 0x00ADD7D4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandDamageSkillBase;

// GLOBAL PC1.2.1 0x00B36E58 XB1.2.1 ? PC1.2 0x00B36E58 PC1.1 0x00AF63D0 PC1.0 0x00ADD558 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandDamageSkillMult;

// GLOBAL PC1.2.1 0x00B36E60 XB1.2.1 ? PC1.2 0x00B36E60 PC1.1 0x00AF61FC PC1.0 0x00ADD384 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandDamageStrengthBase;

// GLOBAL PC1.2.1 0x00B36E68 XB1.2.1 ? PC1.2 0x00B36E68 PC1.1 0x00AF6498 PC1.0 0x00ADD620 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandDamageStrengthMult;

// GLOBAL PC1.2.1 0x00B36E70 XB1.2.1 ? PC1.2 0x00B36E70 PC1.1 0x00AF6154 PC1.0 0x00ADD2DC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandHealthMin;

// GLOBAL PC1.2.1 0x00B36E78 XB1.2.1 ? PC1.2 0x00B36E78 PC1.1 0x00AF6088 PC1.0 0x00ADD210 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandHealthMax;

// GLOBAL PC1.2.1 0x00B36E80 XB1.2.1 ? PC1.2 0x00B36E80 PC1.1 0x00AF6508 PC1.0 0x00ADD690 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandFatigueDamageMult;

// GLOBAL PC1.2.1 0x00B36E88 XB1.2.1 ? PC1.2 0x00B36E88 PC1.1 0x00AF621C PC1.0 0x00ADD3A4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandFatigueDamageBase;

// Ends the current package and restores the one saved in the package extra data.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EAE70 XB1.2.1 0x82367978 PC1.2 0x005EACB0 PC1.1 0x005D7BE0 PC1.0 0x005D7D00 XB1.0 ?.
void Actor::EndInterruptPackage()
{
    if (!pCurrentProcess)
        return;
    EndDialogue();
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (pCurrentProcess->GetRunOncePackage() && ((TESPackage*)pCurrentProcess->GetRunOncePackage())->GetPackType() == 0x16 && !GetSitSleepState())
    {
        if (GetHorse())
            GetHorse()->SetRider(0);
        SetHorse(0);
    }
    pCurrentProcess->SetRunOncePackage(0);
    if (ppack && ppack->IsInterruptPackage())
    {
        RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
        if (m_Extra.GetPackageExtra())
        {
            pCurrentProcess->pCurrentPackage = this->m_Extra.GetPackageExtra();
            AddChangeFlagsForPackage(pCurrentProcess->pCurrentPackage);
            pCurrentProcess->iCurrentProcedureIndex = m_Extra.GetPackageExtraIndex();
            GetCurrentAIProcess()->SetTarget(m_Extra.GetPackageExtraTarget());
            if (ppack->GetPackType() == 0x11 && !pDataHandler->GetClearingData())
            {
                m_Extra.RemoveTrespassPackage();
                static_cast<TrespassPackage*>(ppack)->iNumberActors = 0;
                pDataHandler->EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 10000.0f, GetLocationOnReference(), 10000.0f,
                    LowProcess::LockDoorsatLocation, (intptr_t)this);
            }
            if (pCurrentProcess->GetSavedAquireObject())
            {
                pCurrentProcess->SetAquireObject(pCurrentProcess->GetSavedAquireObject());
                pCurrentProcess->SetSavedAquireObject(0);
            }
            SetActionComplete(m_Extra.GetPackageExtraComplete());
            GetCurrentAIProcess()->SetTargetActivated(m_Extra.GetPackageExtraActivate());
            m_Extra.RemovePackageExtra();
        }
        else
        {
            pCurrentProcess->pCurrentPackage = 0;
            pCurrentProcess->iCurrentProcedureIndex = 0;
            SetActionComplete(0);
            pCurrentProcess->SetTargetActivated(0);
            pCurrentProcess->SetTarget(0);
            if (!pDataHandler->GetClearingData())
                pCurrentProcess->CheckforNewPackage(this, false);
        }
        if (ppack->GetIsCreated())
        {
            if (pSaveLoadGame->GetLoading())
                pSaveLoadGame->DeleteForm(ppack);
            else
                delete ppack;
        }
    }
    if (pCurrentProcess)
        pCurrentProcess->EndMoveMessage(this);
    if (!pDataHandler->GetClearingData() && !GetHorse() && pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
        InitiateGetUpPackage();
}

// Whether a position is unusable for this actor: not finite, outside the interior bound,
// under the landscape or rejected by the character controller.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EB150 XB1.2.1 0x82368200 PC1.2 0x005EAF90 PC1.1 0x005D80E0 PC1.0 0x005D8200 XB1.0 ?.
bool Actor::IsInvalidPosition(const NiPoint3& aPoint, bool abCheckInsideObjects)
{
    TESObjectCELL* pcell = GetParentCell();
    if (!pcell || (pcell->cCellState != 6 && pcell->cCellState != 5))
        return false;
    bool bretval = false;
    bhkCharacterController* pcon;
    if (!_finite(aPoint.x) || !_finite(aPoint.y) || !_finite(aPoint.z)
        || _isnan(aPoint.x) || _isnan(aPoint.y) || _isnan(aPoint.z))
        bretval = true;
    else if (GetParentCell()->GetInterior())
    {
        NiNode* pstatic3D = pcell->QuadNodeChild(0, TESObjectCELL::QNC_STATIC);
        if (pstatic3D)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            NiBound kBound = pstatic3D->GetWorldBound();
            NiPoint3 kCenter = kBound.m_kCenter;
            if (kCenter != NiPoint3::ZERO)
            {
                NiPoint3 diff;
                diff.x = kCenter.x - aPoint.x;
                diff.y = kCenter.y - aPoint.y;
                diff.z = kCenter.z - aPoint.z;
                if (diff.Length() > kBound.m_fRadius)
                    bretval = true;
            }
#else
            NiPoint3 kCenter;
            NiBound bound = pstatic3D->GetWorldBound();
            kCenter = bound.m_kCenter;
            if (kCenter != NiPoint3::ZERO)
            {
                kCenter.x = bound.m_kCenter.x - aPoint.x;
                kCenter.y = bound.m_kCenter.y - aPoint.y;
                kCenter.z = bound.m_kCenter.z - aPoint.z;
                if (kCenter.Length() > bound.m_fRadius)
                    bretval = true;
            }
#endif
        }
    }
    else
    {
        float fHeight = 0.0f;
        if (tes->GetLandHeight(aPoint, fHeight))
        {
            if (aPoint.z < (fHeight - 10.0f))
                bretval = true;
        }
    }
    if (!bretval && abCheckInsideObjects && !pSaveLoadGame->GetSaveGameLoading())
    {
        pcon = GetCharController();
        if (pcon && !((UInt8)(pcon->iFlags >> 11) & 1))
        {
            if (!pcon->CheckGoodPos(aPoint, 0, 0, 1) || pcon->CheckPenetration())
                bretval = true;
        }
    }
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EB370 XB1.2.1 0x82368478 PC1.2 0x005EB1B0 PC1.1 0x005DEC00 PC1.0 0x005DED20 XB1.0 ?.
void Actor::HandleInvalidPosition()
{
    if (!CanMove())
        return;
    if (!IsInvalidPosition(GetLocationOnReference(), true))
        return;
    TESObjectCELL* pcell = GetParentCell();
    if (!pcell)
        return;
    NiPoint3 loc = GetaPointOnThePathGrid(GetLocationOnReference(), pcell, 0, 0, 0);
    SetPosition(loc);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E07D0 XB1.2.1 0x82370C18 PC1.2 0x005E05C0 PC1.1 0x005D2E20 PC1.0 0x005D2FB0 XB1.0 ?.
void Actor::DrainFatigue(float afAmount)
{
    if (!(afAmount >= 0.0f) && HasRagDoll())
    {
        float fcurrentFatigue = GetActorFloatValue(ActorValue::FATIGUE);
        if (!(fcurrentFatigue <= 0.0f))
        {
            float ffatigueMod = afAmount;
            if (ffatigueMod + fcurrentFatigue < 0.0f)
                ffatigueMod = -fcurrentFatigue;
            GameModActorValue(ActorValue::FATIGUE, ffatigueMod, 0);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F3C30 XB1.2.1 0x82376BA0 PC1.2 0x005F3A70 PC1.1 0x005E7880 PC1.0 0x005E7970 XB1.0 ?.
bool Actor::CheckBlockStagger()
{
    if (pCurrentProcess->GetCurrentWeapon(1) || pCurrentProcess->GetCurrentShield(1))
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 read the actor base's skill
        if (SkillLevel::GetSkillLevel((SInt32)FloatFloor((float)GetActorBase(false)->GetActorValue(ActorValue::BLOCK))) < 3)
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 read the actor base's skill
        if (SkillLevel::GetSkillLevel((SInt32)FloatFloor((float)GetActorBase(false)->GetActorValue(ActorValue::BLOCK))) < 3)
#else
        if (SkillLevel::GetSkillLevel(GetBaseActorValue(ActorValue::BLOCK)) < 3)
#endif
#endif
            return false;
        if (!pCurrentProcess->GetCurrentShield(1))
            return false;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 read the actor base's skill
    else if (SkillLevel::GetSkillLevel((SInt32)FloatFloor((float)GetActorBase(false)->GetActorValue(ActorValue::HANDTOHAND))) < 3)
#else
    else if (SkillLevel::GetSkillLevel(GetBaseActorValue(ActorValue::HANDTOHAND)) < 3)
#endif
        return false;
    return Random() % 100 <= iPerkBlockStaggerChance.uValue.i ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F7900 XB1.2.1 0x82387C88 PC1.2 0x005F7740 PC1.1 0x005EBD80 PC1.0 0x005EBE70 XB1.0 ?.
bool Actor::ShouldRotateToTrack(TESObjectREFR* pRef)
{
    if (this == (Actor*)pPlayer)
        return false;
    if (!pRef)
        pRef = pCurrentProcess->GetCurrentHeadTrackTarget();
    if (GetSitSleepState())
        return false;
    bool blinesight = !pCurrentProcess->GetCurrentHeadTrackTarget() || pCurrentProcess->GetCurrentHeadTrackTarget() == this;
    if (blinesight)
        return false;
    if (GetAnimation()->SpecialIdleDonePlaying())
        return false;
    if (!pCurrentProcess->GetCurrentMovementComplete())
        return false;
    if (IsInCombat(true))
        return false;
    if (TESAnimGroup::IsAttackAction(GetAnimation()->GetGroup(AGS_RIGHT_ARM)))
        return false;
    if (pPlayer->IsSneaking() && pRef == pPlayer)
    {
        bool bTrack = 1;
        int idetectionLevel = GetDetectionLevelAgainstActor(0, (Actor*)pPlayer, bTrack, pPlayer->IsPlayerCharacterInCombat(0), 0, 0);
        if (idetectionLevel <= 0)
            return false;
    }
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (ppack)
    {
        switch ((SInt8)ppack->GetPackType())
        {
        case PTYPE_USEITEMAT:
        case PTYPE_DIALOGUE:
            return false;
        case PTYPE_ESCORT:
        case PTYPE_TRAVEL:
            if (GetCurrentAIProcess() && (pCurrentProcess->GetMoveMode() & 0xF))
                return false;
        }
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B36AC0 XB1.2.1 ? PC1.2 0x00B36AC0 PC1.1 0x00AF5D70 PC1.0 0x00ADCF18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistance;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F7A80 XB1.2.1 0x82388068 PC1.2 0x005F78C0 PC1.1 0x005EBEF0 PC1.0 0x005EBFE0 XB1.0 ?.
bool Actor::CanHeadTrack(TESObjectREFR* pRef, bool abCheckLineOfSight)
{
    if (this == pRef || pRef->GetDisabled() || !pRef->Get3D() || pRef->IsProjectile())
        return false;
    if (pRef->IsActor() && ParentIsHorse() && GetHorse() == pRef)
        return false;
    NiPoint3 delta;
    delta.x = pRef->data.Location.x - data.Location.x;
    delta.y = pRef->data.Location.y - data.Location.y;
    delta.z = pRef->data.Location.z - data.Location.z;
    float distance = delta.Unitize();
    float fmaxDist;
    if (pRef == pCurrentProcess->GetCurrentHeadTrackTarget())
        fmaxDist = *fAIMaxHeadTrackDistance.GetFloatPtr() * 1.25f;
    else
        fmaxDist = *fAIMaxHeadTrackDistance.GetFloatPtr() * 0.75f;
    if (distance > fmaxDist)
        return false;
    if (distance < 100.0f && pRef != (Actor*)pPlayer && pRef != (Actor*)pCurrentProcess->GetLastHeadTrackTarget())
        return false;
    float angleToRef = PathHigh::GetZAngleFromVector(delta);
    float deltaAngle = angleToRef - data.Angle.z;
    if (deltaAngle > 3.1415927410125732f)
        deltaAngle -= 6.2831854820251465f;
    if (deltaAngle < -3.1415927410125732f)
        deltaAngle += 6.2831854820251465f;
    float fmaxAngle;
    if (pRef == pCurrentProcess->GetCurrentHeadTrackTarget())
        fmaxAngle = 2.1991148f;
    else
        fmaxAngle = 1.5707964f;
    if (fabs(deltaAngle) > fmaxAngle)
        return false;
    if (pRef->IsActor())
    {
        if (!IsPc() && pRef != (Actor*)pPlayer && GetSitSleepState() && ((Actor*)pRef)->GetSitSleepState())
            return false;
        if (abCheckLineOfSight)
        {
            abCheckLineOfSight = true;
            bool bincombat;
            if (pRef == (Actor*)pPlayer)
                bincombat = pPlayer->IsPlayerCharacterInCombat(false);
            else
                bincombat = ((Actor*)pRef)->IsInCombat(true);
            int idetectionLevel = GetDetectionLevelAgainstActor(0, (Actor*)pRef, abCheckLineOfSight, bincombat, false, 0);
            if (idetectionLevel <= 0)
                return false;
            if (pRef == (Actor*)pPlayer && !abCheckLineOfSight)
                return false;
        }
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E6CD0 XB1.2.1 0x8238A4B0 PC1.2 0x005E6B20 PC1.1 0x005D4A90 PC1.0 0x005D4C10 XB1.0 ?.
bool Actor::IsFleeing(bool abFleePack)
{
    TESPackage* ppack;
    TESPackage* pbasepack;
    if (GetCurrentAIProcess() && (ppack = pCurrentProcess->GetPackageThatIsRunning()) != 0 && ppack->GetPackType() == 0x10)
    {
        if (pPlayer == this)
        {
            if (pPlayer->pCurrentProcess->pCurrentPackage && pPlayer->pCurrentProcess->pCurrentPackage->GetIsCreated())
                delete pPlayer->pCurrentProcess->pCurrentPackage;
            pPlayer->pCurrentProcess->pCurrentPackage = 0;
            return false;
        }
        return true;
    }
    if (GetCurrentAIProcess() && !abFleePack && (pbasepack = pCurrentProcess->pCurrentPackage) != 0)
    {
        UInt8 type = pbasepack->GetPackType();
        if (type == 0x10 || type == 0xA)
            return true;
        if (type == 0xD && pCurrentProcess->GetProcedureIndexPackingRunning() == 1)
            return true;
    }
    return false;
}

extern TESForm* pLockpick;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F01B0 XB1.2.1 0x8238BB30 PC1.2 0x005EFFF0 PC1.1 0x005E3F00 PC1.0 0x005E4060 XB1.0 ?.
void Actor::ForceIdleAnimation()
{
    if (GetSitSleepState())
        return;
    Animation* panim = GetAnimation();
    if (panim)
    {
        panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
        panim->PlayGroup(GetAnimGroup(ANIM_GROUP_IDLE, 0, 0), ACTION_NORMAL, -1);
        SetAnimAction(ANIM_ACTION_NONE, 0);
    }
    if (this == pPlayer)
    {
        panim = pPlayer->GetAnimation(pPlayer->Is3rdPerson());
        if (panim)
        {
            panim->PlayGroup(GetAnimGroup(ANIM_GROUP_IDLE, 0, 0), ACTION_NORMAL, -1);
            panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F80D0 XB1.2.1 0x8238CBD0 PC1.2 0x005F7F10 PC1.1 0x005E4060 PC1.0 0x005E41C0 XB1.0 ?.
void Actor::InitiateClearMountPositionPackage()
{
    if ((SInt32)pCurrentProcess->GetProcessLevel() >= PROCESS_TYPE_MIDDLE_LOW)
        return;
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_CLEAR_MOUNT_POSITION);
    ppack->SetMustComplete(true);
    ppack->CalculateProcedureType();
    PutCreatedPackage(ppack, 1, 1);
    pCurrentProcess->SetHorseClearTimer();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E96E0 XB1.2.1 0x82392B60 PC1.2 0x005E9530 PC1.1 0x005D5860 PC1.0 0x005D59B0 XB1.0 ?.
const char* Actor::GetPickUpSoundName(TESBoundObject* apobjREFR, bool abPickUp, bool abUse)
{
#ifdef VIBLIVION_OBSE
    if (!apobjREFR || OBSEHooks::PickUpSoundSuppressed())
        return 0;
#else
    if (!apobjREFR)
        return 0;
#endif
    UInt32 eformType = apobjREFR->GetFormType();
    if (appMain->GetAudioManager())
    {
    if (apobjREFR == pLockpick)
        return abPickUp == 1 ? "ITMLockpickUp" : "ITMLockpickDown";
    if (TESContainer::IsGold(apobjREFR))
        return abPickUp == 1 ? "ITMGoldUp" : "ITMGoldDown";
    switch (eformType)
    {
    case 0x22:
        return abPickUp == 1 ? "ITMAmmoUp" : "ITMAmmoDown";
    case 0x14:
        if (!((TESObjectARMO*)apobjREFR)->GetArmorWeight())
            return abPickUp == 1 ? "ITMArmorLightUp" : "ITMArmorLightDown";
        if (((TESObjectARMO*)apobjREFR)->GetArmorWeight() == true)
            return abPickUp == 1 ? "ITMArmorHeavyUp" : "ITMArmorHeavyDown";
        break;
    case 0x19:
        if (!abUse)
            return abPickUp == 1 ? "ITMIngredientUp" : "ITMIngredientDown";
        return "NPCHumanChew";
    case 0x16:
        return abPickUp == 1 ? "ITMClothingUp" : "ITMClothingDown";
    case 0x28:
        if (!abUse)
            return abPickUp == 1 ? "ITMPotionUp" : "ITMPotionDown";
        return "NPCHumanSwallow";
    case 0x15:
        if (((TESObjectBOOK*)apobjREFR)->GetScroll())
            return abPickUp == 1 ? "ITMScrollUp" : "ITMScrollDown";
        return abPickUp == 1 ? "ITMBookUp" : "ITMBookDown";
    case 0x13:
        return abPickUp == 1 ? "ITMApparatusUp" : "ITMApparatusDown";
    case 0x27:
        return abPickUp == 1 ? "ITMKeyUp" : "ITMKeyDown";
    case 0x21:
    {
        UInt8 weaponType = ((TESObjectWEAP*)apobjREFR)->GetWeaponType();
        if (weaponType == 0 || weaponType == 1)
            return abPickUp == 1 ? "ITMWeaponBladeUp" : "ITMWeaponBladeDown";
        if (weaponType == 2 || weaponType == 3)
            return abPickUp == 1 ? "ITMWeaponBluntUp" : "ITMWeaponBluntDown";
        if (weaponType == 4)
            return abPickUp == 1 ? "ITMWeaponStaffUp" : "ITMWeaponStaffDown";
        if (weaponType == 5)
            return abPickUp == 1 ? "ITMWeaponBowUp" : "ITMWeaponBowDown";
        break;
    }
    case 0x26:
        return abPickUp == 1 ? "ITMSoulGemUp" : "ITMSoulGemDown";
    }
    return abPickUp == 1 ? "ITMGenericUp" : "ITMGenericDown";
    }
    return abPickUp == 1 ? "ITMGenericUp" : "ITMGenericDown";
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E99C0 XB1.2.1 0x82392F50 PC1.2 0x005E9810 PC1.1 0x005D5B50 PC1.0 0x005D5CA0 XB1.0 ?.
void Actor::PlayPickUpSound(TESBoundObject* apobjREFR, bool abPickUp, bool abUse)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (!apobjREFR)
#else
    if (!apobjREFR || Interface::GetTopMenuID() == 0x3EF)
#endif
        return;
    AudioManager* soundManager = appMain->GetAudioManager();
    const char* soundname = GetPickUpSoundName(apobjREFR, abPickUp, abUse);
    TESGameSoundHandle* sound;
    if (this == pPlayer)
    {
        sound = soundManager->GetSoundHandleByEditorName(soundname, 0x121, false);
        if (!sound)
            return;
        if (!sound->IsPlaying())
            sound->Play(false);
    }
    else
        sound = PlaySoundByEditorName(soundname, 0, 0x102, true);
    if (sound)
    {
        sound->~TESGameSoundHandle();
        operator delete(sound);
    }
}

extern SettingT<GameSettingCollection> sCantUnequipGeneric;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F2530 XB1.2.1 0x823705C0 PC1.2 0x005F2370 PC1.1 0x005E5EB0 PC1.0 0x005E5FF0 XB1.0 ?.
void Actor::RestoreHealth(float afSecondsElapsed)
{
    float Modifiers = 0.0f;
    if (IsPc())
        Modifiers = pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::HEALTH);
    else
    {
        BaseProcess* proc = pCurrentProcess;
        if (proc)
            Modifiers = proc->GetMagicModifier(ActorValue::HEALTH);
    }
    float MaxHealth = GetBaseActorValue(ActorValue::HEALTH) + Modifiers;
    if (GetActorFloatValue(ActorValue::HEALTH) < MaxHealth)
    {
        float HealthRegen = MaxHealth - GetActorFloatValue(ActorValue::HEALTH);
        if (HealthRegen > 0.0f)
            GameModActorValue(ActorValue::HEALTH, HealthRegen, 0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F2720 XB1.2.1 0x82370A08 PC1.2 0x005F2560 PC1.1 0x005E61E0 PC1.0 0x005E6320 XB1.0 ?.
void Actor::RestoreFatigue(float afSecondsElapsed)
{
    float Modifiers = 0.0f;
    if (IsPc())
        Modifiers = pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::FATIGUE);
    else
    {
        BaseProcess* proc = pCurrentProcess;
        if (proc)
            Modifiers = proc->GetMagicModifier(ActorValue::FATIGUE);
    }
    float current = FloatFloor(GetActorFloatValue(ActorValue::FATIGUE));
    if (GetBaseActorValue(ActorValue::FATIGUE) + Modifiers > current)
    {
        float FatigueRegen = GamePlayFormulas::CalcFatigueReturn(GetActorValue(ActorValue::ENDURANCE)) * afSecondsElapsed;
        if (FatigueRegen > 0.0f)
            GameModActorValue(ActorValue::FATIGUE, FatigueRegen, 0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F2E70 XB1.2.1 0x82372878 PC1.2 0x005F2CB0 PC1.1 0x005DFEF0 PC1.0 0x005E0010 XB1.0 ?.
bool Actor::UnEquipObject(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool abFromMenus, bool abForceUnequip, bool abEquipCalling)
{
    bool bflag = false;
    if (apExtra && apExtra->GetLeveledCreature() && !IsDead(false))
    {
        if (this == pPlayer)
            Interface::ShowText(sCantUnequipGeneric.uValue.str, 0, 1, -1.0f);
        return false;
    }
    bool ableft = false;
    if (apExtra && apExtra->GetWorn(true))
        ableft = true;
    if (!apObject)
        return false;
    switch (apObject->GetFormType())
    {
    case ARMO_ID:
        ResetArmorRating();
    case CLOT_ID:
        MagicTarget::Dispel(apObject, true);
        if (this == pPlayer)
        {
            if (Interface::GetMenuMode() && !pPlayer->IsSleepingorResting())
                pPlayer->MagicTarget::UpdateTarget(0.0f);
            pPlayer->RemoveQueuedEnchantment(apObject, apExtra);
            PlayPickUpSound(apObject, 0, 0);
        }
        bflag = RemoveWornItem(apObject, aiNumber, apExtra, ableft, abForceUnequip);
        break;
    case WEAP_ID:
        if (GetHorse() && GetSitSleepState())
        {
            if (this == pPlayer)
                Interface::ShowText(sCantUnequipGeneric.uValue.str, 0, 1, -1.0f);
            return false;
        }
        SetHavokWeapon(0);
        bflag = RemoveWornItem(apObject, aiNumber, apExtra, ableft, abForceUnequip);
        if (pCurrentProcess)
            pCurrentProcess->SetWeaponDrawn(0);
        if (this == pPlayer)
            PlayPickUpSound(apObject, 0, 0);
        break;
    case LIGH_ID:
    {
        SInt32 ftime = ((TESObjectLIGH*)apObject)->data.time;
        if (apExtra && (float)ftime == apExtra->GetTimeLeft())
            apExtra->RemoveTimeLeft();
        TESSound*psound = pDataHandler->GetSound("ITMTorchHeldUnequip");
        if (psound)
        {
            TESGameSoundHandle* pHandle = 0;
            if (this == pPlayer && Interface::GetMenuMode())
            {
                if (pCurrentProcess->GetCurrentTorch(false))
                    pHandle = PlaySoundA(psound->GetFormID(), 0, 0x101, 1);
            }
            else
                pHandle = PlaySoundA(psound->GetFormID(), 0, 0x102, 1);
            if (pHandle)
                delete pHandle;
        }
    }
    case AMMO_ID:
        bflag = RemoveWornItem(apObject, aiNumber, apExtra, ableft, abForceUnequip);
        if (this == pPlayer)
            PlayPickUpSound(apObject, 0, 0);
        break;
    }
    if (!abEquipCalling)
        CheckShieldTorch(0, 0);
    return bflag;
}

// Searches the children of a node for a property.

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 IsPerPixelLightingShaderU(BSShaderProperty* p) { return (SInt32)p->GetShaderPropertyType() >= 5 && (SInt32)p->GetShaderPropertyType() <= 10; }

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E9E70 XB1.2.1 0x82394D48 PC1.2 0x005E9CC0 PC1.1 0x005DDF50 PC1.0 0x005DE070 XB1.0 ?.
void Actor::DoDeathStuff()
{
    if (bEssentialTakeNoDamage.uValue.b)
    {
        TESActorBase* ptactorbase = GetActorBase(false);
        if (ptactorbase->GetEssential())
            return;
    }
    if (!bSetOnDeath)
    {
        this->bSetOnDeath = 1;
        if (bMurderAlarm && pMyKiller && pMyKiller->IsNPC())
        {
            Actor* pactor = this;
            TESForm* pownerform = GetOwner();
            if (IsCreature() || pownerform)
            {
                if (pownerform)
                {
                    if (pownerform->GetFormType() == NPC__ID)
                        pactor = g_processManager.GetActorRefInHigh((TESNPC*)pownerform);
                    else if (pownerform->GetFormType() == FACT_ID)
                        pactor = g_processManager.GetActorRefInHigh((TESFaction*)pownerform);
                }
                Script::SetActionFlag(this->pMyKiller, &m_Extra, 0x20);
                if (pactor && this->pMyKiller)
                    this->pMyKiller->TrespassAlarm(this, pactor, -1);
                this->bMurderAlarm = 0;
            }
            else
                MurderAlarm(this->pMyKiller);
        }
        if (this->pMyKiller == pPlayer)
        {
            TESActorBase* ptactorbase = GetActorBase(true);
            if (ptactorbase)
            {
                if (ptactorbase->listFactions.IsEmpty())
                    ptactorbase = GetActorBase(false);
                if (ptactorbase)
                    ptactorbase->SetPCFactionFlags(PC_FACTIONFLAG_MURDER);
            }
        }
        Script::SetActionFlag(this->pMyKiller, &this->m_Extra, 0x10);
        if (GetCurrentAIProcess())
        {
            pCurrentProcess->SetGreetingTimer(FLT_MAX);
            pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL, 0, 0x7F);
        }
        SetLifeState(ACTOR_LIFE_STATE_DEAD);
        return;
    }
    SetLifeState(ACTOR_LIFE_STATE_DEAD);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EA050 XB1.2.1 0x823951B0 PC1.2 0x005E9EA0 PC1.1 0x005DE1B0 PC1.0 0x005DE2D0 XB1.0 ?.
bool Actor::GetShouldAttackActor(Actor* apActor)
{
    bool bcombat = apActor->IsInCombat(true);
    SInt32 iUnk = 0;
    SInt32 idispcombat = GetDisposition(apActor);
    bool bcrime = false;
    if (bcombat && apActor->GetCombatController())
    {
        Actor* ptargetact = 0;
        if (!Main::GetSceneIsComplex())
        {
        iUnk = apActor->GetCombatController()->GetHighestDispositionToTargets(this, ptargetact);
        if (ptargetact)
        {
            BSSimpleList<SpectatorEvent*>* ptemp = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, ptargetact);
            BSSimpleList<SpectatorEvent*>* peventlist = ptemp;
            if (ptemp)
            {
                for (; ptemp; ptemp = ptemp->m_pkNext)
                {
                    if (!ptemp->GetItem())
                        break;
                    SpectatorEventActor* pspect = ptemp->GetItem()->IsActorInEvent(ptargetact, 0);
                    if (pspect && pspect->bBadGuy)
                    {
                        bcrime = true;
                        break;
                    }
                }
                peventlist->RemoveAll();
            }
            delete peventlist;
        }
        }
    }
    SInt32 inumber = AiFormulas::WantsEngageCombat(idispcombat, iUnk, GetActorValue(ActorValue::AGGRESSION), GetDistanceFromReference(apActor, false),
        bcombat, IsCreature(), bcrime, GetActorValue(ActorValue::RESPONSIBILITY));
    if (inumber > 0)
        return true;
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F8000 XB1.2.1 0x8238CAF8 PC1.2 0x005F7E40 PC1.1 0x005E3FA0 PC1.0 0x005E4100 XB1.0 ?.
void Actor::InitiateDoNothingPackage()
{
    if ((SInt32)pCurrentProcess->GetProcessLevel() >= PROCESS_TYPE_MIDDLE_LOW)
        return;
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_DO_NOTHING);
    ppack->SetMustComplete(true);
    ppack->CalculateProcedureType();
    PutCreatedPackage(ppack, 1, 1);
    if (IsHorse())
        m_Extra.RemovePackageStartLocation();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F4F00 XB1.2.1 0x8237AC58 PC1.2 0x005F4D40 PC1.1 0x005E91E0 PC1.0 0x005E92D0 XB1.0 ?.
void Actor::Recoil()
{
    if (pCurrentProcess && pCurrentProcess->GetAnimAction() == ANIM_ACTION_STAGGER)
        return;
    Animation* animData = TESObjectREFR::GetAnimation();
    if (!animData || !pCurrentProcess || GetSitSleepState())
        return;
    UInt16 groupID = GetAnimGroup(ANIM_GROUP_RECOIL, 0, 0);
    if (TESAnimGroup::GetType(groupID) == 0x1E)
    {
        animData->PlayGroup(groupID, ACTION_START, -1);
        SetAnimAction(ANIM_ACTION_RECOIL, animData->GetCurrentSequence(AGS_RIGHT_ARM));
        StartAnimOn1stPerson(groupID, ACTION_START);
        return;
    }
    animData->ClearGroup(AGS_RIGHT_ARM, 0.0f);
    if (this == pPlayer)
    {
        Animation* firstPerson = pPlayer->GetAnimation(true);
        firstPerson->ClearGroup(AGS_RIGHT_ARM, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F0310 XB1.2.1 0x82390050 PC1.2 0x005F0150 PC1.1 0x005DC5D0 PC1.0 0x005DC6F0 XB1.0 ?.
bool Actor::CheckShouldSaveHavokData(UInt32 aiFlags)
{
    if (!m_spData3D)
        return false;
    if (aiFlags & 0x40)
    {
        if (eLifeState == ACTOR_LIFE_STATE_DYING || eLifeState == ACTOR_LIFE_STATE_DEAD || eLifeState == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
            return true;
        if (eLifeState == ACTOR_LIFE_STATE_REANIMATE)
        {
            BSSimpleList<ActiveEffect*>* plist = ((MagicTarget*)this)->GetActiveEffectList();
            while (plist && (plist->m_pkNext || plist->m_item))
            {
                ActiveEffect* pItem = plist->m_item;
                ReanimateEffect* peffect = dynamic_cast<ReanimateEffect*>(pItem);
                if (peffect && peffect->GetState() < 0x1E)
                    return true;
                plist = plist->m_pkNext;
            }
        }
    }
    BaseProcess* pProcess = pCurrentProcess;
    if (pProcess)
    {
        if (pProcess->GetKnockState() == KNOCK_STATE_EXPLODE)
            return true;
        if (pCurrentProcess->GetKnockState() == KNOCK_STATE_OUT)
            return true;
        if (pCurrentProcess->GetKnockState() == KNOCK_STATE_EXPLODE_LEAD_IN)
            return true;
        if (pCurrentProcess->GetKnockState() == KNOCK_STATE_OUT_LEAD_IN)
            return true;
        if (pCurrentProcess->GetKnockState() == KNOCK_STATE_QUEUED)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E13D0 XB1.2.1 0x823953B8 PC1.2 0x005E11D0 PC1.1 0x005D5E30 PC1.0 0x005D5F80 XB1.0 ?.
void Actor::ReloadTargets(bool abReload)
{
    if (GetHorse() && GetHorse()->GetAnimation())
        GetHorse()->GetAnimation()->ReloadTargets(abReload);
    if (this == pPlayer)
    {
        if (pPlayer->GetAnimation(true))
            pPlayer->GetAnimation(true)->ReloadTargets(abReload);
        if (pPlayer->GetAnimation(false))
            pPlayer->GetAnimation(false)->ReloadTargets(abReload);
    }
    else if (GetAnimation())
        GetAnimation()->ReloadTargets(abReload);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EA1A0 XB1.2.1 0x823954D0 PC1.2 0x005E9FF0 PC1.1 0x005DE300 PC1.0 0x005DE420 XB1.0 ?.
void Actor::InitLightingPropertyPtr(NiAVObject* apObject)
{
    if (!pCurrentProcess || !apObject)
        return;
    NiNode* pparent = apObject->IsNode();
    if (!pparent)
        return;
    NiNode* pbest = (NiNode*)BSUtilities::GetObjectByName(apObject, "SkinAttachment");
    if (!pbest)
    {
        for (UInt32 I = 0; I < pparent->GetArrayCount() && !pbest; I++)
        {
            NiAVObject* pchild = pparent->GetAt(I);
            if (pchild)
            {
                const char* pname = pchild->m_pcName;
                if (pname && _strnicmp(pname, "BIP", 3))
                    pbest = pchild->IsNode();
            }
        }
        if (!pbest)
            pbest = pparent;
    }
    pCurrentProcess->SetLightingShaderProperty((BSShaderPPLightingProperty*)FindPerPixelLighting(pbest));
}

// Next free collision group.

// Returns the editor package, or the package extra if it is interrupted.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E2DD0 XB1.2.1 ? PC1.2 0x005E2C30 PC1.1 0x005D1E70 PC1.0 0x005D2000 XB1.0 ?.
TESPackage* Actor::GetCurrentEditorPackage()
{
    TESPackage* ppack = 0;
    if (pCurrentProcess)
    {
        ppack = pCurrentProcess->pCurrentPackage;
        if (!ppack || ppack->IsInterruptPackage())
            ppack = m_Extra.GetPackageExtra();
    }
    return ppack;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0380 XB1.2.1 ? PC1.2 0x005E0170 PC1.1 0x005D1EA0 PC1.0 0x005D2030 XB1.0 ?.
TESPackage* Actor::GetCurrentPackage()
{
    if (pCurrentProcess)
        return pCurrentProcess->GetPackageThatIsRunning();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E03A0 XB1.2.1 0x82367880 PC1.2 0x005E0190 PC1.1 0x005D1EC0 PC1.0 0x005D2050 XB1.0 ?.
TESPackage* Actor::GetPackageSetAsPcurrent()
{
    if (pCurrentProcess)
        return pCurrentProcess->pCurrentPackage;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E04C0 XB1.2.1 ? PC1.2 0x005E02B0 PC1.1 0x005D21A0 PC1.0 0x005D2330 XB1.0 ?.
bool Actor::IsVampire()
{
    return GetActorValue(ActorValue::VAMPIRISM) > 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E05F0 XB1.2.1 ? PC1.2 0x005E03E0 PC1.1 0x005D23E0 PC1.0 0x005D2570 XB1.0 ?.
void Actor::ClearMoveMode(UInt16 asMovementFlags)
{
    if (pCurrentProcess)
        // BaseProcess::Unk_B1
        pCurrentProcess->SetMoveMode(asMovementFlags, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0610 XB1.2.1 ? PC1.2 0x005E0400 PC1.1 0x005D2400 PC1.0 0x005D2590 XB1.0 ?.
void Actor::SetMoveMode(UInt16 asMovementFlags)
{
    if (pCurrentProcess)
        // BaseProcess::Unk_B1
        pCurrentProcess->SetMoveMode(asMovementFlags, 1);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6BA0 XB1.2.1 0x82389D28 PC1.2 0x005E69F0 PC1.1 0x005D4950 PC1.0 0x005D4AD0 XB1.0 ?.
bool Actor::IsAlarmed()
{
    TESPackage* pbasepack = pCurrentProcess->pCurrentPackage;
    if (pbasepack && pbasepack->GetPackType() == 0xF)
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EFF30 XB1.2.1 0x8238A5D0 PC1.2 0x005EFD70 PC1.1 0x005DADC0 PC1.0 0x005DAEE0 XB1.0 ?.
void Actor::RemoveFleeTarget(Actor* apActor)
{
    TESPackage* pbasepack = GetCurrentPackage();
    if (pbasepack && pbasepack->GetPackType() == 0x10)
    {
        FleePackage* ppack = (FleePackage*)GetCurrentPackage();
        if (ppack && !ppack->IsFleeListEmpty())
        {
            ppack->RemovePursingActor(apActor);
            if (ppack->IsFleeListEmpty())
            {
                if (IsInCombat(true))
                    StopCombat(0);
                else
                    Actor::EndInterruptPackage();
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6D70 XB1.2.1 ? PC1.2 0x005E6BC0 PC1.1 0x005D4B30 PC1.0 0x005D4CB0 XB1.0 ?.
void Actor::SetWantWeaponDrawn(bool abTF)
{
    BaseProcess* pproc = pCurrentProcess;
    if (pproc)
        pproc->SetWantWeaponDrawn(abTF);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0E80 XB1.2.1 ? PC1.2 0x005E0C70 PC1.1 0x005D4BB0 PC1.0 0x005D4D30 XB1.0 ?.
bool Actor::IsContinuingPackageforPC()
{
    if (pCurrentProcess)
        return pCurrentProcess->ContinuingPackageforPC();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0EE0 XB1.2.1 ? PC1.2 0x005E0CD0 PC1.1 0x005D4D80 PC1.0 0x005D4F00 XB1.0 ?.
ANIMATION_ACTION Actor::GetAnimAction()
{
    if (pCurrentProcess)
        return pCurrentProcess->GetAnimAction();
    return ANIM_ACTION_NONE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E14A0 XB1.2.1 ? PC1.2 0x005E12A0 PC1.1 0x005D5F00 PC1.0 0x005D6050 XB1.0 ?.
Actor* Actor::GetCommandingActor()
{
    if (pCurrentProcess)
        // BaseProcess::GetCreatureSoul
        return pCurrentProcess->GetCommandingActor();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F0410 XB1.2.1 0x823901E0 PC1.2 0x005F0250 PC1.1 0x005DC6C0 PC1.0 0x005DC7E0 XB1.0 ?.
void Actor::GetOffHorseQuick()
{
    Animation* phorseAnim;
    Animation* priderAnim;
    Creature* phorse = 0;
    Actor* prider;
    if (GetHorse())
    {
        phorse = (Creature*)GetHorse();
        prider = this;
    }
    else
    {
        if (!GetRider())
            return;
        if (IsCreature())
            phorse = (Creature*)this;
        prider = GetRider();
    }
    if (!phorse || !prider)
        return;
    BaseProcess* phorseProcess = phorse->pCurrentProcess;
    phorseAnim = phorse->GetAnimation();
    priderAnim = prider->GetAnimation();
    if (this == pPlayer)
        priderAnim = pPlayer->GetAnimation(false);
    phorse->SetRider(0);
    if (phorse->GetCurrentAIProcess())
        phorse->pCurrentProcess->pCurrentPackage = 0;
    if (phorse->pCurrentProcess)
        phorse->pCurrentProcess->SetMoveMode(0xF, false);
    prider->SetHorse(0);
    if (phorseProcess)
        phorseProcess->SetSitSleepState(phorse, SIT_SLEEP_NORMAL, 0, 0x7F);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: no null check
    prider->GetCurrentAIProcess()->SetSitSleepState(prider, SIT_SLEEP_NORMAL, 0, 0x7F);
#else
    if (prider->GetCurrentAIProcess())
        prider->GetCurrentAIProcess()->SetSitSleepState(prider, SIT_SLEEP_NORMAL, 0, 0x7F);
#endif
    if (priderAnim)
        priderAnim->ClearDelta();
    if (phorseAnim)
        phorseAnim->ClearDelta();
    phorse->ReloadTargets(false);
    NiNode* pav;
    bhkCharacterController* pcon;
    if (prider == pPlayer)
    {
        pPlayer->ClearSitHeadingDelta();
        pav = (NiNode*)(NiAVObject*)phorse->m_spData3D;
        pcon = phorse->GetCharController();
    }
    else
    {
        pav = (NiNode*)(NiAVObject*)prider->m_spData3D;
        pcon = prider->GetCharController();
    }
    UInt32 uiGroup = bhkCollisionFilter::GetNewSystemGroup();
    if (pcon)
        pcon->SetCollisionGroup(uiGroup);
    bhkWorld::SetGroup(pav, uiGroup, true, false);
    prider->SetChaseBip(false);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F0750 XB1.2.1 0x82392060 PC1.2 0x005F0590 PC1.1 0x005DD170 PC1.0 0x005DD290 XB1.0 ?.
bool Actor::CheckSummonedActor()
{
    bool bsummoned = false;
    if (!GetCurrentAIProcess() || !GetCurrentAIProcess()->GetCommandingActor())
        return false;
    Actor* pcommander = pCurrentProcess->GetCommandingActor();
    BSSimpleList<ActiveEffect*>* plist = pcommander->GetActiveEffectList();
    if (plist)
    {
        do
        {
            if (plist->IsEmpty())
                break;
            ActiveEffect* peffect = plist->m_item;
            if (peffect && peffect->GetEffectItem()->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
            {
                SummonCreatureEffect* psummonEffect = dynamic_cast<SummonCreatureEffect*>(peffect);
                Actor* psummonedActor = psummonEffect ? psummonEffect->GetSummonedCreature() : 0;
                if (psummonedActor == this)
                {
                    psummonEffect->pSummonedCreature = 0;
                    peffect->Dispel(true);
                    bsummoned = true;
                }
            }
            plist = plist->m_pkNext;
        } while (plist);
    }
    return bsummoned;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E02D0 XB1.2.1 ? PC1.2 0x005E00C0 PC1.1 0x005D1DD0 PC1.0 0x005D1F60 XB1.0 ?.
float Actor::DifficultyLevelCheckModHealth(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    return afValue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E13A0 XB1.2.1 ? PC1.2 0x005E11A0 PC1.1 0x005D5E00 PC1.0 0x005D5F50 XB1.0 ?.
bool Actor::QDoubleGravity()
{
    return pCurrentProcess ? (pCurrentProcess->GetMoveMode() & 0xA01) == 0x201 : false;
}

// Reference found by Actor::EvaluateReferenceforHorseMarker.
// GLOBAL PC1.2.1 0x00B3B778 XB1.2.1 0x82AF15D0 PC1.2 0x00B3B778 PC1.1 0x00AFD304 PC1.0 0x00AE3D04 XB1.0 ?. Name src: OR PDB
TESObjectREFR* pCurrentHorseMarker;

// Debug toggles set by console commands.
// GLOBAL PC1.2.1 0x00B3B77C XB1.2.1 0x82AF15D4 PC1.2 0x00B3B77C PC1.1 0x00AFD308 PC1.0 0x00AE3D08 XB1.0 ?. Name src: OR PDB
bool Actor::bAllPointsVisible;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2E20 XB1.2.1 0x82367EA0 PC1.2 0x005E2C80 PC1.1 0x005D7E80 PC1.0 0x005D7FA0 XB1.0 ?.
NiPoint3 Actor::GetaPointOnThePathGrid(NiPoint3 apCurrentPoint, TESObjectCELL* apCell, bool abSetZ, bool absameZ, bool abCheckPickToPoint)
{
    if (apCell)
    {
        if (apCell->GetPathGrid())
        {
            bool bFound = false;
            TESPathGridPoint* ppoint = AStarGrid::GetLowestCostLoadedPoint(apCurrentPoint, this, abCheckPickToPoint, 0);
            if (ppoint)
            {
                BSSimpleList<TESPathGridPoint*>* pconlist = ppoint->GetConnections();
                if (pconlist && !pconlist->IsEmpty())
                {
                    TESPathGridPoint* pgridpoint = pconlist->m_item;
                    if (pgridpoint && (!absameZ || fabs((float)(pgridpoint->GetCoord().z - (double)GetLocationOnReference().z)) < 80.0f))
                    {
                        NiPoint3 pointB = pgridpoint->GetCoord();
                        const NiPoint3* pCoord = &ppoint->GetCoord();
                        NiPoint3 dest2 = pointB - *pCoord;
                        float fTimeDelta = dest2.Unitize();
                        float fDestDist = (float)(Random() % 1000 / 1000.0f * fTimeDelta);
                        if (fDestDist > fTimeDelta)
                            apCurrentPoint = pointB;
                        else
                            apCurrentPoint = dest2 * fDestDist + ppoint->GetCoord();
                        bFound = true;
                    }
                }
                else if (!absameZ || ppoint->GetCoord().z == GetLocationOnReference().z)
                    apCurrentPoint = ppoint->GetCoord();
            }
            if (!bFound)
                apCurrentPoint = GetLocationOnReference();
        }
        else if (!apCell->GetInterior())
        {
            float fheight;
            tes->GetLandHeight(apCurrentPoint, fheight);
            fheight = fheight + 32.0f;
            if (abSetZ || apCurrentPoint.z < fheight)
                apCurrentPoint.z = fheight;
        }
    }
    return apCurrentPoint;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E3320 XB1.2.1 0x8236B848 PC1.2 0x005E3180 PC1.1 0x005D2240 PC1.0 0x005D23D0 XB1.0 ?.
TESClass* Actor::GetClass()
{
    if (IsNPC())
    {
        TESNPC* pNpc = (TESNPC*)GetObjectReference();
        if (pNpc)
            return pNpc->pCl;
    }
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6FE0 XB1.2.1 0x8238BAC8 PC1.2 0x005E6E30 PC1.1 0x005D4E30 PC1.0 0x005D4FB0 XB1.0 ?.
bool Actor::IsSurfacing()
{
    bool bretval = false;
    if (pCurrentProcess)
    {
        TESPackage* ppack = pCurrentProcess->GetPackageThatIsRunning();
        if (ppack && ppack->GetPackType() == 0x1C)
            bretval = true;
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00602050 XB1.2.1 0x8238CF28 PC1.2 0x00601E90 PC1.1 0x005F3470 PC1.0 0x005F3560 XB1.0 ?.
void Actor::PlaceActorOnHorse(Creature* apHorse)
{
    if (!apHorse)
        return;
    NiAVObject* prider3D = (NiAVObject*)apHorse->m_spData3D;
    NiNode* pHorseNode = (NiNode*)prider3D;
    NiAVObject* pav = m_spData3D;
    Animation* phorseAnim = apHorse->GetAnimation();
    Animation* priderAnim = GetAnimation();
    if (this == pPlayer)
    {
        pav = pPlayer->Get3D(false);
        priderAnim = pPlayer->GetAnimation(false);
    }
    if (!pHorseNode || !pav)
        return;
    NiAVObject* pparent = pHorseNode->GetObjectByName("ActorParent");
    if (!pparent)
    {
        Warning("Missing 'ActorParent' node for horse '%s'.",
            TESModel::GetModel(apHorse->GetObjectReference()));
        return;
    }
    pparent->SetScale(1.0f / GetScale());
    pCurrentProcess->SetMoveMode(0x400, false);
    SetChaseBip(true);
    if (pCurrentProcess)
        pCurrentProcess->SetMoveMode(0x30, false);
    SetHeading(0.0f);
    pav->SetRotate(GetOrientation());
    priderAnim->ClearDelta();
    priderAnim->ClearGroup(AGS_LOWER_BODY, 0.0f);
    priderAnim->cSkipNextBlend = 1;
    NiNode* pParentNode = (NiNode*)pparent->IsNode();
    pParentNode->AttachChild(pav, true);
    phorseAnim->SetTime(priderAnim->GetTime());
    apHorse->ReloadTargets(true);
    pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_IS_SITTING, 0, 0x7F);
    UInt32 uiGroup;
    NiAVObject*p3d;
    bhkCharacterController* pcon;
    if (this == pPlayer)
    {
        pParentNode->AttachChild(pPlayer->Get3D(true), true);
        uiGroup = pPlayer->GetCollisionFilter().GetGroup();
        p3d = (NiNode*)apHorse->Get3D();
        pcon = apHorse->GetCharController();
    }
    else
    {
        uiGroup = apHorse->GetCollisionFilter().GetGroup();
        p3d = (NiNode*)Get3D();
        pcon = GetCharController();
    }
    if (pcon && p3d)
    {
        pcon->SetCollisionGroup(uiGroup);
        bhkWorld::SetGroup(p3d, uiGroup, true, false);
    }
    phorseAnim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
    phorseAnim->cSkipNextBlend = 1;
    if (!pSaveLoadGame->GetLoading())
        apHorse->PickAnimations(1.0f, 1.0f);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool Actor_CanCastSpell(Actor* apActor, SpellItem* apSpell)
{
    MagicItem* pItem = apSpell;
    if (pItem->GetSpellType() == MagicSystem::ABILITY || pItem->GetSpellType() == MagicSystem::DISEASE)
        return false;
    MagicCaster* pCaster = apActor;
    return pCaster->CheckCast((MagicItem*)pItem, 0, 0, false);
}

// Spells the actor can cast, hostile or not.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E8ED0 XB1.2.1 0x82390E80 PC1.2 0x005E8D20 PC1.1 0x005DC9E0 PC1.0 0x005DCB00 XB1.0 ?.
BSSimpleList<SpellItem*>* Actor::FindSpells(bool abIsHostile)
{
    BSSimpleList<SpellItem*>* pallSpells = new BSSimpleList<SpellItem*>;
    TESActorBase* pBase = GetActorBase(false);
    BSSimpleList<SpellItem*>* pspells = &pBase->spellList;
    while (pspells && pspells->m_item)
    {
        pallSpells->AddHead(pspells->m_item);
        pspells = pspells->m_pkNext;
    }
    if (IsNPC())
    {
        TESRace* pRace = GetRace();
        BSSimpleList<SpellItem*>* pracespells = &pRace->spellList;
        while (pracespells && pracespells->m_item)
        {
            pallSpells->AddHead(pracespells->m_item);
            pracespells = pracespells->m_pkNext;
        }
    }
    pBase = GetActorBase(false);
    BSSimpleList<TESLevSpell*>* pleveledSpells = &pBase->leveledSpellList;
    while (pleveledSpells && !pleveledSpells->IsEmpty())
    {
        TESLevSpell* pleveledSpell = pleveledSpells->m_item;
        if (pleveledSpell)
        {
            BSSimpleList<SpellItem*>* ptemplevel = pleveledSpell->GetLeveledSpells(this);
            BSSimpleList<SpellItem*>* pspellList = ptemplevel;
            if (ptemplevel)
            {
                while (pspellList && !pspellList->IsEmpty())
                {
                    SpellItem* pspell = pspellList->m_item;
                    if (pspell && Actor_CanCastSpell(this, pspell))
                        pallSpells->AddHead(pspell);
                    pspellList = pspellList->m_pkNext;
                }
                ptemplevel->RemoveAll();
                delete ptemplevel;
            }
        }
        pleveledSpells = pleveledSpells->m_pkNext;
    }
    BSSimpleList<SpellItem*>* pAlltemp = new BSSimpleList<SpellItem*>;
    for (BSSimpleList<SpellItem*>* pTemp = pallSpells; pTemp; pTemp = pTemp->m_pkNext)
    {
        SpellItem* pcurrentspell = pTemp->m_item;
        if (!pcurrentspell)
            break;
        if (Actor_CanCastSpell(this, pcurrentspell))
        {
            bool bHostile = pcurrentspell->IsHostile();
            if (abIsHostile)
            {
                if (bHostile)
                    pAlltemp->AddHead(pcurrentspell);
            }
            else if (!bHostile)
                pAlltemp->AddHead(pcurrentspell);
        }
    }
    pallSpells->RemoveAll();
    delete pallSpells;
    return pAlltemp;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F9200 XB1.2.1 0x823919B0 PC1.2 0x005F9040 PC1.1 0x005E44D0 PC1.0 0x005E4630 XB1.0 ?.
void Actor::MoveActorAndFollowers(TESObjectREFR* apMarker)
{
    Actor* pactor = this;
    BSSimpleList<Actor*>* plist = 0;
    while (pactor)
    {
        if (!pactor->IsDead(false) && (PathAvoider::GetActorUsesSmartAvoidance(pactor) || !pPlayer->bTravelUseDoor))
        {
            NiPoint3 point;
            float fdist;
            pactor->PlaceHorseAtMarker(apMarker, fdist, point);
            if (pactor->pCurrentProcess->GetSitSleepState() && !pactor->GetHorse())
            {
                BaseProcess* pProcess = pactor->pCurrentProcess;
                ((TESObjectREFR*)pProcess->GetCurrentFurniture())->SetMarkerUsed(pProcess->GetFurnitureMarkerID(), false);
                pactor->GetAnimation()->cSkipNextBlend = 1;
                pactor->GetCurrentAIProcess()->SetSitSleepState(pactor, SIT_SLEEP_NORMAL, pactor->GetCurrentAIProcess()->GetCurrentFurniture(), 0x7F);
                pProcess = pactor->pCurrentProcess;
                TESObjectREFR* pFurniture = (TESObjectREFR*)pProcess->GetCurrentFurniture();
                FurnitureMark* pMark = pProcess->GetFurnitureMarker();
                pactor->ModHeading(-((TESFurniture*)pFurniture->GetObjectReference())->GetMarkerHeadingOffset(pMark->QNumber()));
                pactor->SetHeading((float)(pactor->GetHeading() + 3.1415927410125732f));
                (pactor->pCurrentProcess->GetFurnitureMarker())->SetHeading(0.0f);
                (pactor->pCurrentProcess->GetFurnitureMarker())->SetNumber(0);
                *(NiPoint3*)pactor->pCurrentProcess->GetFurnitureMarker() = NiPoint3::ZERO;
                pactor->GetCurrentAIProcess()->SetFurniture(0, 0x7F, pactor->GetCurrentAIProcess()->GetFurnitureMarker());
                pactor->SetChaseBip(false);
            }
            TESObjectCELL* ptelcell = apMarker->GetParentCell();
            TESWorldSpace* ptelworld = apMarker->GetWorldSpace();
            pactor->SetLocationOnReference(apMarker->GetLocationOnReference());
            if (ptelcell && tes->IsCellLoaded(ptelcell, false))
            {
                pactor->SetAngleOnReferenceZ(apMarker->GetData()->Angle.z);
                pactor->SetAngleOnReferenceX(0.0f);
            }
            else
                pactor->SetAngleOnReferenceX(FLT_MAX);
            TESObjectREFR::MoveRefToNewSpace(pactor, ptelcell, ptelworld);
        }
        if (pactor == this)
        {
            ExtraFollower* pfollow = m_Extra.GetFollowerExtra();
            if (!pfollow)
                return;
            pactor = pfollow->pActorlist->m_item;
            plist = pfollow->pActorlist->m_pkNext;
        }
        else
        {
            if (!plist)
                return;
            pactor = plist->m_item;
            plist = plist->m_pkNext;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E11A0 XB1.2.1 0x8238D4C0 PC1.2 0x005E0F90 PC1.1 0x005D50E0 PC1.0 0x005D5230 XB1.0 ?.
float Actor::GetSellValuePercentage(Actor* apActor)
{
    float afluckmodmercTarget = GamePlayFormulas::GetLuckModifiedSkill(apActor->GetActorValue((ActorValue::Index)ActorValue::MERCANTILE), apActor->GetActorValue(ActorValue::LUCK));
    SInt32 iDisposition = apActor->GetDisposition(apActor);
    return GamePlayFormulas::GetSellValuePercentage((SInt32)afluckmodmercTarget, iDisposition);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E1200 XB1.2.1 0x8238D600 PC1.2 0x005E0FF0 PC1.1 0x005D5130 PC1.0 0x005D5280 XB1.0 ?.
float Actor::GetBuyValuePercentage(Actor* apActor)
{
    float afluckmodmercTarget = GamePlayFormulas::GetLuckModifiedSkill(apActor->GetActorValue((ActorValue::Index)ActorValue::MERCANTILE), apActor->GetActorValue(ActorValue::LUCK));
    SInt32 iDisposition = apActor->GetDisposition(pPlayer);
    return GamePlayFormulas::GetBuyValuePercentage((SInt32)afluckmodmercTarget, iDisposition);
}

// Remembers the reference when it is an exterior instance of the 0x12 default static.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E1260 XB1.2.1 0x823921C0 PC1.2 0x005E1050 PC1.1 0x005D57F0 PC1.0 0x005D5940 XB1.0 ?.
bool Actor::EvaluateReferenceforHorseMarker(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    if (apRef->GetObjectReference() == pHorseMarker && !(apRef->GetParentCell() && apRef->GetParentCell()->GetInterior()))
    {
        pCurrentHorseMarker = apRef;
        return true;
    }
    pCurrentHorseMarker = 0;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E12B0 XB1.2.1 ? PC1.2 0x005E10A0 PC1.1 0x005D5840 PC1.0 0x005D5990 XB1.0 ?.
BSFaceGenAnimationData* Actor::GetFaceAnimationData()
{
    if (pCurrentProcess)
        return pCurrentProcess->GetFaceAnimationData(this);
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E9A60 XB1.2.1 0x823934E8 PC1.2 0x005E98B0 PC1.1 0x005DDA90 PC1.0 0x005DDBB0 XB1.0 ?.
bool Actor::IsMountPointClear()
{
    Actor* prider = GetRider();
    Actor* pHorse = 0;
    if (IsCreature())
        pHorse = this;
    bool bflag = true;
    if (prider && pHorse && prider->Get3D() && pHorse->Get3D())
    {
        NiPoint3 entryPoint = ((Creature*)pHorse)->GetEntryPoint();
        if (prider->pCurrentProcess->GetCharController() && !prider->pCurrentProcess->GetCharController()->CheckGoodPos(entryPoint, prider != pPlayer, 0, 0))
            bflag = false;
        else
        {
        float* pPos = ((float*)&GetLocationOnReference());
        NiPoint3 direction(pPos[0] - entryPoint.x, pPos[1] - entryPoint.y, pPos[2] - entryPoint.z);
        direction.Unitize();
        direction *= 25.0;
        entryPoint = entryPoint + direction;
            if (prider->pCurrentProcess->GetCharController() && !prider->pCurrentProcess->GetCharController()->CheckGoodPos(entryPoint, prider != pPlayer, 0, 0))
                bflag = false;
        }
    }
    return bflag;
}

extern SettingT<INISettingCollection> fAnimationDefaultBlend;

// Whether the actor casts a shadow: not flagged no-shadow and not a ghost.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EA380 XB1.2.1 0x82365360 PC1.2 0x005EA1C0 PC1.1 0x005DE8B0 PC1.0 0x005DE9D0 XB1.0 ?.
void Actor::AddDeathItems()
{
    TESActorBase* pBase = GetActorBase(true);
    TESLevItem* plevitem = (TESLevItem*)pBase->GetDeathItem();
    if (!plevitem)
    {
        pBase = GetActorBase(false);
        plevitem = (TESLevItem*)pBase->GetDeathItem();
    }
    if (plevitem)
    {
        BSSimpleList<ContainerObject*>* pList;
        Script* pScript;
        TESContainer tempcont;
        pBase = GetActorBase(false);
        plevitem->CalculateCurrentFormList(pBase->GetLevel(), 1, &tempcont);
        ContainerObject* pcont = tempcont.objectList.m_item;
        for (pList = &tempcont.objectList; pList; pList = pList->m_pkNext)
        {
            if (!pList->GetItem())
                break;
            if (pList->GetItem()->pObj && pList->GetItem()->pObj->IsBoundObject())
            {
                TESBoundObject* pItem = pList->GetItem()->pObj;
                if (pItem)
                {
                    TESForm*pObj = pcont->pObj;
                    TESScriptableForm* pScriptable = dynamic_cast<TESScriptableForm*>(pObj);
                    pScript = pScriptable ? pScriptable->GetFormScript() : 0;
                    if (pScript)
                    {
                        ExtraDataList* pExtra = 0;
                        for (UInt32 n = 0; n < (UInt32)pcont->i_count; n++)
                        {
                            pExtra = new ExtraDataList;
                            pExtra->SetCount(1);
                            if (pExtra && !pExtra->GetScript())
                            {
                                pExtra->SetScript(pScript);
                                pExtra->SetScriptLocals(pExtra->GetScript()->CloneLocals());
                            }
                        }
                        AddObjecttoContainer(pItem, pExtra, 1);
                    }
                    else
                        AddObjecttoContainer(pItem, 0, pcont->i_count);
                }
            }
        }
    }
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
        pinventory->InitScripts();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EA5E0 XB1.2.1 ? PC1.2 0x005EA420 PC1.1 0x005D6480 PC1.0 0x005D65A0 XB1.0 ?.
bool Actor::HasShadow()
{
    return !GetActorBase(false)->GetNoShadow() && !m_Extra.GetGhost();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1AB0 XB1.2.1 ? PC1.2 0x005E1910 PC1.1 0x005D6440 PC1.0 0x005D6560 XB1.0 ?.
bool Actor::GetNoPersuasion()
{
    return GetActorBase(false)->GetNoPersuasion();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1AF0 XB1.2.1 ? PC1.2 0x005E1950 PC1.1 0x005D64D0 PC1.0 0x005D65F0 XB1.0 ?.
bool Actor::CanCheckCorpses()
{
    return GetActorBase(false)->GetAllowCorpseCheck();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1B30 XB1.2.1 0x823655A0 PC1.2 0x005E1990 PC1.1 0x005D6510 PC1.0 0x005D6630 XB1.0 ?.
bool Actor::HasBlood()
{
    return !(GetActorBase(false)->GetNoBloodDecal() && GetActorBase(false)->GetNoBloodSpray());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1BB0 XB1.2.1 ? PC1.2 0x005E1A10 PC1.1 0x005D6580 PC1.0 0x005D66A0 XB1.0 ?.
const char* Actor::GetBloodDecalTexture()
{
    TESActorBase* base = GetActorBase(false);
    return base->GetBloodDecalTexture();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1BF0 XB1.2.1 ? PC1.2 0x005E1A50 PC1.1 0x005D65C0 PC1.0 0x005D66E0 XB1.0 ?.
const char* Actor::GetBloodSprayModel()
{
    TESActorBase* base = GetActorBase(false);
    return base->GetBloodSprayModel();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1C70 XB1.2.1 0x82365680 PC1.2 0x005E1AD0 PC1.1 0x005D6630 PC1.0 0x005D6750 XB1.0 ?.
bool Actor::DoesFly()
{
    TESActorBase* form = GetActorBase(false);
    return form->DoesFly();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1D30 XB1.2.1 ? PC1.2 0x005E1B90 PC1.1 0x005D66C0 PC1.0 0x005D67E0 XB1.0 ?.
bool Actor::GetEssential()
{
    TESActorBase* pbase = GetActorBase(false);
    return pbase->GetEssential();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1D70 XB1.2.1 ? PC1.2 0x005E1BD0 PC1.1 0x005D66F0 PC1.0 0x005D6810 XB1.0 ?.
bool Actor::GetRespawn()
{
    TESActorBase* base = GetActorBase(false);
    return base->GetRespawn();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1DF0 XB1.2.1 0x823657E8 PC1.2 0x005E1C50 PC1.1 0x005D6770 PC1.0 0x005D6890 XB1.0 ?.
SEX Actor::GetSex()
{
    TESActorBase* base = GetActorBase(false);
    return (SEX)base->GetSex();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EAE10 XB1.2.1 0x823678A0 PC1.2 0x005EAC50 PC1.1 0x005D7B80 PC1.0 0x005D7CA0 XB1.0 ?.
TESObjectREFR* Actor::GetCurrentTarget()
{
    if (pCurrentProcess)
    {
        if (IsInCombat(true) && (!pCurrentProcess->IsRunningRunOnce() || IsFleeing(0)))
        {
            Actor* pref = GetCombatTarget();
            if (pref)
                return pref;
        }
        return (Actor*)pCurrentProcess->GetTarget();
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E30A0 XB1.2.1 0x8236B368 PC1.2 0x005E2F00 PC1.1 0x005D1F70 PC1.0 0x005D2100 XB1.0 ?.
bool Actor::IsEscorterBehind()
{
    bool bflag = false;
    if (pCurrentProcess)
    {
        TESPackage* ppack = pCurrentProcess->GetPackageThatIsRunning();
        TESObjectREFR* ptarget = pCurrentProcess->GetTarget();
        if (ppack && ppack->GetPackType() == 2 && ptarget == pPlayer && ptarget)
        {
            NiPoint3 kToActor;
            kToActor = (*((NiPoint3*)&GetLocationOnReference()) - ppack->GetLocationCoord(this));
            NiPoint3 kToTarget;
            kToTarget = (*((NiPoint3*)&ptarget->GetLocationOnReference()) - ppack->GetLocationCoord(this));
            if (pPlayer->GetParentCell() && pPlayer->GetParentCell()->GetInterior()
                && ppack->GetLocationCell(this) && ppack->GetLocationCell(this)->GetInterior()
                && ppack->GetLocationCell(this) != pPlayer->GetParentCell())
                bflag = false;
            else if (kToActor.Length() > kToTarget.Length())
                bflag = true;
        }
    }
    return bflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3220 XB1.2.1 0x8236B550 PC1.2 0x005E3080 PC1.1 0x005D20E0 PC1.0 0x005D2270 XB1.0 ?.
bool Actor::IsFollowing()
{
    bool result = false;
    TESPackage* ppack = GetCurrentPackage();
    if (ppack)
    {
        if ((ppack->GetPackType() == 1 && !ppack->GetIsCreated()) || ppack->GetPackType() == 0x1F)
            result = true;
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E32D0 XB1.2.1 ? PC1.2 0x005E3130 PC1.1 0x005D2200 PC1.0 0x005D2390 XB1.0 ?.
bool Actor::IsNpc()
{
    if (GetObjectReference()->GetFormType() == NPC__ID)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E4330 XB1.2.1 0x82374BA8 PC1.2 0x005E4190 PC1.1 0x005D31F0 PC1.0 0x005D3380 XB1.0 ?.
CPP_INLINE ItemChange* Actor::GetArmorBeingWorn(BIPED_OBJECT aePart)
{
    ItemChange* pItem = 0;
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
        pItem = pinventory->GetWornItem(aePart, true);
    return pItem;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E4A00 XB1.2.1 0x82375B30 PC1.2 0x005E4860 PC1.1 0x005D3690 PC1.0 0x005D3820 XB1.0 ?.
bool Actor::HasObjects(TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeFormID, SInt32 ainumber, UInt32 aId, PACKAGE_OBJECT_TYPE& aeMatchId)
{
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
        return pinventory->ContainerHasObjects(apObj, aeFormID, ainumber, aeMatchId, aId, this);
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EA680 XB1.2.1 ? PC1.2 0x005EA4C0 PC1.1 0x005D68E0 PC1.0 0x005D6A00 XB1.0 ?.
bool Actor::BreathesAboveWater()
{
    bool result = true;
    if (GetObjectReference()->GetFormType() != NPC__ID && SwimsOnly())
        result = false;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F4880 XB1.2.1 0x8237A1D0 PC1.2 0x005F46C0 PC1.1 0x005E8A70 PC1.0 0x005E8B60 XB1.0 ?.
float Actor::GetFatiguePercentage()
{
    float ibaseFatigue = (float)GetBaseActorValue(ActorValue::FATIGUE);
    float result;
    if (ibaseFatigue != 0.0f)
        result = GetActorFloatValue(ActorValue::FATIGUE) / ibaseFatigue;
    else
        result = 1.0f;
    return result;
}

// Raises or lowers the actor's block.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F4AE0 XB1.2.1 0x8237A6B8 PC1.2 0x005F4920 PC1.1 0x005E8DE0 PC1.0 0x005E8ED0 XB1.0 ?.
bool Actor::SetBlock(bool abBlock)
{
    bool bstartTheBlock = abBlock;
    if (bstartTheBlock && !pCurrentProcess->GetCurrentShield(true) && !pCurrentProcess->GetWeaponDrawn())
    {
        if (GetCombatController())
            GetCombatController()->bBlocking = GetBlocked();
        return false;
    }
    {
        Animation* panim = GetAnimation();
        if (!panim)
        {
            if (GetCombatController())
                GetCombatController()->bBlocking = GetBlocked();
            return false;
        }
        BSAnimGroupSequence* pseq = panim->GetCurrentSequence(AGS_LEFT_ARM);
        if (pseq && pseq->GetState() != 1)
        {
            if (GetCombatController())
                GetCombatController()->bBlocking = GetBlocked();
            return false;
        }
        SInt32 iAction;
        if (pCurrentProcess && (iAction = pCurrentProcess->GetAnimAction()) != -1)
        {
            if (iAction == 3)
            {
                if (TESAnimGroup::IsAttackAction(panim->GetGroup(AGS_RIGHT_ARM)))
                {
                    if (TESAnimGroup::IsPowerAttackAction(panim->GetGroup(AGS_RIGHT_ARM)))
                        bstartTheBlock = false;
                    else if ((SInt32)panim->GetGroupAction(AGS_RIGHT_ARM) < 2)
                        bstartTheBlock = false;
                }
                else if (TESAnimGroup::IsPowerAttackAction(panim->GetGroup(AGS_LEFT_ARM)))
                    bstartTheBlock = false;
            }
        }
        else
            bstartTheBlock = true;
        if (pCurrentProcess && (iAction = pCurrentProcess->GetAnimAction()) != -1 && iAction != 3)
        {
            if (iAction != 6 || abBlock || !panim->GetGroup(AGS_LEFT_ARM))
                return false;
            float fduration = *fAnimationDefaultBlend.GetFloatPtr();
            if (pseq)
            {
                UInt8 cblendFrames = pseq->GetAnimGroup()->GetBlendFrames();
                if (cblendFrames)
                    fduration = cblendFrames / 30.0f;
            }
            panim->ClearGroup(AGS_LEFT_ARM, fduration);
            if (this == pPlayer)
                pPlayer->GetAnimation(true)->ClearGroup(AGS_LEFT_ARM, fduration);
            SetAnimAction(ANIM_ACTION_NONE, 0);
            if (GetCombatController())
                GetCombatController()->bBlocking = 0;
            return true;
        }
        if (!abBlock || !bstartTheBlock)
            return false;
        UInt16 sanimGroup = GetAnimGroup(ANIM_GROUP_BLOCK_IDLE, 0, false);
        if (panim->GetGroup(AGS_LEFT_ARM) == sanimGroup)
        {
            SetAnimAction(ANIM_ACTION_BLOCK, panim->GetCurrentSequence(AGS_LEFT_ARM));
            if (GetCombatController())
                GetCombatController()->bBlocking = abBlock;
            return true;
        }
        panim->PlayGroup(sanimGroup, ACTION_START, -1);
        SetAnimAction(ANIM_ACTION_BLOCK, panim->GetCurrentSequence(AGS_LEFT_ARM));
        StartAnimOn1stPerson(sanimGroup, ACTION_START);
        if (GetCombatController())
            GetCombatController()->bBlocking = abBlock;
        return true;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0A90 XB1.2.1 ? PC1.2 0x005E0880 PC1.1 0x005D3EA0 PC1.0 0x005D4020 XB1.0 ?.
ItemChange* Actor::CreateWeaponAmmoAquireList(PACKAGE_OBJECT_TYPE eType)
{
    ItemChange* result = 0;
    if (pCurrentProcess)
        result = pCurrentProcess->CreateWeaponAquireList(this, (PACKAGE_OBJECT_TYPE)eType);
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E5A00 XB1.2.1 0x82381CF8 PC1.2 0x005E5850 PC1.1 0x005D9F50 PC1.0 0x005DA070 XB1.0 ?.
ItemChange* Actor::GetRandomWornArmor()
{
    ItemChange* pcheckArmorWorn = 0;
    ItemChange* parmorItem = 0;
    SInt32 icount = 0;
    UInt8 cused = 0;
#define WORN_LOOKUP(slot, bit) \
    if (!(cused & (bit))) \
    { \
        pcheckArmorWorn = GetArmorBeingWorn((BIPED_OBJECT)(slot)); \
        cused |= (bit); \
    }
    do
    {
        if (icount >= 7)
            break;
        SInt32 iwhich = Random() % 100;
        SInt32 icheck = iArmorDamageHelmChance.uValue.i;
        if (iwhich < icheck)
        {
            WORN_LOOKUP(0, 1)
            if (pcheckArmorWorn)
                parmorItem = pcheckArmorWorn;
            else if (!(cused & 2))
            {
                WORN_LOOKUP(1, 2)
                if (pcheckArmorWorn)
                    parmorItem = pcheckArmorWorn;
            }
        }
        icheck += iArmorDamageCuirassChance.uValue.i;
        if (!parmorItem && iwhich < icheck)
        {
            WORN_LOOKUP(2, 4)
            if (pcheckArmorWorn)
                parmorItem = pcheckArmorWorn;
        }
        icheck += iArmorDamageGreavesChance.uValue.i;
        if (!parmorItem && iwhich < icheck)
        {
            WORN_LOOKUP(3, 8)
            if (pcheckArmorWorn)
                parmorItem = pcheckArmorWorn;
        }
        icheck += iArmorDamageGauntletsChance.uValue.i;
        if (!parmorItem && iwhich < icheck)
        {
            WORN_LOOKUP(4, 0x10)
            if (pcheckArmorWorn)
                parmorItem = pcheckArmorWorn;
        }
        icheck += iArmorDamageBootsChance.uValue.i;
        if (parmorItem)
            return parmorItem;
        if (iwhich < icheck)
        {
            WORN_LOOKUP(5, 0x20)
            if (pcheckArmorWorn)
                parmorItem = pcheckArmorWorn;
        }
        else
        {
            if (!(cused & (1 << 13)))
            {
                BaseProcess* pProcess = pCurrentProcess;
                pcheckArmorWorn = pProcess ? pProcess->GetCurrentShield(true) : 0;
            }
            if (pcheckArmorWorn && pcheckArmorWorn->pExtraObjectList && pcheckArmorWorn->pExtraObjectList->GetItem())
            {
                parmorItem = new ItemChange(pcheckArmorWorn->GetContainerObject(), pcheckArmorWorn->pExtraObjectList->GetItem()->GetCount());
                ExtraDataList* pExtra = pcheckArmorWorn->pExtraObjectList->GetItem();
                if (pExtra)
                    parmorItem->pExtraObjectList->AddHead(pExtra);
            }
        }
        if (parmorItem)
            return parmorItem;
        icount++;
    } while (!parmorItem);
#undef WORN_LOOKUP
    return parmorItem;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F5D10 XB1.2.1 0x82383008 PC1.2 0x005F5B50 PC1.1 0x005E21B0 PC1.0 0x005E22D0 XB1.0 ?.
void Actor::DropAddOnObjects()
{
    ItemChange* pshieldItem = pCurrentProcess->GetCurrentShield(true);
    if (pshieldItem && !pshieldItem->IsFirstExtraLeveledCreature())
    {
        NiNode*pnode = pCurrentProcess->GetShieldBone(GetBiped());
        NiPoint3 point = pnode->GetWorldTranslate();
        NiPoint3 rotate;
        pnode->GetWorldRotate().ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
        InventoryChanges* pinventory = m_Extra.GetContainerChanges();
        ItemChange* pchange = pinventory->GetWornItem(BO_SHIELD, false);
        TESObjectREFR::SetDroppedItemData(this, DropObject(pshieldItem->GetContainerObject(), pchange->GetExtraDataList()->m_item, 1, &point, &rotate));
        delete pchange;
    }
    bool btorchNotWorn = false;
    ItemChange* ptorchItem = pCurrentProcess->GetCurrentTorch(true);
    if (!ptorchItem)
    {
        ptorchItem = pCurrentProcess->GetCurrentTorch(false);
        btorchNotWorn = true;
    }
    if (ptorchItem)
    {
        InventoryChanges* pinventory = this->m_Extra.GetContainerChanges();
        ItemChange* pchange = pinventory->GetWornItem(BO_TORCH, false);
        if (btorchNotWorn)
            UnEquipObject(pchange->GetContainerObject(), 1, 0, 0, 0, 0);
        else
        {
            NiAVObject* pnode = pCurrentProcess->GetTorchBone(GetBiped());
            NiPoint3 point = pnode->GetWorldTranslate();
            NiPoint3 rotate;
            pnode->GetWorldRotate().ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
            TESObjectREFR::SetDroppedItemData(this, DropObject(ptorchItem->GetContainerObject(), pchange->GetExtraDataList()->m_item, 1, &point, &rotate));
        }
        delete pchange;
    }
    ItemChange* pweaponItem = pCurrentProcess->GetCurrentWeapon(true);
    TESObjectWEAP* pboundWeapon = pCurrentProcess->GetLastBoundWeapon();
    if (pweaponItem && IsWeaponDrawn() && !pweaponItem->IsFirstExtraLeveledCreature()
        && pweaponItem->GetContainerObject() != pboundWeapon)
    {
        bool brefreshEnchant = false;
        EnchantmentItem* penchant = TESEnchantableForm::GetFormEnchanting(pweaponItem->GetContainerObject());
        if (penchant)
            brefreshEnchant = true;
        NiAVObject* pnode;
        if ((UInt8)((TESObjectWEAP*)pweaponItem->GetContainerObject())->GetWeaponType() == WEAPON_MARKSMAN_BOW)
            pnode = pCurrentProcess->GetTorchBone(GetBiped());
        else
            pnode = pCurrentProcess->GetWeaponBone(GetBiped());
        if (pnode)
        {
            NiPoint3 point = pnode->GetWorldTranslate();
            NiPoint3 rotate;
            pnode->GetWorldRotate().ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
            TESObjectREFR::SetDroppedItemData(this, DropObject(pweaponItem->GetContainerObject(), pweaponItem->GetExtraDataList()->m_item, 1, &point, &rotate));
            if (brefreshEnchant)
                pCurrentProcess->RefreshMagicShaderEffects(this, true, false, false);
        }
    }
}

// Sets the dead state; essential actors are only knocked out.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E6680 XB1.2.1 0x823860A8 PC1.2 0x005E64D0 PC1.1 0x005DA900 PC1.0 0x005DAA20 XB1.0 ?.
void Actor::SetLifeState(ACTOR_LIFE_STATE aeLifeState)
{
    if (bEssentialTakeNoDamage.uValue.b)
    {
        TESActorBase* actorBase = GetActorBase(false);
        if (actorBase->GetEssential() && (aeLifeState == ACTOR_LIFE_STATE_DEAD || aeLifeState == ACTOR_LIFE_STATE_DYING))
            aeLifeState = ACTOR_LIFE_STATE_ESSENTIAL_DOWN;
    }
    if (aeLifeState == ACTOR_LIFE_STATE_DEAD)
    {
        if (pCurrentProcess)
        {
            BSFaceGenAnimationData* panimdata = pCurrentProcess->GetFaceAnimationData(this);
            if (panimdata)
                panimdata->SetDead(true, 1);
        }
        InventoryChanges* pchanges = m_Extra.GetContainerChanges();
        if (pchanges)
            pchanges->CleanUpBoundItems(this);
    }
    if (aeLifeState && pCurrentProcess && !pCurrentProcess->GetProcessLevel())
    {
        BaseProcess* phighProcess = pCurrentProcess;
        if (phighProcess->GetFadeState() == BaseProcess::FADE_TELEPORT_IN || phighProcess->GetFadeState() == BaseProcess::FADE_TELEPORT_OUT)
            ((HighProcess*)phighProcess)->FadeIn(this, 0);
    }
    if (eLifeState != aeLifeState)
        AddChange(CHANGE_ACTOR_LIFESTATE);
    eLifeState = aeLifeState;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6C10 XB1.2.1 0x8238A378 PC1.2 0x005E6A60 PC1.1 0x005D49C0 PC1.0 0x005D4B40 XB1.0 ?.
bool Actor::IsInDialoguewithPlayer()
{
    Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
    if (pstat)
    {
        DialogMenu* pmenu = (DialogMenu*)pstat->GetMenu();
        if (pmenu && pstat->IsVisible() && pCurrentProcess && pCurrentProcess->GetTalkingtoPC())
            return true;
    }
    return false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005F4E10 XB1.2.1 0x8237AAD0 PC1.2 0x005F4C50 PC1.1 0x005E90F0 PC1.0 0x005E91E0 XB1.0 ?.
void Actor::BlockHit(bool abBlockAttack)
{
    if (pCurrentProcess && pCurrentProcess->GetAnimAction() == ANIM_ACTION_STAGGER)
        return;
    Animation* panim = TESObjectREFR::GetAnimation();
    if (!panim || !pCurrentProcess || GetSitSleepState())
        return;
    SInt32 type = (abBlockAttack != 0) + 0x1C;
    UInt16 groupID = GetAnimGroup((ANIM_GROUP_ENUM)type, 0, 0);
    if (TESAnimGroup::GetType(groupID) != type && TESAnimGroup::GetType(groupID) == 0x1C)
        type = 0x1C;
    if (TESAnimGroup::GetType(groupID) == type)
    {
        panim->PlayGroup(groupID, ACTION_START, -1);
        if (type == 0x1D)
            SetAnimAction(ANIM_ACTION_ATTACK, panim->GetSequence(animGroupInfo[0x1D]));
        else
            SetAnimAction(ANIM_ACTION_BLOCK, panim->GetSequence(animGroupInfo[type]));
        StartAnimOn1stPerson(groupID, ACTION_START);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0E60 XB1.2.1 ? PC1.2 0x005E0C50 PC1.1 0x005D4B20 PC1.0 0x005D4CA0 XB1.0 ?.
bool Actor::IsTalking()
{
    return pCurrentProcess->IsTalking(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E7230 XB1.2.1 0x8238BF40 PC1.2 0x005E7080 PC1.1 0x005DB020 PC1.0 0x005DB140 XB1.0 ?.
void Actor::CheckShieldTorch(TESBoundObject* apObject, bool abflag)
{
    BaseProcess* pProcess = pCurrentProcess;
    if (!pProcess || pDataHandler->GetClearingData())
        return;
    bool bshieldChange = false;
    bool bRemoveShieldVar;
    ItemChange* ptorch = pProcess->GetCurrentTorch(false);
    ItemChange* pshield = pCurrentProcess->GetCurrentShield(false);
    ItemChange* pweapon = pCurrentProcess->GetCurrentWeapon(false);
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    bool bsitting = false;
    if (GetSitSleepState() == SIT_SLEEP_IS_SITTING)
        bsitting = true;
    ItemChange* pwornshield = 0;
    ItemChange* pworntorch = 0;
    if (pinventory)
    {
        pwornshield = pinventory->GetWornItem(BO_SHIELD, false);
        pworntorch = pinventory->GetWornItem(BO_TORCH, false);
    }
    bool bistwohanded = false;
    UInt8 bDrawn = pCurrentProcess->GetWeaponDrawn();
    if (!bDrawn)
        bDrawn = pCurrentProcess->GetWantWeaponDrawn();
    if (!abflag && !bDrawn && Interface::GetMenuMode())
        bDrawn = true;
    bRemoveShieldVar = true;
    if (!apObject || abflag)
        bRemoveShieldVar = false;
    if (pweapon)
    {
        bistwohanded = ((TESObjectWEAP*)pweapon->pContainerObj)->IsTwoHandedWeapon();
    }
#define UNEQUIP_SHIELD(flag) \
    { \
        pshield->SetWorn(false, false, false); \
        RemoveShield(flag); \
        bshieldChange = true; \
    }
#define UNEQUIP_TORCH() \
    { \
        ptorch->SetWorn(false, false, false); \
        RemoveTorch(); \
    }
#define EQUIP_SHIELD() \
    { \
        if (pwornshield && pshield->pExtraObjectList) \
            pshield->pExtraObjectList->AddHead(pwornshield->pExtraObjectList->m_item); \
        AttachShield((TESObjectARMO*)pshield->pContainerObj); \
        bshieldChange = true; \
    }
#define EQUIP_TORCH() \
    { \
        if (pworntorch && ptorch->pExtraObjectList) \
            ptorch->pExtraObjectList->AddHead(pworntorch->pExtraObjectList->m_item); \
        AttachTorch((TESObjectLIGH*)ptorch->pContainerObj); \
    }
    if (apObject)
    {
        switch ((UInt32)apObject->GetFormType())
        {
        case WEAP_ID:
            if (bistwohanded)
            {
                if (pshield && pshield->GetWorn(false))
                    UNEQUIP_SHIELD(true)
                if (ptorch && ptorch->GetWorn(false) && bDrawn)
                    UNEQUIP_TORCH()
                break;
            }
            if (!bDrawn && ptorch)
            {
                if (pshield && pshield->GetWorn(false))
                    UNEQUIP_SHIELD(bRemoveShieldVar)
                if (!ptorch->GetWorn(false) && !IsDead(false))
                    EQUIP_TORCH()
                break;
            }
            if (!pweapon || (!bDrawn && ptorch))
                break;
            if (pshield && !pshield->GetWorn(false) && !IsDead(false))
                EQUIP_SHIELD()
            if (!ptorch)
                break;
            if (ptorch->GetWorn(false) && bDrawn && pshield)
            {
                UNEQUIP_TORCH()
                break;
            }
            if (!ptorch->GetWorn(false) && !IsDead(false) && (!bDrawn || !pshield))
                EQUIP_TORCH()
            break;
        case LIGH_ID:
            if (!(bistwohanded ? bDrawn : (bDrawn && pshield && pshield->GetWorn(false))))
            {
                if (pshield && pshield->GetWorn(false) && !bDrawn)
                    UNEQUIP_SHIELD(bRemoveShieldVar)
            }
            else if (ptorch && ptorch->GetWorn(false) && bDrawn)
                UNEQUIP_TORCH()
            break;
        case ARMO_ID:
            if (!static_cast<TESBipedModelForm*>((TESObjectARMO*)apObject)->FillsBipedSlot(BO_SHIELD, false))
                break;
            if (bDrawn)
            {
                if (pshield && pweapon)
                {
                    if (ptorch && ptorch->GetWorn(false))
                        UNEQUIP_TORCH()
                }
                else if (ptorch && !ptorch->GetWorn(false) && !IsDead(false))
                    EQUIP_TORCH()
            }
            else if (ptorch && pshield)
            {
                UNEQUIP_SHIELD(false)
                break;
            }
            if (pshield && (!pweapon || bistwohanded))
                UNEQUIP_SHIELD(false)
            break;
        }
    }
    else
    {
        if (bistwohanded)
        {
            if (pshield && pshield->GetWorn(false))
                UNEQUIP_SHIELD(bRemoveShieldVar)
            if (ptorch)
            {
                bool bisweaondrawn = ptorch->GetWorn(false);
                if (bisweaondrawn && bDrawn)
                    UNEQUIP_TORCH()
                else if (!bDrawn && !IsDead(false))
                {
                    if (!ptorch->GetWorn(false))
                        EQUIP_TORCH()
                    else
                        AttachTorch((TESObjectLIGH*)ptorch->pContainerObj);
                }
            }
        }
        else if (!pweapon)
        {
            if (pshield && pshield->GetWorn(false))
                UNEQUIP_SHIELD(bRemoveShieldVar)
            if (ptorch)
            {
                if (!ptorch->GetWorn(false))
                {
                    if (!IsDead(false))
                        EQUIP_TORCH()
                }
                else if (!IsDead(false))
                    AttachTorch((TESObjectLIGH*)ptorch->pContainerObj);
            }
        }
        else if (bDrawn)
        {
            if (pshield && !pshield->GetWorn(false) && !IsDead(false))
            {
                EQUIP_SHIELD()
                if (ptorch && ptorch->GetWorn(false))
                    UNEQUIP_TORCH()
            }
            else if (ptorch && !ptorch->GetWorn(false) && !pshield && !IsDead(false))
                EQUIP_TORCH()
        }
        else if (ptorch)
        {
            if (pshield && pshield->GetWorn(false))
                UNEQUIP_SHIELD(bRemoveShieldVar)
            if (!ptorch->GetWorn(false) && !IsDead(false))
                EQUIP_TORCH()
        }
        else if (pshield && !pshield->GetWorn(false) && !IsDead(false))
            EQUIP_SHIELD()
        if (bsitting && !GetHorse())
        {
            if (pshield && pshield->GetWorn(false))
                UNEQUIP_SHIELD(bRemoveShieldVar)
            if (ptorch && !ptorch->GetWorn(false) && !IsDead(false))
                EQUIP_TORCH()
        }
    }
#undef UNEQUIP_SHIELD
#undef UNEQUIP_TORCH
#undef EQUIP_SHIELD
#undef EQUIP_TORCH
    if (pwornshield)
        delete pwornshield;
    if (pworntorch)
        delete pworntorch;
    if (bshieldChange)
        ResetArmorRating();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E7B90 XB1.2.1 ? PC1.2 0x005E79E0 PC1.1 0x005DB940 PC1.0 0x005DBA60 XB1.0 ?.
void Actor::DeleteCastPowers()
{
    BSSimpleList<CastPowerItem*>* plist = &CastPowers;
    while (plist)
    {
        CastPowerItem* pitem = plist->m_item;
        if (pitem)
            operator delete(pitem);
        plist = plist->m_pkNext;
    }
    CastPowers.RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E8DE0 XB1.2.1 ? PC1.2 0x005E8C30 PC1.1 0x005D5680 PC1.0 0x005D57D0 XB1.0 ?.
void Actor::AddChangeFlagsForPackage(TESPackage* apPackage)
{
    UInt32 uiFlags = GetChangeFlagsForPackage(apPackage);
    if (uiFlags)
        AddChange(uiFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E91E0 XB1.2.1 0x823911A0 PC1.2 0x005E9030 PC1.1 0x005DCCA0 PC1.0 0x005DCDC0 XB1.0 ?.
void Actor::FindASpellToUse(PACKAGE_OBJECT_TYPE eSpellType, MagicSystem::EffectID aeEffect, bool abCheckCast)
{
    BSSimpleList<SpellItem*>* pallSpells = new BSSimpleList<SpellItem*>;
    TESActorBase* pBase = GetActorBase(false);
    MagicCaster* pCaster = this;
    for (BSSimpleList<SpellItem*>* pspellstemp = &pBase->spellList; pspellstemp && pspellstemp->m_item; pspellstemp = pspellstemp->m_pkNext)
    {
        SpellItem* pspell = pspellstemp->m_item;
        MagicItem* pMagic = pspell;
        if (pMagic->GetSpellType() != MagicSystem::ABILITY && pMagic->GetSpellType() != MagicSystem::DISEASE && pCaster->CheckCast((MagicItem*)pMagic, 0, 0, false))
            pallSpells->AddHead(pspell);
    }
    TESNPC* pNPC;
    if (IsNPC() && (pNPC = (TESNPC*)GetObjectReference()) != 0 && pNPC->GetFormRace())
    {
        for (BSSimpleList<SpellItem*>* pracespells = &pNPC->GetFormRace()->spellList; pracespells && pracespells->m_item; pracespells = pracespells->m_pkNext)
        {
            SpellItem* pspell = pracespells->m_item;
            MagicItem* pMagic = pspell;
            if (pMagic->GetSpellType() != MagicSystem::ABILITY && pMagic->GetSpellType() != MagicSystem::DISEASE &&
                (pCaster->CheckCast((MagicItem*)pMagic, 0, 0, false) || !abCheckCast))
                pallSpells->AddHead(pspell);
        }
    }
    BSSimpleList<SpellItem*>* pleveledSpells = pCurrentProcess->GetLeveledSpells(this, false);
    while (pleveledSpells)
    {
        if (!pleveledSpells->m_pkNext && !pleveledSpells->m_item)
            break;
        SpellItem* pspell = pleveledSpells->m_item;
        if (pspell && (pCaster->CheckCast((MagicItem*)static_cast<MagicItem*>(pspell), 0, 0, false) || !abCheckCast))
            pallSpells->AddHead(pspell);
        pleveledSpells = pleveledSpells->m_pkNext;
    }
    BSSimpleList<SpellItem*>* pspells = new BSSimpleList<SpellItem*>;
    for (BSSimpleList<SpellItem*>* pAlltemp = pallSpells; pAlltemp && pAlltemp->m_item; pAlltemp = pAlltemp->m_pkNext)
    {
        if (pAlltemp && pAlltemp->m_item)
        {
        SpellItem* pspell = pAlltemp->m_item;
        EffectItem* peffectitem = pspell->GetCostliestEffect((MagicSystem::Range)3, false);
        EffectItemList* plist = pspell;
        switch (eSpellType)
        {
        case POTYPE_SPELL:
            pspells->AddHead(pspell);
            break;
        case POTYPE_SPELL_MYSTICISM:
            if (peffectitem->GetEffectSetting()->data.iMagicSchool == MagicSystem::MYSTICISM)
                pspells->AddHead(pspell);
            break;
        case POTYPE_SPELL_RESTORATION:
            if (peffectitem->GetEffectSetting()->data.iMagicSchool == MagicSystem::RESTORATION)
                pspells->AddHead(pspell);
            break;
        case POTYPE_SPELL_RANGED:
            if (peffectitem->data.iRange == 2)
                pspells->AddHead(pspell);
            break;
        case POTYPE_SPELL_ALTERATION:
            if (peffectitem->GetEffectSetting()->data.iMagicSchool == MagicSystem::ALTERATION)
                pspells->AddHead(pspell);
            break;
        case POTYPE_SPELL_CONJURATION:
            if (peffectitem->GetEffectSetting()->data.iMagicSchool == MagicSystem::CONJURATION)
                pspells->AddHead(pspell);
            break;
        case POTYPE_SPELL_DESTRUCTION:
            if (peffectitem->GetEffectSetting()->data.iMagicSchool == MagicSystem::DESTRUCTION)
                pspells->AddHead(pspell);
            break;
        case POTYPE_SPELL_ILLUSION:
            if (peffectitem->GetEffectSetting()->data.iMagicSchool == MagicSystem::ILLUSION)
                pspells->AddHead(pspell);
            break;
        case POTYPE_SPELL_SELF:
            if (peffectitem->data.iRange != 0)
                break;
            if (aeEffect == (UInt32)-1)
            {
                pspells->AddHead(pspell);
                break;
            }
            for (EffectItemList* pList = plist; pList; pList = static_cast<EffectItemList*>(pList->m_pkNext))
            {
                if (!pList->m_pkNext && !pList->m_item)
                    break;
                if (pList->m_item->GetEffectSetting()->GetEffectID() == aeEffect)
                    pspells->AddHead(pspell);
            }
            break;
        case POTYPE_SPELL_TOUCH:
            if (peffectitem->data.iRange == 1)
                pspells->AddHead(pspell);
            break;
        }
        }
    }
    UInt32 uiRand = Random();
    if (pspells && pspells->m_item)
    {
        UInt32 uiCount = pspells->ItemsInList();
        SInt32 irand = uiRand % uiCount;
        SInt32 inum = 0;
        for (BSSimpleList<SpellItem*>* pTemp = pspells; pTemp && pTemp->m_item; pTemp = pTemp->m_pkNext)
        {
            MagicItem* pMagic = pTemp->m_item;
            if (pCaster->CheckCast((MagicItem*)pMagic, 0, 0, false) || !abCheckCast)
            {
                pCurrentProcess->SetCurrentPackageSpell((MagicItem*)pMagic);
                if (irand <= inum)
                    break;
                inum++;
            }
        }
    }
    pspells->RemoveAll();
    pallSpells->RemoveAll();
    delete pallSpells;
    delete pspells;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E9690 XB1.2.1 0x82391FC8 PC1.2 0x005E94E0 PC1.1 0x005D57B0 PC1.0 0x005D5900 XB1.0 ?.
void Actor::ClearProcessItems()
{
    if (GetCurrentAIProcess())
    {
        GetCurrentAIProcess()->SetCurrentWeapon(0, 0);
        pCurrentProcess->SetCurrentAmmo(0);
        pCurrentProcess->SetCurrentTorch(0);
        pCurrentProcess->SetCurrentShield(0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E1370 XB1.2.1 ? PC1.2 0x005E1170 PC1.1 0x005D5DC0 PC1.0 0x005D5F10 XB1.0 ?.
void Actor::SetVisibilityMask(bool abVal, SInt32 aiVisMask)
{
    UInt32 flags;
    if (abVal)
        flags = iVisFlags | aiVisMask;
    else
        flags = this->iVisFlags & ~aiVisMask;
    this->iVisFlags = flags;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EB400 XB1.2.1 0x82368550 PC1.2 0x005EB240 PC1.1 0x005DEC80 PC1.0 0x005DEDA0 XB1.0 ?.
bool Actor::MoveToSafePoint()
{
    bool moved = false;
    if (CanMove() && !SwimsOnly())
    {
        bool bMove = true;
        TESPackage* ppack;
        if (pCurrentProcess && (ppack = pCurrentProcess->pCurrentPackage) != 0 && ppack->IsActorAtLocation(this, 0, -1.0f))
        {
            if (ppack->GetPackType() == 6 && ppack->GetLocationReference(this)
                && ppack->GetLocationReference(this)->GetObjectReference() == pXMarkerHeading)
                bMove = false;
            else if (ppack->GetPackageLocation() && ppack->pPackLoc->GetLocType() == PLT_EDITORLOC && !ppack->GetLocationRadius())
                bMove = false;
        }
        if (bMove)
        {
            NiPoint3 dest = GetLocationOnReference();
            TESObjectCELL* pparentcell = GetParentCell();
            if (pparentcell)
                dest = GetaPointOnThePathGrid(dest, GetParentCell(), 0, 0, 0);
            TESObjectREFR::SetLocationOnReference(dest);
            moved = true;
        }
    }
    return moved;
}

// Point at weapon reach in front of the weapon node, in world space.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E6A40 XB1.2.1 0x82389288 PC1.2 0x005E6890 PC1.1 0x005DAB60 PC1.0 0x005DAC80 XB1.0 ?.
NiPoint3 Actor::GetWeaponPosition()
{
    NiNode* pav = (NiNode*)Get3D();
    if (!pav)
    {
        return NiPoint3::ZERO;
    }
    ItemChange* pweapon = pCurrentProcess->GetCurrentWeapon(1);
    float freach;
    if (pweapon)
    {
        float weaponReach = ((TESObjectWEAP*)pweapon->pContainerObj)->GetData()->fReach;
        freach = CombatFormulas::CalcWeaponReach(weaponReach);
    }
    else
        freach = 0.0f;
    NiAVObject* pobj = (NiAVObject*)BSUtilities::GetObjectByName(pav, bipedBoneName[3]);
    if (!pobj)
    {
        return NiPoint3::ZERO;
    }
    NiTransform parentTrans;
    pav->GetWorldTransform().Invert(parentTrans);
    NiTransform trans = parentTrans * pobj->GetWorldTransform();
    NiPoint3 offset;
    offset.x = 0.0f;
    offset.y = freach;
    offset.z = 0.0f;
    NiPoint3 result = trans * offset;
    return result;
}

// GLOBAL PC1.2.1 0x00B37478 XB1.2.1 ? PC1.2 0x00B37478 PC1.1 0x00AF6A1C PC1.0 0x00ADDD40 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fJumpFallTimeMin;

// GLOBAL PC1.2.1 0x00B37468 XB1.2.1 ? PC1.2 0x00B37468 PC1.1 0x00AF6FF4 PC1.0 0x00ADE098 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fJumpFallTimeMult;

// GLOBAL PC1.2.1 0x00B37460 XB1.2.1 ? PC1.2 0x00B37460 PC1.1 0x00AF6928 PC1.0 0x00ADD8B8 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fJumpFallTimeBase;

// GLOBAL PC1.2.1 0x00B37488 XB1.2.1 ? PC1.2 0x00B37488 PC1.1 0x00AF6C50 PC1.0 0x00ADDDD0 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fJumpFallSkillMult;

// GLOBAL PC1.2.1 0x00B37480 XB1.2.1 ? PC1.2 0x00B37480 PC1.1 0x00AF6708 PC1.0 0x00ADD8B0 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fJumpFallSkillBase;

// GLOBAL PC1.2.1 0x00B37490 XB1.2.1 ? PC1.2 0x00B37490 PC1.1 0x00AF6D80 PC1.0 0x00ADDED8 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> gs_fJumpFallRiderMult;

// Whether a node is in view.


#include "TESShared/BSTimer.h"
#include "TESShared/BipedAnim.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F1330 XB1.2.1 0x82394FF0 PC1.2 0x005F1170 PC1.1 0x005DE120 PC1.0 0x005DE240 XB1.0 ?.
bool Actor::CanSkipActorUpdate()
{
    if (GetQuestObject())
        return false;
    BaseProcess* pCurrentProcess = this->pCurrentProcess;
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (!ppack || (ppack->GetPackType() == 5 && pCurrentProcess->iCurrentProcedureIndex) || (ppack->GetPackType() == 6 && pCurrentProcess->iCurrentProcedureIndex))
    {
        if (pCurrentProcess->GetForceNextUpdate())
        {
            this->pCurrentProcess->SetForceNextUpdate(false);
            return false;
        }
        NiNode* pnode = (NiNode*)Get3D();
        if (pnode && pnode->IsFadeNode() && !((BSFadeNode*)pnode)->ShouldUpdate(Main::spWorldRoot->GetCamera(), 0.8f))
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1A50 XB1.2.1 0x82364CF0 PC1.2 0x005E18B0 PC1.1 0x005D1BB0 PC1.0 0x005D1D40 XB1.0 ?.
char Actor::GetLastTurn()
{
    char result = 0;
    if (pCurrentProcess && !pCurrentProcess->GetProcessLevel())
    {
        HighProcess* pproc = (HighProcess*)pCurrentProcess;
        if (pproc)
            result = pproc->GetLastTurn();
    }
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E1A80 XB1.2.1 0x82364D68 PC1.2 0x005E18E0 PC1.1 0x005D1BE0 PC1.0 0x005D1D70 XB1.0 ?.
void Actor::SetLastTurn(char acVal)
{
    if (pCurrentProcess && !pCurrentProcess->GetProcessLevel())
    {
        HighProcess* pproc = (HighProcess*)pCurrentProcess;
        if (pproc)
            pproc->cLastTurn = acVal;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1E90 XB1.2.1 0x823658C8 PC1.2 0x005E1CF0 PC1.1 0x005D6800 PC1.0 0x005D6920 XB1.0 ?.
bool Actor::SwimsOnly()
{
    return !DoesWalk() && DoesSwim() && !DoesFly();
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool HasNoSpeed(Actor* actor)
{
    return actor->GetActorValue(ActorValue::SPEED) == ActorValue::STRENGTH;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F12D0 XB1.2.1 ? PC1.2 0x005F1110 PC1.1 0x005DDF00 PC1.0 0x005DE020 XB1.0 ?.
void Actor::CheckInCombat()
{
    bhkCharacterController* pcon = GetCharController();
    if (!pcon)
        return;
    bool unk = IsInCombat(true) ? true : HasNoSpeed(this);
    if (unk)
        pcon->iFlags |= 0x4000;
    else
        pcon->iFlags &= ~0x4000;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1F40 XB1.2.1 ? PC1.2 0x005E1DA0 PC1.1 0x005D1C60 PC1.0 0x005D1DF0 XB1.0 ?.
TESWorldSpace* Actor::GetEditorLocationWorld()
{
    TESForm* location = pEditorLocForm;
    TESWorldSpace* pworld = 0;
    if (location && location->GetFormType() == WRLD_ID)
        pworld = (TESWorldSpace*)location;
    return pworld;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E0630 XB1.2.1 0x8236BE10 PC1.2 0x005E0420 PC1.1 0x005D2420 PC1.0 0x005D25B0 XB1.0 ?.
bool Actor::CheckMoveMode(UInt16 asMovementFlags)
{
    bool bretval = false;
    if (pCurrentProcess && (asMovementFlags & pCurrentProcess->GetMoveMode()))
        bretval = true;
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0970 XB1.2.1 ? PC1.2 0x005E0760 PC1.1 0x005D3710 PC1.0 0x005D38A0 XB1.0 ?.
float Actor::GetSpellCost(MagicItem* apSpell)
{
    return apSpell->GetCost(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E5480 XB1.2.1 ? PC1.2 0x005E52E0 PC1.1 0x005D3AA0 PC1.0 0x005D3C30 XB1.0 ?.
bool Actor::GetShouldCheckMagicNode()
{
    BaseProcess* proc = pCurrentProcess;
    if (proc)
        return proc->GetShouldCheckMagicNode();
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0A60 XB1.2.1 ? PC1.2 0x005E0850 PC1.1 0x005D3C50 PC1.0 0x005D3DD0 XB1.0 ?.
float Actor::GetFatigue()
{
    return GetActorFloatValue(ActorValue::FATIGUE);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F6020 XB1.2.1 0x82383460 PC1.2 0x005F5E60 PC1.1 0x005E9FC0 PC1.0 0x005EA0B0 XB1.0 ?.
void Actor::Resurrect(bool abResetInventory, bool abAttach3D, bool abGetupResurect)
{
    SetDelete(false);
    m_Extra.RemoveSavedMovementData();
    bSetOnDeath = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (abGetupResurect && Get3D())
#else
    if (abGetupResurect && Get3D() && GetParentCell() && tes->IsCellLoaded(GetParentCell(), true))
#endif
    {
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
        float currentvalue = GetActorFloatValue(ActorValue::HEALTH);
        float fadd = GetBaseActorValue(ActorValue::HEALTH) - currentvalue;
        GameModActorValue(ActorValue::HEALTH, fadd, 0);
        GetCharController()->SetPosition(GetLocationOnReference());
        pCurrentProcess->SetCharController(0);
        InitHavok();
        if (pCurrentProcess)
            pCurrentProcess->SetKnockState(KNOCK_STATE_OUT);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        Animation* panim = GetAnimation();
        if (panim)
            panim->ZeroGlobalTransform();
#endif
        return;
    }
    pScriptModifiers.DeleteAllModifiers();
    SetLifeState(ACTOR_LIFE_STATE_ALIVE);
    bDeadFlag = 0;
    if (this != pPlayer)
    {
        if (pCurrentProcess)
            g_processManager.RemoveReference(this, pCurrentProcess->GetProcessLevel());
        delete pCurrentProcess;
        pCurrentProcess = new LowProcess;
    }
    if (abResetInventory)
        ResetInventory(false);
    if (this == pPlayer)
        return;
    TESObjectCELL* pcell = GetParentCell();
    if (pcell && tes->IsCellLoaded(pcell, false) && abAttach3D)
    {
        pModelLoader->QueueReference(this, tes->GetCellPriority(pcell, 0));
        if (pcell->GetAttached())
            MovetoHigh();
        else
            MovetoMiddleHigh();
        return;
    }
    switch (GetDesiredProcessLevel())
    {
    case PROCESS_TYPE_HIGH:
        MovetoHigh();
        break;
    case PROCESS_TYPE_MIDDLE_HIGH:
        MovetoMiddleHigh();
        break;
    case PROCESS_TYPE_MIDDLE_LOW:
        MovetoMiddleLow();
        break;
    case PROCESS_TYPE_LOW:
        g_processManager.AddReference(this, PROCESS_TYPE_LOW, 0, 0, 0);
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0E10 XB1.2.1 ? PC1.2 0x005E0C00 PC1.1 0x005D48B0 PC1.0 0x005D4A30 XB1.0 ?.
void Actor::SetAlert(bool abflag)
{
    if (pCurrentProcess)
        pCurrentProcess->SetAlert(abflag);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0E30 XB1.2.1 ? PC1.2 0x005E0C20 PC1.1 0x005D48D0 PC1.0 0x005D4A50 XB1.0 ?.
bool Actor::GetAlert()
{
    if (pCurrentProcess)
        return pCurrentProcess->GetAlert();
    return false;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x005EFAE0 XB1.2.1 0x82389E08 PC1.2 0x005EF920 PC1.1 0x005E3630 PC1.0 0x005E3790 XB1.0 ?.
bhkCharacterController* Actor::Move(float afDeltaTime, NiPoint3& arDeltaMove, UInt32 aiMoveDir)
{
    if (IsInDialoguewithPlayer() && !(aiMoveDir & 0x3F))
        return 0;
    if (pCurrentProcess)
    {
        PathMiddleHigh* ppathsystem = 0;
        if (pCurrentProcess->GetPathSystem() && pCurrentProcess->GetPathSystem()->GetPathLevel() == PATH_HIGH)
            ppathsystem = (PathMiddleHigh*)pCurrentProcess->GetPathSystem();
        bhkCharacterController* pcon = GetCharController();
        if (pcon)
        {
            if (ppathsystem && !ppathsystem->IsHighPathTargetListEmpty() && pcon->IsSwimming())
            {
                NiPoint3 goal = ppathsystem->GetCurrentHighTargetCoord();
                NiPoint3 current = GetLocationOnReference();
                NiPoint3 delta = current - goal;
                delta.Unitize();
                SetLooking(delta.z * 1.5707963705062866f);
            }
                    if (pcon->getState() == 5 && GetRider())
            {
                if (arDeltaMove.y > 0.0f)
                    SetLooking(-0.17453292f);
                else
                    SetLooking(0.17453292f);
            }
            bhkAvoidBox* pab = pcon->spAvoidBox;
            if (pab)
            {
                float fcheck = 0.0f;
                float fplayerdist = pPlayer->GetDistanceFromPoint(*((NiPoint3*)&GetLocationOnReference()));
                if (!NodeInFrustum((NiNode*)Get3D(), (NiCamera*)Main::spWorldRoot->GetCamera()))
                    fplayerdist += 1000.0f;
                if (fplayerdist > 1000.0f)
                {
                    if (fplayerdist < 4096.0f)
                        fcheck = 10.0f;
                    else if (fplayerdist < 8192.0f)
                        fcheck = 25.0f;
                    else
                        fcheck = 50.0f;
                }
                pab->SetCheckDistance(fcheck * 0.1428767293691635f);
            }
        }
    }
    bhkCharacterController* pcc = MobileObject::Move(afDeltaTime, arDeltaMove, aiMoveDir);
    bool bHit = false;
    if (pcc)
        bHit = pcc->QHitDamage();
    if (bHit)
    {
#ifdef VIBLIVION_OBSE
        OBSEHooks::FallImpact(this);
#endif
        pcc->ClearFlag(bhkCharacterController::HITDAMAGE);
        float fall = pcc->fDamageTime;
        pcc->fDamageTime = 0.0f;
        if (fall >= gs_fJumpFallTimeMin.uValue.f)
        {
            float damage = fall * gs_fJumpFallTimeMult.uValue.f + gs_fJumpFallTimeBase.uValue.f;
            bhkCharacterController* pcon = pcc;
            Actor* rider = GetRider();
            if (rider && rider->GetCharController())
                pcon = rider->GetCharController();
            float scale = pcon->fAcrobatics * gs_fJumpFallSkillMult.uValue.f + gs_fJumpFallSkillBase.uValue.f;
            scale *= damage;
            bool immune = false;
            TESForm* base = GetObjectReference();
            if (base && IsActor())
                immune = static_cast<TESActorBase*>(base)->DoesFly();
            if (!immune && !GetHorse() && GetSitSleepState())
                immune = true;
            if (!GetHorse() && !immune)
            {
                UseSkill(ActorValue::ACROBATICS, SA_FALL, 0.0f);
                DoDamage(scale, 0.0f, 0);
                TriggerPain(true, true);
                if (rider)
                {
                    if (*gs_fJumpFallRiderMult.GetFloatPtr() > 0.0f)
                    {
                        rider->UseSkill(ActorValue::ACROBATICS, SA_FALL, 0.0f);
                        float* pMult = gs_fJumpFallRiderMult.GetFloatPtr();
                        rider->DoDamage(scale * *pMult, 0.0f, 0);
                        rider->TriggerPain(true, true);
                    }
                }
            }
        }
    }
    return pcc;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Actor::DoesWalk()
{
    TESActorBase* base = 0;
    TESForm* form = GetObjectReference();
    if (form && IsActor())
        base = static_cast<TESActorBase*>(form);
    return base->DoesWalk();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E10A0 XB1.2.1 0x8238D250 PC1.2 0x005E0E90 PC1.1 0x005D4FA0 PC1.0 0x005D5120 XB1.0 ?.
DETECTION_LEVEL Actor::GetDetectionLevelValue(Actor* apActor)
{
    UInt32 result = 0;
    if (pCurrentProcess)
    {
        DetectionState* pstate = pCurrentProcess->GetDetectionState(apActor);
        if (pstate)
            result = pstate->eDetectionLevel;
    }
    return (DETECTION_LEVEL)result;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F0D60 XB1.2.1 0x82392990 PC1.2 0x005F0BA0 PC1.1 0x005DD750 PC1.0 0x005DD870 XB1.0 ?.
bool Actor::GetShowHealthBar()
{
    bool bflag = false;
    if (this == pPlayer)
        return false;
    if (!bHealthBarShowing.uValue.b || GetHealth() >= (SInt32)GetActorBase(false)->GetHealth())
        return false;
    {
    {
    if (!IsDead(false) && pCurrentProcess && !pCurrentProcess->GetProcessLevel())
    {
    NiCamera* pcam = Main::spWorldRoot->GetCamera();
    NiNode* pp = (NiNode*)NiObject::DynamicCast(&NiNode::ms_RTTI, Get3D());
    if (NodeInFrustum(pp, pcam)
        && GetDistanceFromReference(pPlayer, 0) <= 700.0f)
    {
        NiPoint3 movedir = (*((NiPoint3*)&GetLocationOnReference()) - pPlayer->GetLocationOnReference());
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore;
        float ftargetangledelta = fabs(PathHigh::GetActorAngleDelta(pPlayer, ftargetangle, fignore));
        if (ftargetangledelta < 1.5707963705062866f)
            bflag = true;
    }
    }
    }
    }
    return bflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1C30 XB1.2.1 0x82365628 PC1.2 0x005E1A90 PC1.1 0x005D6600 PC1.0 0x005D6720 XB1.0 ?.
bool Actor::DoesSwim()
{
    TESActorBase* base = GetActorBase(false);
    return base->DoesSwim();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1CF0 XB1.2.1 0x82365768 PC1.2 0x005E1B50 PC1.1 0x005D6690 PC1.0 0x005D67B0 XB1.0 ?.
bool Actor::GetUseWeaponShield()
{
    TESActorBase* base = GetActorBase(false);
    return base->GetUseWeaponShield();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1F90 XB1.2.1 ? PC1.2 0x005E1DF0 PC1.1 0x005D6A60 PC1.0 0x005D6B80 XB1.0 ?.
SInt32 Actor::GetActorBaseEnergyLevel()
{
    TESActorBase* base = GetActorBase(false);
    return base->GetEnergy();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E02B0 XB1.2.1 ? PC1.2 0x005E00A0 PC1.1 0x005D1DB0 PC1.0 0x005D1F40 XB1.0 ?.
void Actor::EndMovement()
{
    if (pCurrentProcess)
        pCurrentProcess->EndMoveMessage(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0510 XB1.2.1 0x8236BA40 PC1.2 0x005E0300 PC1.1 0x005D22A0 PC1.0 0x005D2430 XB1.0 ?.
bool Actor::IsRunning()
{
    if (pCurrentProcess && (pCurrentProcess->GetMoveMode() & 0x200))
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E05D0 XB1.2.1 ? PC1.2 0x005E03C0 PC1.1 0x005D23C0 PC1.0 0x005D2550 XB1.0 ?.
void Actor::ClearMoveModeAll()
{
    if (pCurrentProcess)
        pCurrentProcess->SetMoveMode(0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E3DC0 XB1.2.1 ?PC1.2 0x005E3C20 PC1.1 0x005D2DC0 PC1.0 0x005D2F50 XB1.0 ?.
PackageLocation* Actor::GetCurrentPackageLocation()
{
    if (pCurrentProcess)
    {
        TESPackage* ppack = pCurrentProcess->GetPackageThatIsRunning();
        if (ppack)
            return ppack->pPackLoc;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4080 XB1.2.1 ? PC1.2 0x005E3EE0 PC1.1 0x005D2F20 PC1.0 0x005D30B0 XB1.0 ?.
const char* Actor::GetCurrentPackageType()
{
    if (pCurrentProcess && pCurrentProcess->pCurrentPackage)
        return PackageTypeNames[(SInt8)pCurrentProcess->pCurrentPackage->GetPackType()];
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4400 XB1.2.1 0x82374F30 PC1.2 0x005E4260 PC1.1 0x005D32C0 PC1.0 0x005D3450 XB1.0 ?.
ItemChange* Actor::GetBestFoodItem()
{
    ItemChange* item = 0;
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
        item = pinventory->GetBestFood();
    return item;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4420 XB1.2.1 0x82374F98 PC1.2 0x005E4280 PC1.1 0x005D32E0 PC1.0 0x005D3470 XB1.0 ?.
SInt32 Actor::GetGoldAmount()
{
    SInt32 amount = 0;
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
        amount = pinventory->GetGoldAmount();
    return amount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0A70 XB1.2.1 ? PC1.2 0x005E0860 PC1.1 0x005D3E80 PC1.0 0x005D4000 XB1.0 ?.
void Actor::ClearProcessAquireList()
{
    if (pCurrentProcess)
        pCurrentProcess->ClearAquireList();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6B70 XB1.2.1 0x82389CD0 PC1.2 0x005E69C0 PC1.1 0x005D4920 PC1.0 0x005D4AA0 XB1.0 ?.
bool Actor::IsinSpectator()
{
    TESPackage* pbasepack = GetCurrentPackage();
    if (pbasepack && pbasepack->GetPackType() == 0x13)
        return true;
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E8870 XB1.2.1 ? PC1.2 0x005E86C0 PC1.1 0x005D5260 PC1.0 0x005D53B0 XB1.0 ?.
bool Actor::OffersServicesPackage()
{
    TESPackage* ppack = m_Extra.GetPackageExtra();
    if (ppack && (ppack->PackData.iPackFlags & 1))
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E8E30 XB1.2.1 ? PC1.2 0x005E8C80 PC1.1 0x005DC960 PC1.0 0x005DCA80 XB1.0 ?.
void Actor::SetUnConscious(bool abFlag)
{
    if (abFlag)
        SetLifeState(ACTOR_LIFE_STATE_UNCONSCIOUS);
    else if (eLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS)
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
}

// Refreshes the inventory menus.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E21D0 XB1.2.1 ? PC1.2 0x005E2030 PC1.1 - PC1.0 - XB1.0 ?.
void Actor::RemoveDispostionModifierForActor(Actor* apActor)
{
    for (BSSimpleList<DispositionModifier*>* plist = &DispModifierList; plist; plist = plist->m_pkNext)
    {
        DispositionModifier* pmod = plist->m_item;
        if (!pmod)
            return;
        if (pmod->pactormodified == apActor)
        {
            plist->Remove(pmod);
            ::operator delete(pmod);
            return;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E0340 XB1.2.1 ? PC1.2 0x005E0130 PC1.1 0x005D1E40 PC1.0 0x005D1FD0 XB1.0 ?.
void Actor::GetMissedPacks(BSSimpleList<TESPackage*>* apPacks, float afStartdate)
{
    float fhour = appCalendar.GetHour();
    TESAIForm::GetMissedPackages(this, apPacks, afStartdate, fhour);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E34B0 XB1.2.1 0x823677F0 PC1.2 0x005E3310 PC1.1 0x005D2370 PC1.0 0x005D2500 XB1.0 ?.
bool Actor::IsAllowedToFall()
{
    bool bretval = false;
    if (pCurrentProcess)
    {
        TESPackage* ppack = pCurrentProcess->pCurrentPackage;
        if (!ppack || ppack->IsInterruptPackage())
            ppack = m_Extra.GetPackageExtra();
        if (ppack && ppack->GetAllowFalls())
            bretval = true;
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E4A40 XB1.2.1 0x82376128 PC1.2 0x005E48A0 PC1.1 0x005D36D0 PC1.0 0x005D3860 XB1.0 ?.
void Actor::PayGoldToActor(Actor* apRef, SInt32 aiamount)
{
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    pinventory->RemoveGold(this, aiamount, apRef);
    if (this == pPlayer)
        Interface::UpdateInventory(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EDEC0 XB1.2.1 0x8237F4B0 PC1.2 0x005EDD00 PC1.1 0x005E1EE0 PC1.0 0x005E2000 XB1.0 ?.
void Actor::NonCombatHit(bool abPowerAttack, ArrowProjectile* apArrow, Actor* apTarget)
{
    if (iShowHitVector.uValue.i > 1 && !apArrow)
    {
        NiColorA arcl;
        if (IsPc())
            arcl = NiColorA(0.0f, 0.0f, 1.0f, 1.0f);
        else
            arcl = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);
        NiPoint3 hitVector;
        NiPoint3 stopPos;
        NiNode* pav = (NiNode*)Get3D();
        if (pav)
        {
            hitVector = pav->GetWorldTransform() * *pCurrentProcess->GetWeaponLastPos();
            stopPos = pav->GetWorldTransform() * GetWeaponPosition();
        }
        NiPoint3 dir;
        dir = stopPos - hitVector;
        dir.Unitize();
        NiAVObject* parrow = BSTestObjects::CreateDirArrow(dir * 800.0 * 0.1f, &arcl);
        parrow->m_kLocal.m_Translate = stopPos;
        NiVertexColorProperty* pvp = new NiVertexColorProperty;
        pvp->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
        pvp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
        parrow->AttachProperty(pvp);
        NiZBufferProperty* pzp = new NiZBufferProperty;
        pzp->SetZBufferTest(false);
        pzp->SetZBufferWrite(true);
        parrow->AttachProperty(pzp);
        tes->AddTempDebugObject(parrow, fHitVectorDelay.uValue.f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0AC0 XB1.2.1 ? PC1.2 0x005E08B0 PC1.1 0x005D4230 PC1.0 0x005D43B0 XB1.0 ?.
float Actor::GetAlphaMult()
{
    float result;
    if (pCurrentProcess)
        result = pCurrentProcess->GetAlphaMult();
    else
        result = 1.0f;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0DD0 XB1.2.1 0x82386D90 PC1.2 0x005E0BC0 PC1.1 0x005D4770 PC1.0 0x005D48F0 XB1.0 ?.
float Actor::GetDispositionForEmotions()
{
    if (pCurrentProcess)
        return pCurrentProcess->GetEmotionsDispostion(this, pCurrentProcess->GetCurrentHeadTrackTarget());
    return 50.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E6BC0 XB1.2.1 0x82389D50 PC1.2 0x005E6A10 PC1.1 0x005D4970 PC1.0 0x005D4AF0 XB1.0 ?.
bool Actor::IsWaiting()
{
    TESPackage* ppack = GetCurrentPackage();
    if (ppack)
    {
        UInt32 index = ppack->ePROCEDURE_TYPE;
        if (index != -1
            && (ppack->GetWaiting() || Procedure_Action[index][pCurrentProcess->GetProcedureIndexPackingRunning()] == 0xD))
            return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E7BE0 XB1.2.1 0x8238DCF8 PC1.2 0x005E7A30 PC1.1 0x005DBA10 PC1.0 0x005DBB30 XB1.0 ?.
void Actor::AlertAccompanyToPackageChange()
{
    ExtraFollower* pfollow = m_Extra.GetFollowerExtra();
    if (pfollow)
    {
        for (BSSimpleList<Actor*>* ptemp = pfollow->pActorlist; ptemp && ptemp->GetItem(); ptemp = ptemp->m_pkNext)
        {
            Actor* pactor = ptemp->GetItem();
            TESPackage* ppack;
            if (pactor->GetCurrentAIProcess() && (ppack = pactor->GetCurrentAIProcess()->GetPackageThatIsRunning()) && ppack->GetPackType() == 7)
                pactor->pCurrentProcess->SetProcedureIndexRunning(0);
        }
    }
}

// The default combat style.

// FUNCTION PC1.2.1 0x005F13D0 XB1.2.1 0x82364A08 PC1.2 0x005F1210 PC1.1 0x005DE3D0 PC1.0 0x005DE4F0 XB1.0 ?.
Actor::~Actor()
{
    if (!GetTemporary())
    {
        pPlayer->RemoveActorFromPlayercombatList(this);
        if (GetCurrentAIProcess())
        {
            WadingWaterData* pwaterdat = pCurrentProcess->GetWadingWaterData();
            if (pwaterdat)
                pwaterdat->bRemoveMe = true;
        }
        BSSimpleList<DispositionModifier*>* plist = &DispModifierList;
        while (plist)
        {
            if (!plist->GetItem())
                break;
            operator delete(plist->m_item);
                    plist = plist->m_pkNext;
        }
        this->DispModifierList.RemoveAll();
        g_processManager.LipBackgroundManager.CancelLipFile(this);
        Actor::EndInterruptPackage();
        bool unloading = pDataHandler->GetClearingData();
        if (!unloading)
        {
            if (pPathBuilder)
                pPathBuilder->RemovePathForActor(this);
            CleanUpOtherMobileObjects(true);
            g_processManager.ReferDestructorNullOut(this);
            SpectatorEventsRunning.RemoveActor(this);
            g_processManager.NullOutActorInCrimeList(this);
            if (GetCurrentAIProcess())
            {
                if (pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH || !pCurrentProcess->GetProcessLevel())
                {
                    BSShaderAccumulator* result = BSShaderManager::GetAccumulator();
                    if (result)
                        result->RemoveBoundVolume(GetFormID());
                    UnloadPermanentMagic();
                }
                CheckSummonedActor();
            }
        }
        g_processManager.RemoveActorFromTempChangeList(this);
        DeleteCastPowers();
        pScriptModifiers.DeleteAllModifiers();
        Set3D(0);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1CB0 XB1.2.1 0x823656D0 PC1.2 0x005E1B10 PC1.1 0x005D6660 PC1.0 0x005D6780 XB1.0 ?.
bool Actor::FightsInWater()
{
    TESActorBase* actorBase = GetActorBase(false);
    return actorBase->FightsInWater();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1FD0 XB1.2.1 ? PC1.2 0x005E1E30 PC1.1 0x005D6AA0 PC1.0 0x005D6BC0 XB1.0 ?.
UInt16 Actor::GetLevel()
{
    TESActorBase* actorBase = GetActorBase(false);
    return actorBase->GetLevel();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3350 XB1.2.1 0x8236B8C0 PC1.2 0x005E31B0 PC1.1 0x005D82F0 PC1.0 0x005D8410 XB1.0 ?.
bool Actor::CanMove()
{
    if (IsParalyzed() || IsDead(false) || IsKnockedOut() || IsRestrained() || eLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS)
        return false;
    return GetSitSleepState() ? false : true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0590 XB1.2.1 0x8236BC10 PC1.2 0x005E0380 PC1.1 0x005D2330 PC1.0 0x005D24C0 XB1.0 ?.
bool Actor::IsTurning()
{
    if (pCurrentProcess && (pCurrentProcess->GetMoveMode() & 0x30))
        return true;
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6E00 XB1.2.1 0x8238A7D8 PC1.2 0x005E6C50 PC1.1 0x005D4BF0 PC1.0 0x005D4D70 XB1.0 ?.
void Actor::UnlockLockDoorsProcedure()
{
    if (!pCurrentProcess || IsDead(false))
        return;
    TESPackage* pCurrentPackage = pCurrentProcess->pCurrentPackage;
    if (!pCurrentPackage || !GetParentCell() || pCurrentPackage->IsInterruptPackage())
        return;
    if (pCurrentPackage->GetLockDoorsAtStart())
        pDataHandler->EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 5000.0f, GetLocationOnReference(), 5000.0f, LowProcess::LockDoorsatLocation, (intptr_t)this);
    else if (pCurrentPackage->GetUnlockDoorsAtStart())
        pDataHandler->EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 5000.0f, GetLocationOnReference(), 5000.0f, LowProcess::UnLockDoorsatLocation, (intptr_t)this);
    if (!pCurrentPackage->IsActorAtLocation(this, false, -1.0f) || pCurrentProcess->GetLockedLocation())
        return;
    if (pCurrentPackage->GetLockDoorsAtLocation())
    {
        pDataHandler->EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 5000.0f, GetLocationOnReference(), 5000.0f, LowProcess::LockDoorsatLocation, (intptr_t)this);
        pCurrentProcess->SetLockedLocation(1);
    }
    else if (pCurrentPackage->GetUnlockDoorsAtLocation())
        pDataHandler->EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 5000.0f, GetLocationOnReference(), 5000.0f, LowProcess::UnLockDoorsatLocation, (intptr_t)this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E6FA0 XB1.2.1 0x8238BA30 PC1.2 0x005E6DF0 PC1.1 0x005D4DF0 PC1.0 0x005D4F70 XB1.0 ?.
bool Actor::IsEating()
{
    bool bflag = false;
    if (pCurrentProcess)
    {
        TESPackage* ppack = pCurrentProcess->pCurrentPackage;
        if (ppack && ppack->GetPackType() == 3)
        {
            UInt32 index = ppack->ePROCEDURE_TYPE;
            if (Procedure_Action[index][pCurrentProcess->GetProcedureIndexPackingRunning()] == 5)
                bflag = true;
        }
    }
    return bflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E8EC0 XB1.2.1 ? PC1.2 0x005E8D10 PC1.1 0x005D56E0 PC1.0 0x005D5830 XB1.0 ?.
void Actor::SetGhost(bool abflag)
{
    m_Extra.SetGhost(abflag);
}

// Plays the swing-miss feedback of an attack that hit an object: the hit reaction on an actor target,
// otherwise the miss effect and an impact on the struck material.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005F05F0 XB1.2.1 0x823916E0 PC1.2 0x005F0430 PC1.1 0x005DD030 PC1.0 0x005DD150 XB1.0 ?.
void Actor::FakeWeaponHitSound(NiPoint3 aLocation, TESObjectREFR* apTarget, bhkRigidBody* apBody, MATERIAL_TYPE eTargetMat)
{
    SInt32 iMaterial;
    bhkCollisionObject* pCollision;
    if (!apBody && apTarget && apTarget->Get3D() && (pCollision = FindFirstCollisionObject(apTarget->Get3D())) != 0)
    {
        apBody = (bhkRigidBody*)(bhkWorldObject*)pCollision->spWorldObject;
        iMaterial = GetWorldObjectShape(apBody)->QMaterial();
    }
    else
        iMaterial = eTargetMat;
    ImpactMixer::COLLISION_SOUND fakeCollisionData;
    fakeCollisionData.fFriction = 0.5f;
    fakeCollisionData.pBody1 = 0;
    fakeCollisionData.cMaterialType1 = 0x1F;
    fakeCollisionData.cMaterialType2 = iMaterial;
    fakeCollisionData.Location = aLocation;
    fakeCollisionData.fVelocity = 100.0f;
    fakeCollisionData.pBody2 = apBody;
    fakeCollisionData.iID = (UInt32)(uintptr_t)apBody + (UInt32)(uintptr_t)this;
    BaseProcess* pProcess = pCurrentProcess;
    ItemChange* pcurrentWeaponItem = pProcess ? pProcess->GetCurrentWeapon(1) : 0;
    TESObjectWEAP* pcurrentWeapon = pcurrentWeaponItem ? (TESObjectWEAP*)pcurrentWeaponItem->pContainerObj : 0;
    if (apTarget && apTarget->IsActor())
    {
        ImpactMixer::PlayHitSound(this, 0.0f, 0.0f, (Actor*)apTarget, pcurrentWeapon ? (SInt8)pcurrentWeapon->GetWeaponType() : -1, -1, -1, 0, 0);
        return;
    }
    if (iMaterial != 6)
        ImpactMixer::PlayHitSound(this, 0.0f, 0.0f, this, pcurrentWeapon ? (SInt8)pcurrentWeapon->GetWeaponType() : -1, -1, -1, 1, 0);
    ImpactMixer::PlayCollisionSound(fakeCollisionData);
}

// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Knocks the target's ragdoll along the swing direction of this actor's weapon.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F0EE0 XB1.2.1 0x82393030 PC1.2 0x005F0D20 PC1.1 0x005DD8B0 PC1.0 0x005DD9D0 XB1.0 ?.
void Actor::DoWeaponKillForce(Actor* target, float damage)
{
    if (!target)
        return;
    if (target->GetObjectReference()->GetFormType() == CREA_ID && !target->HasRagDoll())
        return;
    NiNode* pNode = (NiNode*)(NiAVObject*)target->m_spData3D;
    if (!pNode)
        return;
    NiNode* p3D = (NiNode*)Get3D();
    NiPoint3 kTo = NiPoint3::ZERO;
    NiPoint3 kFrom = NiPoint3::ZERO;
    if (p3D)
    {
        kTo = p3D->m_kWorld * *pCurrentProcess->GetWeaponLastPos();
        kFrom = p3D->m_kWorld * GetWeaponPosition();
    }
    kFrom = kTo - kFrom;
    kFrom.Unitize();
    kFrom *= 2048.0f;
    kFrom.x = kFrom.x + kTo.x;
    kFrom.y += kTo.y;
    kFrom.z += kTo.z;
    float fForce = CombatFormulas::GetDeathForce(damage);
    bhkForceController::RemoveForce(pNode);
    bhkWorld::SetMotion(pNode, hkMotion::MOTION_DYNAMIC, true, false);
    pNode->Update(0.0f, false);
    union __declspec(align(16)) { float f[4]; char c[16]; } kImpulse;
    kImpulse.f[0] = (float)(kFrom.x * hkFactor);
    kImpulse.f[1] = (float)(kFrom.y * hkFactor);
    kImpulse.f[2] = (float)(kFrom.z * hkFactor);
    TESHavokUtilities::AddExplosionImpulse(pNode, *(hkVector4*)&kImpulse, fForce);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005ECCD0 XB1.2.1 0x82373E08 PC1.2 0x005ECB10 PC1.1 0x005E08C0 PC1.0 0x005E09E0 XB1.0 ?.
void Actor::DoTrap(TrapEntry* apTrap, TargetEntry* apTarget)
{
    float fdeathPushBack = 0.0f;
    float fminVelocity = 0.0f;
    float fdamage = 0.0f;
    float fpushBack = 0.0f;
    float fvelScale = 1.0f;
    bool bcontinuous = false;
    TESObjectREFR* ptrapRef = apTrap->QReference();
    Script* pscript = ptrapRef->GetExtra()->GetScript();
    if (this == pPlayer && ptrapRef && ptrapRef == pPlayer->pGrabbedObject)
        return;
    ScriptLocals* plocals;
    if (pscript && (plocals = ptrapRef->GetExtra()->GetScriptLocals()) != 0)
    {
        UInt32 itrapDamageID;
        UInt32 ilevelDamageID;
        UInt32 itrapPushBackID;
        UInt32 itrapMinVelID;
        UInt32 itrapContinuousID;
        UInt32 itrapDeathPushBackID;
        if (pscript->FindVariable("fTrapDamage", &itrapDamageID))
            fdamage = plocals->GetVariable(itrapDamageID, 0);
        if (pscript->FindVariable("fLevelledDamage", &ilevelDamageID))
        {
            double levelled = (float)plocals->GetVariable(ilevelDamageID, 0);
            fdamage = GetLevel() * levelled + fdamage;
        }
        if (pscript->FindVariable("fTrapPushBack", &itrapPushBackID))
            fpushBack = plocals->GetVariable(itrapPushBackID, 0);
        if (pscript->FindVariable("fTrapMinVelocity", &itrapMinVelID))
        {
            fminVelocity = plocals->GetVariable(itrapMinVelID, 0);
            if (fminVelocity < 0.0f)
                fminVelocity = 0.0f;
            else
                fminVelocity *= 0.1428767293691635f;
        }
        if (pscript->FindVariable("bTrapContinuous", &itrapContinuousID))
            bcontinuous = plocals->GetVariable(itrapContinuousID, 0) != 0.0;
        if (pscript->FindVariable("fTrapDeathPushBack", &itrapDeathPushBackID))
            fdeathPushBack = plocals->GetVariable(itrapDeathPushBackID, 0);
        else
            fdeathPushBack = fpushBack / 10.0;
    }
    if (!bcontinuous && apTarget->QHit())
        return;
    bhkCharacterController* pcon = GetCharController();
    const hkCollidable* collidable = apTrap->QCollidable();
    hkEntity* owner = collidable->m_broadPhaseHandle.m_type == 1 ? (hkEntity*)collidable->getOwner() : 0;
    hkVector4 trapLoc;
    hkVector4 trapVel;
    if (owner)
    {
        if (!apTarget->QHit())
        {
            trapVel = apTarget->QVelocityAtHit();
            trapLoc = apTarget->QPositionAtHit();
        }
        else
        {
            hkRigidMotion* motion = (hkRigidMotion*)owner->getMotion();
            trapVel = motion->getLinearVelocity();
            trapLoc = motion->getTransform().getTranslation();
        }
        if (fminVelocity != 0.0f && !(trapVel.length3() >= fminVelocity))
            fdamage = 0.0f;
        else if (pcon)
        {
            hkCharacterProxy* object = (hkCharacterProxy*)pcon->phkObject;
            const hkVector4& own = object ? object->getLinearVelocity() : hkVector4Zero;
            hkVector4 relative;
            relative.setSub4(own, trapVel);
            float scale = fminVelocity == 0.0f ? 10.0f : fminVelocity;
            fvelScale = relative.length3() / scale;
            if (fvelScale > 2.0f)
                fvelScale = 2.0f;
        }
    }
    else
    {
        if (!apTarget->QHit())
            trapLoc = apTarget->QPositionAtHit();
        else
            trapLoc = collidable->getTransform().getTranslation();
        NiPoint3* pos = (NiPoint3*)&GetLocationOnReference();
        hkVector4 delta;
        delta(0) = pos->x * 0.1428767293691635f;
        delta(1) = pos->y * 0.1428767293691635f;
        delta(2) = pos->z * 0.1428767293691635f;
        delta(3) = 0.0f;
        trapVel.setSub4(delta, trapLoc);
        float half = GetHeight() * 0.5;
        half = half * 0.1428767293691635f;
        trapVel(2) = half + trapVel(2);
    }
    bool bwasAlive = !IsDead(false);
    UInt32 layer = apTrap->QCollidable()->getCollisionFilterInfo() & 0x3F;
    float fresistance;
    float fmax;
    if (layer == 0x10)
    {
        fmax = GetActorFloatValue(ActorValue::RESIST_POISON) / 100.0;
        fmax = fmax < 1.0f ? fmax : 1.0f;
        fresistance = 1.0f - fmax;
    }
    else
    {
        fmax = GetActorFloatValue(ActorValue::RESIST_NORMAL_WEAPONS) / 100.0;
        fmax = fmax < 1.0f ? fmax : 1.0f;
        fresistance = 1.0f - fmax;
    }
    fdamage = fresistance * fdamage;
    if (fdamage > 0.0f)
    {
#ifdef VIBLIVION
        const float fRefTrapStep = 1.0f / 60.0f;
        const bool bUseHavokTrapStep = bhkWorld::QDeltaTime() > 0.0f
            && (bhkWorld::bFixedStepInterp || (appTimer.GetSeconds() > 0.0f && fRefTrapStep - appTimer.GetSeconds() > 1e-3f));
        if (bcontinuous)
            fdamage = (bUseHavokTrapStep ? bhkWorld::QDeltaTime() : appTimer.GetSeconds()) * fvelScale * fdamage;
#else
        if (bcontinuous)
            fdamage = appTimer.GetSeconds() * fvelScale * fdamage;
#endif
        DoDamage(fdamage, 0.0f, 0);
        float half = GetHeight() * 0.5;
        NiPoint3 up;
        up.x = half * NiPoint3::UNIT_Z.x;
        up.y = half * NiPoint3::UNIT_Z.y;
        up.z = half * NiPoint3::UNIT_Z.z;
        NiPoint3& center3D = Get3D()->m_kWorld.m_Translate;
        NiPoint3 center;
        center.x = center3D.x + up.x;
        center.y = center3D.y + up.y;
        center.z = center3D.z + up.z;
        NiPoint3 targetPos;
        HK2NI(&targetPos, &trapLoc);
        if (layer != 0x10)
        {
            CreateBlood(fdamage + fdamage, targetPos, center, NiPoint3::ZERO, 0);
            if (!bcontinuous && owner && apTarget->QMaterialAtHit() != MT_INVALID)
            {
                NiPoint3 at;
                ImpactMixer::COLLISION_SOUND collisionData;
                collisionData.Location = *HK2NI(&at, &trapLoc);
                collisionData.fVelocity = trapVel.length3() * 3.0f;
                collisionData.fFriction = 0.5f;
                collisionData.cMaterialType1 = 0x1F;
                collisionData.cMaterialType2 = (char)apTarget->QMaterialAtHit();
                bhkRigidBody* body = (bhkRigidBody*)owner->getUserData();
                collisionData.iID = (SInt32)(intptr_t)this + (SInt32)(intptr_t)body;
                collisionData.pBody1 = 0;
                collisionData.pBody2 = body;
                ImpactMixer::PlayCollisionSound(collisionData);
            }
        }
        TriggerPain(true, true);
        bool bwasKilled = bwasAlive && IsDead(false);
        if (fpushBack > 0.0f)
        {
            if (fdeathPushBack > 200.0)
                fdeathPushBack = 200.0f;
            if (bwasKilled && this != pPlayer)
            {
                bhkWorld::SetMotion(Get3D(), hkMotion::MOTION_DYNAMIC, true, false);
                bhkForceController::RemoveForce(Get3D());
                trapVel.normalize3();
                trapVel.mul4(1024.0f);
                trapLoc.sub4(trapVel);
                TESHavokUtilities::AddExplosionImpulse(Get3D(), trapLoc, fdeathPushBack);
            }
            else if (pcon)
            {
                if (fpushBack > 1000.0)
                    fpushBack = 1000.0f;
#ifdef VIBLIVION
                if (bcontinuous)
                {
                    float fPushStep = bUseHavokTrapStep ? bhkWorld::QDeltaTime() : appTimer.GetSeconds();
                    if (bUseHavokTrapStep && fRefTrapStep - fPushStep > 1e-3f)
                        fPushStep = fRefTrapStep;
                    fpushBack = fPushStep * fvelScale * fpushBack;
                }
#else
                if (bcontinuous)
                    fpushBack = appTimer.GetSeconds() * fvelScale * fpushBack;
#endif
                if (apTrap->QCollidable())
                {
                    NiPoint3 dir;
                    HK2NI(&dir, &trapVel);
                    dir.Unitize();
                    dir *= fpushBack;
                    pcon->SetVelocityModifier(dir, 0.5f);
                }
            }
        }
    }
    apTarget->SetHit(true);
}

// FUNCTION PC1.2.1 0x008BCCF0 XB1.2.1 ? PC1.2 0x007150B0 PC1.1 0x0078E300 PC1.0 0x0078E540 XB1.0 ?.

// FUNCTION PC1.2.1 0x006AF800 XB1.2.1 0x8246DA90 PC1.2 0x006AF1E0 PC1.1 0x00698E70 PC1.0 0x00698DE0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,int,unsigned int>;

// FUNCTION PC1.2.1 0x006AF820 XB1.2.1 0x824705E8 PC1.2 0x006AF200 PC1.1 0x00698F00 PC1.0 0x00698E70 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, int, unsigned int >;

// FUNCTION PC1.2.1 0x006B0BE0 XB1.2.1 0x824706B0 PC1.2 0x006B05C0 PC1.1 0x00698E90 PC1.0 0x00698E00 XB1.0 ?.
template <>
NiTPointerMap<int, unsigned int >::~NiTPointerMap()
{
    this->RemoveAll();
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00698F40 PC1.0 0x00698EB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006B0C50 XB1.2.1 0x82470650 PC1.2 0x006B0630 PC1.1 0x00698F90 PC1.0 0x00698F00 XB1.0 ?.
template class NiTPointerMap<int, unsigned int >;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E4920 XB1.2.1 0x823757C8 PC1.2 0x005E4780 PC1.1 0x005D92C0 PC1.0 0x005D93E0 XB1.0 ?.
void Actor::CheckStaffEnchantment(ItemChange* apStaffItem)
{
    if (apStaffItem && apStaffItem->GetContainerObject() && apStaffItem->pContainerObj->GetFormType() == WEAP_ID)
    {
        TESObjectWEAP* pstaff = (TESObjectWEAP*)apStaffItem->pContainerObj;
        TESEnchantableForm* penchantable = pstaff;
        EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
        if (penchantment)
        {
            float fcharge = apStaffItem->GetItemCharge();
            float fcost = penchantment->GetCost(this);
            if (fcharge < fcost)
            {
                if (IsPc())
                    pPlayer->ShowInsufficientChargeMessage();
                return;
            }
            MagicItem* pItem = penchantment;
            if (CheckCast((MagicItem*)pItem, 0, 0, 0))
            {
                ExtraDataList* extra = apStaffItem->pExtraObjectList->m_item;
                apStaffItem->SetItemCharge(fcharge - fcost, m_Extra.GetContainerChanges(), extra);
            }
            SetCurrentSpell(pItem);
            ReleaseCast(0);
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F5050 XB1.2.1 0x8237AE38 PC1.2 0x005F4E90 PC1.1 0x005E9310 PC1.0 0x005E9400 XB1.0 ?.
ANIM_GROUP_ENUM Actor::Dodge(UInt8 acMoveDir)
{
    Animation* panim = TESObjectREFR::GetAnimation();
    if (!panim || !pCurrentProcess)
        return ANIM_GROUP_NONE;
    UInt32 eanimGroup = 0xFF;
    if (acMoveDir & 1)
        eanimGroup = 0xB;
    else if (acMoveDir & 2)
        eanimGroup = 0xC;
    else if (acMoveDir & 4)
        eanimGroup = 0xD;
    else if (acMoveDir & 8)
        eanimGroup = 0xE;
    UInt16 sanimGroup = GetAnimGroup((ANIM_GROUP_ENUM)eanimGroup, 0, 0);
    switch (sanimGroup)
    {
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
        break;
    default:
        return ANIM_GROUP_NONE;
    }
    panim->PlayGroup(sanimGroup, ACTION_START, -1);
    SetAnimAction(ANIM_ACTION_DODGE, panim->GetCurrentSequence(AGS_LOWER_BODY));
    StartAnimOn1stPerson(sanimGroup, ACTION_START);
    sanimGroup = (UInt16)((sanimGroup & 0xFF03) | 3);
    float fanimSpeed = 1.0f;
    float funitsPerSec = GetWalkSpeed();
    if (panim->GetGroupSpeed(sanimGroup))
        fanimSpeed = funitsPerSec / panim->GetGroupSpeed(sanimGroup);
    panim->SetMoveSpeed(fanimSpeed);
    return (ANIM_GROUP_ENUM)eanimGroup;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E7C30 XB1.2.1 0x8238DDA8 PC1.2 0x005E7A80 PC1.1 0x005D5190 PC1.0 0x005D52E0 XB1.0 ?.
void Actor::WaitforPlayerAtJailMarker(TESObjectREFR* apPrisonMarker, bool abSetWaiting)
{
    if (!apPrisonMarker)
        return;
    TESObjectREFR* pInsideprison = apPrisonMarker->GetTeleport()->GetLinkedDoor();
    DoorTeleportData* ptel = pInsideprison->GetTeleport();
    if (!ptel)
        return;
    TESObjectCELL* ptelcell = ptel->GetTeleportCell();
    TESWorldSpace* ptelworld = ptel->GetTeleportWorldSpace();
    SetLocationOnReference(ptel->GetTeleportPosition());
    if (ptelcell && tes->IsCellLoaded(ptelcell, false))
    {
        SetAngleOnReferenceZ(ptel->GetTeleportRotation().z);
        SetAngleOnReferenceX(0.0f);
    }
    else
        SetAngleOnReferenceX(3.402823466e+38f);
    TESObjectREFR::MoveRefToNewSpace(this, ptelcell, ptelworld);
    TESPackage* pPackage = pCurrentProcess->pCurrentPackage;
    if (pPackage && abSetWaiting)
        pPackage->SetWaiting(true);
}

// First person camera node (annotated in ActorProcessControl.cpp).

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E45F0 XB1.2.1 0x82375400 PC1.2 0x005E4450 PC1.1 0x005D3520 PC1.0 0x005D36B0 XB1.0 ?.
void Actor::CastAlchemy(MagicItem* apPotionIngredient, bool abLast)
{
    if (apPotionIngredient->GetSpellType() != MagicSystem::POTION
        && apPotionIngredient->GetSpellType() != MagicSystem::WORTCRAFT)
        return;
    TESBoundObject* pobject = dynamic_cast<TESBoundObject*>(apPotionIngredient);
    if (abLast)
    {
        if (apPotionIngredient->GetSpellType() == MagicSystem::POTION)
        {
            AlchemyItem* ppotion = dynamic_cast<AlchemyItem*>(apPotionIngredient);
            DrinkPotion(ppotion, 0, true);
            return;
        }
        Eat((TESBoundObject*)((TESForm*)pobject), 0, 1);
        return;
    }
    SetCurrentSpell(apPotionIngredient);
    ReleaseCast(0);
    RemoveItem(pobject, 0, 1, 0, 0, 0, 0, 0, 1, 0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00603160 XB1.2.1 0x823909E8 PC1.2 0x00602FA0 PC1.1 0x005ECFD0 PC1.0 0x005ED0C0 XB1.0 ?.
void Actor::UseTorch()
{
    if (this == pPlayer)
        return;
    ItemChange* ptorch = pCurrentProcess->GetCurrentTorch(false);
    ItemChange* pshield = pCurrentProcess->GetCurrentShield(false);
    bool bistwohanded = false;
    UInt8 bisweaondrawn = pCurrentProcess->GetWeaponDrawn();
    ItemChange* pweapon = pCurrentProcess->GetCurrentWeapon(true);
    if (pweapon)
    {
        bistwohanded = ((TESObjectWEAP*)pweapon->pContainerObj)->IsTwoHandedWeapon();
    }
    if (Actor::GetShouldUseTorch())
    {
        if (ptorch)
        {
            if (ptorch->GetWorn(false))
                return;
            if (bisweaondrawn && bistwohanded)
                return;
            if (pshield)
            {
                pshield->SetWorn(0, 0, 0);
                RemoveShield(0);
            }
            ptorch->SetWorn(1, 0, 0);
            AttachTorch((TESObjectLIGH*)ptorch->pContainerObj);
            return;
        }
        if (bisweaondrawn && bistwohanded)
            return;
        ptorch = GetBestLight();
        if (!ptorch)
            return;
        ExtraDataList* pextra = 0;
        if (ptorch->pExtraObjectList)
            pextra = ptorch->pExtraObjectList->m_item;
        EquipObject(ptorch->pContainerObj, 1, pextra, 1, 0);
        if (pshield)
        {
            pshield->SetWorn(0, 0, 0);
            RemoveShield(0);
        }
        ptorch->SetWorn(1, 0, 0);
        AttachTorch((TESObjectLIGH*)ptorch->pContainerObj);
    }
    else if (ptorch && ptorch->GetWorn(false))
    {
        ptorch->SetWorn(0, 0, 0);
        RemoveTorch();
        if (pshield && !bistwohanded)
        {
            pshield->SetWorn(1, 0, 0);
            AttachShield((TESObjectARMO*)pshield->pContainerObj);
        }
        UnEquipObject(ptorch->pContainerObj, 1, 0, 0, 0, 0);
    }
}

// Heals with a restore health spell or potion when health is low.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00603320 XB1.2.1 0x82393280 PC1.2 0x00603160 PC1.1 0x005EDA30 PC1.0 0x005EDB20 XB1.0 ?.
void Actor::Heal()
{
    bool bmidCast = GetAnimation() ? TESAnimGroup::IsAttackAction(GetAnimation()->GetGroup(AGS_LEFT_ARM)) : false;
    if (IsInCombat(true))
        return;
    if (IsRestrained() || eLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS)
        return;
    if (!GetCurrentAIProcess() || bmidCast)
        return;
    if (GetActorValue(ActorValue::HEALTH) >= GetBaseActorValue(ActorValue::HEALTH))
        return;
    if (pCurrentProcess->GetHasHealingSpells())
    {
        FindASpellToUse(POTYPE_SPELL_SELF, MagicSystem::RESTORE_HEALTH, 0);
        MagicItem* pspell = (MagicItem*)pCurrentProcess->GetCurrentPackageSpell();
        if (pspell)
        {
            if (MagicCaster::CastSpell(pspell, static_cast<MagicTarget*>(this), 0))
                pCurrentProcess->SetHasHealingSpells(1);
            pCurrentProcess->SetCurrentPackageSpell(0);
            return;
        }
        pCurrentProcess->SetHasHealingSpells(0);
    }
    if (pCurrentProcess->GetHasHealingPotions())
    {
        TESActorBase* base = GetActorBase(false);
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, base ? static_cast<TESContainer*>(base) : 0);
        if (pinventory)
        {
            ItemChange* pchange = pinventory->GetPotion(MagicSystem::RESTORE_HEALTH);
            if (pchange)
            {
                ExtraDataList* pextra = 0;
                if (pchange->pExtraObjectList)
                    pextra = pchange->pExtraObjectList->m_item;
                EquipObject(pchange->pContainerObj, 1, pextra, 1, 0);
                pCurrentProcess->SetHasHealingPotions(1);
                return;
            }
        }
        pCurrentProcess->SetHasHealingPotions(0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F11F0 XB1.2.1 0x823944F0 PC1.2 0x005F1030 PC1.1 0x005DDE20 PC1.0 0x005DDF40 XB1.0 ?.
void Actor::GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection)
{
    if (this == pPlayer && p1stPersonCamera)
        aOrigin = p1stPersonCamera->GetWorldTransform().m_Translate;
    else
    {
        aOrigin = data.Location;
        aOrigin.z += GetEyeLevel();
    }
    NiMatrix3 rot;
    rot.MakeZRotation(GetHeading());
    if (this == pPlayer)
    {
        NiMatrix3 rot2;
        rot2.MakeXRotation(GetAngleX());
        rot = rot * rot2;
    }
    aDirection.x = rot.GetEntry(0, 1);
    aDirection.y = rot.GetEntry(1, 1);
    aDirection.z = rot.GetEntry(2, 1);
    aDirection.Unitize();
}

// GLOBAL PC1.2.1 0x00B3B784 XB1.2.1 ? PC1.2 0x00B3B784 PC1.1 0x00AFD310 PC1.0 0x00AE3D10 XB1.0 ?. Name src: OR PDB
TESObjectCELL* pLastCheckedPointCell;

// GLOBAL PC1.2.1 0x00B3A400 XB1.2.1 ? PC1.2 0x00B3A400 PC1.1 0x00AFA2B4 PC1.0 0x00AE0FA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathPreferredPointBonus;

// GLOBAL PC1.2.1 0x00B3A408 XB1.2.1 ? PC1.2 0x00B3A408 PC1.1 0x00AFA274 PC1.0 0x00AE0FA0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathInvalidMovementTypePenalty;

// GLOBAL PC1.2.1 0x00B3A410 XB1.2.1 ? PC1.2 0x00B3A410 PC1.1 0x00AFA318 PC1.0 0x00AE1048 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathNPCWadingPenalty;

// GLOBAL PC1.2.1 0x00B3A418 XB1.2.1 ? PC1.2 0x00B3A418 PC1.1 0x00AFA2FC PC1.0 0x00AE1038 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathNonFishSwimmingPenalty;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EC180 XB1.2.1 0x8236BAE0 PC1.2 0x005EBFC0 PC1.1 0x005D83A0 PC1.0 0x005D84C0 XB1.0 ?.
bool Actor::IsJumping()
{
    Animation* panim = GetAnimation();
    if (panim && panim->GetCurrentSequence(AGS_LOWER_BODY))
    {
        TESAnimGroup* pGroup = ((BSAnimGroupSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY))->GetAnimGroup();
        switch (pGroup->GetType())
        {
        case ANIM_GROUP_JUMP_START:
        case ANIM_GROUP_JUMP_LOOP:
        case ANIM_GROUP_JUMP_LAND:
            return true;
        }
    }
    if (GetCharController())
    {
        bhkCharacterController* pcon = GetCharController();
        if (pcon->getState() == 2)
            return true;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EC1F0 XB1.2.1 0x8236BF78 PC1.2 0x005EC030 PC1.1 0x005D84C0 PC1.0 0x005D85E0 XB1.0 ?.
float Actor::CalcPointDesirability(TESPathGridPoint* apPoint)
{
    float fvalue = 1.0f;
    if (apPoint)
    {
        if (apPoint->IsPreferredPoint() && !IsCreature())
            fvalue = 1.0f - fPathPreferredPointBonus.uValue.f;
        bool bswimpoint = false;
        UInt8 bwadepoint = false;
        if (!apPoint->IsOpen() && !apPoint->IsClosed())
        {
            if (apPoint->IsWadeNode())
            {
                bwadepoint = true;
                NiPoint3 coord = apPoint->GetCoord();
                if (!pLastCheckedPointCell || (!pLastCheckedPointCell->GetInterior() && !pLastCheckedPointCell->IsPointInCellExterior(coord)))
                {
                    if (GetParentCell()->GetInterior())
                        pLastCheckedPointCell = GetParentCell();
                    else
                        pLastCheckedPointCell = pDataHandler->GetCellFromWorldCoord(coord.x, coord.y, GetWorldSpace(), 0);
                }
                if (IsPointDeepUnderwater(coord, pLastCheckedPointCell, 0.875f))
                    bswimpoint = bwadepoint;
            }
            apPoint->SetSwimNode(bswimpoint);
        }
        else
        {
            bswimpoint = apPoint->IsSwimNode();
            bwadepoint = apPoint->IsWadeNode();
        }
        if (bswimpoint)
        {
            if (!(GetActorBase(false))->DoesSwim())
                fvalue += fPathInvalidMovementTypePenalty.uValue.f;
            else if (!BreathesUnderwater() && !IsAllowedToSwim())
                fvalue += *fPathNonFishSwimmingPenalty.GetFloatPtr();
        }
        else
        {
            if (SwimsOnly())
                fvalue += fPathInvalidMovementTypePenalty.uValue.f;
            if (bwadepoint && !IsAllowedToSwim())
                fvalue += fPathNPCWadingPenalty.uValue.f;
        }
    }
    return fvalue;
}

// Whether the actor's current package lets it barter now.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E8900 XB1.2.1 0x82390498 PC1.2 0x005E8750 PC1.1 0x005D52F0 PC1.0 0x005D5440 XB1.0 ?.
bool Actor::GetOfferBarter()
{
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (!ppack)
        return false;
    if (ppack->IsInterruptPackage())
        ppack = m_Extra.GetPackageExtra();
    if (!ppack || !(ppack->PackData.iPackFlags & 1))
        return false;
    if (!ppack->IsActorAtLocation(this, false, -1.0f))
    {
        if (!GetParentCell() || !GetParentCell()->IsActorCellOwner(this))
            return false;
    }
    TESActorBase* pBase = GetActorBase(false);
    return pBase->TESAIForm::GetOffersService(0x259F);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E89B0 XB1.2.1 ? PC1.2 0x005E8800 PC1.1 0x005D5390 PC1.0 0x005D54E0 XB1.0 ?.
bool Actor::GetOfferTraining()
{
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (!ppack)
        return false;
    if (ppack->IsInterruptPackage())
        ppack = m_Extra.GetPackageExtra();
    if (!ppack || !(ppack->PackData.iPackFlags & 1))
        return false;
    TESActorBase* pBase = GetActorBase(false);
    return pBase->TESAIForm::GetOffersService(0x4000);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E8A20 XB1.2.1 ? PC1.2 0x005E8870 PC1.1 0x005D5400 PC1.0 0x005D5550 XB1.0 ?.
bool Actor::GetOfferRepair()
{
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (!ppack)
        return false;
    if (ppack->IsInterruptPackage())
        ppack = m_Extra.GetPackageExtra();
    if (!ppack || !(ppack->PackData.iPackFlags & 1))
        return false;
    TESActorBase* pBase = GetActorBase(false);
    return pBase->TESAIForm::GetOffersService(0x20000);
}

// Detaches the "EditorMarker" node from the tree, using the BSX-flagged root's controller manager palette.
// Returns true if any marker was found.
// Lets every active effect on this actor drop references to a caster being deleted.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E69E0 XB1.2.1 0x82388368 PC1.2 0x005E6830 PC1.1 0x005DAB00 PC1.0 0x005DAC20 XB1.0 ?.
void Actor::CheckDeletedCaster(MagicCaster* apMagicCaster)
{
    if (!apMagicCaster)
        return;
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    for (BSSimpleList<ActiveEffect*>* node = plist; node; node = node->m_pkNext)
    {
        if (!node->ItemsInList())
            break;
        if (node->GetItem())
            node->m_item->CheckDeletedCaster(apMagicCaster);
    }
}

// Number of live arrow projectiles.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3500 XB1.2.1 0x8236C280 PC1.2 0x005E3360 PC1.1 0x005D2560 PC1.0 0x005D26F0 XB1.0 ?.
float Actor::GetEquippedEncumbrance()
{
    TESForm* base = GetObjectReference();
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, (base && IsActor()) ? static_cast<TESContainer*>((TESActorBase*)base) : 0);
    float fequippedWeight = pinventory->GetEquippedWeight(this);
    float ftotalWeight = GetWeightInContainer();
    float fextraEncumbrance = GetActorFloatValue(ActorValue::ENCUMBRANCE) - ftotalWeight;
    float ftotalEncumbrance = fextraEncumbrance + fequippedWeight;
    return 0.0f > ftotalEncumbrance ? 0.0f : ftotalEncumbrance;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E4010 XB1.2.1 0x82370CD8 PC1.2 0x005E3E70 PC1.1 0x005D2EB0 PC1.0 0x005D3040 XB1.0 ?.
void Actor::CheckDrainFatigueAttacking(bool abPowerAttack)
{
    BaseProcess* pProcess = pCurrentProcess;
    ItemChange* pcurrentWeaponItem = pProcess ? pProcess->GetCurrentWeapon(1) : 0;
    TESObjectWEAP* pcurrentWeapon = pcurrentWeaponItem ? (TESObjectWEAP*)pcurrentWeaponItem->GetContainerObject() : 0;
    float weight;
    if (pcurrentWeapon)
    {
        if ((UInt8)pcurrentWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW || (UInt8)pcurrentWeapon->GetWeaponType() == WEAPON_STAFF)
            return;
        weight = pcurrentWeapon->GetFormWeight();
    }
    else
        weight = 0.0f;
    float ffatigueModifier = CombatFormulas::CalcFatigueAttacking(weight, abPowerAttack);
    DrainFatigue(-ffatigueModifier);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E4260 XB1.2.1 0x82373650 PC1.2 0x005E40C0 PC1.1 0x005D3120 PC1.0 0x005D32B0 XB1.0 ?.
bool Actor::RemoveWornItem(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool ableft, bool abforce)
{
    if (!apObject)
        return true;
    bool bExtraBad = false;
    bool bUnequip = true;
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
    {
        if (!pSaveLoadGame->GetLoading())
        {
            Script::SetActionFlag(this, apExtra, 8);
            Script::SetActionFlag(apObject, &this->m_Extra, 8);
        }
        bExtraBad = pinventory->RemoveWorn(bUnequip, apObject, aiNumber, this, apExtra, ableft, abforce);
    }
    TESEnchantableForm* pEF = dynamic_cast<TESEnchantableForm*>((TESForm*)apObject);
    EnchantmentItem* penchant = pEF ? pEF->GetFormEnchanting() : 0;
    if (penchant)
    {
        ((MagicItem*)penchant)->Unload(1);
        if (this == pPlayer)
            pPlayer->ReviseTelekinesisSelected();
    }
    return bExtraBad;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4A80 XB1.2.1 0x823764C0 PC1.2 0x005E48E0 PC1.1 0x005D94F0 PC1.0 0x005D9610 XB1.0 ?.
ItemChange* Actor::CanBeDisarmed()
{
    if (IsPc() && pPlayer->IsGodMode())
        return 0;
    BaseProcess* proc = pCurrentProcess;
    if (proc)
    {
        ItemChange* pweaponItem = proc->GetCurrentWeapon(1);
        if (pweaponItem)
        {
            TESObjectWEAP* pweapon = (TESObjectWEAP*)pweaponItem->pContainerObj;
            if (pweapon && pweapon->GetFormType() == WEAP_ID && GetCurrentAIProcess() && pCurrentProcess->GetWeaponDrawn())
                return pweapon->GetQuestObject() ? 0 : pweaponItem;
        }
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00601670 XB1.2.1 0x82387B48 PC1.2 0x006014B0 PC1.1 0x005F2FB0 PC1.0 0x005F30A0 XB1.0 ?.
TESObjectREFR* Actor::GetBestDefaultHeadTrackTarget()
{
    BSSimpleList<Actor*> potentialTargets;
    ReferenceProcessList* pHighList = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    BSSimpleList<MobileObject*>* pmoblist = pHighList->GetHead();
    while (pmoblist)
    {
        if (pmoblist->IsEmpty())
            break;
        MobileObject* pmob = pmoblist->m_item;
        if (CanHeadTrack((Actor*)pmob, true) && pmob)
            potentialTargets.AddHead((Actor*)pmob);
        pmoblist = pmoblist->m_pkNext;
    }
    if (CanHeadTrack(pPlayer, true))
        potentialTargets.AddHead(pPlayer);
    float fcurrentHighestTrackingScore = 0.0f;
    Actor* currentBestTarget = 0;
    for (BSSimpleList<Actor*>* ppotentialTargets = &potentialTargets; ppotentialTargets; ppotentialTargets = ppotentialTargets->m_pkNext)
    {
        if (ppotentialTargets->IsEmpty())
            break;
        Actor* pcurrentTarget = ppotentialTargets->m_item;
        float fRating = ComputeTargetDesirability(pcurrentTarget);
        if (fRating > fcurrentHighestTrackingScore)
        {
            fcurrentHighestTrackingScore = fRating;
            currentBestTarget = pcurrentTarget;
        }
    }
    potentialTargets.RemoveAll();
    return currentBestTarget;
}

// Base form as an actor base, null for non-actors.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline TESActorBase* Actor_GetActorBase(Actor* apActor)
{
    TESActorBase* base = apActor->GetActorBase(false);
    return base;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0FB0 XB1.2.1 ? PC1.2 0x005E0DA0 PC1.1 0x005D4EB0 PC1.0 0x005D5030 XB1.0 ?.
void Actor::SetCombatStyle(TESCombatStyle* apCombatStyle)
{
    if (apCombatStyle == TESCombatStyle::GetDefaultCombatStyle())
        Actor_GetActorBase(this)->SetCombatStyle(0);
    else
        Actor_GetActorBase(this)->SetCombatStyle(apCombatStyle);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F8170 XB1.2.1 0x8238CC98 PC1.2 0x005F7FB0 PC1.1 0x005E4100 PC1.0 0x005E4260 XB1.0 ?.
void Actor::InitiateSummonCreatureDefendPackage(Actor* apActor)
{
    if ((SInt32)pCurrentProcess->GetProcessLevel() < PROCESS_TYPE_MIDDLE_LOW)
    {
        TESPackage* ppack = new TESPackage;
        ppack->SetPackType(PTYPE_SUMMON_CREATURE_DEFEND);
        ppack->SetMustComplete(true);
        ppack->CalculateProcedureType();
        PackageTarget* pnew = new PackageTarget;
        ppack->SetPackageTarget(pnew);
        ppack->pPackTarg->SetTargType(PTT_REFERENCE);
        ppack->pPackTarg->SetTargReference(apActor);
        ppack->pPackTarg->SetTargValue(500);
        if (pCurrentProcess->pCurrentPackage)
            GetExtra()->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
                pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
        PutCreatedPackage(ppack, 0, 1);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E8890 XB1.2.1 ? PC1.2 0x005E86E0 PC1.1 0x005D5280 PC1.0 0x005D53D0 XB1.0 ?.
bool Actor::GetOfferRecharge()
{
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (ppack)
    {
        if (ppack->IsInterruptPackage())
            ppack = m_Extra.GetPackageExtra();
        if (ppack && ppack->GetServicesEnabled())
        {
            TESActorBase* pBase = GetActorBase(false);
            return pBase->GetOffersService(0x10000);
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E12E0 XB1.2.1 ? PC1.2 0x005E10E0 PC1.1 0x005D5C00 PC1.0 0x005D5D50 XB1.0 ?.
bool Actor::PathFindImmediate()
{
    bool result = false;
    if (GetCombatController() && pCurrentProcess->GetTarget())
    {
        bool bElsewhere = (pCurrentProcess->GetTarget())->GetWorldSpace() != GetWorldSpace()
            || (pCurrentProcess->GetTarget())->GetParentCell() != GetParentCell();
        if (bElsewhere)
            result = true;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E9D40 XB1.2.1 0x82394678 PC1.2 0x005E9B90 PC1.1 0x005D5C90 PC1.0 0x005D5DE0 XB1.0 ?.
bool Actor::ShouldHelpInAFight(Actor* apActor)
{
    bool bflag = false;
    if (!apActor->GetCurrentAIProcess())
        return false;
    if (IsNPC())
    {
        if (apActor->IsNPC())
        {
            TESActorBase* pBase = GetActorBase(false);
            bool bEvil = pBase->IsInEvilFactionsOnly();
            if (bEvil)
            {
                TESActorBase* pOtherBase = apActor->GetActorBase(false);
                if (pOtherBase->IsInEvilFactionsOnly())
                    bflag = true;
            }
            else
            {
                TESActorBase* pOtherBase = apActor->GetActorBase(false);
                if (!pOtherBase->IsInEvilFactionsOnly())
                    bflag = true;
            }
        }
        else if (apActor->IsAnOwner(this, true) || this == apActor->pCurrentProcess->GetCommandingActor())
            bflag = true;
    }
    else if (!apActor->IsNPC() || IsAnOwner(apActor, true) || apActor == pCurrentProcess->GetCommandingActor())
        bflag = true;
    return bflag;
}

// GLOBAL PC1.2.1 0x00B36AC8 XB1.2.1 ? PC1.2 0x00B36AC8 PC1.1 0x00AF5A44 PC1.0 0x00ADCDB0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIBestHeadTrackDistance;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005E68A0 XB1.2.1 0x82387EC8 PC1.2 0x005E66F0 PC1.1 0x005D47A0 PC1.0 0x005D4920 XB1.0 ?.
float Actor::ComputeTargetDesirability(TESObjectREFR* apRef)
{
    BaseProcess* pHigh = (GetCurrentAIProcess() && GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_HIGH) ? pCurrentProcess : 0;
    if (!pHigh)
        return 0.0f;
    NiPoint3* pPos = (NiPoint3*)&GetLocationOnReference();
    NiPoint3 kDelta = apRef->GetLocationOnReference() - *pPos;
    float fRating = (float)sqrt(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z);
    if (apRef != pPlayer)
    {
        if (fRating < fAIBestHeadTrackDistance.uValue.f)
            fRating = fRating / fAIBestHeadTrackDistance.uValue.f;
        else
            fRating = (1000.0f - fRating) / (1000.0f - fAIBestHeadTrackDistance.uValue.f);
    }
    else
        fRating = (1000.0f - fRating) / 1000.0f;
    if (apRef == pCurrentProcess->GetCurrentHeadTrackTarget())
        fRating = fRating * (fHeadTrackTimer + 1.0f);
    if (apRef == pPlayer)
        fRating = fRating + fRating;
    if (apRef->IsDead(false))
        fRating = fRating * 0.5f;
    return fRating;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EA640 XB1.2.1 ? PC1.2 0x005EA480 PC1.1 0x005D68A0 PC1.0 0x005D69C0 XB1.0 ?.
bool Actor::BreathesUnderwater()
{
    bool bbreathes = false;
    if (!IsNpc() && SwimsOnly())
        bbreathes = true;
    if (GetActorValue(ActorValue::WATER_BREATHING))
        return true;
    return bbreathes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1F60 XB1.2.1 ? PC1.2 0x005E1DC0 PC1.1 0x005D1C80 PC1.0 0x005D1E10 XB1.0 ?.
TESObjectCELL* Actor::GetEditorLocationInteriorCell()
{
    TESObjectCELL* pint = 0;
    TESForm* pCell = pEditorLocForm;
    if (pCell && pCell->GetFormType() == CELL_ID)
    {
        if (!((TESObjectCELL*)pCell)->GetInterior())
            return 0;
        pint = (TESObjectCELL*)pCell;
    }
    return pint;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E03E0 XB1.2.1 0x82368190 PC1.2 0x005E01D0 PC1.1 0x005D1F20 PC1.0 0x005D20B0 XB1.0 ?.
NiPoint3 Actor::GetRandomPointOnThePathGrid(const NiPoint3& aPoint)
{
    NiPoint3 retpoint = aPoint;
    TESPathGridPoint* ppoint = AStarGrid::GetRandomLoadedPoint(aPoint, this);
    if (ppoint)
        retpoint = ((TESConnectedPoint*)ppoint)->GetCoord();
    return retpoint;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3590 XB1.2.1 0x8236C328 PC1.2 0x005E33F0 PC1.1 0x005D25E0 PC1.0 0x005D2770 XB1.0 ?.
float Actor::GetWalkSpeed()
{
    if (IsOverEncumbered())
        return 0.0f;
    bool bsneak = IsSneaking();
    bool bnoWeapon = !pCurrentProcess->GetWeaponDrawn();
    float fequippedencumbrance = GetEquippedEncumbrance();
    bool bIsNPC = IsNpc();
#ifdef VIBLIVION_OBSE
    float fspeed = GamePlayFormulas::GetActorWalkSpeed((float)OBSEHooks::MovementSpeed(this, GetActorValue(ActorValue::SPEED)), fequippedencumbrance, bsneak, bnoWeapon, bIsNPC);
#else
    float fspeed = GamePlayFormulas::GetActorWalkSpeed((float)GetActorValue(ActorValue::SPEED), fequippedencumbrance, bsneak, bnoWeapon, bIsNPC);
#endif
    TESPackage* ppack = GetCurrentPackage();
    if (ppack && ppack->GetPackType() == 1)
    {
        Actor* pLeader = (Actor*)GetCurrentPackageTarget();
        if (pLeader && pLeader != pPlayer && pLeader->IsActor() && pLeader->pCurrentProcess)
        {
            float ftargspeed = pLeader->GetWalkSpeed();
            if (ftargspeed > 0.0f)
            {
                if (GetDistanceFromReference(pLeader, false) < 150.0f)
                    ftargspeed = ftargspeed - 50.0f;
                if (ftargspeed > 0.0f && !(fspeed < ftargspeed))
                    fspeed = ftargspeed;
            }
        }
    }
    return fspeed;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3750 XB1.2.1 0x8236C548 PC1.2 0x005E35B0 PC1.1 0x005D2780 PC1.0 0x005D2910 XB1.0 ?.
float Actor::GetRunSpeed()
{
    if (IsOverEncumbered())
        return 0.0f;
    bool bnoWeapon = !pCurrentProcess->GetWeaponDrawn();
    float fequippedencumbrance = GetEquippedEncumbrance();
    bool bSneaking = IsSneaking();
    bool bIsNPC = IsNpc();
#ifdef VIBLIVION_OBSE
    float fspeed = GamePlayFormulas::GetActorRunSpeed((float)OBSEHooks::MovementSpeed(this, GetActorValue((ActorValue::Index)ActorValue::SPEED)), fequippedencumbrance, bnoWeapon, (float)GetActorValue(ActorValue::ATHLETICS), bIsNPC, bSneaking);
#else
    float fspeed = GamePlayFormulas::GetActorRunSpeed((float)GetActorValue((ActorValue::Index)ActorValue::SPEED), fequippedencumbrance, bnoWeapon, (float)GetActorValue(ActorValue::ATHLETICS), bIsNPC, bSneaking);
#endif
    TESPackage* ppack = GetCurrentPackage();
    if (ppack && ppack->GetPackType() == 1)
    {
        Actor* pLeader = (Actor*)GetCurrentPackageTarget();
        if (pLeader && pLeader != pPlayer && pLeader->IsActor() && pLeader->pCurrentProcess)
        {
            float ftargspeed = pLeader->GetRunSpeed();
            if (ftargspeed > 0.0f)
            {
                if (GetDistanceFromReference(pLeader, false) < 150.0f)
                    ftargspeed = ftargspeed - 50.0f;
                if (ftargspeed > 0.0f && !(fspeed < ftargspeed))
                    fspeed = ftargspeed;
            }
        }
    }
    return fspeed;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3920 XB1.2.1 0x8236C7B8 PC1.2 0x005E3780 PC1.1 0x005D2940 PC1.0 0x005D2AD0 XB1.0 ?.
float Actor::GetSwimWalkSpeed()
{
    if (IsOverEncumbered())
        return 0.0f;
    bool bnoWeapon = !pCurrentProcess->GetWeaponDrawn();
    float fequippedencumbrance = GetEquippedEncumbrance();
    bool bIsNPC = IsNpc();
#ifdef VIBLIVION_OBSE
    float fspeed = GamePlayFormulas::GetActorSwimWalkSpeed((float)OBSEHooks::MovementSpeed(this, GetActorValue((ActorValue::Index)ActorValue::SPEED)), fequippedencumbrance, bnoWeapon, bIsNPC, (float)GetActorValue(ActorValue::ATHLETICS), (float)GetActorValue(ActorValue::SWIM_SPEED_MULT));
#else
    float fspeed = GamePlayFormulas::GetActorSwimWalkSpeed((float)GetActorValue((ActorValue::Index)ActorValue::SPEED), fequippedencumbrance, bnoWeapon, bIsNPC, (float)GetActorValue(ActorValue::ATHLETICS), (float)GetActorValue(ActorValue::SWIM_SPEED_MULT));
#endif
    TESPackage* ppack = GetCurrentPackage();
    if (ppack && ppack->GetPackType() == 1)
    {
        Actor* pLeader = (Actor*)GetCurrentPackageTarget();
        if (pLeader && pLeader != pPlayer && pLeader->IsActor() && pLeader->pCurrentProcess)
        {
            float ftargspeed = pLeader->GetSwimWalkSpeed();
            if (ftargspeed > 0.0f)
            {
                if (GetDistanceFromReference(pLeader, false) < 150.0f)
                    ftargspeed = ftargspeed - 50.0f;
                if (ftargspeed > 0.0f && !(fspeed < ftargspeed))
                    fspeed = ftargspeed;
            }
        }
    }
    return fspeed;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3AD0 XB1.2.1 0x8236CA58 PC1.2 0x005E3930 PC1.1 0x005D2AE0 PC1.0 0x005D2C70 XB1.0 ?.
float Actor::GetSwimRunSpeed()
{
    if (IsOverEncumbered())
        return 0.0f;
    bool bnoWeapon = !pCurrentProcess->GetWeaponDrawn();
    float fequippedencumbrance = GetEquippedEncumbrance();
    bool bIsNPC = IsNpc();
#ifdef VIBLIVION_OBSE
    float fspeed = GamePlayFormulas::GetActorSwimRunSpeed((float)OBSEHooks::MovementSpeed(this, GetActorValue((ActorValue::Index)ActorValue::SPEED)), fequippedencumbrance, bnoWeapon, bIsNPC, (float)GetActorValue(ActorValue::ATHLETICS), (float)GetActorValue(ActorValue::SWIM_SPEED_MULT));
#else
    float fspeed = GamePlayFormulas::GetActorSwimRunSpeed((float)GetActorValue((ActorValue::Index)ActorValue::SPEED), fequippedencumbrance, bnoWeapon, bIsNPC, (float)GetActorValue(ActorValue::ATHLETICS), (float)GetActorValue(ActorValue::SWIM_SPEED_MULT));
#endif
    TESPackage* ppack = GetCurrentPackage();
    if (ppack && ppack->GetPackType() == 1)
    {
        Actor* pLeader = (Actor*)GetCurrentPackageTarget();
        if (pLeader && pLeader != pPlayer && pLeader->IsActor() && pLeader->pCurrentProcess)
        {
            float ftargspeed = pLeader->GetSwimRunSpeed();
            if (ftargspeed > 0.0f)
            {
                if (GetDistanceFromReference(pLeader, false) < 150.0f)
                    ftargspeed = ftargspeed - 50.0f;
                if (ftargspeed > 0.0f && !(fspeed < ftargspeed))
                    fspeed = ftargspeed;
            }
        }
    }
    return fspeed;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3C80 XB1.2.1 0x8236CD10 PC1.2 0x005E3AE0 PC1.1 0x005D2C80 PC1.0 0x005D2E10 XB1.0 ?.
float Actor::GetFlySpeed()
{
    if (IsOverEncumbered())
        return 0.0f;
    float fequippedencumbrance = GetEquippedEncumbrance();
    float fspeed = GamePlayFormulas::GetActorFlySpeed((float)GetActorValue(ActorValue::SPEED), fequippedencumbrance);
    TESPackage* ppack = GetCurrentPackage();
    if (ppack && ppack->GetPackType() == 1)
    {
        Actor* pref = (Actor*)GetCurrentPackageTarget();
        if (pref && pref != pPlayer && pref->IsActor() && pref->pCurrentProcess)
        {
            float ftargspeed = pref->GetFlySpeed();
            if (ftargspeed > 0.0f)
            {
                if (GetDistanceFromReference(pref, false) < 150.0f)
                    ftargspeed = ftargspeed - 50.0f;
                if (ftargspeed > 0.0f && !(fspeed < ftargspeed))
                    fspeed = ftargspeed;
            }
        }
    }
    return fspeed;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E3DE0 XB1.2.1 0x8236DEE8 PC1.2 0x005E3C40 PC1.1 0x005D86D0 PC1.0 0x005D87F0 XB1.0 ?.
bool Actor::CanCastWornEnchantment(TESBoundObject* apObject, ExtraDataList* apExtra)
{
    bool bresult = true;
    if (MagicTarget::IsEnchantmentTarget(apObject))
        return false;
    TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(apObject);
    EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
    if (penchantment && penchantment->data.eCastingType == MagicSystem::CONSTANT_EFFECT)
    {
        EffectItemList* peffectsToEquip = penchantment;
        if ((peffectsToEquip->HasEffect(EffectSetting::USE_ASSOCIATED_ARMOR) || peffectsToEquip->HasEffect(EffectSetting::USE_ASSOCIATED_WEAPON)) && peffectsToEquip)
        {
            do
            {
                if (peffectsToEquip->IsEmpty() || !bresult)
                    break;
                EffectItem* peffectToEquip = peffectsToEquip->m_item;
                peffectsToEquip = peffectsToEquip->m_pkNext ? static_cast<EffectItemList*>(peffectsToEquip->m_pkNext) : 0;
                if (peffectToEquip)
                {
                    for (BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList(); plist; plist = plist->m_pkNext)
                    {
                        if (plist->IsEmpty() || !bresult)
                            break;
                        ActiveEffect* pitem = plist->m_item;
                        if (pitem && pitem->FromWornEnchantment())
                        {
                            EffectItem* activeItem = pitem->GetEffectItem();
                            bresult = !MagicSystem::CheckBoundItemEffects(peffectToEquip, activeItem);
                        }
                    }
                    if (bresult && IsPc())
                    {
                        for (BSSimpleList<TESBoundObject*>* penchantItemList = pPlayer->QueuedWornEnchantments; penchantItemList; penchantItemList = penchantItemList->m_pkNext)
                        {
                            if (penchantItemList->IsEmpty() || !bresult)
                                break;
                            TESForm* form = penchantItemList->m_item;
                            TESEnchantableForm* penchantableForm = form ? dynamic_cast<TESEnchantableForm*>((TESBoundObject*)form) : 0;
                            EnchantmentItem* pitemEnchantment = penchantableForm ? penchantableForm->GetFormEnchanting() : 0;
                            if (pitemEnchantment && pitemEnchantment->data.eCastingType == MagicSystem::CONSTANT_EFFECT)
                            {
                                for (EffectItemList* peffects = pitemEnchantment; peffects; )
                                {
                                    if (peffects->IsEmpty() || !bresult)
                                        break;
                                    bresult = !MagicSystem::CheckBoundItemEffects(peffectToEquip, peffects->m_item);
                                    peffects = peffects->m_pkNext ? static_cast<EffectItemList*>(peffects->m_pkNext) : 0;
                                }
                            }
                        }
                    }
                }
            } while (peffectsToEquip);
        }
    }
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F4190 XB1.2.1 0x82378AC8 PC1.2 0x005F3FD0 PC1.1 0x005E8290 PC1.0 0x005E8380 XB1.0 ?.
void Actor::CheckMagicNode()
{
    NiNode* pnode = GetMagicNode();
    if (!pnode)
    {
        SetShouldCheckMagicNode(false);
        return;
    }
    MagicItem* pspell = GetCurrentSpell();
    bool battach = false;
    Animation* panim = GetAnimation();
    if (panim)
    {
        if (pspell)
        {
            bool bEnchanted = false;
            if (pCurrentProcess->GetCurrentWeapon(1) && pCurrentProcess->IsCurrentWeaponStaff())
            {
                TESBoundObject* pWeapon = pCurrentProcess->GetCurrentWeapon(1)->pContainerObj;
                TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(pWeapon);
                EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
                bEnchanted = (penchantment ? (MagicItem*)penchantment : 0) == pspell;
            }
            NiControllerSequence* pseq = (NiControllerSequence*)panim->GetCurrentSequence((ANIM_GROUP_SECTION)(bEnchanted ? 3 : 1));
            if (pseq && pseq->GetState() == 1)
                battach = true;
        }
        else
        {
            NiControllerSequence* pseq = (NiControllerSequence*)panim->GetCurrentSequence(AGS_LEFT_ARM);
            if (pseq && pseq->GetState() == 1)
                battach = true;
        }
    }
    if (pspell)
    {
        if (!pnode->GetChildCount() && battach)
            AttachCastingArt(pspell);
        return;
    }
    if (pnode->GetChildCount() > 0)
    {
        if (!battach)
            pnode->m_kChildren.RemoveAll();
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        {
            NiAVObject* pav = pnode->GetAt(i);
            NiObject* po = pav ? pav->GetControllers() : 0;
            NiControllerManager* pmanager = po ? (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI, po) : 0;
            NiControllerSequence* pseq = pmanager ? pmanager->GetSequenceByName("SpecialIdle_Cast") : 0;
            if (pseq && pseq->GetLastTime() > pseq->GetEndKeyTime())
                NiPointer<NiAVObject> spDetached = pnode->DetachChildAt(i);
        }
    }
    if (!pnode->GetChildCount())
    {
        SetShouldCheckMagicNode(false);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005EDCE0 XB1.2.1 0x82378DC0 PC1.2 0x005EDB20 PC1.1 0x005E1360 PC1.0 0x005E1480 XB1.0 ?.
void Actor::AttachCastingArt(MagicItem* apSpell)
{
    NiAVObject* pdata3D = 0;
    EffectSetting* pavEffect = 0;
    if (apSpell)
    {
        pavEffect = apSpell->GetAVEffect((MagicSystem::Range)0);
        if (pavEffect && pavEffect->cModel.Length() > 0)
            pdata3D = MagicProjectile::Clone3D(pavEffect);
    }
    NiNode* pnode = GetMagicNode();
    if (pnode && pdata3D)
    {
        pnode->m_kChildren.RemoveAll();
        pnode->AttachChild(pdata3D, true);
        if (pavEffect->GetLight() && !Main::GetSceneIsComplex())
        {
            if (MagicCaster::pLight)
                delete MagicCaster::pLight;
            MagicCaster::pLight = 0;
            MagicLight* plight = new MagicLight(pavEffect->GetLight()->GetFormID(), pnode);
            MagicCaster::pLight = plight;
        }
        NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
            static_cast<NiObjectNET*>(pdata3D)->GetControllers());
        NiControllerSequence* pseq = pmanager ? pmanager->GetSequenceByName("SpecialIdle_Cast") : 0;
        if (pseq)
        {
            pmanager->DeactivateAll(0.0f);
            pseq->Activate(0, 0, 1.0f, 0.0f, 0, 0);
            pmanager->SetActive(true);
            pseq->SetOffset(-NI_INFINITY);
            if (MagicCaster::pLight)
                MagicCaster::pLight->Fade(true, (float)(pseq->GetEndKeyTime() * 0.75f));
        }
        if (MagicCaster::pLight)
            MagicCaster::pLight->Update(0.0f);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F48D0 XB1.2.1 0x8237A318 PC1.2 0x005F4710 PC1.1 0x005E8B80 PC1.0 0x005E8C70 XB1.0 ?.
bool Actor::StartAttack(ANIM_GROUP_ENUM aeAttack)
{
    if (!SkillLevel::GetSkillLevel(GetBaseActorValue(ActorValue::ACROBATICS)) && IsJumping())
        return false;
    if (!IsWeaponDrawn())
        return false;
    BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, this);
    BSSimpleList<SpectatorEvent*>* phead = peventlist;
    while (peventlist)
    {
        if (peventlist->IsEmpty())
            break;
        SpectatorEvent* pevent = peventlist->m_item;
        peventlist = peventlist->m_pkNext;
        pevent->SetLookAtActor(this);
    }
    phead->RemoveAll();
    delete phead;
    if (!pCurrentProcess->CanAttack())
        return false;
    if (pCurrentProcess && pCurrentProcess->GetAnimAction() == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED && GetAnimation() && (SInt32)GetAnimation()->GetGroupAction(AGS_RIGHT_ARM) <= 3)
        return false;
    if (pCurrentProcess->IsCurrentWeaponBow() && !pCurrentProcess->GetCurrentAmmo(1))
        return false;
    Animation* panim = GetAnimation();
    if (panim)
    {
        if (GetActorValue(ActorValue::INVISIBILITY) > 0)
            MagicTarget::Dispel(MagicSystem::INVISIBILITY, (MagicCaster*)0);
        if (pCurrentProcess->GetCurrentTorch(1) && !pCurrentProcess->GetCurrentWeapon(1) && aeAttack == ANIM_GROUP_ATTACK_LEFT)
            aeAttack = ANIM_GROUP_ATTACK_RIGHT;
        if (pCurrentProcess->IsCurrentWeaponStaff())
        {
            aeAttack = ANIM_GROUP_ATTACK_RIGHT;
            StartStaffCast(pCurrentProcess->GetCurrentWeapon(1));
        }
        UInt16 sanimGroup = GetAnimGroup(aeAttack, 0, 0);
        if (TESAnimGroup::IsAttackAction(sanimGroup))
        {
            panim->PlayGroup(sanimGroup, ACTION_START, -1);
            SetAnimAction((ANIMATION_ACTION)(pCurrentProcess->IsCurrentWeaponBow() ? 4 : 2), panim->GetCurrentSequence(AGS_RIGHT_ARM));
            StartAnimOn1stPerson(sanimGroup, ACTION_START);
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F3B50 XB1.2.1 0x82374C10 PC1.2 0x005F3990 PC1.1 0x005E7460 PC1.0 0x005E7550 XB1.0 ?.
SInt32 Actor::GetBootWeight()
{
    SInt32 iWeight = 0;
    if (Main::bSceneIsComplex)
        return 5;
    if (IsSneaking())
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1 read the actor base's sneak value.
        if (SkillLevel::GetSkillLevel((SInt32)FloatFloor((float)GetActorBase(false)->GetActorValue(ActorValue::SNEAK))) >= 2)
#else
        if (SkillLevel::GetSkillLevel(GetBaseActorValue(ActorValue::SNEAK)) >= 2)
#endif
            return 0;
    }
    if (GetObjectReference()->GetFormType() == CREA_ID)
    {
        TESCreature* pCreature = (TESCreature*)GetObjectReference();
        if (pCreature)
            iWeight = (SInt32)pCreature->GetFootWeight();
    }
    else
    {
        InventoryChanges* pChanges = m_Extra.GetContainerChanges();
        if (pChanges)
        {
            ItemChange* pItem = pChanges->GetWornItem(BO_FOOT, false);
            if (pItem)
            {
                if (pItem->pContainerObj)
                    iWeight = (SInt32)((TESObjectARMO*)pItem->pContainerObj)->GetFormWeight();
                delete pItem;
            }
        }
    }
    return iWeight;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F5870 XB1.2.1 0x8237DF60 PC1.2 0x005F56B0 PC1.1 0x005E1BF0 PC1.0 0x005E1D10 XB1.0 ?.
void Actor::InitiateCastTouchSpellPackage(MagicItem* apSpell, TESObjectREFR* apTarget)
{
    MagicItemForm* pmagicItemForm = dynamic_cast<MagicItemForm*>(apSpell);
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_CAST_TOUCH_SPELL);
    ppack->SetMustReachLocation(true);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetRadius(0);
    ploc->SetLocReference(apTarget);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->CalculateProcedureType();
    ppack->pPackTarg->SetTargType(PTT_OBJECT);
    ppack->pPackTarg->SetTargObject(pmagicItemForm);
    PutCreatedPackage(ppack, 1, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005F59E0 XB1.2.1 0x8237E118 PC1.2 0x005F5820 PC1.1 0x005E1D60 PC1.0 0x005E1E80 XB1.0 ?.
void Actor::InitiateCastTargetSpellPackage(MagicItem* apSpell, TESObjectREFR* apTarget, bool abAddIndex)
{
    MagicItemForm* pmagicItemForm = dynamic_cast<MagicItemForm*>(apSpell);
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_CAST_TARGET_SPELL);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(apTarget);
    ploc->SetRadius(0x78);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->CalculateProcedureType();
    ppack->pPackTarg->SetTargType(PTT_OBJECT);
    ppack->pPackTarg->SetTargObject(pmagicItemForm);
    PutCreatedPackage(ppack, 1, 1);
    if (abAddIndex)
        pCurrentProcess->AddToProcedureIndexRunning(this, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E65B0 XB1.2.1 0x82385918 PC1.2 0x005E6400 PC1.1 0x005D4540 PC1.0 0x005D46C0 XB1.0 ?.
float Actor::GetCurrentSpeed()
{
    float fSpeed;
    if (!pCurrentProcess->GetProcessLevel())
    {
        if (pCurrentProcess->GetMoveMode() & 0x200)
        {
            if (pCurrentProcess->GetMoveMode() & 0x800)
                fSpeed = Actor::GetSwimRunSpeed();
            else if (pCurrentProcess->GetMoveMode() & 0x2000)
                fSpeed = Actor::GetFlySpeed();
            else
                fSpeed = GetRunSpeed();
        }
        else if (pCurrentProcess->GetMoveMode() & 0x800)
            fSpeed = GetSwimWalkSpeed();
        else if (pCurrentProcess->GetMoveMode() & 0x2000)
            fSpeed = Actor::GetFlySpeed();
        else
            fSpeed = GetWalkSpeed();
    }
    else
        fSpeed = GetWalkSpeed();
    return fSpeed;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E8E60 XB1.2.1 0x82390DF0 PC1.2 0x005E8CB0 PC1.1 0x005DC990 PC1.0 0x005DCAB0 XB1.0 ?.
void Actor::SetRestrained(bool abFlag)
{
    if (abFlag)
    {
        SetLifeState(ACTOR_LIFE_STATE_RESTRAINED);
        if (pCurrentProcess)
            pCurrentProcess->SetMoveMode(0);
    }
    else if (eLifeState == ACTOR_LIFE_STATE_RESTRAINED)
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
}

// Barter gold bonus of master mercantile.
// GLOBAL PC1.2.1 0x00B375E8 XB1.2.1 0x82A725B4 PC1.2 0x00B375E8 PC1.1 0x00AF6750 PC1.0 0x00ADD8F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkExtraBarterGoldMaster;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1E30 XB1.2.1 0x82365838 PC1.2 0x005E1C90 PC1.1 0x005D67A0 PC1.0 0x005D68C0 XB1.0 ?.
bool Actor::HasNoRumors()
{
    if (!IsNPC())
        return true;
    ExtraHasNoRumors* pextra = (ExtraHasNoRumors*)m_Extra.GetExtraData(EXTRA_NO_RUMORS);
    if (pextra)
        return pextra->bNoRumors;
    TESActorBase* pBase = GetActorBase(false);
    return pBase->GetNoRumors();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005FAA70 XB1.2.1 0x8236B5E8 PC1.2 0x005FA8B0 PC1.1 0x005EE380 PC1.0 0x005EE470 XB1.0 ?.
UInt32 Actor::GetBarterGoldBase()
{
    TESActorBase* pActorBase = GetActorBase(false);
    UInt16 usBarterGold = pActorBase->actorData.usBartergold;
    UInt32 igold = m_Extra.GetInvestmentGold() + usBarterGold;
#ifdef VIBLIVION_OBSE
    if (SkillLevel::GetSkillLevel(pPlayer->GetBaseActorValue(ActorValue::MERCANTILE)) == SkillLevel::MASTER && OBSEHooks::SkillPerkEnabled(ActorValue::MERCANTILE, 4))
#else
    if (SkillLevel::GetSkillLevel(pPlayer->GetBaseActorValue(ActorValue::MERCANTILE)) == SkillLevel::MASTER)
#endif
        igold += iPerkExtraBarterGoldMaster.uValue.i;
    return igold;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E3400 XB1.2.1 0x8236BCB0 PC1.2 0x005E3260 PC1.1 0x005D8410 PC1.0 0x005D8530 XB1.0 ?.
bool Actor::IsAllowedToSwim()
{
    if (bInWater)
        return true;
    if (IsFightingOrAlarmed())
    {
        CombatController* pcont = GetCombatController();
        if (pcont)
        {
            if (!FightsInWater() && pcont->eCurrentStrategy != CombatController::FLEE)
                return false;
            UInt32 uiState = pcont->GetStrategy();
            if (uiState == 0xD || CombatController::IsRangeStrategy((CombatController::Strategy)uiState))
                return false;
        }
        return DoesSwim();
    }
    bool bretval = false;
    if (IsNPC())
    {
        if (GetCurrentAIProcess() && pCurrentProcess->pCurrentPackage)
        {
            bool bSwim = (pCurrentProcess->pCurrentPackage->PackData.iPackFlags >> 18) & 1;
            if (bSwim)
                bretval = true;
        }
    }
    else
        bretval = DoesSwim();
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0710 XB1.2.1 ? PC1.2 0x005E0500 PC1.1 0x005D24E0 PC1.0 0x005D2670 XB1.0 ?.
bool Actor::IsBadConnection(TESPathGridPoint* apPoint1, TESPathGridPoint* apPoint2)
{
    bool bResult = false;
    if (!apPoint1)
    {
    }
    else if (!apPoint2)
    {
    }
    else if (pCurrentProcess && pCurrentProcess->GetPathSystem() && pCurrentProcess->GetPathSystem()->GetPathLevel() == PATH_HIGH)
    {
        PathHigh* ppath = (PathHigh*)pCurrentProcess->GetPathSystem();
        if (ppath)
            bResult = ppath->IsBadConnection(apPoint1, apPoint2);
    }
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E4140 XB1.2.1 0x823726C8 PC1.2 0x005E3FA0 PC1.1 0x005D2FC0 PC1.0 0x005D3150 XB1.0 ?.
void Actor::GetOutofFurnitureQuick()
{
    if (!pCurrentProcess->GetSitSleepState())
        return;
    if (GetHorse())
        return;
    {
        BaseProcess* pProcess = pCurrentProcess;
        ((TESObjectREFR*)pProcess->GetCurrentFurniture())->SetMarkerUsed(pProcess->GetCurrentFurnitureIndex(), false);
    }
    GetAnimation()->cSkipNextBlend = 1;
    GetCurrentAIProcess()->SetSitSleepState(this, SIT_SLEEP_NORMAL, GetCurrentAIProcess()->GetCurrentFurniture(), 0x7F);
    (pCurrentProcess->GetFurnitureMarker())->SetHeading(0.0f);
    (pCurrentProcess->GetFurnitureMarker())->SetNumber(0);
    (pCurrentProcess->GetFurnitureMarker())->SetPosition(NiPoint3::ZERO);
    GetCurrentAIProcess()->SetFurniture(0, 0x7F, GetCurrentAIProcess()->GetFurnitureMarker());
    if (this == pPlayer)
        pPlayer->ClearSitHeadingDelta();
    SetChaseBip(false);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E08C0 XB1.2.1 0x823752C0 PC1.2 0x005E06B0 PC1.1 0x005D3490 PC1.0 0x005D3620 XB1.0 ?.
bool Actor::DrinkPotion(AlchemyItem* apPotion, ExtraDataList* pextra, bool abNow)
{
    if (!apPotion)
        return false;
    bool bconsumed = true;
    if (this == pPlayer && !abNow)
    {
        bconsumed = pPlayer->AddEatDrinkItem(apPotion);
        if (bconsumed)
            RemoveItem(apPotion, pextra, 1, 0, 0, 0, 0, 0, 1, 0);
    }
    else
    {
        SetCurrentSpell(apPotion);
        ReleaseCast(0);
        if (this != pPlayer)
            RemoveItem(apPotion, pextra, 1, 0, 0, 0, 0, 0, 1, 0);
    }
    if (this == pPlayer)
        QuickKeysMenu::CheckForItemsGone();
#ifdef VIBLIVION_OBSE
    if (bconsumed && abNow)
        OBSEHooks::DrinkPotion(this, apPotion);
#endif
    return bconsumed;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E5850 XB1.2.1 0x8237D530 PC1.2 0x005E56A0 PC1.1 0x005D3E00 PC1.0 0x005D3F80 XB1.0 ?.
float Actor::GetAnimGroupDuration(ANIM_GROUP_ENUM aeGroup)
{
    float fDuration = 0.0f;
    if (GetAnimation() && GetAnimGroup(aeGroup, 0, 0))
    {
        TESAnimGroup* panimGroup = GetAnimation()->GetTESAnimGroup(GetAnimGroup(aeGroup, 0, 0));
        if (panimGroup)
            fDuration = panimGroup->GetTime(AGA_STOP);
    }
    return fDuration;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E6780 XB1.2.1 0x82386BB0 PC1.2 0x005E65D0 PC1.1 0x005D4670 PC1.0 0x005D47F0 XB1.0 ?.
ItemChange* Actor::GetItemBeingEscorted()
{
    ItemChange* pitem = 0;
    TESObjectREFR* pTarget = 0;
    TESBoundObject* pObj = 0;
    if (pCurrentProcess && pCurrentProcess->pCurrentPackage)
    {
        PackageTarget* pPackTarg = pCurrentProcess->pCurrentPackage->pPackTarg;
        if (pPackTarg)
        {
            switch (pPackTarg->GetTargType())
            {
            case PTT_REFERENCE:
                pTarget = pPackTarg->GetTargReference();
                break;
            case PTT_OBJECT:
                if (pPackTarg->GetTargObject() && pPackTarg->GetTargObject()->IsBoundObject())
                    pObj = (TESBoundObject*)pPackTarg->GetTargObject();
                break;
            case PTT_TYPE:
                pPackTarg->GetTargObjectType();
                break;
            }
        }
    }
    if (pTarget)
        pitem = GetInventoryItem(pTarget->GetObjectReference(), pTarget->GetFormID());
    else if (pObj)
        pitem = GetInventoryItem(pObj, 0);
    return pitem;
}

// Whether the current package is one of the fight/alarm package types (0xC, 0xF).
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Actor::IsFightingOrAlarmed()
{
    return pCurrentProcess && pCurrentProcess->pCurrentPackage && (pCurrentProcess->pCurrentPackage->GetPackType() == 0xC || pCurrentProcess->pCurrentPackage->GetPackType() == 0xF);
}

// Head tracking target: the process' head-track target. The package target distance check against
// fAIMaxHeadTrackDistance has no effect in this build (the remaster returns the package target when in range).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E6830 XB1.2.1 0x82386C90 PC1.2 0x005E6680 PC1.1 0x005D4710 PC1.0 0x005D4890 XB1.0 ?.
TESObjectREFR* Actor::GetHeadingTarget()
{
    if (pSaveLoadGame->GetLoading())
        return 0;
    if (!GetCurrentAIProcess())
        return 0;
    TESObjectREFR* ptar = GetCurrentAIProcess()->GetCurrentHeadTrackTarget();
    if (ptar)
        return ptar;
    if (pCurrentProcess && pCurrentProcess->GetPackageThatIsRunning() && this != pPlayer)
    {
        TESObjectREFR* pPackageTarget = GetCurrentPackageTarget();
        if (pPackageTarget)
        {
            pPackageTarget->GetDistanceFromReference(this, false);
            fAIMaxHeadTrackDistance.GetFloatPtr();
        }
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F0270 XB1.2.1 ? PC1.2 0x005F00B0 PC1.1 0x005DB970 PC1.0 0x005DBA90 XB1.0 ?.
bool Actor::IsCloseToGround(float afHeight)
{
    bool bres = true;
    bhkCharacterController* pcon = GetCharController();
    if (pcon && m_spData3D)
    {
        NiAVObject* pav = m_spData3D->GetObjectByName("Bip01 NonAccum");
        if (pav)
        {
            NiPoint3 kBone = pav->GetWorldTranslate();
            NiPoint3 bipPos;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            pcon->GetPosition(bipPos);
#else // 1.2 change: the position goes through the NiPoint3 GetPosition wrapper.
            {
                hkVector4 kPosition;
                pcon->GetPosition(kPosition);
                HK2NI(&bipPos, &kPosition);
            }
#endif
            float fh = kBone.z - bipPos.z;
            bres = fh <= afHeight;
        }
    }
    return bres;
}

// GLOBAL PC1.2.1 0x00B394C0 XB1.2.1 0x82A7448C PC1.2 0x00B394C0 PC1.1 0x00AF77B8 PC1.0 0x00ADF718 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoEatQuestItem;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E0200 XB1.2.1 ? PC1.2 0x005DFFF0 PC1.1 0x005D1CB0 PC1.0 0x005D1E40 XB1.0 ?.
void Actor::SetEditorLocation(TESWorldSpace* apWorld, TESObjectCELL* apInterior, const NiPoint3& aCoord, float afZRot)
{
    EditorLocCoord = aCoord;
    fEditorLocZRot = afZRot;
    if (apInterior && apInterior->GetInterior())
    {
        pEditorLocForm = (TESForm*)apInterior;
        return;
    }
    this->pEditorLocForm = (TESForm*)apWorld;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F25F0 XB1.2.1 0x82370790 PC1.2 0x005F2430 PC1.1 0x005E6000 PC1.0 0x005E6140 XB1.0 ?.
void Actor::RestoreMagicka(float afSecondsElapsed, bool bIgnoreSpell)
{
    if (GetCurrentSpell() && bIgnoreSpell)
        return;
    float fmodifiers = 0.0f;
    if (IsPc())
        fmodifiers = pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::MAGICKA);
    else
    {
        BaseProcess* pProcess = pCurrentProcess;
        if (pProcess)
            fmodifiers = pProcess->GetMagicModifier(ActorValue::MAGICKA);
    }
    float fmaxMagicka = GetBaseActorValue(ActorValue::MAGICKA) + fmodifiers;
    float magicka = GetActorFloatValue(ActorValue::MAGICKA);
    if (FloatFloor(magicka) < fmaxMagicka)
    {
        float fmagickaModifier = MagicFormulas::CalcMagickaReturn(GetActorValue(ActorValue::WILLPOWER), GetActorValue(ActorValue::STUNTED_MAGICKA), fmaxMagicka) * afSecondsElapsed;
        if (fmagickaModifier > 0.0f)
            GameModActorValue(ActorValue::MAGICKA, fmagickaModifier, 0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E44C0 XB1.2.1 0x823750E0 PC1.2 0x005E4320 PC1.1 0x005D3370 PC1.0 0x005D3500 XB1.0 ?.
void Actor::Eat(TESBoundObject* apfood, ExtraDataList* pextra, bool abNow)
{
    if (!apfood)
        return;
    if (apfood->GetQuestObject())
    {
        Interface::ShowText(sNoEatQuestItem.uValue.str, 0, 1, -1.0f);
        return;
    }
    if (!pSaveLoadGame->GetLoading())
    {
        Script::SetActionFlag(this, pextra, 2);
#ifdef VIBLIVION_OBSE
        if (abNow)
            OBSEHooks::EatIngredient(this, apfood);
#endif
        Script::SetActionFlag(apfood, GetExtra(), 2);
    }
    MagicItem* peatspell = 0;
    if (apfood->IsMagicItem())
        peatspell = (MagicItemObject*)apfood;
    if (this == pPlayer && !abNow)
    {
        pPlayer->IncMiscStat(PlayerCharacter::MSL_INGREDIENTS_EATEN, 1);
        if (pPlayer->AddEatDrinkItem(peatspell))
            RemoveItem(apfood, pextra, 1, 0, 0, 0, 0, 0, 1, 0);
        return;
    }
    SetCurrentSpell(peatspell);
    ReleaseCast(0);
    if (this != pPlayer)
        RemoveItem(apfood, pextra, 1, 0, 0, 0, 0, 0, 1, 0);
    if (this == pPlayer)
        QuickKeysMenu::CheckForItemsGone();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005ED730 XB1.2.1 0x823773D0 PC1.2 0x005ED570 PC1.1 0x005D9560 PC1.0 0x005D9680 XB1.0 ?.
bool Actor::ShouldTalkTo(TESObjectREFR* apRef)
{
    bool bflag = false;
    if (!GetCurrentAIProcess())
        return false;
    if (GetParentCell() && GetParentCell()->GetInterior())
    {
        if (fabs(GetLocationOnReference().z - apRef->GetLocationOnReference().z) > 90.0f)
            return bflag;
    }
    if (pCurrentProcess && pCurrentProcess->pCurrentPackage && ((UInt8)(pCurrentProcess->pCurrentPackage->PackData.iPackFlags >> 12) & 1))
        return false;
    if (!IsDead(false)
        && !IsSleeping()
        && !IsEating()
        && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_NORMAL)
        && !(GetCurrentPackage() && GetCurrentPackage()->IsInterruptPackage())
        && pCurrentProcess->GetAwarePlayerTimer() <= 0.0f)
        bflag = true;
    return bflag;
}

// GLOBAL PC1.2.1 0x00B37BF0 XB1.2.1 ? PC1.2 0x00B37BF0 PC1.1 0x00AF6A24 PC1.0 0x00ADDBB0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPainDelay;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EF9B0 XB1.2.1 0x82389B38 PC1.2 0x005EF7F0 PC1.1 0x005DACA0 PC1.0 0x005DADC0 XB1.0 ?.
WeaponObject* Actor::SetHavokWeapon(bool abTF)
{
    WeaponObject* pwo = 0;
    if (m_spData3D)
    {
        NiAVObject* pav = (NiAVObject*)BSUtilities::GetObjectByName(m_spData3D, "Weapon");
        if (pav)
        {
            if (abTF)
            {
                if (!(pav->GetCollisionObject() ? pav->GetCollisionObject() : 0) && pCurrentProcess->GetCurrentWeapon(1))
                {
                    TESObjectWEAP* pweapon = (TESObjectWEAP*)pCurrentProcess->GetCurrentWeapon(1)->pContainerObj;
                    float fattackReach = pweapon->GetData()->fReach;
                    float fLength = CombatFormulas::CalcWeaponReach(fattackReach) - 24.0f;
                    pwo = new WeaponObject(fLength, 3.0f, pav, 0);
                }
            }
            else
                pav->SetCollisionObject(0);
        }
    }
    return pwo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E70F0 XB1.2.1 0x8238BD78 PC1.2 0x005E6F40 PC1.1 0x005DAF20 PC1.0 0x005DB040 XB1.0 ?.
void Actor::TriggerPain(bool abVoice, bool abBlur)
{
    BaseProcess* pBase;
    if (IsDead(false) || IsKnockedOut() || eLifeState == ACTOR_LIFE_STATE_REANIMATE || (pBase = pCurrentProcess) == 0 || pBase->GetProcessLevel())
        return;
    HighProcess* pprocess = (HighProcess*)pCurrentProcess;
    if (fLastUpdate < pprocess->GetVoiceTimer() && fLastUpdate > pprocess->GetVoiceTimer() - *fPainDelay.GetFloatPtr())
        return;
    pprocess->fVoiceTimer = this->fLastUpdate + *fPainDelay.GetFloatPtr();
    if (this == pPlayer)
    {
        if (abBlur)
            StartGethitEffect(1.5f);
        if (abVoice)
            pPlayer->CombatVocalization(0, 1, 0);
        return;
    }
    if (abVoice)
    {
        TESGameSoundHandle* psound = pprocess->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        SpeakCombatTopic(&psound, this, 0, 1, 0);
    }
}

// Puts the actor into a flee package with a waterbreathing spell lookup.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F5730 XB1.2.1 0x8237DE18 PC1.2 0x005F5570 PC1.1 0x005E1AC0 PC1.0 0x005E1BE0 XB1.0 ?.
void Actor::InitiateSurfacePackage()
{
    if (IsHorse() && GetRider())
        return;
    if (this == pPlayer)
        return;
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_SURFACE);
    ppack->PackData.iPackFlags |= 6;
    PackageLocation* pLocation = new PackageLocation;
    pLocation->SetLocType(PLT_REFERENCE);
    pLocation->SetLocReference(this);
    ppack->SetPackageLocation(pLocation);
    if (pLocation)
        delete pLocation;
    ppack->CalculateProcedureType();
    FindASpellToUse(POTYPE_SPELL_SELF, (MagicSystem::EffectID)('RBAW'), 1);
    PutCreatedPackage(ppack, true, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E2210 XB1.2.1 0x82366778 PC1.2 0x005E2070 PC1.1 0x005D70C0 PC1.0 0x005D71E0 XB1.0 ?.
void Actor::GetDerivedAttributeValues(ActorValue::Index aiWhich, float& afModifier, float& afMult)
{
    afModifier = 0.0f;
    afMult = 1.0f;
    if (ActorValue::IsDerivedAttribute(aiWhich))
    switch (aiWhich)
    {
    case ActorValue::HEALTH:
        afModifier = (float)GamePlayFormulas::CalcPCBaseHealth(GetActorValue(ActorValue::STRENGTH), GetActorValue(ActorValue::ENDURANCE));
        return;
    case ActorValue::MAGICKA:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
        afMult = GetActorFloatValue(ActorValue::MAGICKA_MULTIPLIER) / 10.0;
    {
        bool bIsPC = IsPc();
        afModifier = (float)GamePlayFormulas::CalculateMagicka(GetActorValue(ActorValue::INTELLIGENCE), bIsPC);
    }
#else
        // 1.0/1.1 scale by the multiplier in single precision.
        afMult = GetActorFloatValue(ActorValue::MAGICKA_MULTIPLIER) / 10.0f;
        afModifier = (float)GamePlayFormulas::CalculateMagicka(GetActorValue(ActorValue::INTELLIGENCE), IsPc());
#endif
        return;
    case ActorValue::FATIGUE:
        afModifier = (float)Calc_ActorBaseFatigue(GetActorValue(ActorValue::STRENGTH), GetActorValue(ActorValue::ENDURANCE), GetActorValue(ActorValue::AGILITY), GetActorValue(ActorValue::WILLPOWER));
        return;
    case ActorValue::ENCUMBRANCE:
        afModifier = GamePlayFormulas::GetActorMaxEncumbrance((float)GetActorValue(ActorValue::STRENGTH));
        return;
    }
}

extern SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility;
extern float fPlayerCameraAlpha;
extern float fHorseAlpha;
extern Actor* pHorseAlpha;

#define ACTOR_ALPHA_MIN(a, b) ((a) < (b) ? (a) : (b))
#define ACTOR_ALPHA_MAX(a, b) ((a) > (b) ? (a) : (b))

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EE1B0 XB1.2.1 0x823839F8 PC1.2 0x005EDFF0 PC1.1 0x005DA1C0 PC1.0 0x005DA2E0 XB1.0 ?.
void Actor::UpdateAlpha()
{
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && &m_Extra && m_Extra.GetRefractionPropertyExtra())
    {
        SetRefraction(true, this->m_Extra.GetRefractionPropertyExtra()->fRefractionPower);
        return;
    }
    float fChameleon = ACTOR_ALPHA_MIN(1.0f, ACTOR_ALPHA_MAX(0.0f, 1.0f - GetActorFloatValue(ActorValue::CHAMELEON) / 100.0f));
    bool invisible;
    float finvisibility;
    float fInvisible = (float)GetActorValue(ActorValue::INVISIBILITY);
    if (fInvisible > 0.0f)
    {
        invisible = true;
        finvisibility = 0.0f;
    }
    else
    {
        invisible = false;
        finvisibility = 1.0f;
    }
    float ffade = 1.0f;
    float fextra = 1.0f;
    if (pCurrentProcess && !pCurrentProcess->GetProcessLevel())
    {
        fextra = pCurrentProcess->GetAlphaMult();
        ffade = ((HighProcess*)pCurrentProcess)->GetFadeAlpha();
        if (pCurrentProcess->GetFadeState() == BaseProcess::FADE_OUT)
            finvisibility = 1.0f;
    }
    float ffinalAlpha = finvisibility * fChameleon * ffade * fextra;
    if (this == pPlayer)
    {
        if (invisible)
        {
            if (ffinalAlpha < fMagicPlayerMinimumInvisibility.uValue.f)
                ffinalAlpha = fMagicPlayerMinimumInvisibility.uValue.f;
        }
        ffinalAlpha = fPlayerCameraAlpha * ffinalAlpha;
    }
    if (this == pHorseAlpha)
        ffinalAlpha = fHorseAlpha;
    SetAlpha(ffinalAlpha);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EFFD0 XB1.2.1 0x8238B348 PC1.2 0x005EFE10 PC1.1 0x005E3A30 PC1.0 0x005E3B90 XB1.0 ?.
void Actor::SetAnimAction(ANIMATION_ACTION aeAction, BSAnimGroupSequence* apAnimSeq)
{
    BSAnimGroupSequence* pSequence = (BSAnimGroupSequence*)apAnimSeq;
    switch (pCurrentProcess ? pCurrentProcess->GetAnimAction() : -1)
    {
    case 6:
        {
            bool bSkip = false;
            switch (aeAction)
            {
            case ANIM_ACTION_ATTACK:
                if (pSequence && pSequence->GetAnimGroup()->GetType() == ANIM_GROUP_BLOCK_ATTACK)
                    bSkip = true;
                break;
            case ANIM_ACTION_BLOCK:
                bSkip = true;
                break;
            }
            if (bSkip)
                break;
        }
        if (pSequence && animGroupInfo[pSequence->GetAnimGroup()->GetType()].eSectionLayer == AGS_LEFT_ARM)
            break;
        {
            Animation* panim = TESObjectREFR::GetAnimation();
            if (panim)
            {
                panim->ClearGroup(AGS_LEFT_ARM, 0.0f);
                if (this == pPlayer)
                {
                    Animation* pPlayerAnim = pPlayer->GetAnimation(true);
                    pPlayerAnim->ClearGroup(AGS_LEFT_ARM, 0.0f);
                }
            }
        }
        break;
    case 3:
        if (!pCurrentProcess || !pCurrentProcess->GetCurrentWeapon(1) || ((TESObjectWEAP*)pCurrentProcess->GetCurrentWeapon(1)->GetContainerObject())->GetWeaponType() != WEAPON_MARKSMAN_BOW)
            break;
    case 5:
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        if (((pCurrentProcess ? pCurrentProcess->GetAnimAction() : -1) == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED && aeAction != ANIM_ACTION_ATTACK_FOLLOW_THROUGH)
            || ((pCurrentProcess ? pCurrentProcess->GetAnimAction() : -1) == 3 && aeAction != ANIM_ACTION_NONE && aeAction != ANIM_ACTION_ATTACK))
        {
            BipedAnim* ptmpBiped = GetBiped();
            SInt32 ibipedCount = 1;
            if (this == pPlayer)
                ibipedCount = 2;
            do
            {
                if (this == pPlayer && ibipedCount == 1)
                    {
                    bool bThirdPerson = pPlayer->Is3rdPerson();
                    ptmpBiped = pPlayer->GetBiped(bThirdPerson);
                }
                NiNode* parrow = pCurrentProcess->GetArrowBone(ptmpBiped);
                if (parrow)
                    parrow->m_kChildren.RemoveAll();
            } while (--ibipedCount);
        }
        break;
    }
#ifdef VIBLIVION_OBSE
    if (pCurrentProcess && aeAction != ANIM_ACTION_NONE && pCurrentProcess->GetAnimAction() != aeAction)
        OBSEHooks::ActionChange(this, aeAction);
#endif
    if (pCurrentProcess)
        pCurrentProcess->SetAnimAction(aeAction, pSequence);
}

extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC;
// GLOBAL PC1.2.1 0x00B36C10 XB1.2.1 ? PC1.2 0x00B36C10 PC1.1 0x00AF5BA4 PC1.0 0x00ADCD88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActorTurnDegree;
// GLOBAL PC1.2.1 0x00B36C18 XB1.2.1 ? PC1.2 0x00B36C18 PC1.1 0x00AF5DE0 PC1.0 0x00ADCF80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActorKeepTurnDegree;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00603500 XB1.2.1 0x82386F88 PC1.2 0x00603340 PC1.1 0x005F3D50 PC1.0 0x005F3E40 XB1.0 ?.
void Actor::ProcessTracking(float afDelta)
{
    if (!pCurrentProcess || pCurrentProcess->GetProcessLevel())
        return;
    HighProcess* phighProcess = (HighProcess*)pCurrentProcess;
    if (!phighProcess || !pCurrentProcess || !pCurrentProcess->GetFaceAnimationData(this))
        return;
    if (!m_spData3D)
        return;
    NiAVObject* pbip01Node = m_spData3D->GetObjectByName("Bip01 NonAccum");
    NiAVObject* pspine2Node = pbip01Node->GetObjectByName("Bip01 Spine2");
    NiAVObject* pheadNode = pspine2Node->GetObjectByName("Bip01 Head");
    if ((~iVisFlags & 7) != 0)
    {
        bWasInFrustum = 0;
        (pCurrentProcess ? pCurrentProcess->GetFaceAnimationData(this) : 0)->bShouldHeadTrack = 0;
        return;
    }
    if (!this->bWasInFrustum)
    {
        GetFaceAnimationData()->bFullTrackUpdate = 1;
        this->bWasInFrustum = 1;
    }
    if (pPlayer->GetDistanceFromReference(this, false) > fAIMaxHeadTrackDistanceFromPC.uValue.f)
    {
        GetFaceAnimationData()->bShouldHeadTrack = 0;
        return;
    }
    if (pCurrentProcess->GetCurrentHeadTrackTarget() && pCurrentProcess->GetCurrentHeadTrackTarget()->IsMobileObject() && !pCurrentProcess->GetCurrentHeadTrackTarget()->Get3D())
        pCurrentProcess->ClearAllHeadTrackTargets();
    fUpdateTargetTimer -= appTimer.GetSeconds();
    fHeadTrackTimer -= appTimer.GetSeconds();
    if (this->fUpdateTargetTimer <= 0.0f)
    {
        this->fUpdateTargetTimer += RandomFloat(0.2f, 0.4f);
        if (pCurrentProcess->CanSetDefaultHeadTrackTarget())
        {
            if (fHeadTrackTimer < 0.0f)
                fHeadTrackTimer = 0.0f;
            TESObjectREFR* currentBestTarget = GetBestDefaultHeadTrackTarget();
            if (GetCurrentPackage() && (GetCurrentPackage()->GetPackType() == 6 || GetCurrentPackage()->GetPackType() == 9)
                && GetCurrentPackage() && GetCurrentPackage()->pPackTarg)
            {
                TESObjectREFR* ppackTarg = GetCurrentPackage()->pPackTarg->GetTargReference();
                if (ppackTarg)
                {
                    float fminTargetDist = 100.0f;
                    if (ppackTarg == pPlayer)
                        fminTargetDist = 500.0f;
                    if (GetDistanceFromReference(ppackTarg, false) < fminTargetDist)
                        currentBestTarget = ppackTarg;
                }
            }
            if (currentBestTarget != pCurrentProcess->GetCurrentHeadTrackTarget())
            {
                pCurrentProcess->SetDefaultHeadTrackTarget(currentBestTarget);
                fHeadTrackTimer = RandomFloat(4.0f, 10.0f);
            }
        }
    }
    if (ShouldRotateToTrack(0))
    {
        phighProcess->SetForceRotate(1);
        NiPoint3 delta = ((pCurrentProcess->GetCurrentHeadTrackTarget()->GetLocationOnReference()) - GetLocationOnReference());
        float ftorsoHeading = PathHigh::GetZAngleFromVector(delta);
        float fignore = 0.0f;
        float fangledif = PathHigh::GetActorAngleDelta(this, ftorsoHeading, fignore);
        float ftargetangle = (float)(iActorTurnDegree.uValue.i* 0.017453292f * 0.8f);
        if (IsTurning())
            ftargetangle = (float)(iActorKeepTurnDegree.uValue.i * 0.017453292f * 0.8f);
        fangledif = fabs(fangledif);
        if (fangledif > ftargetangle)
            PathHigh::RotateActor(this, ftorsoHeading, 1);
        else
            ClearMoveMode(0x30);
    }
    BSFaceGenAnimationData* panimdata = GetFaceAnimationData();
    double distance = pPlayer->GetDistanceFromReference(phighProcess->GetCurrentHeadTrackTarget(), false);
    bool bcloseEnough;
    if (*fAIMaxSmileDistance.GetFloatPtr() >= distance)
        bcloseEnough = true;
    else
        bcloseEnough = false;
    if (panimdata)
    {
        if (IsInCombat(true))
        {
            if (BSFaceGenManager::GetUseEmotions())
            {
                panimdata->SetExpressionTargetFromDisposition(bcloseEnough ? GetDispositionForEmotions() : 50.0f, 0);
            }
            else
                panimdata->ResetCurrentMorphs(0.0f, true, false, false, false, false);
        }
        else if (BSFaceGenManager::GetUseEmotions())
        {
            if (pCurrentProcess)
            {
                if (!pCurrentProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE) && !pCurrentProcess->GetLastSpeakingEmotion())
                {
                    float value = bcloseEnough ? GetDispositionForEmotions() : 50.0f;
                    panimdata->SetExpressionTargetFromDisposition(value, 0);
                }
            }
            else
            {
                float value = bcloseEnough ? GetDispositionForEmotions() : 50.0f;
                panimdata->SetExpressionTargetFromDisposition(value, 0);
            }
        }
        else
            panimdata->ResetCurrentMorphs(0.0f, true, false, false, false, false);
    }
    bool bDoNotHeadTrackThisTime = false;
    if (eLifeState != ACTOR_LIFE_STATE_ALIVE && eLifeState != ACTOR_LIFE_STATE_RESTRAINED)
        bDoNotHeadTrackThisTime = true;
    if (pCurrentProcess && GetBiped())
    {
        if (GetHighestPriority(Get3D(), (GetBiped())->GetParentBone(BIPED_BONE_HEAD)) >= 90)
            bDoNotHeadTrackThisTime = true;
        if (TESAnimGroup::IsAttackAction(GetAnimation()->GetGroup(AGS_RIGHT_ARM)))
            bDoNotHeadTrackThisTime = true;
    }
    if (pCurrentProcess->GetCurrentHeadTrackTarget() && !bDoNotHeadTrackThisTime)
    {
        TESObjectREFR* pcurrentTarget = pCurrentProcess->GetCurrentHeadTrackTarget();
        if (pPlayer->IsSneaking() && pcurrentTarget == pPlayer)
        {
            bool blinesight = 1;
            int idetectionLevel = GetDetectionLevelAgainstActor(0, pPlayer, blinesight, pPlayer->IsPlayerCharacterInCombat(false), 0, 0);
            if (idetectionLevel <= 0)
                bDoNotHeadTrackThisTime = true;
        }
        NiPoint3 delta;
        delta = pcurrentTarget->GetLookingAtLocation() - GetLookingAtLocation();
        if (GetHorse() && pcurrentTarget->IsActor() && ((Actor*)pcurrentTarget)->GetHorse())
            delta.z = 0.0f;
        if (bDoNotHeadTrackThisTime)
            delta.z = 0.0f;
        delta.Unitize();
        panimdata->SetHeadTrackVector(delta, 0);
    }
    else
        panimdata->SetHeadTrackVector(NiPoint3::ZERO, 0);
    panimdata->SetHeadTrackRotateTorso(!IsMoving());
    pbip01Node->GetParent()->GetParent()->UpdateWorldData();
    pbip01Node->GetParent()->UpdateWorldData();
    pbip01Node->UpdateWorldData();
    if (GetFaceAnimationData())
    {
        GetFaceAnimationData()->UpdateTracking(appTimer.GetSeconds(), (NiNode*)pheadNode, (NiNode*)pbip01Node);
        if (GetFaceAnimationData()->bShouldHeadTrack && !bDisableHeadTracking.uValue.b)
        {
            float ftorsoPitch;
            float yaw;
            GetFaceAnimationData()->GetCurrentTorsoRotation(appTimer.GetSeconds(), (NiNode*)pheadNode, yaw, ftorsoPitch);
            ((BSBipNode*)pspine2Node->GetParent())->ApplyRotationToWholeSpine(yaw);
        }
    }
}

extern SettingT<GameSettingCollection> fObjectHitWeaponReach;
// GLOBAL PC1.2.1 0x00B37D30 XB1.2.1 ? PC1.2 0x00B37D30 PC1.1 0x00AF6EE0 PC1.0 0x00ADE038 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActivatePickLength;
NiPoint3 operator*(float afScale, const NiPoint3& arPoint);

// Casts the attack of the actor at the objects in front of it: knocks clutter, sprays blood and deals hand-to-hand
// or weapon damage to actors, and lets the player trigger traps. True when something was hit.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F9620 XB1.2.1 0x82393978 PC1.2 0x005F9460 PC1.1 0x005EDBC0 PC1.0 0x005EDCB0 XB1.0 ?.
bool Actor::ObjectHit()
{
    bool bret = false;
    TESObjectCELL* pcell = GetParentCell();
    bhkWorld* pw = pcell ? pcell->GetBHKWorld() : 0;
    HitCaster* phitCaster = pPlayer->GetHitCaster();
    float fPickLen;
    ItemChange* pweaponItem;
    if (pCurrentProcess && (pweaponItem = pCurrentProcess->GetCurrentWeapon(true)) != 0 && pweaponItem->pContainerObj)
        fPickLen = fObjectHitWeaponReach.uValue.f;
    else
        fPickLen = (float)(SInt32)iActivatePickLength.uValue.u;
    if (pw && phitCaster && !phitCaster->GetWorld())
    {
        NiPoint3 direction;
        NiPoint3 origin;
        GetEyeVector(origin, direction);
        phitCaster->Add(pw);
        UInt32 igroup = GetCollisionFilter().GetGroup();
        if (phitCaster->iGroup != igroup)
            phitCaster->SetShapeGroup(igroup);
        if (phitCaster->CastShape(origin, direction, fPickLen))
        {
            NiAVObject* phit3d = GetAVObjectForCollidable((hkCollidable*)phitCaster->PointCollector.getHits()[0].m_rootCollidableB);
            TESObjectREFR* pref = phit3d ? TESObjectREFR::FindReferenceFor3D(phit3d) : 0;
            hkRigidBody* prb = hkGetRigidBody(phitCaster->PointCollector.getHits()[0].m_rootCollidableB);
            if (prb)
            {
                bhkRigidBody* pbody = bhkRigidBody::Getbhk(prb);
                bret = true;
                NiAVObject* pav = Get3D();
                NiPoint3 swingStart = NiPoint3::ZERO;
                NiPoint3 swingEnd = NiPoint3::ZERO;
                if (pav)
                {
                    const NiTransform& rWorld = pav->GetWorldTransform();
                    swingStart = rWorld * *pCurrentProcess->GetWeaponLastPos();
                    swingEnd = rWorld * GetWeaponPosition();
                }
                NiPoint3 dir = swingEnd - swingStart;
                dir.Unitize();
                NiPoint3 contactPoint;
                HK2NI(&contactPoint, &phitCaster->PointCollector.getHits()[0].m_contact.getPosition());
                ItemChange* pcurrentWeaponItem = pCurrentProcess ? pCurrentProcess->GetCurrentWeapon(true) : 0;
                TESForm* pWeaponForm = pcurrentWeaponItem ? pcurrentWeaponItem->pContainerObj : 0;
                float fWeight;
                if (pWeaponForm)
                    fWeight = ((TESObjectWEAP*)pWeaponForm)->TESWeightForm::GetFormWeight();
                else
                {
                    ItemChange* parmorItem = GetArmorBeingWorn(BO_HAND);
                    if (parmorItem)
                        fWeight = ((TESObjectARMO*)parmorItem->pContainerObj)->TESWeightForm::GetFormWeight();
                    else
                    {
                        fWeight = 0.0f;
                        bret = false;
                    }
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                fWeight = fWeight + 3.0f;
#else
                fWeight = fWeight + 3.0;
#endif
                UInt32 key = phitCaster->PointCollector.getHits()[0].m_shapeKeyB;
                MATERIAL_TYPE emat = (MATERIAL_TYPE)0;
                if (pbody->GetCollisionFilter().GetLayer() == L_GROUND)
                    emat = (MATERIAL_TYPE)tes->GetLandMaterialType(contactPoint);
                else
                {
                    bhkShape* pshape = GetWorldObjectShape(pbody);
                    if (pshape)
                    {
                        emat = (MATERIAL_TYPE)pshape->QMaterial();
                        if (key != 0xFFFFFFFF)
                        {
                            bhkShapeCollection* pshapeCollection = pshape->FindShapeCollection();
                            if (pshapeCollection)
                                emat = (MATERIAL_TYPE)pshapeCollection->QSubMaterial(key);
                        }
                    }
                }
                float fobjectMass = NiMin(fWeight, *fWeaponClutterKnockMaxWeaponMass.GetFloatPtr());
                float fMult = *fWeaponClutterKnockMult.GetFloatPtr();
                NiPoint3 forceNI = dir * fMult * fobjectMass;
                float fmass = prb->getRigidMotion()->getMass();
                if (fmass < *fWeaponClutterKnockMinClutterMass.GetFloatPtr())
                {
                    float fScale = fmass / *fWeaponClutterKnockMinClutterMass.GetFloatPtr();
                    forceNI *= fScale;
                }
                if (pbody->GetCollisionFilter().GetLayer() == L_BIPED)
                    forceNI *= *fWeaponClutterKnockBipedScale.GetFloatPtr();
                hkVector4 forceHK;
                NI2HK(&forceHK, &forceNI);
                pw->MarkForWrite();
                const hkVector4& rPoint = phitCaster->PointCollector.getHits()[0].m_contact.getPosition();
                prb->activate();
                prb->getRigidMotion()->applyPointImpulse(forceHK, rPoint);
                pw->UnMarkForWrite();
                FakeWeaponHitSound(contactPoint, pref, pbody, emat);
                if (bret)
                {
                    NiPoint3 orientation = dir;
                    orientation -= (orientation.Dot(direction) * direction);
                    orientation.Unitize();
                    const char* pfilename;
                    if (pbody->GetCollisionFilter().GetLayer() == L_BIPED)
                    {
                        if (pref && pref->IsActor())
                            pfilename = ((Actor*)pref)->GetBloodSprayModel();
                        else
                            pfilename = sBloodParticleDefault.String();
                    }
                    else
                        pfilename = TESHavokUtilities::GetParticleFilenameForMaterial(emat);
                    if (pfilename)
                    {
                        UInt32 quad = GetParentCell()->GetQuadForRef(this);
                        NiNode* pparentnode = GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
                        BSTempEffectParticle* pparticle = new BSTempEffectParticle(GetParentCell(), 5.0f, pparentnode, pfilename, orientation,
                            contactPoint, 1.0f, 1);
                        g_processManager.AddTempEffect((BSTempEffect*)pparticle);
                    }
                }
                bret = true;
            }
            else
            {
                if (this != pPlayer)
                {
                    hkPhantom* pphanHK = hkGetPhantom(phitCaster->PointCollector.getHits()[0].m_rootCollidableB);
                    bhkPhantom* pphanBHK = pphanHK ? bhkPhantom::Getbhk(pphanHK) : 0;
                    if (pref && pref->IsActor() && !pref->IsDead(false) && pphanBHK
                        && pphanBHK->GetCollisionFilter().GetLayer() == L_CHARCONTROLLER)
                    {
                        ItemChange* pcurrentWeaponItem = pCurrentProcess ? pCurrentProcess->GetCurrentWeapon(true) : 0;
                        TESObjectWEAP* pWeaponForm = pcurrentWeaponItem ? (TESObjectWEAP*)pcurrentWeaponItem->pContainerObj : 0;
                        WEAPON_TYPE weapType = pWeaponForm ? (WEAPON_TYPE)(SInt8)pWeaponForm->GetWeaponType() : (WEAPON_TYPE)-1;
                        float ffakeDamage = 0.0f;
                        float funusedFatigueDamage;
                        if (pcurrentWeaponItem)
                            ffakeDamage = pcurrentWeaponItem->GetModifiedAttackDamage(this, 1.0f);
                        else if (IsCreature())
                            ffakeDamage = (float)GetAttackDamage();
                        else
                            CombatFormulas::CalcHandToHandDamage(GetActorValue(ActorValue::HANDTOHAND), GetActorValue(ActorValue::LUCK), GetActorValue(ActorValue::STRENGTH),
                                GetFatiguePercentage(), pref->IsKnockedOut(), ffakeDamage, funusedFatigueDamage);
                        Actor* pActor = (Actor*)pref;
                        if (pActor->IsCreature())
                            ImpactMixer::PlayHitSound(this, ffakeDamage, 0.0f, pActor, weapType, -1, -1, 0, 0);
                        else
                        {
                            ItemChange* parmorItem = pActor->GetRandomWornArmor();
                            if (parmorItem)
                            {
                                ImpactMixer::PlayHitSound(this, ffakeDamage, ffakeDamage, pActor, weapType,
                                ((TESObjectARMO*)parmorItem->pContainerObj)->GetArmorWeight(), -1, 1, 0);
                                delete parmorItem;
                            }
                            else
                                ImpactMixer::PlayHitSound(this, ffakeDamage, 0.0f, pActor, weapType, -1, -1, 1, 0);
                        }
                        bret = true;
                    }
                }
            }
            if (this == pPlayer)
            {
                TESTrapListener* pl;
                if (pref && pref->GetParentCell() && pref->GetParentCell()->GetBHKWorld())
                    pl = (TESTrapListener*)pref->GetParentCell()->GetBHKWorld()->pTrapListener;
                else
                    pl = 0;
                if (pl && pref == (TESObjectREFR*)InterfaceManager::Instance(false, true)->pActivateRef
                    && pl->IsCurrentTrigger(pref) && pref->GetExtra())
                {
                    Script::SetActionFlag(pref, pref->GetExtra(), 0x10000000);
                    bret = true;
                }
            }
        }
        phitCaster->Remove();
    }
    return bret;
}

extern SettingT<GameSettingCollection> sCanNotEquipQuestArrows;
extern TESForm* pRepairHammer;
extern TESForm* pVarlaStone;
extern TESForm* pWelkyndStone;
class TESSigilStone;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FAEA0 XB1.2.1 0x82371688 PC1.2 0x005FACE0 PC1.1 0x005E6380 PC1.0 0x005E64C0 XB1.0 ?.
void Actor::EquipObject(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool abNow, bool abForceEquip)
{
    bool bCantEquip = false;
    if (apObject->GetFormType() == AMMO_ID)
    {
        if (apObject->GetQuestObject())
        {
            Script::SetActionFlag(this, apExtra, 2);
            Script::SetActionFlag(apObject, GetExtra(), 2);
            if (IsPc())
                Interface::ShowText(sCanNotEquipQuestArrows.uValue.str, 0, 1, -1.0f);
            return;
        }
#if OBLIVION_VERSION >= OBLIVION_1_1_425
        // 1.1 change: arrows cannot be swapped while one is nocked.
        if (pCurrentProcess && pCurrentProcess->GetAnimAction() == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED)
        {
            if (IsPc())
                Interface::ShowText(sCantEquipGeneric.uValue.str, 0, 1, -1.0f);
            return;
        }
#endif
    }
    if (apExtra && apExtra->GetLeveledCreature() && !abForceEquip)
    {
        if (IsPc())
            Interface::ShowText(sCantEquipGeneric.uValue.str, 0, 1, -1.0f);
        return;
    }
    TESForm* pBase = GetObjectReference();
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, (pBase && IsActor()) ? (TESContainer*)(TESActorBase*)pBase : 0);
    SInt32 inum = pinventory->GetObjectCount(apObject);
    TESBipedModelForm* pmodel = TESBipedModelForm::GetFormAsBipedModel(apObject);
    if (inum <= 0)
        return;
    if (aiNumber <= 0 && (apObject->GetFormType() == AMMO_ID || apObject == pRepairHammer || apObject->GetFormType() == SLGM_ID))
        aiNumber = inum;
    float fHealth;
    ExtraHealth* pHealth;
    if (apExtra && (pHealth = (ExtraHealth*)apExtra->GetExtraData(EXTRA_HEALTH)) != 0)
        fHealth = pHealth->fHealth;
    else
        fHealth = (float)TESHealthForm::GetFormHealth(apObject);
    bool bEat = false;
    switch (apObject->GetFormType())
    {
    case WEAP_ID:
        if (GetHorse() && GetSitSleepState())
        {
            if (IsPc())
                Interface::ShowText(sCantEquipGeneric.uValue.str, 0, 1, -1.0f);
            return;
        }
        if (aiNumber > 1)
            aiNumber = 1;
        if (fHealth > 0.0f)
            Actor::AddWornItem(apObject, aiNumber, apExtra, abForceEquip);
        else if (IsPc() && Interface::GetMenuMode())
            Interface::ShowText(sCantEquipBrokenItem.uValue.str, 0, 1, -1.0f);
        pPlayer->ResetInsufficientChargeMessage();
        ResetArmorRating();
        break;
    case ARMO_ID:
        if (pmodel->FillsBipedSlot(BO_SHIELD, false) && fHealth <= 0.0f)
        {
            if (IsPc() && Interface::GetMenuMode())
                Interface::ShowText(sCantEquipBrokenItem.uValue.str, 0, 1, -1.0f);
            return;
        }
        ResetArmorRating();
    case LIGH_ID:
        if (apObject->GetFormType() == LIGH_ID)
        {
            TESForm* pSound = pDataHandler->GetSound("ITMTorchHeldEquip");
            if (pSound)
            {
                TESGameSoundHandle* pHandle;
                if (IsPc() && Interface::GetMenuMode())
                    pHandle = PlaySoundA(pSound->GetFormID(), 0, 0x121, 1);
                else
                    pHandle = PlaySoundA(pSound->GetFormID(), 0, 0x102, 1);
                if (pHandle)
                    delete pHandle;
            }
        }
    case CLOT_ID:
        if (CanCastWornEnchantment((TESBoundObject*)apObject, apExtra))
        {
            if (aiNumber > 1)
                aiNumber = 1;
            if (Actor::AddWornItem(apObject, aiNumber, apExtra, abForceEquip))
            {
                if (IsPc() && !abNow)
                    pPlayer->AddQueuedEnchantment((TESBoundObject*)apObject, apExtra);
                else
                    CheckEquipWornEnchantment((TESBoundObject*)apObject, apExtra);
            }
            break;
        }
        if (this != pPlayer)
            break;
        Interface::ShowText(sCanNotEquipWornEnchantment.uValue.str, 0, 1, -1.0f);
        return;
    case AMMO_ID:
        Actor::AddWornItem(apObject, aiNumber, apExtra, abForceEquip);
        if (ArrowProjectile::GetArrowCount() > 0)
            ArrowProjectile::DeleteAttachedArrows(apObject, aiNumber, this, true, true);
        break;
    case INGR_ID:
        Script::SetActionFlag(this, apExtra, 2);
        if (!apObject->GetQuestObject())
        {
            Eat(apObject, apExtra, this != pPlayer);
            PlayPickUpSound(apObject, 1, 1);
        }
        else if (IsPc())
            Interface::ShowText(sNoEatQuestItem.uValue.str, 0, 1, -1.0f);
        return;
    case ALCH_ID:
        bEat = true;
        if (((AlchemyItem*)apObject)->CanBePoison())
        {
            if (this != pPlayer)
                break;
            pPlayer->CheckPoisonWeapon((AlchemyItem*)apObject);
            return;
        }
        Script::SetActionFlag(this, apExtra, 2);
        if (DrinkPotion((AlchemyItem*)apObject, apExtra, this != pPlayer))
            PlayPickUpSound(apObject, 1, 1);
        return;
    case APPA_ID:
    {
        if (this != pPlayer)
            break;
        if (pPlayer->IsPlayerCharacterInCombat(false) && !iAllowAlchemyDuringCombat.uValue.i)
        {
            Interface::ShowText(sCanNotEquipAlchemy.uValue.str, 0, 1, -1.0f);
            return;
        }
        InventoryChanges* pcontainerInventory = m_Extra.GetContainerChanges();
        if (pcontainerInventory)
        {
            ItemChange* pMortor = pcontainerInventory->GetBestApparatus(APPARATUS_MORTAR_PESTLE);
            ItemChange* pAlembic = pcontainerInventory->GetBestApparatus(APPARATUS_ALEMBIC);
            ItemChange* pCalcinator = pcontainerInventory->GetBestApparatus(APPARATUS_CALCINATOR);
            ItemChange* pRetort = pcontainerInventory->GetBestApparatus(APPARATUS_RETORT);
            if (pMortor)
            {
                Interface::HideMenus();
                AlchemyMenu::Create(pMortor, pAlembic, pCalcinator, pRetort);
                break;
            }
            if (pAlembic)
                delete pAlembic;
            if (pCalcinator)
                delete pCalcinator;
            if (pRetort)
                delete pRetort;
        }
        Interface::CreateMessageMenu(sNoMortor.uValue.str, 0, 1, sOk.uValue.str, 0);
        return;
    }
    case BOOK_ID:
        if (this != pPlayer)
            break;
        if (pPlayer->IsPlayerCharacterInCombat(false) && !Interface::GetMenuMode())
        {
            Interface::ShowText(sCanNotReadBook.uValue.str, 0, 1, -1.0f);
            return;
        }
        apObject->Activate(0, this, 0, 0, 1);
        break;
    case SGST_ID:
        if (this != pPlayer)
            break;
        if (pPlayer->IsPlayerCharacterInCombat(false) && !Interface::GetMenuMode())
        {
            Interface::ShowText(sCanNotReadBook.uValue.str, 0, 1, -1.0f);
            return;
        }
        if (pPlayer->GetHorse() && GetSitSleepState())
        {
            Interface::ShowText(sCantUnequipGeneric.uValue.str, 0, 1, -1.0f);
            return;
        }
        Interface::HideMenus();
        SigilStoneMenu::Create((TESSigilStone*)apObject);
        break;
    case SLGM_ID:
    {
        if (this != pPlayer)
            break;
        if (pPlayer->IsPlayerCharacterInCombat(false) && !iAllowRechargeDuringCombat.uValue.i)
        {
            Interface::ShowText(sCanNotEquipSoulGem.uValue.str, 0, 1, -1.0f);
            return;
        }
        if (!((TESSoulGem*)apObject)->GetSoul() && (!apExtra || !apExtra->GetSoul()))
        {
            Interface::ShowText(sNoSoulInGem.uValue.str, 0, 1, -1.0f);
            return;
        }
        Interface::HideMenus();
        ItemChange* pchange = new ItemChange(apObject, 0);
        pchange->pExtraObjectList->AddHead(apExtra);
        if (!apExtra)
            pchange->SetCountDelta(aiNumber);
        else
            pchange->SetCountDelta(apExtra->GetCount());
        RechargeMenu::Create(pchange);
        break;
    }
    default:
        bCantEquip = true;
        break;
    }
    if (apObject == pRepairHammer && IsPc())
    {
        if (pPlayer->IsPlayerCharacterInCombat(false) && !iAllowRepairDuringCombat.uValue.i)
        {
            Interface::ShowText(sCanNotEquipRepairHammer.uValue.str, 0, 1, -1.0f);
            return;
        }
        bCantEquip = false;
        Interface::HideMenus();
        RepairMenu::Create(REPAIR, aiNumber, 0, 0);
    }
    if (apObject == pVarlaStone && IsPc())
    {
        if (pPlayer->IsPlayerCharacterInCombat(false) && !iAllowRechargeDuringCombat.uValue.i)
        {
            Interface::ShowText(sCanNotEquipSoulGem.uValue.str, 0, 1, -1.0f);
            return;
        }
        bCantEquip = false;
        if (RechargeAllEnchanted())
        {
            RemoveItem(apObject, apExtra, 1, 0, 0, 0, 0, 0, 1, 0);
            Interface::ShowNotify(sVarlaStoneMessage.uValue.str, 2.0f, 0, 0);
            TESForm* pSound = pDataHandler->GetSound("ITMWelkyndStoneUse");
            if (pSound)
            {
                TESGameSoundHandle* pHandle = PlaySoundA(pSound->GetFormID(), 0, 1, 1);
                if (pHandle)
                    delete pHandle;
            }
        }
        else
            Interface::ShowNotify(sNoItemsToRecharge.uValue.str, -1.0f, 0, 0);
    }
    if (apObject == pWelkyndStone && IsPc())
    {
        float fmodifiers = pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::MAGICKA);
        double dCurrent = GetActorFloatValue(ActorValue::MAGICKA);
        if (GetBaseActorValue(ActorValue::MAGICKA) + fmodifiers > dCurrent)
        {
            float fbase = GetBaseActorValue(ActorValue::MAGICKA) + fmodifiers;
            float fDelta = fbase - GetActorFloatValue(ActorValue::MAGICKA);
            GameModActorValue(ActorValue::MAGICKA, fDelta, 0);
            if (pPlayer == this)
                Interface::ShowNotify(sWelkyndStoneMessage.uValue.str, -1.0f, 0, 0);
            TESForm* pSound = pDataHandler->GetSound("ITMWelkyndStoneUse");
            if (pSound)
            {
                TESGameSoundHandle* pHandle = PlaySoundA(pSound->GetFormID(), 0, 1, 1);
                if (pHandle)
                    delete pHandle;
            }
            Script::SetActionFlag(this, apExtra, 2);
            RemoveItem(apObject, apExtra, 1, 0, 0, 0, 0, 0, 1, 0);
            QuickKeysMenu::CheckForItemsGone();
        }
        else
            Interface::ShowText(sMagicAlreadyFull.uValue.str, 0, 1, -1.0f);
        return;
    }
    if (!bCantEquip || this == pPlayer)
    {
        if (bCantEquip)
            Interface::ShowText(sCantEquipGeneric.uValue.str, 0, 1, -1.0f);
        if (IsPc())
            PlayPickUpSound(apObject, 1, bEat);
    }
    if (!pSaveLoadGame->GetLoading())
    {
        Script::SetActionFlag(this, apExtra, 2);
        Script::SetActionFlag(apObject, &m_Extra, 2);
    }
}

extern SettingT<GameSettingCollection> fDetectionNightEyeBonus;
SInt32 CalcDetectionLevel(SInt32 aiObserverSkill, SInt32 aiTargetSkill, SInt32 aiLineOfSight, float afDistance,
    SInt32 aiObserverBlindness, SInt32 aiLight, SInt32 aiTargetChameleon, SInt32 aiBootWeight, bool abMakingNoise,
    bool abUseTargetSkill, bool abAttacking, bool abInCombat, bool abRunning, bool abSwimming, bool abSleeping,
    bool abExterior);

// Detection level of the target by the actor, refreshing the stored detection state. Shows the detection debug
// text when it is enabled for the target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F6540 XB1.2.1 0x82385B60 PC1.2 0x005F6380 PC1.1 0x005EA9C0 PC1.0 0x005EAAB0 XB1.0 ?.
SInt32 Actor::GetDetectionLevelAgainstActor(bool abRunFormula, Actor* apActor, bool& abLineofSight, bool binCombat, bool abattacked, bool abCombat)
{
    if (!pCurrentProcess)
        return 0;
    abLineofSight = 0;
    SInt32 idetection = 0x7FFFFFFF;
    DetectionState* pstate = pCurrentProcess->GetDetectionState(apActor);
    if (pstate)
    {
        idetection = pstate->iLevel;
        abLineofSight = pstate->bLineofSight;
    }
    if (apActor->Get3D())
    {
    if (abRunFormula || idetection == 0x7FFFFFFF)
    {
    float fdistance = GetDistanceFromReference(apActor, false);
    Main::iNumberActorsDetection++;
    SInt32 ilightlevel = (SInt32)apActor->pCurrentProcess->CalculateLightValue(apActor, 0);
    if (GetActorFloatValue(ActorValue::NIGHT_EYE_BONUS) > 0.0f)
    {
        ilightlevel = (SInt32)(ilightlevel * fDetectionNightEyeBonus.uValue.f);
        if (ilightlevel > 100)
            ilightlevel = 100;
    }
    ACTOR_SEGMENT_INVIEW einView = ACTOR_SEGMENT_INVIEW_NONE;
    bool iLineofsite = LineOfSight(1, apActor, 1, &einView, 0);
    if (GetCombatController() && GetCombatController()->GetTarget() == apActor)
        GetCombatController()->SetTargetSegmentInView(einView);
    abLineofSight = iLineofsite;
    SInt32 ibootweight = apActor->GetBootWeight();
    if (apActor->IsSneaking() && SkillLevel::GetSkillLevel(apActor->GetBaseActorValue(ActorValue::SNEAK)) >= 2)
        ibootweight = 0;
    bool bmovingB;
    if (apActor->IsMoving())
        bmovingB = true;
    else
        bmovingB = false;
    bool bRunning = false;
    if (apActor->pCurrentProcess->GetMoveMode() & 0x200)
        bRunning = true;
    if (apActor->IsSneaking() && SkillLevel::GetSkillLevel(apActor->GetBaseActorValue(ActorValue::SNEAK)) >= 3)
    {
        bmovingB = false;
        bRunning = false;
    }
    bool bsneakingB = apActor->IsSneaking();
    bool bUnderwater = IsPointDeepUnderwater(*((NiPoint3*)&GetLocationOnReference()), GetParentCell(), 0.875f);
    bool bSleeping;
    if (pCurrentProcess)
        bSleeping = pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING;
    else
        bSleeping = false;
    bool bExterior = true;
    if (binCombat)
        bsneakingB = false;
    if (apActor->GetParentCell())
        bExterior = !apActor->GetParentCell()->GetInterior();
    SInt32 fsneakA = (SInt32)GamePlayFormulas::GetLuckModifiedSkill((SInt32)GetActorFloatValue(ActorValue::SNEAK), (SInt32)GetActorFloatValue(ActorValue::LUCK));
    SInt32 fsneakB = (SInt32)GamePlayFormulas::GetLuckModifiedSkill((SInt32)apActor->GetActorFloatValue(ActorValue::SNEAK),
        (SInt32)apActor->GetActorFloatValue(ActorValue::LUCK));
    SInt32 iinvisibility;
    if (apActor->GetActorValue(ActorValue::INVISIBILITY) > 0)
    {
        iinvisibility = 100;
        idetection = -100;
    }
    else
    {
        iinvisibility = apActor->GetActorValue(ActorValue::CHAMELEON);
        if (iinvisibility >= 100)
            idetection = -100;
        else
            idetection = CalcDetectionLevel(fsneakA, fsneakB, iLineofsite, fdistance, GetActorValue(ActorValue::BLINDNESS), ilightlevel,
                iinvisibility, ibootweight, bmovingB, bsneakingB, abattacked, binCombat, bRunning, bUnderwater, bSleeping, bExterior);
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (fdistance <= 900.0f)
#else
    if (fdistance <= 900.0)
#endif
        idetection = (SInt32)(apActor->pCurrentProcess->GetDetectionModifier() + idetection);
    if (!abRunFormula || abattacked)
    {
        UInt32 eLevel = 0;
        if (idetection > 0)
            eLevel = 3;
        if (this != pPlayer)
            pCurrentProcess->InsertIntoDetectionList(apActor, (DETECTION_LEVEL)eLevel, iLineofsite, idetection);
    }
    if (g_processManager.bShowDetectionStats && ((g_processManager.pStatdetect == 0 && apActor == pPlayer) || g_processManager.pStatdetect == apActor))
    {
        Actor* pDebug = 0;
        if (Main::pDebugTextReference && Main::pDebugTextReference->IsActor())
            pDebug = (Actor*)Main::pDebugTextReference;
        SInt32 iLine = (SInt32)(FontManager::Instance()->GetFont(iDebugTextFont.uValue.i - 1)->GetBaseLine()
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            + 3.0f);
#else
            + 3.0);
#endif
        SInt32 iY = iLine + 10;
        if (pDebug == this)
        {
            char acBuffer[200];
            Interface::Print(pDebug->GetFullName(), (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "Running Detection Against %s", apActor->GetFullName());
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "%s sneak value %i", pDebug->GetFullName(), fsneakA);
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "%s sneak value %i", apActor->GetFullName(), fsneakB);
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "Line of sight %i", iLineofsite);
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "Distance between %.0f", fdistance);
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "%s blindess value %i", pDebug->GetFullName(), GetActorValue(ActorValue::BLINDNESS));
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "Light level on %s is  %i", apActor->GetFullName(), ilightlevel);
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "Invisiblity level %s is  %i", apActor->GetFullName(), iinvisibility);
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            _snprintf(acBuffer, 200, "%s boot weight is  %i", apActor->GetFullName(), ibootweight);
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            if (bmovingB)
                _snprintf(acBuffer, 200, "%s is moving", apActor->GetFullName());
            else
                _snprintf(acBuffer, 200, "%s is not moving", apActor->GetFullName());
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            if (bsneakingB)
                _snprintf(acBuffer, 200, "%s is sneaking", apActor->GetFullName());
            else
                _snprintf(acBuffer, 200, "%s is not sneaking", apActor->GetFullName());
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            if (abattacked)
                _snprintf(acBuffer, 200, "%s attaked %s", apActor->GetFullName(), pDebug->GetFullName());
            else
                _snprintf(acBuffer, 200, "%s did not attack %s ", apActor->GetFullName(), pDebug->GetFullName());
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            if (binCombat)
                _snprintf(acBuffer, 200, "%s is in combat", apActor->GetFullName());
            else
                _snprintf(acBuffer, 200, "%s is not in combat ", apActor->GetFullName());
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            if (bRunning)
                _snprintf(acBuffer, 200, "%s is running", apActor->GetFullName());
            else
                _snprintf(acBuffer, 200, "%s is not running", apActor->GetFullName());
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            if (bUnderwater)
                _snprintf(acBuffer, 200, "%s is underwater", apActor->GetFullName());
            else
                _snprintf(acBuffer, 200, "%s is not underwater", apActor->GetFullName());
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            iY += iLine;
            if (bSleeping)
                _snprintf(acBuffer, 200, "%s is sleeping", pDebug->GetFullName());
            else
                _snprintf(acBuffer, 200, "%s is not sleeping", pDebug->GetFullName());
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
            _snprintf(acBuffer, 200, "%s detection level to %s is  %i", pDebug->GetFullName(), apActor->GetFullName(), idetection);
            iY += iLine;
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
        }
    }
    }
    }
    else
        idetection = -1;
    return idetection;
}



// Draws the actor info debug text: attributes, skills, the remaining actor values and the condition of the
// carried weapons and armor, in three columns.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005F8890 XB1.2.1 ? PC1.2 0x005F86D0 PC1.1 0x005ED180 PC1.0 0x005ED270 XB1.0 ?.
void PrintActorInfo(Actor* apActor, SInt32 aiLineHeight, SInt32* apY, SInt32* apY2)
{
    char acBuffer[200];
    char acFormat[12];
    float fLeft = (float)iDebugTextLeftRightOffset.uValue.i;
    float fRight = (float)(0x500 - iDebugTextLeftRightOffset.uValue.i);
    SInt32 iY = *apY;
    SInt32 iY2 = *apY2;
    float fMid = (fRight - fLeft) * 0.5 + fLeft;
    if (!apActor || !apActor->IsActor())
    {
        Interface::Print("ACTOR INFO: Current ref is not an actor.", fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
    }
    else
    {
        sprintf(acBuffer, "ACTOR INFO: %s", apActor->GetFullName());
        Interface::Print(acBuffer, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        strcpy(acFormat, "%s: %.1f/%d");
        Interface::Print("ATTRIBUTES", fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        SInt32 iSkillY = iY;
        SInt32 i;
        for (i = 0; i < 0xC; i++)
        {
            if (i == 0xB)
                sprintf(acBuffer, acFormat, ActorValue::GetActorValueName((ActorValue::Index)i), (double)apActor->GetActorFloatValue((ActorValue::Index)i),
                    (SInt32)GamePlayFormulas::GetActorMaxEncumbrance(apActor->GetActorFloatValue(ActorValue::STRENGTH)));
            else
                sprintf(acBuffer, acFormat, ActorValue::GetActorValueName((ActorValue::Index)i), (double)apActor->GetActorFloatValue((ActorValue::Index)i),
                    (SInt32)FloatFloor(apActor->GetBaseActorFloatValue((ActorValue::Index)i)));
            Interface::Print(acBuffer, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
        }
        for (i = 0x21; i < 0x28; i++)
        {
            sprintf(acBuffer, acFormat, ActorValue::GetActorValueName((ActorValue::Index)i), (double)apActor->GetActorFloatValue((ActorValue::Index)i),
                (SInt32)FloatFloor(apActor->GetBaseActorFloatValue((ActorValue::Index)i)));
            Interface::Print(acBuffer, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
        }
        Interface::Print("SKILLS", fMid, (float)iSkillY, 2, -1);
        iSkillY += aiLineHeight;
        if (apActor->GetObjectReference()->GetFormType() == CREA_ID)
        {
            sprintf(acBuffer, acFormat, "COMBAT", (double)apActor->GetActorFloatValue(ActorValue::ARMORER),
                (SInt32)FloatFloor(apActor->GetBaseActorFloatValue(ActorValue::ARMORER)));
            Interface::Print(acBuffer, fMid, (float)iSkillY, 2, -1);
            iSkillY += aiLineHeight;
            sprintf(acBuffer, acFormat, "MAGIC", (double)apActor->GetActorFloatValue(ActorValue::ALCHEMY),
                (SInt32)FloatFloor(apActor->GetBaseActorFloatValue(ActorValue::ALCHEMY)));
            Interface::Print(acBuffer, fMid, (float)iSkillY, 2, -1);
            iSkillY += aiLineHeight;
            sprintf(acBuffer, acFormat, "STEALTH", (double)apActor->GetActorFloatValue(ActorValue::ACROBATICS),
                (SInt32)FloatFloor(apActor->GetBaseActorFloatValue(ActorValue::ACROBATICS)));
            Interface::Print(acBuffer, fMid, (float)iSkillY, 2, -1);
            iSkillY += aiLineHeight;
        }
        else
        {
            for (i = 0xC; i < 0x21; i++)
            {
                sprintf(acBuffer, acFormat, ActorValue::GetActorValueName((ActorValue::Index)i), (double)apActor->GetActorFloatValue((ActorValue::Index)i),
                    (SInt32)FloatFloor(apActor->GetBaseActorFloatValue((ActorValue::Index)i)));
                Interface::Print(acBuffer, fMid, (float)iSkillY, 2, -1);
                iSkillY += aiLineHeight;
            }
        }
        if (iSkillY > iY)
            iY = iSkillY;
        iY += aiLineHeight;
        Interface::Print("ACTOR VALUES", fMid, (float)iY, 2, -1);
        float afX[3];
        float afColor[3];
        afX[0] = fLeft;
        iY += aiLineHeight;
        afX[1] = fMid;
        afX[2] = fRight;
        afColor[0] = 1.0f;
        afColor[1] = 2.0f;
        afColor[2] = 3.0f;
        for (i = 0x28; i < 0x48; i++)
        {
            SInt32 iColumn = i % 3;
            sprintf(acBuffer, acFormat, ActorValue::GetActorValueName((ActorValue::Index)i), (double)apActor->GetActorFloatValue((ActorValue::Index)i),
                (SInt32)FloatFloor(apActor->GetBaseActorFloatValue((ActorValue::Index)i)));
            Interface::Print(acBuffer, afX[iColumn], (float)iY, (SInt32)afColor[iColumn], -1);
            if (iColumn == 2)
                iY += aiLineHeight;
        }
        Interface::Print("INVENTORY", fRight, (float)iY2, 3, -1);
        iY2 += aiLineHeight;
        InventoryChanges* pChanges = apActor->GetExtra()->GetContainerChanges();
        if (pChanges)
        {
            for (BSSimpleList<ItemChange*>* pNode = pChanges->pListofChanges; pNode && (pNode->m_pkNext || pNode->m_item);
                pNode = pNode->m_pkNext)
            {
                ItemChange* pItem = pNode->m_item;
                TESForm* pForm = pItem ? pItem->pContainerObj : 0;
                if (!pForm || !pItem->GetWorn(false))
                    continue;
                if (pForm->GetFormType() == ARMO_ID)
                {
                    TESFullName* pName = dynamic_cast<TESFullName*>(pForm);
                    const char* pText = pName ? (pName->GetFullName()) : "";
                    sprintf(acBuffer, "%.20s: %.1f%%", pText, (double)pItem->GetItemHealth(true));
                    Interface::Print(acBuffer, fRight, (float)iY2, 3, -1);
                }
                else if (pForm->GetFormType() == WEAP_ID)
                {
                    UInt16 usDamage = ((TESObjectWEAP*)pForm)->GetAttackDamage();
                    TESFullName* pName = dynamic_cast<TESFullName*>(pForm);
                    const char* pText = pName ? (pName->GetFullName()) : "";
                    sprintf(acBuffer, "%.20s: %ddmg %.1f%%", pText, usDamage, (double)pItem->GetItemHealth(true));
                    Interface::Print(acBuffer, fRight, (float)iY2, 3, -1);
                }
                else
                    continue;
                iY2 += aiLineHeight;
            }
        }
    }
    *apY = iY;
    if (iY > iY2)
        *apY2 = iY;
    else
        *apY2 = iY2;
}

extern SettingT<GameSettingCollection> fEssentialDeathTime;
extern SettingT<GameSettingCollection> fDeathSoundMaxDistance;
// GLOBAL PC1.2.1 0x00B148E4 XB1.2.1 ? PC1.2 0x00B148E4 PC1.1 0x00AFD3CC PC1.0 0x00AE3DCC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMaxHiPerfCombatCount;
extern SettingT<GameSettingCollection> iDeathDropWeaponChance;

// Kills the actor: knocks out an essential actor instead, otherwise records the kill, plays the death animation,
// sound and ragdoll and drops the add-on objects. Logs the death when death tracking is on.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006005F0 XB1.2.1 0x82382308 PC1.2 0x00600430 PC1.1 0x005E9610 PC1.0 0x005E9700 XB1.0 ?.
void Actor::Kill(Actor* apAttacker, float afDamage)
{
    if (IsDead(false))
        return;
    bMurderAlarm = 0;
    StopCurrentDialogue();
    if (this == pPlayer->pLastRiddenHorse)
        pPlayer->pLastRiddenHorse = 0;
    if (bEssentialTakeNoDamage.uValue.b && GetEssential())
    {
        if (eLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS || eLifeState == ACTOR_LIFE_STATE_RESTRAINED)
        {
            float endurance = (float)GetBaseActorValue(ActorValue::HEALTH);
            float fadd = fEssentialHealthPercentReGain.uValue.f * endurance;
            float currentvalue = GetActorFloatValue(ActorValue::HEALTH);
            GameModActorValue(ActorValue::HEALTH, fadd - currentvalue, 0);
            return;
        }
        m_Extra.RemoveCrimeGoldExtra();
        pCurrentProcess->SetEssentialDownTimer(*fEssentialDeathTime.GetFloatPtr());
        StopCombat(0);
        Actor::EndInterruptPackage();
        if (pCurrentProcess && pCurrentProcess->GetCurrentFurniture())
            ((TESObjectREFR*)pCurrentProcess->GetCurrentFurniture())->SetMarkerUsed(pCurrentProcess->GetCurrentFurnitureIndex(), false);
        if (GetHorse() || GetRider())
            GetOffHorseQuick();
        MagicCaster::InterruptCast();
        SetLifeState(ACTOR_LIFE_STATE_ESSENTIAL_DOWN);
        float endurance = (float)GetBaseActorValue(ActorValue::HEALTH);
        float fadd = *fEssentialHealthPercentReGain.GetFloatPtr() * endurance;
        float currentvalue = GetActorFloatValue(ActorValue::HEALTH);
        GameModActorValue(ActorValue::HEALTH, fadd - currentvalue, 0);
        char acBuffer[200];
        sprintf(acBuffer, "%s %s", GetFullName(), sEssentialCharacterDown.uValue.str);
        Interface::ShowText(acBuffer, 0, 1, -1.0f);
    }
    else
    {
        if (pCurrentProcess)
            pCurrentProcess->SetGreetingFlag(0);
        if (apAttacker && apAttacker->GetCurrentAIProcess() && apAttacker->GetCurrentAIProcess()->GetCommandingActor())
            apAttacker = apAttacker->GetCurrentAIProcess()->GetCommandingActor();
        if ((IsNPC() || GetOwner()) && apAttacker && apAttacker->IsNPC())
        {
            if (pCurrentProcess && pCurrentProcess->GetIsAggressor())
                this->bMurderAlarm = 0;
            else
                this->bMurderAlarm = !SpectatorEventsRunning.IsActorBadGuy(this);
        }
        if (apAttacker == pPlayer && !IsDying())
        {
            if (IsNPC())
            {
                pPlayer->IncMiscStat(PlayerCharacter::MSL_PEOPLE_KILLED, 1);
                if (!IsPartofEvilFaction() && this->bMurderAlarm)
                    pPlayer->SetIsAMurderer();
            }
            else
                pPlayer->IncMiscStat(PlayerCharacter::MSL_CREATURES_KILLED, 1);
        }
        if (pCurrentProcess && pCurrentProcess->GetCurrentFurniture())
            ((TESObjectREFR*)pCurrentProcess->GetCurrentFurniture())->SetMarkerUsed(pCurrentProcess->GetCurrentFurnitureIndex(), false);
        AddDeathItems();
        if (this != pPlayer)
            pMyKiller = apAttacker;
        if (GetHorse() || GetRider())
            GetOffHorseQuick();
        MagicCaster::InterruptCast();
        UInt16 usGroup = GetAnimGroup(ANIM_GROUP_DEATH, 0, false);
        if (TESAnimGroup::GetType(usGroup) == 0x20)
        {
            Animation* panim = GetAnimation();
            panim->PlayGroup(usGroup, ACTION_START, -1);
            pCurrentProcess->EndMoveMessage(this);
        }
        if (pCurrentProcess)
        {
            pCurrentProcess->ClearAllHeadTrackTargets();
            float fdist;
            if (!pCurrentProcess->GetProcessLevel()
                && (IsPc() || !Main::bSceneIsComplex
                    || (fdist = GetDistanceFromReference(pPlayer, false)) <= fDeathSoundMaxDistance.uValue.f))
            {
                if (GetObjectReference()->GetFormType() == CREA_ID)
                {
                    const TESSound* psound;
                    TESCreature* pcreatureRef;
                    if (IsCreature() && (pcreatureRef = (TESCreature*)GetObjectReference()) != 0)
                        psound = pcreatureRef->PickCreatureSound(CREA_SOUND_DEATH);
                    else
                        psound = 0;
                    AudioManager* paudioManager = appMain->GetAudioManager();
                    if (psound && paudioManager)
                    {
                        TESGameSoundHandle* psoundHand = paudioManager->GetSoundHandle(psound->GetFormID(), 0x102, 0);
                        if (psoundHand)
                        {
                            NiPoint3 kPos = GetLocationOnReference();
                            psoundHand->SetPosition(kPos.x, kPos.y, kPos.z);
                            paudioManager->RegisterMovingSound(*(UInt32*)psoundHand, this);
                            psoundHand->Play(false);
                            delete psoundHand;
                        }
                    }
                }
                else
                    CombatVocalization(apAttacker, 1, 1);
            }
        }
        SetLifeState(ACTOR_LIFE_STATE_DYING);
        AudioManager* paudioManager = appMain->GetAudioManager();
        if (IsPc() && paudioManager)
        {
            paudioManager->MediaOpen(8, (char*)".\\Data\\Music\\Special\\death.mp3", 0);
            paudioManager->MediaPlay();
        }
        BSFaceGenAnimationData* panimdata;
        if (pCurrentProcess && (panimdata = pCurrentProcess->GetFaceAnimationData(this)) != 0)
            panimdata->SetDead(true, false);
        if (IsPc() && !pPlayer->Is3rdPerson())
            pPlayer->SetFirstPerson(false);
        MiddleHighProcess* pprocess = (MiddleHighProcess*)pCurrentProcess;
        if (pprocess && !pprocess->GetProcessLevel())
        {
            bool bdetected = pprocess->bDetectLifeDetected;
            if (bdetected)
                pprocess->bDetectLifeDetected = DetectLifeEffect::CheckActorDetected(this, bdetected);
        }
        if (pCurrentProcess)
        {
            pCurrentProcess->ComputeLastTimeProcessed();
            pCurrentProcess->SetDeathTime((float)(appCalendar.GetDaysPassed() * 24.0f + appCalendar.GetHour()));
        }
        TESActorBase* pActorBase = GetActorBase(false);
        tes->AddDeadCount(pActorBase, 1);
        if (IsInCombat(true))
            StopCombat(0);
        if (IsTresPassing())
            m_Extra.RemoveTrespassPackage();
        NiAVObject* p3dObj = (NiAVObject*)m_spData3D;
        NiNode* pNode = (NiNode*)p3dObj;
        NiPoint3 dr;
        hkCharacterProxy* pProxy;
        if (GetCharController() && (pProxy = (hkCharacterProxy*)GetCharController()->phkObject) != 0)
            HK2NI(&dr, &pProxy->getLinearVelocity());
        if (IsPc())
            SetChaseBip(true);
        else
            DetachCharController();
        if (pCurrentProcess && !pCurrentProcess->GetProcessLevel())
        {
            pCurrentProcess->SetGreetingTimer(fDyingTimer.uValue.f);
            if (pCurrentProcess->GetKnockState() && pCurrentProcess->GetKnockState() != KNOCK_STATE_GET_UP)
            {
                if (IsParalyzed())
                {
                    bhkRigidBody::SetFixed(pNode, false);
                    NiMatrix3 rot;
                    rot.MakeZRotation(GetHeading());
                    NiPoint3 direction;
                    direction.x = 0.0f;
                    direction.y = 5.0f;
                    direction.z = 0.0f;
                    direction = rot * direction;
                    hkVector4 velocity;
                    NI2HK(&velocity, &direction);
                    TESHavokUtilities::AddVelocity(pNode, velocity);
                }
            }
            else
            {
                NiMatrix3 rot;
                rot.MakeZRotation(GetHeading());
                NiPoint3 direction;
                direction.x = 0.0f;
                direction.y = 1.0f;
                direction.z = 0.0f;
                direction = rot * direction;
                bhkWorld::SetMotion(pNode, hkMotion::MOTION_KEYFRAMED, true, false);
                bhkBlendController::DoKnockDown(pNode, direction, true, 0.0f, false);
            }
            if ((CombatController::GetCombatantCount() <= iMaxHiPerfCombatCount.uValue.i || !HasRagDoll()) && pCurrentProcess && !pCurrentProcess->GetCommandingActor()
                && (Random() % 100 <= iDeathDropWeaponChance.uValue.i|| !HasRagDoll()))
                DropAddOnObjects();
        }
        else
        {
            DoDeathStuff();
            RunScript();
            bDeadFlag = 1;
        }
        if (pCurrentProcess)
        {
            Actor::EndInterruptPackage();
            if (pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetIsCreated() && pCurrentProcess->pCurrentPackage)
                delete pCurrentProcess->pCurrentPackage;
            pCurrentProcess->SetRunOncePackage(0);
            pCurrentProcess->pCurrentPackage = 0;
        }
        if (CombatController::GetShowVerboseMessages())
            Interface::PrintLine("%.20s is dead!", GetFullName());
    }
    if (bTrackAllDeaths.uValue.b)
    {
        if (apAttacker)
        {
            UInt32 uiAttackerID = apAttacker->GetFormID();
            TESActorBase* pAttackerActor = apAttacker->GetActorBase(false);
            const char* pAttackerName = pAttackerActor->TESFullName::GetFullName();
            UInt32 uiID = this->GetFormID();
            TESActorBase* pActor = GetActorBase(false);
            const char* pName = pActor->TESFullName::GetFullName();
            SendInitFlowMessage("'%s' (%08X) was killed by '%s' (%08X).", pName, uiID, pAttackerName, uiAttackerID);
            return;
        }
        UInt32 uiID = GetFormID();
        TESActorBase* pActor = GetActorBase(false);
        const char* pName = pActor->TESFullName::GetFullName();
        SendInitFlowMessage("'%s' (%08X) has died with no attacker.", pName, uiID);
    }
}

extern SettingT<GameSettingCollection> iSpeakSoundLipDistance;
// GLOBAL PC1.2.1 0x00B1490C XB1.2.1 ? PC1.2 0x00B1490C PC1.1 0x00AFD3E4 PC1.0 0x00AE3DE4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bBackgroundLoadLipFiles;
// GLOBAL PC1.2.1 0x00B161E0 XB1.2.1 ? PC1.2 0x00B161E0 PC1.1 0x00AFFEDC PC1.0 0x00AE63F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDBVoiceAttenuationIn2D;

// Line of sight from the actor's eyes to a reference: within the view cone, picks rays at the middle (and for
// ranged combat also the top and bottom) of the reference. Reports which point was seen.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F2820 XB1.2.1 0x82370E88 PC1.2 0x005F2660 PC1.1 0x005DF8E0 PC1.0 0x005DFA00 XB1.0 ?.
bool Actor::LineOfSight(bool abRunFormula, TESObjectREFR* pTarget, bool abUseEyeLevel, ACTOR_SEGMENT_INVIEW* aeInView, bool abfull360)
{
    bool bInSight = false;
    Actor* pActorTarget = 0;
    if (pTarget && pTarget->Get3D() && !(pTarget->IsDead(false) && IsInCombat(true)))
    {
        float fSecondspassed = appTimer.GetSeconds();
        SInt32 iTotalNumber = iDetectionHighNumPicks.uValue.i - 5;
        pCurrentProcess->fSystemTimeClock += fSecondspassed;
        if ((SInt32)(1.0f / fSecondspassed) < 20)
            iTotalNumber = iDetectionPicks.uValue.i;
        if (Main::iNumberLOSPicks > iTotalNumber)
        {
            if (this != pPlayer && !IsInCombat(true))
                return false;
            if (CombatController::GetCombatantCount() <= iMaxHiPerfCombatCount.uValue.i)
                return false;
            if (aeInView)
                *aeInView = ACTOR_SEGMENT_INVIEW_MIDDLE;
            return true;
        }
        if (pTarget->IsActor())
            pActorTarget = (Actor*)pTarget;
        if (!abRunFormula)
        {
            bInSight = pCurrentProcess->GetLineSightonActor(this, pActorTarget);
            return bInSight;
        }
        if (aeInView)
            *aeInView = ACTOR_SEGMENT_INVIEW_NONE;
        NiPoint3 movedir = ((pTarget->GetData()->Location) - data.Location);
        float fignore;
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float ftargetangledelta = fabs(PathHigh::GetActorAngleDelta(this, ftargetangle, fignore));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (!(ftargetangledelta < 1.6580628156661987f) && !abfull360)
#else
        if (!(ftargetangledelta < 1.6580628156661987) && !abfull360)
#endif
            return false;
        if (Actor::bAllPointsVisible)
        {
            if (aeInView)
                *aeInView = ACTOR_SEGMENT_INVIEW_TOP;
            return true;
        }
        TESObjectCELL* pCell = GetParentCell();
        if (!pCell)
            return false;
        NiPoint3 origPoint = data.Location;
        if (abUseEyeLevel)
            origPoint.z += GetEyeLevel();
        else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            origPoint.z += GetHeight() * 0.75f;
#else
            origPoint.z += GetHeight() * 0.75;
#endif
        TESObjectCELL* pparentCell;
        if (!pCell->GetInterior())
            pparentCell = pDataHandler->GetCellFromWorldCoord(origPoint.x, origPoint.y, pCell->GetWorldSpace(), 0);
        else
            pparentCell = pCell;
        if (!tes->IsCellLoaded(pparentCell, true))
            return false;
        bhkPickData pickRes;
        TESObjectREFR* phitref = 0;
        phitref = pTarget->IsMobileObject() ? pTarget : phitref;
        MobileObject* pmob = (MobileObject*)phitref;
        SpecificItemCollector collector(L_LOS, pmob);
        NiPoint3 destPoint = pTarget->GetData()->Location;
        pickRes.pAllCollector = 0;
        pickRes.pCloseCollector = (hkClosestRayHitCollector*)&collector;
        ((bhkVector4*)&pickRes)->NI2HKNS(origPoint);
        pickRes.m_filterInfo = (GetCollisionFilter().iFilter & 0xFFFF001A) | 0x1A;
        double dTop = pTarget->GetBoundMax().z;
        float fTargetHeight = dTop - pTarget->GetBoundMin().z;
        ACTOR_SEGMENT_INVIEW esegments[3];
        float fzs[3];
        esegments[0] = ACTOR_SEGMENT_INVIEW_MIDDLE;
        esegments[1] = ACTOR_SEGMENT_INVIEW_TOP;
        esegments[2] = ACTOR_SEGMENT_INVIEW_BOTTOM;
        fzs[0] = 0.5f;
        fzs[1] = 0.75f;
        fzs[2] = 0.25f;
        pCell = GetParentCell();
        if (!pCell)
            return false;
        bhkWorld* pw = (bhkWorld*)pCell->GetBHKWorld();
        NiPoint3 pbounds[3];
        pbounds[0] = origPoint;
        pbounds[1] = destPoint;
        pbounds[2].x = destPoint.x;
        pbounds[2].y = destPoint.y;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pbounds[2].z = fTargetHeight * 0.5f + destPoint.z;
#else
        pbounds[2].z = fTargetHeight * 0.5 + destPoint.z;
#endif
        hkAabb aabb;
        hkAabbUtil::calcAabb((float*)pbounds, 3, 0xC, aabb);
        hkSimdReal kScale = 0.1428767293691635f;
        aabb.m_min.mul4(kScale);
        aabb.m_max.mul4(kScale);
        pw->MarkForWrite();
        hkWorld* pHavokWorld = pw ? (hkWorld*)pw->GethkWorld() : 0;
        int icacheSize = pHavokWorld->getBroadPhase()->getAabbCacheSize();
        char* pcache = hkAllocateStack<char>(icacheSize);
        pHavokWorld = pw ? (hkWorld*)pw->GethkWorld() : 0;
        pHavokWorld->getBroadPhase()->calcAabbCache(aabb, pcache);
        pw->UnMarkForWrite();
        float fBase = destPoint.z;
        pickRes.pCache = (char*)pcache;
        CombatController* pcomcont = GetCombatController();
        SInt32 ipickcount = 1;
        if (pActorTarget == pPlayer || IsPc() || (pcomcont && CombatController::IsRangeStrategy((CombatController::Strategy)pcomcont->GetStrategy()))
            || (pActorTarget && pActorTarget->GetCombatController()
                && CombatController::IsRangeStrategy((CombatController::Strategy)(pActorTarget->GetCombatController()->GetStrategy()))))
            ipickcount = 3;
        for (SInt32 i = 0; i < ipickcount; i++)
        {
            destPoint.z = fzs[i] * fTargetHeight + fBase;
            pickRes.SetTo(destPoint);
            Main::iNumberLOSPicks++;
            NiAVObject* phit = tes->Pick(pickRes);
            if (!phit || TESObjectREFR::FindReferenceFor3D(phit) == pTarget)
            {
                bInSight = true;
                if (aeInView)
                    *aeInView = esegments[i];
                break;
            }
        }
        hkDeallocateStack(pcache);
        return bInSight;
    }
    return false;
}

// Says a voice file: drives the lip animation and the facial emotion and plays the sound, positioned on the actor
// unless it is the player or a 2D line. Returns the time the line takes.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F7310 XB1.2.1 0x82386448 PC1.2 0x005F7150 PC1.1 0x005EB850 PC1.0 0x005EB940 XB1.0 ?.
float Actor::SpeakSoundFunction(const char* apSoundFile, TESGameSoundHandle*& apSoundHand, DIALOGUE_EMOTION aeEmotiontype, UInt32 aiEmotionValue, SInt32 aiStringLength, bool abSetEmotion, bool ab2D,
    bool abQueue, bool abLip)
{
    float fdelay = 0.0f;
    BSStringT<char> tempstring(apSoundFile);
    LipSynchAnim* panim = (LipSynchAnim*)pCurrentProcess->GetLipAnim();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (!apSoundFile)
        return 0.0f;
#endif
    {
        char wavFileName[512];
        strcpy(wavFileName, apSoundFile);
        if (Get3D())
        {
            StopCurrentDialogue();
            float fSoundDuration = 0.0f;
            bool bisPlayer = IsPc();
            bool b2D;
            if (bisPlayer)
                b2D = true;
            else
                b2D = ab2D;
            BSFaceGenAnimationData* pfaceAnimdata;
            if (GetDistanceFromReference(pPlayer, false) < iSpeakSoundLipDistance.uValue.i
                && (!bisPlayer || pPlayer->Is3rdPerson()) && (pfaceAnimdata = GetFaceAnimationData()) != 0)
            {
                if (!panim)
                {
                    if (abLip && !pCurrentProcess->GetLipFileFailed())
                    {
                        if (LipSynchAnim::ChangeFilenameToLipSynch(tempstring))
                        {
                            if (abQueue && bBackgroundLoadLipFiles.uValue.b)
                            {
                                pCurrentProcess->SetWaitingforLipFile(1);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                g_processManager.LipBackgroundManager.BuildLipSynicFile(this, tempstring.m_data, panim);
#else
                                g_processManager.LipBackgroundManager.BuildLipSynicFile(this, tempstring.m_data);
#endif
                                return 0.0f;
                            }
                            panim = LipSynchAnim::LoadFromFile(tempstring);
                            pCurrentProcess->SetWaitingforLipFile(0);
                        }
                    }
                    else
                    {
                        BSFaceGenAnimationData* panimdata = GetFaceAnimationData();
                        if (panimdata)
                            panimdata->AddAnimationDataFromNote("BigAah 0.9f 0.2f 0.1f 0.2f");
                        if (pCurrentProcess->GetLipFileFailed())
                            pCurrentProcess->SetLipFileFailed(0);
                    }
                }
                if (panim)
                {
                    fSoundDuration = (float)(panim->iNumFrames / 30.0f);
                    ((LipSynchAnim*)panim)->ApplyToNode(pfaceAnimdata, 0.2f);
                }
                if (BSFaceGenManager::GetUseEmotions())
                {
                    if (!aeEmotiontype)
                    {
                        if (pCurrentProcess && IsInDialoguewithPlayer())
                            pfaceAnimdata->SetExpressionTargetFromDisposition(pCurrentProcess->GetEmotionsDispostion(this, pPlayer), 1);
                        else
                            pfaceAnimdata->SetExpressionTargetFromDisposition(GetDispositionForEmotions(), 1);
                    }
                    else
                    {
                        BS_FACEGEN_EXPRESSION eexp = BSFaceGenManager::GetExpressionFromEmotion((DIALOGUE_EMOTION)aeEmotiontype);
                        pfaceAnimdata->SetExpressionTarget(eexp, (float)(aiEmotionValue / 100.0f));
                    }
                }
                else
                    pfaceAnimdata->ResetCurrentMorphs(0.0f, true, false, false, false, false);
                if (abSetEmotion && pCurrentProcess)
                    pCurrentProcess->SetLastSpeakingEmotion(aeEmotiontype);
            }
            AudioManager* pAudioManager = appMain->GetAudioManager();
            if (pAudioManager)
            {
                apSoundHand = pAudioManager->GetSoundHandle(wavFileName, b2D ? 5 : 6, 0, fSoundDuration);
                if (apSoundHand)
                {
                    if (!b2D)
                    {
                        NiPoint3 loc = GetLocationOnReference();
                        pAudioManager->SetMinMaxDistanceExact(apSoundHand->GetID(), AudioManager::fDialogAttenuationMin.uValue.f,
                            AudioManager::fDialogAttenuationMax.uValue.f);
                        apSoundHand->SetPosition(loc.x, loc.y, loc.z);
                        pAudioManager->RegisterMovingSound(apSoundHand->GetID(), this);
                    }
                    else
                        apSoundHand->SetStaticAttenuation((UInt16)(*fDBVoiceAttenuationIn2D.GetFloatPtr() * 100.0f));
                    if (panim)
                    {
                        float fplaydelay = (panim->GetStartingDelay() + BSFaceGenAnimationData::fSpeechDelay.uValue.f) * 1000.0f;
                        apSoundHand->PlayAfter((UInt32)fplaydelay, 0);
                        fdelay = panim->GetStartingDelay() + BSFaceGenAnimationData::fSpeechDelay.uValue.f;
                        if ((UInt16)apSoundHand->GetDuration())
                            fdelay = (UInt16)apSoundHand->GetDuration() / 1000.0f + fdelay;
                        else
                            fdelay = fdelay + 2.0f;
                    }
                    else
                    {
                        apSoundHand->PlayAfter(1, 0);
                        fdelay = (SInt32)aiStringLength * *fAIDefaultSpeechMult.GetFloatPtr();
                    }
                    pCurrentProcess->SetSoundHandle(ACTOR_SOUND_HANDLE_VOICE, apSoundHand);
                }
                else
                {
                    apSoundHand = new TESGameSoundHandle(-100);
                    fdelay = (SInt32)aiStringLength * *fAIDefaultSpeechMult.GetFloatPtr();
                }
            }
            if (panim)
            {
                delete panim;
                pCurrentProcess->SetLipAnim(0);
                pCurrentProcess->SetWaitingforLipFile(0);
            }
            return fdelay;
        }
    }
    return 0.0f;
}

// Bow draw strength of an actor.
// Weapon condition damage for a hit.
// Jump landing material sound.
extern SettingT<GameSettingCollection> fArrowBowTimerMult;

// Picks the animations for the actor each frame: advances the current anim action (weapon draw and sheathe,
// melee and spell attacks, bow draw and release, jumps), then chooses the movement group from the move flags
// and plays it at a speed matching the actor's walk or run speed, plus the torch and weapon groups.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005FCAB0 XB1.2.1 0x8237AFB0 PC1.2 0x005FC8F0 PC1.1 0x005EF330 PC1.0 0x005EF420 XB1.0 ?.
void Actor::PickAnimations(float afMoveScale, float afTurnScale)
{
    if (IsDead(false))
        return;
    if (IsPc() && !pPlayer->b3rdPerson)
        return;
    Animation* panim = GetAnimation();
    bhkCharacterController* pcharController = GetCharController();
    if (!panim || !pCurrentProcess || !pcharController)
        return;
    if (!pCurrentProcess->GetProcessLevel())
        ((HighProcess*)pCurrentProcess)->UpdateTurnTimer();
    if (GetRider() == pPlayer)
    {
        afMoveScale = fPCMoveScale;
        afTurnScale = fPCTurnScale;
    }
    float fanimSpeed = 1.0f;
    float fspeed = 0.0f;
    ANIM_GROUP_ENUM eanimGroup = (ANIM_GROUP_ENUM)0;
    ANIM_GROUP_MOVE_ENUM eanimMove = (ANIM_GROUP_MOVE_ENUM)0;
    ANIM_GROUP_WEAPON_ENUM eanimWeapon = (ANIM_GROUP_WEAPON_ENUM)0;
    ANIMATION_ACTION eanimAction = (ANIMATION_ACTION)-1;
    BSAnimGroupSequence* pseqLowerBody = (BSAnimGroupSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY);
    BipedAnim* pbiped = GetBiped();
    if (GetAnimAction() != ANIM_ACTION_NONE)
    {
        if (!pCurrentProcess->GetAnimActionAnimSeq() || !pCurrentProcess->GetAnimActionAnimSeq()->GetState())
        {
            if (GetAnimAction() == ANIM_ACTION_BLOCK && TESAnimGroup::GetType(panim->GetGroup(AGS_LEFT_ARM)) == 0x1B)
            {
                eanimAction = (ANIMATION_ACTION)6;
                SetAnimAction(ANIM_ACTION_BLOCK, panim->GetCurrentSequence(AGS_LEFT_ARM));
            }
            else
                SetAnimAction(ANIM_ACTION_NONE, 0);
        }
        else
        {
            switch (GetAnimAction())
            {
            case ANIM_ACTION_ATTACK:
            {
                UInt32 uiType =
                    animGroupInfo[pCurrentProcess->GetAnimActionAnimSeq()->GetAnimGroup()->GetType()].eSectionLayer;
                switch (uiType)
                {
                case AGS_RIGHT_ARM:
                    if (panim->GetGroupAction(AGS_RIGHT_ARM) != AGA_STOP)
                        break;
                    switch (animGroupInfo[TESAnimGroup::GetType(panim->GetGroup(AGS_RIGHT_ARM))].eAction)
                    {
                    case 6:
                    {
                        Actor* pblockedActor =
                            (Actor*)CombatController::GetFacingTarget(this, (float)(*fCombatDistance.GetFloatPtr() * GetScale()));
                        if (pblockedActor)
                        {
                            CheckBlockDisarm(pblockedActor);
                            pblockedActor->Stagger();
                            if (pCurrentProcess->GetCurrentShield(true))
                                ImpactMixer::PlayHitSound(this, 10.0f, 100.0f, pblockedActor, -1, -1,
                                    ((TESObjectARMO*)pCurrentProcess->GetCurrentShield(true)->GetContainerObject())->GetArmorWeight(), 0, 0);
                        }
                        if (IsAttacking())
                            SetAnimAction(ANIM_ACTION_BLOCK, pCurrentProcess->GetAnimActionAnimSeq());
                        break;
                    }
                    case 5:
                        if (IsPc() || IsInCombat(true))
                            AttackHandling(true, 0, 0);
                        else if (pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetPackType() == 8 && !pCurrentProcess->IsCurrentWeaponBow())
                            ObjectHit();
                        else
                            NonCombatHit(true, 0, 0);
                        CheckDrainFatigueAttacking(!IsCreature());
                        if (IsAttacking())
                            SetAnimAction(ANIM_ACTION_ATTACK_FOLLOW_THROUGH, pCurrentProcess->GetAnimActionAnimSeq());
                        break;
                    case 4:
                        if (pCurrentProcess->IsCurrentWeaponStaff())
                            CheckStaffEnchantment(pCurrentProcess->GetCurrentWeapon(true));
                        else if (GetCurrentSpell())
                            ReleaseCast(0);
                        else
                        {
                            if (IsPc() || IsInCombat(true))
                                AttackHandling(false, 0, 0);
                            else if (pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetPackType() == 8 && !pCurrentProcess->IsCurrentWeaponBow())
                                ObjectHit();
                            else
                                NonCombatHit(false, 0, 0);
                            CheckDrainFatigueAttacking(false);
                        }
                        if (IsAttacking())
                            SetAnimAction(ANIM_ACTION_ATTACK_FOLLOW_THROUGH, pCurrentProcess->GetAnimActionAnimSeq());
                        break;
                    }
                    break;
                case AGS_LEFT_ARM:
                    if (panim->GetGroupAction(AGS_LEFT_ARM) != AGA_STOP)
                        break;
                    UInt32 uiHit = animGroupInfo[TESAnimGroup::GetType(panim->GetGroup(AGS_LEFT_ARM))].eAction;
                    if (uiHit < 4 || uiHit > 5)
                        break;
                    if (GetCurrentSpell())
                    {
                        bool bDeep = IsPointDeepUnderwater(*((NiPoint3*)&GetLocationOnReference()), GetParentCell(), 0.875f);
                        if ((IsSwimming() || bDeep) && GetCurrentSpell()->HasSummonedActorEffect())
                        {
                            if (IsPc())
                                Interface::ShowText(sCanNotSummonInWater.uValue.str, 0, 1, -1.0f);
                        }
                        else
                            ReleaseCast(0);
                    }
                    SetAnimAction(ANIM_ACTION_ATTACK_FOLLOW_THROUGH, pCurrentProcess->GetAnimActionAnimSeq());
                    break;
                }
                break;
            }
            case ANIM_ACTION_ATTACK_BOW:
            {
                if (panim->GetGroupAction(AGS_RIGHT_ARM) != AGA_STOP)
                    break;
                BipedAnim* ptmpBiped = pbiped;
                SInt32 ibipedCount = 1;
                if (IsPc())
                    ibipedCount = 2;
                do
                {
                    if (IsPc() && ibipedCount == 1)
                        ptmpBiped = pPlayer->GetBiped(true);
                    NiNode*pquiver = pCurrentProcess->GetQuiverBone(ptmpBiped);
                    NiNode* pBone = pCurrentProcess->GetArrowBone(ptmpBiped);
                    if (pquiver && pBone)
                    {
                        NiNode* parrow = (NiNode*)pquiver->GetObjectByName("Arrow:0");
                        if (!parrow)
                            Warning("Could not find Arrow:0 on Quiver");
                        else
                        {
                            NiAVObject* parrowClone = (NiAVObject*)parrow->Clone();
                            pBone->AttachChild(parrowClone, true);
                            if (IsPc() && !PlayerCharacter::IsGodMode())
                            {
                                NiAVObject* parrowToCull;
                                SInt32 iLeft = GetItemCountinContainer(pCurrentProcess->GetCurrentAmmo(true)->pContainerObj);
                                if (iLeft == 1)
                                    parrowToCull = parrow;
                                else
                                {
                                    if (iLeft > iMaxArrowsInQuiver.uValue.i)
                                        continue;
                                    BSStringT<char> arrowName;
                                    arrowName.SPrintF("Arrow%d", iLeft - 1);
                                    parrowToCull = pquiver->GetObjectByName(arrowName.m_data);
                                }
                                if (parrowToCull)
                                    parrowToCull->SetAppCulled(true);
                            }
                        }
                    }
                } while (--ibipedCount);
                SetAnimAction(ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED, pCurrentProcess->GetAnimActionAnimSeq());
                break;
            }
            case ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED:
            {
                if (panim->GetGroupAction(AGS_RIGHT_ARM) != AGA_ATTACK_STOP)
                    break;
                NiPoint3 arrowPos = NiPoint3::ZERO;
                BipedAnim* ptmpBiped = pbiped;
                SInt32 ibipedCount = 1;
                if (IsPc())
                    ibipedCount = 2;
                do
                {
                    if (IsPc() && ibipedCount == 1)
                        ptmpBiped = pPlayer->GetBiped(true);
                    if (!pCurrentProcess->GetArrowBone(ptmpBiped))
                        continue;
                    NiNode* pBone = pCurrentProcess->GetArrowBone(ptmpBiped);
                    NiAVObject* parrowObj = pBone->GetAt(0);
                    if (!parrowObj)
                        continue;
                    parrowObj->UpdateWorldData();
                    if (IsPc())
                    {
                        bool b1stPersonCulled = false;
                        if (pPlayer->Get3D(true) && pPlayer->Get3D(true)->GetAppCulled())
                            b1stPersonCulled = true;
                        if (ibipedCount == 1 ? !b1stPersonCulled : (ibipedCount == 2 && b1stPersonCulled))
                            arrowPos = parrowObj->GetWorldTranslate();
                    }
                    else
                        arrowPos = parrowObj->GetWorldTranslate();
                    BSShaderManager::GetShadowSceneNode(0)->RemoveObject(pBone);
                    pBone->m_kChildren.RemoveAll();
                } while (--ibipedCount);
                float fzAngle = GetHeading();
                float fxAngle = GetAngleX();
                float funitsPerSec = 1.0f;
                if (IsPc())
                    funitsPerSec = NiMin(1.0f,
                        (float)(pPlayer->GetBowTimer() * *fArrowBowTimerMult.GetFloatPtr()
                            + *fArrowBowTimerBase.GetFloatPtr()));
                ItemChange* parrowItem = pCurrentProcess->GetCurrentAmmo(true);
                ItemChange* pweapon = pCurrentProcess->GetCurrentWeapon(true);
                if (parrowItem && pweapon && !parrowItem->pContainerObj->GetQuestObject())
                {
                    TESAmmo* pammo = 0;
                    if (parrowItem->pContainerObj && parrowItem->pContainerObj->GetFormType() == AMMO_ID)
                        pammo = (TESAmmo*)parrowItem->pContainerObj;
                    TESObjectWEAP* pbow = 0;
                    if (pweapon->pContainerObj && pweapon->pContainerObj->GetFormType() == WEAP_ID)
                        pbow = (TESObjectWEAP*)pweapon->pContainerObj;
                    if (this != pPlayer)
                    {
                        CombatController* pcombat = GetCombatController();
                        Actor* ptarget = pcombat ? pcombat->GetTarget() : 0;
                        float farrowSpeed = (pammo ? pammo->data.fSpeed : 1.0f)
                            * *fArrowSpeedMult.GetFloatPtr();
                        float fgravity = ArrowProjectile::GetGravity(this);
                        if (ptarget)
                        {
                            NiPoint3 angle = CombatController::GetAngleToProjectedTarget(arrowPos, ptarget, farrowSpeed, fgravity,
                            pcombat->GetTargetSegmentInView());
                            fxAngle = angle.x;
                            fzAngle = angle.z;
                        }
                    }
                    if (IsSwimming())
                        funitsPerSec = (float)(funitsPerSec * 0.1f);
                    if (this != pPlayer || !pPlayer->GetControlsDisabled())
                    {
                        ArrowProjectile* parrowProjectile =
                            new ArrowProjectile(this, arrowPos, fzAngle, fxAngle, funitsPerSec, parrowItem, pweapon);
                        if (parrowProjectile)
                            g_processManager.AddReference((MobileObject*)parrowProjectile, PROCESS_TYPE_HIGH, false, false, 0);
                        UseAmmo();
                        if (!GetSkillLevel((ActorValue::Index)((UInt32)0x1C)))
                            DrainFatigue(-*fMarksmanFatigueBurnPerShot.GetFloatPtr());
                        if (GetActorValue(ActorValue::INVISIBILITY) > 0)
                            MagicTarget::Dispel(MagicSystem::INVISIBILITY, (MagicCaster*)0);
                        SInt32 iDamage = pbow->GetAttackDamage();
                        float fweaponDamage = CombatFormulas::CalcDamageToWeapon((float)iDamage);
                        DamageEquipment(pweapon, fweaponDamage, false);
                    }
                }
                SetAnimAction(ANIM_ACTION_ATTACK_FOLLOW_THROUGH, pCurrentProcess->GetAnimActionAnimSeq());
                break;
            }
            case ANIM_ACTION_EQUIP_WEAPON:
            case ANIM_ACTION_UNEQUIP_WEAPON:
            {
                if (pCurrentProcess->GetWeaponDrawn() == (GetAnimAction() == ANIM_ACTION_EQUIP_WEAPON))
                    break;
                if ((SInt32)panim->GetGroupAction(AGS_RIGHT_ARM) < 1)
                    break;
                Animation* ptmpAnim = panim;
                BipedAnim* pDrawBiped = pbiped;
                SInt32 ibipedCount = 1;
                if (IsPc())
                    ibipedCount = 2;
                pCurrentProcess->SetWeaponDrawn(GetAnimAction() == ANIM_ACTION_EQUIP_WEAPON);
                for (; ibipedCount; ibipedCount--)
                {
                    if (IsPc() && ibipedCount == 1)
                    {
                        ptmpAnim = pPlayer->GetAnimation(true);
                        pDrawBiped = pPlayer->GetBiped(true);
                    }
                    pCurrentProcess->ForceWeaponDrawnSheathed(GetAnimAction() == ANIM_ACTION_EQUIP_WEAPON, pDrawBiped, ptmpAnim, this);
                }
                pCurrentProcess->RefreshMagicShaderEffects(this, true, false, false);
                if (pCurrentProcess->GetWeaponDrawn() && pCurrentProcess->GetWeaponEnchantmentVisuals())
                {
                    MagicShaderHitEffect* peffect = g_processManager.FindAndCleanupWeaponShaderHitEffect(this, pCurrentProcess->GetWeaponEnchantmentVisuals());
                    if (peffect)
                        peffect->ResetAlphaTimer();
                    if (pCurrentProcess->GetCurrentWeapon(true))
                    {
                        TESObjectWEAP* pweapon = 0;
                        if (pCurrentProcess->GetCurrentWeapon(true)->pContainerObj
                            && pCurrentProcess->GetCurrentWeapon(true)->pContainerObj->GetFormType() == WEAP_ID)
                            pweapon = (TESObjectWEAP*)pCurrentProcess->GetCurrentWeapon(true)->pContainerObj;
                        EnchantmentItem* pEnchantment = TESEnchantableForm::GetFormEnchanting(pweapon);
                        bool bMagic = true;
                        if (!(pEnchantment && (MagicItem*)pEnchantment))
                        {
                            AlchemyItem* pPoison = pCurrentProcess->GetCurrentWeapon(true)->GetPoison();
                            if (!pPoison || !(MagicItem*)pPoison)
                                bMagic = false;
                        }
                        const char* pSound = 0;
                        if (bMagic)
                        switch ((SInt8)pweapon->GetWeaponType())
                        {
                        case WEAPON_BLADE_ONE_HAND:
                            pSound = "WPNBlade1HandEquipEnchanted";
                            break;
                        case WEAPON_BLADE_TWO_HAND:
                            pSound = "WPNBlade2HandEquipEnchanted";
                            break;
                        case WEAPON_BLUNT_ONE_HAND:
                            pSound = "WPNBlunt1HandEquipEnchanted";
                            break;
                        case WEAPON_BLUNT_TWO_HAND:
                            pSound = "WPNBlunt2HandEquipEnchanted";
                            break;
                        default:
                            break;
                        }
                        if (pSound)
                        {
                            TESGameSoundHandle* pHandle = PlaySoundByEditorName(pSound, 0, 0x102, 1);
                            if (pHandle)
                                delete pHandle;
                        }
                    }
                }
                CheckShieldTorch(0, 0);
                break;
            }
            case ANIM_ACTION_WAIT_FOR_LOWER_BODY_ANIM:
                if (GetSitSleepState())
                    break;
                switch (pcharController->getState())
                {
                case 0:
                    if (GetActorType() && (pCurrentProcess->GetMoveMode() & 0xF)
                        && (!pseqLowerBody || pseqLowerBody->GetAnimGroup()->GetType() == ANIM_GROUP_JUMP_LAND))
                        SetAnimAction(ANIM_ACTION_NONE, 0);
                    break;
                case 1:
                    SetAnimAction(ANIM_ACTION_NONE, 0);
                    break;
                case 2:
                    if (pseqLowerBody && pseqLowerBody->GetAnimGroup()->GetType() == ANIM_GROUP_JUMP_LOOP)
                        SetAnimAction(ANIM_ACTION_NONE, 0);
                    break;
                }
                break;
            case ANIM_ACTION_DODGE:
                fspeed = GetWalkSpeed();
                break;
            }
        }
    }
    UInt32 uiAdvance = GetAdvanceNumber();
    if (uiAdvance && eanimAction == -1)
    {
        SInt32 iCurrent = GetAnimAction();
        if (iCurrent < 2 || iCurrent > 5)
        {
            do
            {
                if (GetSkillAdvanceDelayed() != ActorValue::INT_END)
                    UseSkill(GetSkillAdvanceDelayed(), SA_ATTACK, 0.0f);
            } while (--uiAdvance);
            SetAdvanceNumber(0);
        }
    }
    if (eanimAction == -1)
    {
        if (!GetSitSleepState())
        {
            SInt32 iCurrent = GetAnimAction();
            if (iCurrent == -1 || (iCurrent >= 2 && iCurrent <= 5))
            {
                switch (pcharController->getState())
                {
                case 0:
                    if (pseqLowerBody
                        && (pseqLowerBody->GetAnimGroup()->GetType() == ANIM_GROUP_JUMP_LOOP
                            || pseqLowerBody->GetAnimGroup()->GetType() == ANIM_GROUP_JUMP_START))
                    {
                        if (!GetActorType() || !(pCurrentProcess->GetMoveMode() & 0xF))
                        {
                            if (GetAnimAction() == ANIM_ACTION_NONE)
                                eanimAction = (ANIMATION_ACTION)10;
                            eanimGroup = (ANIM_GROUP_ENUM)0x2A;
                            panim->cSkipNextBlend = 1;
                        }
                        ImpactMixer::PlayJumpLand(this, pcharController->eSupportMaterial);
                    }
                    break;
                case 1:
                    eanimGroup = (ANIM_GROUP_ENUM)0x29;
                    break;
                case 2:
                    if (!(*fJumpAnimDelay.GetFloatPtr() > pcharController->fFallTime) && !GetHorse())
                        eanimGroup = (ANIM_GROUP_ENUM)0x29;
                    else if (pseqLowerBody && pseqLowerBody->GetAnimGroup()->GetType() == ANIM_GROUP_JUMP_LOOP)
                        eanimGroup = (ANIM_GROUP_ENUM)0x29;
                    break;
                }
            }
            if (pCurrentProcess->GetWantWeaponDrawn() && !pCurrentProcess->GetWeaponDrawn() && GetAnimAction() == ANIM_ACTION_NONE && CanMove())
            {
                if (!panim->SpecialIdleDonePlaying())
                    panim->SpecialIdleFree(1, 0);
                eanimGroup = (ANIM_GROUP_ENUM)0x11;
                eanimAction = (ANIMATION_ACTION)0;
                if (pCurrentProcess->GetCurrentTorch(true) && pCurrentProcess->IsCurrentWeaponBow())
                    RemoveTorch();
            }
        }
        if (!pCurrentProcess->GetWantWeaponDrawn() && pCurrentProcess->GetWeaponDrawn() && GetAnimAction() == ANIM_ACTION_NONE && !IsParalyzed()
            && !IsDead(false) && !IsKnockedOut() && eLifeState != ACTOR_LIFE_STATE_RESTRAINED && eLifeState != ACTOR_LIFE_STATE_UNCONSCIOUS)
        {
            eanimGroup = (ANIM_GROUP_ENUM)0x12;
            eanimAction = (ANIMATION_ACTION)1;
        }
    }
    if ((!GetActorType() && IsInCombat(true)) || (GetActorType() && pCurrentProcess->GetWeaponDrawn()) || eanimAction == 0
        || eanimAction == 1)
    {
        if (pCurrentProcess->GetCurrentWeapon(true))
            eanimWeapon =
                (ANIM_GROUP_WEAPON_ENUM)weaponToAnimGroupWeapon[(SInt8)((TESObjectWEAP*)pCurrentProcess->GetCurrentWeapon(true)->pContainerObj)->GetWeaponType()];
        else
            eanimWeapon = (ANIM_GROUP_WEAPON_ENUM)1;
    }
    if (pCurrentProcess->GetAnimAction() == ANIM_ACTION_BLOCK && (pCurrentProcess->GetMoveMode() & 0x200))
    {
        pCurrentProcess->SetMoveMode(0x200, false);
        pCurrentProcess->SetMoveMode(0x100, true);
    }
    UInt16 smoveMode = pCurrentProcess->GetMoveMode();
    if (smoveMode & 0x800)
        eanimMove = (ANIM_GROUP_MOVE_ENUM)2;
    else if (smoveMode & 0x2000)
        eanimMove = (ANIM_GROUP_MOVE_ENUM)3;
    else if (smoveMode & 0x400)
        eanimMove = (ANIM_GROUP_MOVE_ENUM)1;
    if (!eanimGroup)
    {
        if (!GetHorse())
        {
            switch (GetSitSleepState())
            {
            case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
            case SIT_SLEEP_WAITING_FOR_SLEEP_ANIM:
                if (panim->SpecialIdlePlaying() || panim->SpecialIdleDonePlaying())
                    eanimGroup = (ANIM_GROUP_ENUM)1;
                break;
            case SIT_SLEEP_IS_SITTING:
            case SIT_SLEEP_WANT_TO_STAND:
            case SIT_SLEEP_IS_SLEEPING:
            case SIT_SLEEP_WANT_TO_WAKE:
                eanimGroup = (ANIM_GROUP_ENUM)1;
                break;
            }
            if (IsPc() && InterfaceManager::Instance(false, true)->IsMenuInStack(Interface::eRaceSexMenu))
                eanimGroup = (ANIM_GROUP_ENUM)1;
        }
        fanimSpeed = afMoveScale;
        if (smoveMode & 0xF)
        {
            if (smoveMode & 0x200)
            {
                if (smoveMode & 1)
                    eanimGroup = (ANIM_GROUP_ENUM)7;
                else if (smoveMode & 2)
                    eanimGroup = (ANIM_GROUP_ENUM)8;
                else if (smoveMode & 4)
                    eanimGroup = (ANIM_GROUP_ENUM)9;
                else if (smoveMode & 8)
                    eanimGroup = (ANIM_GROUP_ENUM)10;
                if (GetActorType())
                    fspeed = GetRunSpeed();
                else
                    fspeed = GetWalkSpeed();
            }
            else if (smoveMode & 0xFF00)
            {
                if (smoveMode & 1)
                    eanimGroup = (ANIM_GROUP_ENUM)3;
                else if (smoveMode & 2)
                    eanimGroup = (ANIM_GROUP_ENUM)4;
                else if (smoveMode & 4)
                    eanimGroup = (ANIM_GROUP_ENUM)5;
                else if (smoveMode & 8)
                    eanimGroup = (ANIM_GROUP_ENUM)6;
                fspeed = GetWalkSpeed();
            }
        }
        else if (smoveMode & 0x10)
            eanimGroup = (ANIM_GROUP_ENUM)0xF;
        else if (smoveMode & 0x20)
            eanimGroup = (ANIM_GROUP_ENUM)0x10;
    }
    if (eanimAction != -1 && GetAnimAction() != ANIM_ACTION_NONE)
        return;
    if (fspeed < 1.0f && eanimGroup >= 3 && eanimGroup <= 0x10 && eanimGroup != 0xF && eanimGroup != 0x10)
    {
        eanimGroup = (ANIM_GROUP_ENUM)0;
    }
    UInt16 sanimGroup = panim->PickBestAnimation(TESAnimGroup::AnimGroup(eanimMove, eanimWeapon, eanimGroup), false);
    ANIM_GROUP_ENUM efoundGroup = TESAnimGroup::GetType(sanimGroup);
    if (eanimAction != -1 && eanimGroup != efoundGroup)
        eanimAction = (ANIMATION_ACTION)-1;
    if (GetAnimAction() != ANIM_ACTION_NONE && pCurrentProcess->GetAnimActionAnimSeq()
        && panim->GetSequence(animGroupInfo[efoundGroup]) == pCurrentProcess->GetAnimActionAnimSeq())
    {
        if (GetAnimAction() != ANIM_ACTION_FORCE_SCRIPT_ANIM)
            return;
        UInt16 usCurrent = panim->GetGroup(AGS_LOWER_BODY);
        if (!GetActorType())
            usCurrent = (usCurrent & 0xFF03) | 3;
        else
        {
            switch (TESAnimGroup::GetType(usCurrent))
            {
            case 4:
            case 5:
            case 6:
            case 11:
            case 12:
            case 13:
            case 14:
                usCurrent = (usCurrent & 0xFF03) | 3;
                break;
            case 8:
            case 9:
            case 10:
                usCurrent = (usCurrent & 0xFF07) | 7;
                break;
            }
        }
        switch (TESAnimGroup::GetType(usCurrent))
        {
        case 3:
        case 4:
        case 5:
        case 6:
        case 11:
        case 12:
        case 13:
        case 14:
            fspeed = GetWalkSpeed();
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            fspeed = GetRunSpeed();
            break;
        case 15:
        case 16:
            panim->SetMoveSpeed(afTurnScale);
            return;
        }
        if (panim->GetGroupSpeed(usCurrent))
            fanimSpeed = (float)(fspeed / panim->GetGroupSpeed(usCurrent) * fanimSpeed);
        panim->SetMoveSpeed(fanimSpeed);
        return;
    }
    if (sanimGroup != 0xFF)
    {
        if (efoundGroup == 0xF || efoundGroup == 0x10)
            panim->SetMoveSpeed(afTurnScale);
        else if (efoundGroup >= 3 && efoundGroup <= 0x10)
        {
            UInt16 sspeedGroup = sanimGroup;
            if (!GetActorType())
                sspeedGroup = (sanimGroup & 0xFF03) | 3;
            else
            {
                switch (TESAnimGroup::GetType(sanimGroup))
                {
                case 4:
                case 5:
                case 6:
                case 11:
                case 12:
                case 13:
                case 14:
                    sspeedGroup = (sanimGroup & 0xFF03) | 3;
                    break;
                case 8:
                case 9:
                case 10:
                    sspeedGroup = (sanimGroup & 0xFF07) | 7;
                    break;
                }
            }
            if (panim->GetGroupSpeed(sspeedGroup))
                fanimSpeed = (float)(fspeed / panim->GetGroupSpeed(sspeedGroup) * fanimSpeed);
            panim->SetMoveSpeed(fanimSpeed);
        }
        else if (efoundGroup >= 0x11 && efoundGroup <= 0x1A)
        {
            ItemChange* pweapon = pCurrentProcess->GetCurrentWeapon(true);
            if (pweapon)
                panim->SetAttackSpeed(((TESObjectWEAP*)pweapon->pContainerObj)->GetData()->fSpeed);
            else
                panim->SetAttackSpeed(1.0f);
        }
    }
    if (panim->GetGroup(animGroupInfo[efoundGroup].eSectionLayer) != sanimGroup && panim->GroupLoaded(sanimGroup))
    {
        panim->PlayGroup(sanimGroup, ACTION_START, -1);
        if (eanimAction != -1 && !TESAnimGroup::IsIdleAnim(sanimGroup))
            SetAnimAction(eanimAction, panim->GetSequence(animGroupInfo[efoundGroup]));
        StartAnimOn1stPerson(sanimGroup, ACTION_START);
        if (efoundGroup == 0x28)
        {
            UInt16 usLand = panim->PickBestAnimation(TESAnimGroup::AnimGroup(eanimMove, eanimWeapon, ANIM_GROUP_JUMP_LOOP), false);
            panim->PlayGroup(usLand, ACTION_NORMAL, -1);
            StartAnimOn1stPerson(usLand, ACTION_NORMAL);
        }
    }
    BSAnimGroupSequence* pleftHandSeq = (BSAnimGroupSequence*)panim->GetCurrentSequence(AGS_LEFT_HAND);
    if (pCurrentProcess->GetCurrentTorch(true) && !(IsPc() && pPlayer->IsInDialoguewithPlayer()))
    {
        UInt16 storchAnimGroup = panim->PickBestAnimation(TESAnimGroup::AnimGroup(eanimMove, eanimWeapon, ANIM_GROUP_TORCH_IDLE), false);
        if (panim->GetGroup(animGroupInfo[TESAnimGroup::GetType(storchAnimGroup)].eSectionLayer) != storchAnimGroup
            && panim->GroupLoaded(storchAnimGroup))
        {
            panim->PlayGroup(storchAnimGroup, ACTION_START, -1);
            StartAnimOn1stPerson(storchAnimGroup, ACTION_START);
        }
    }
    else if (!pCurrentProcess->GetCurrentTorch(true) && pleftHandSeq
        && pleftHandSeq->GetAnimGroup()->GetType() == ANIM_GROUP_TORCH_IDLE)
    {
        panim->ClearGroup(AGS_LEFT_HAND, 0.0f);
        if (IsPc())
            pPlayer->GetAnimation(true)->ClearGroup(AGS_LEFT_HAND, 0.0f);
    }
    if (panim->GetCurrentSequence(AGS_RIGHT_ARM) && TESAnimGroup::IsAttackAction(panim->GetGroup(AGS_RIGHT_ARM)))
        pCurrentProcess->SaveWeaponLastPos(GetWeaponPosition());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
BirthSign* Actor::GetBirthSign()
{
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void Actor::UseAmmo()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
SInt32 Actor::GetAttackDamage()
{
    return 0;
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool Actor::Unk_D9(UInt32 auiArg)
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void Actor::UseSkill(ActorValue::Index aiWhichSkill, SKILL_ACTION aeSkillAction, float afModifier)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void Actor::UseSkill(ActorValue::Index aiWhichSkill, float afUsage, TESSkill* apSkill)
{
}

extern "C" int _purecall();

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float Actor::GetTurningSpeed()
{
    _purecall();
    return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ACTOR_TYPE Actor::GetActorType()
{
    _purecall();
    return ACTOR_TYPE_CREATURE;
}

// Brings an actor's horse along when the actor goes to a door: finds the doors on the path to the target, and
// moves the horse (or the player's last horse) to the linked door of the first door in the horse's worldspace, or
// to the target itself when there is no door on the way.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005F0810 XB1.2.1 0x82392258 PC1.2 0x005F0650 PC1.1 0x005DD230 PC1.0 0x005DD350 XB1.0 ?.
void Actor::PlaceHorseAtMarker(TESObjectREFR* apRef, float& ftotaldist, NiPoint3 point)
{
    Actor* pActor = this;
    bool bRiding = false;
    TESWorldSpace* pHorseWorld = 0;
    Creature*phorse = pActor->GetHorse();
    if (phorse)
    {
        bRiding = true;
        if (pActor == pPlayer)
        {
            bool bOwner = !phorse->GetOwner() || phorse->IsAnOwner(pPlayer, true);
            if (bOwner)
                pPlayer->pLastRiddenHorse = pActor->GetHorse();
            else if (pPlayer == pActor)
            {
                pActor->GetOffHorseQuick();
                return;
            }
        }
    }
    else if (pPlayer->pLastRiddenHorse && pPlayer->pLastRiddenHorse->GetOwner() && !pPlayer->pLastRiddenHorse->IsAnOwner(pPlayer, true))
        pPlayer->pLastRiddenHorse = 0;
    if (pActor == pPlayer)
    {
        if (pPlayer->pLastRiddenHorse && pPlayer->pLastRiddenHorse->IsDead(false))
            pPlayer->pLastRiddenHorse = 0;
        if (!phorse)
            phorse = pPlayer->pLastRiddenHorse;
    }
    if (phorse)
        pHorseWorld = phorse->GetWorldSpace();
    {
        BSSimpleList<TESObjectREFR*> doorlist;
        PathLow temppath;
        TESObjectREFR* pTarget = apRef;
        temppath.BuildLowPathForActor(pPlayer, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace());
        temppath.FillReferenceListFromLowPathTargets(&doorlist);
        ((float*)&pActor->GetLocationOnReference());
        pActor->GetSpace();
        if (!doorlist.IsEmpty() && !pPlayer->bTravelUseDoor && pActor == pPlayer)
            pPlayer->bTravelUseDoor = 1;
        if (!doorlist.IsEmpty())
        {
            BSSimpleList<TESObjectREFR*>* plist = &doorlist;
            bool bNextDoor = false;
            if (bRiding)
                pActor->GetOffHorseQuick();
            do
            {
                if (plist->IsEmpty())
                    break;
                TESObjectREFR* pdoor = plist->m_item;
                DoorTeleportData* ptel = pdoor->GetTeleport();
                ptel->GetLinkedDoor()->GetSpace();
                ptel->GetTeleportPosition();
                if (bNextDoor)
                {
                    TESWorldSpace* pspace = pdoor->GetWorldSpace();
                    if (pspace)
                        pspace->EnumReferencesCloseToPoint(pdoor->GetLocationOnReference(), 9000.0f,
                            pdoor->GetLocationOnReference(), 9000.0f, Actor::EvaluateReferenceforHorseMarker, (intptr_t)pActor);
                    TESObjectCELL* ptelcell;
                    TESWorldSpace* ptelworld;
                    if (!pCurrentHorseMarker)
                    {
                        pCurrentHorseMarker = pdoor;
                        pCurrentHorseMarker = pdoor->GetTeleport()->GetLinkedDoor();
                        DoorTeleportData* phorseTel = pCurrentHorseMarker->GetTeleport();
                        ptelcell = phorseTel->GetTeleportCell();
                        ptelworld = phorseTel->GetTeleportWorldSpace();
                    }
                    else
                    {
                        ptelcell = pCurrentHorseMarker->GetParentCell();
                        ptelworld = pCurrentHorseMarker->GetWorldSpace();
                    }
                    if (pPlayer == pActor)
                    {
                        if (pPlayer->pLastRiddenHorse)
                        {
                        pPlayer->pLastRiddenHorse->SetLocationOnReference(pCurrentHorseMarker->GetLocationOnReference());
                        if (ptelcell && tes->IsCellLoaded(ptelcell, false))
                            pPlayer->pLastRiddenHorse->SetAngleOnReferenceZ(pCurrentHorseMarker->GetData()->Angle.z);
                        else
                            pPlayer->pLastRiddenHorse->SetAngleOnReferenceX(FLT_MAX);
                        TESObjectREFR::MoveRefToNewSpace(pPlayer->pLastRiddenHorse, ptelcell, ptelworld);
                        if (tes->IsCellLoaded(ptelcell, true))
                            pPlayer->pLastRiddenHorse->MoveHavok(0);
                        break;
                        }
                    }
                    else if (phorse)
                    {
                        phorse->SetLocationOnReference(pCurrentHorseMarker->GetLocationOnReference());
                        if (ptelcell && tes->IsCellLoaded(ptelcell, false))
                            phorse->SetAngleOnReferenceZ(pCurrentHorseMarker->GetData()->Angle.z);
                        else
                            phorse->SetAngleOnReferenceX(FLT_MAX);
                        TESObjectREFR::MoveRefToNewSpace(phorse, ptelcell, ptelworld);
                        if (tes->IsCellLoaded(ptelcell, true))
                            phorse->MoveHavok(0);
                        break;
                    }
                    bNextDoor = false;
                    continue;
                }
                if (phorse && pHorseWorld == (TESWorldSpace*)pdoor->GetSpace())
                {
                    bNextDoor = true;
                    continue;
                }
                plist = plist->m_pkNext;
            } while (plist);
        }
        else if (bRiding)
        {
            pActor->GetOffHorseQuick();
            TESObjectREFR* pTarget2 = (TESObjectREFR*)apRef;
            TESObjectCELL* ptelcell = pTarget2->GetParentCell();
            TESWorldSpace* ptelworld = pTarget2->GetWorldSpace();
            phorse->SetLocationOnReference(pTarget2->GetLocationOnReference());
            if (ptelcell && tes->IsCellLoaded(ptelcell, false))
            {
                phorse->SetAngleOnReferenceZ(pTarget2->GetData()->Angle.z);
                phorse->SetAngleOnReferenceX(0.0f);
            }
            else
                phorse->SetAngleOnReferenceX(FLT_MAX);
            TESObjectREFR::MoveRefToNewSpace(phorse, ptelcell, ptelworld);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005F87F0 XB1.2.1 0x82390CC8 PC1.2 0x005F8630 PC1.1 0x005E4430 PC1.0 0x005E4590 XB1.0 ?.
void Actor::ClearDeathState()
{
    if (!m_spData3D)
        return;
    bhkBlendController::DoGetUp(m_spData3D, 1.0f);
    if (pCurrentProcess)
    {
        BSFaceGenAnimationData* panimData = pCurrentProcess->GetFaceAnimationData(this);
        if (panimData)
            panimData->SetDead(0, 0);
    }
    ReloadTargets(true);
    bhkCharacterController* pcon = GetCharController();
    if (pcon && GetParentCell())
    {
        TESObjectCELL* cell = GetParentCell();
        bhkWorld* world;
        if (cell->GetInterior())
            world = (bhkWorld*)cell->ExtraData.GetBHKWorld();
        else
            world = TESObjectCELL::spExteriorWorld;
        pcon->SetWorld(world);
    }
}

// Actor::Update. Kept apart from Actor.cpp because it needs the
// generated bhkCharacterController.
// GLOBAL PC1.2.1 0x00B14E90 XB1.2.1 ? PC1.2 0x00B14E90 PC1.1 0x00AFDF4C PC1.0 0x00AE47F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bHealthBarShowing;
// GLOBAL PC1.2.1 0x00B1490C XB1.2.1 ? PC1.2 0x00B1490C PC1.1 0x00AFD3E4 PC1.0 0x00AE3DE4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bBackgroundLoadLipFiles;

extern SettingT<GameSettingCollection> fEssentialHealthPercentReGain;
extern SettingT<GameSettingCollection> fAIMinGreetingDistance;
extern SettingT<GameSettingCollection> fSplashScale1;
extern SettingT<GameSettingCollection> sSplashParticles;
extern SettingT<GameSettingCollection> fActorAnimZAdjust;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00603CA0 XB1.2.1 0x8236E268 PC1.2 0x00603AE0 PC1.1 0x005F4460 PC1.0 0x005F4550 XB1.0 ?.
void Actor::Update(float afDelta)
{
    NiNode* node = (NiNode*)Get3D();
    BSFaceGenAnimationData* panimData = pCurrentProcess ? pCurrentProcess->GetFaceAnimationData(this) : 0;
    bhkCharacterController* pbhkCharCont = GetCharController();
    Animation* panim = GetAnimation();
    if (!node || !GetParentCell() || !GetParentCell()->GetAttached())
        return;
    if (afDelta >= 900.0f)
    {
        if (pCurrentProcess)
            pCurrentProcess->SetForceNextUpdate(1);
        return;
    }
    bool b1stPerson = IsPc() && !pPlayer->Is3rdPerson();
    if (GetCharController())
    {
        bool onGround = false;
        if (panim)
        {
            UInt32 egroup = panim->GetGroup(AGS_RIGHT_ARM);
            if (TESAnimGroup::IsPowerAttackAction(egroup) && (SInt32)TESAnimGroup::GetType(egroup) < 0x1A)
                onGround = true;
            else
            {
                UInt32 eleftGroup = panim->GetGroup(AGS_LEFT_ARM);
                if (TESAnimGroup::IsPowerAttackAction(eleftGroup) && (SInt32)TESAnimGroup::GetType(eleftGroup) < 0x1A)
                    onGround = true;
            }
        }
        bhkCharacterController* pcon = GetCharController();
        (pcon ? (bhkCharacterListener*)pcon : 0)->SetStickyCollisions(onGround);
    }
    if (pCurrentProcess)
    {
        pCurrentProcess->UpdateKnockState(this);
        pCurrentProcess->UpdateWadingWater(this);
        if (bHealthBarShowing.uValue.b)
            pCurrentProcess->UpdateHealthBar(this);
        if ((GetSitSleepState() == SIT_SLEEP_IS_SLEEPING || IsUnConscious()) && panimData && !panimData->GetDead())
            panimData->SetDead(1, 0);
        if (eLifeState == ACTOR_LIFE_STATE_ESSENTIAL_DOWN && (pCurrentProcess->GetKnockState() == KNOCK_STATE_OUT || pCurrentProcess->GetKnockState() == KNOCK_STATE_EXPLODE))
        {
            pCurrentProcess->ModEssentialDownTimer();
            if (pCurrentProcess->GetEssentialDownTimer() <= 0.0f)
            {
                SetLifeState(ACTOR_LIFE_STATE_ALIVE);
                float endurance = GetBaseActorValue(ActorValue::HEALTH);
                float fGain = *fEssentialHealthPercentReGain.GetFloatPtr() * endurance;
                float fcurrent = GetActorFloatValue(ActorValue::HEALTH);
                GameModActorValue(ActorValue::HEALTH, fGain - fcurrent, 0);
            }
        }
    }
    if (this != pPlayer)
    {
        TESPackage* ppack = 0;
        if (pCurrentProcess)
            ppack = pCurrentProcess->GetPackageThatIsRunning();
        if (!IsInCombat(true) && (!ppack || ppack->GetPackType() != 8) && GetBlocked())
            Actor::SetBlock(0);
        if (bForceSneak || (ppack && (ppack->GetAlwaysSneak())))
            SetMoveMode(0x400);
        else if (IsSneaking())
            ClearMoveMode(0x400);
    }
    if (GetActorType() != ACTOR_TYPE_PC)
        EndMovement(this);
    if (ParentIsHorse())
    {
        SetHeading(GetHorse()->GetHeading());
        TESObjectREFR::SetLocationOnReference(GetHorse()->GetLocationOnReference());
    }
    else if (GetRider())
        NiBlendTransformInterpolator::bsAlwaysBlend = true;
    NiPoint3 pos = data.Location;
    if (b1stPerson)
    {
        if (ParentIsHorse())
            pos = NiPoint3::ZERO;
        float fJumpHeight = pPlayer->GetEyeHeight();
        pos.z = fJumpHeight + pos.z;
        node->SetTranslate(pos);
        pPlayer->UpdateArmRotation();
    }
    else
    {
        float fheading = MobileObject::GetHeading();
        if (ParentIsHorse())
        {
            fheading = 0.0f;
            pos = NiPoint3::ZERO;
        }
        if (!bSkipHavokThisFrame)
        {
            if (!GetSitSleepState() && !IsDead(false) && !IsKnockedOut() && !ParentIsHorse())
                pos.z = *fActorAnimZAdjust.GetFloatPtr() + pos.z;
            node->SetTranslate(pos);
        }
        NiMatrix3 rot;
        rot.MakeZRotation(fheading);
        if (pbhkCharCont && pbhkCharCont->fPitchAngle != 0.0f)
        {
            NiMatrix3 rotPitch;
            rotPitch.MakeXRotation(pbhkCharCont->fPitchAngle);
            rot = rot * rotPitch;
        }
        node->SetRotate(MultipleMatrixByRace(rot, 0));
    }
    REFR_LIGHT* plight = GetLight();
    if (plight && plight->spLight)
        BSShaderManager::GetShadowSceneNode(0)->UpdateLight(plight->spLight);
    if (panim)
    {
        panim->UpdateMovementNoWorldUpdate(this);
        if (!b1stPerson && ParentIsHorse())
        {
            bhkCharacterController* horseController = GetHorse()->GetCharController();
            if (horseController)
            {
                NiAVObject* spine = panim->spManager->GetObjectPalette()->GetAVObject("Bip01 Spine");
                NiAVObject* spine1 = panim->spManager->GetObjectPalette()->GetAVObject("Bip01 Spine1");
                if (spine && spine1)
                {
                    NiMatrix3 rotation;
                    rotation.MakeZRotation(horseController->fPitchAngle * 0.5f);
                    NiMatrix3 temp = spine->m_kLocal.m_Rotate;
                    temp = temp * rotation;
                    spine->SetRotate(temp);
                    temp = spine1->m_kLocal.m_Rotate;
                    temp = temp * rotation;
                    spine1->SetRotate(temp);
                }
            }
        }
        if (!IsUnConscious() && (!IsDead(false) || eLifeState == ACTOR_LIFE_STATE_DYING) && !IsSleeping() && !b1stPerson
            && !IsKnockedOut())
            ProcessTracking(appTimer.GetSeconds());
        panim->UpdateSceneGraphNoController();
        switch (GetSitSleepState())
        {
        case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
        case SIT_SLEEP_WANT_TO_STAND:
        case SIT_SLEEP_WAITING_FOR_SLEEP_ANIM:
        case SIT_SLEEP_WANT_TO_WAKE:
        {
            NiPoint3 offset = NiPoint3::ZERO;
            float scale = GetScale();
            if (scale != 1.0f)
            {
                panim->GetDelta(&offset, this, GetNoCollision(), 0);
                if (offset.z != 0.0f)
                {
                    float fDelta = offset.z - offset.z * scale;
                    SetLocationOnReferenceZ(GetLocationOnReference().z - fDelta);
                }
            }
            break;
        }
        }
    }
    NiBlendTransformInterpolator::bsAlwaysBlend = false;
    if (!b1stPerson)
    {
        if (pbhkCharCont && !Interface::GetMenuMode() && !IsDead(false))
        {
            bool underwater = IsPointDeepUnderwater(data.Location, GetParentCell(), 0.01f);
            bool headUnderwater = IsPointDeepUnderwater(data.Location, GetParentCell(), 0.7f);
            bool submerged = IsPointDeepUnderwater(data.Location, GetParentCell(), 0.875f);
#ifdef VIBLIVION_OBSE
            float maxBreath = OBSEHooks::MaxSwimBreath(this, GamePlayFormulas::SwimBreathTime(GetActorValue(ActorValue::ENDURANCE)));
            SInt32 eobseBreath = OBSEHooks::kSwimBreath_Vanilla;
#else
            float maxBreath = GamePlayFormulas::SwimBreathTime(GetActorValue(ActorValue::ENDURANCE));
#endif
            bool benteringWater = !bInWater && underwater;
            this->bInWater = underwater;
            if (!IsDead(false))
            {
                bool bcanbreathe;
                if (BreathesAboveWater())
                    bcanbreathe = !submerged || !(pCurrentProcess->GetMoveMode() & 0x800);
                else
                    bcanbreathe = submerged;
#ifdef VIBLIVION_OBSE
                eobseBreath = OBSEHooks::SwimBreath(this, bcanbreathe, submerged, maxBreath);
                if (eobseBreath == OBSEHooks::kSwimBreath_Vanilla)
                    eobseBreath = ((IsPc() && pPlayer->IsGodMode()) || bcanbreathe) ? OBSEHooks::kSwimBreath_CanBreathe : OBSEHooks::kSwimBreath_NoBreath;
                if (eobseBreath >= OBSEHooks::kSwimBreath_Skip)
                    ;
                else if (eobseBreath == OBSEHooks::kSwimBreath_CanBreathe)
#else
                if ((IsPc() && pPlayer->IsGodMode()) || bcanbreathe)
#endif
                    pCurrentProcess->SetBreathTimer(maxBreath);
                else
                {
                    float fbreathTime = pCurrentProcess->GetBreathTimer();
#ifdef VIBLIVION_OBSE
                    if (eobseBreath == OBSEHooks::kSwimBreath_NoTick)
                        ;
                    else
#endif
                    if (GetActorValue(ActorValue::WATER_BREATHING))
                        fbreathTime = fbreathTime + appTimer.GetSeconds();
                    else
                        fbreathTime = fbreathTime - appTimer.GetSeconds();
                    if (fbreathTime < 0.0f)
                    {
                        float ftime = appTimer.GetSeconds();
                        DoDamage(GamePlayFormulas::SwimBreathDamage(GetBaseActorValue(ActorValue::HEALTH)) * ftime, 0.0f, 0);
                        TESGameSoundHandle* phndl = PlaySoundByEditorName("NPCHumanDrowning", 0, 0x102, false);
                        if (phndl)
                        {
                            delete phndl;
                        }
                        TriggerPain(true, true);
                        fbreathTime = 0.0f;
                    }
                    else
                    {
                        if (maxBreath < fbreathTime)
                            fbreathTime = maxBreath;
                        float fswimSpeed = GetSwimWalkSpeed();
                        float depth = GetParentCell()->GetWaterHeight() - GetLocationOnReference().z;
                        if (fbreathTime < depth / fswimSpeed + 1.0f && !SwimsOnly() && !IsSurfacing())
                            InitiateSurfacePackage();
                    }
                    pCurrentProcess->SetBreathTimer(fbreathTime);
                }
            }
#ifdef VIBLIVION_OBSE
            if (IsPc() && eobseBreath != OBSEHooks::kSwimBreath_SkipMenu)
#else
            if (IsPc())
#endif
            {
                bool show;
                Tile* pbreathMenu = (Tile*)Tile::GetMenuByClass(Interface::eBreathMenu);
                if (underwater && !pbreathMenu)
                    pbreathMenu = BreathMenu::Create();
                if (submerged)
                {
                    show = bBreathMenuShown;
                    if (!show)
                    {
                        BreathMenu::Show();
                        show = true;
                        bBreathMenuShown = show;
                    }
                }
                else
                {
                    if (!pbreathMenu)
                        show = false;
                    else if (!underwater)
                    {
                        Menu* pmenu = pbreathMenu->GetMenu();
                        delete pmenu;
                        bBreathMenuShown = false;
                        show = false;
                    }
                    else
                    {
                        show = bBreathMenuShown;
                        if (show)
                        {
                            float flastValue = BreathMenu::GetPercentage();
                            if (flastValue < 0.01f)
                            {
                                TESGameSoundHandle* phndl;
                                if (GetSex())
                                    phndl = PlaySoundByEditorName("NPCHumanGaspFemale", 0, 0x102, true);
                                else
                                    phndl = PlaySoundByEditorName("NPCHumanGaspMale", 0, 0x102, true);
                                if (phndl)
                                {
                                    delete phndl;
                                }
                            }
                            BreathMenu::Hide();
                            show = false;
                            bBreathMenuShown = show;
                        }
                    }
                }
                if (pbreathMenu && show)
                    BreathMenu::SetPercentage(pCurrentProcess->GetBreathTimer() / maxBreath);
            }
            if ((!submerged && GetActorValue(ActorValue::WATER_WALKING)) || DoesFly())
                pbhkCharCont->fSwimFloatHeight = 0.1f;
            else
                pbhkCharCont->fSwimFloatHeight = 1.6f;
            if (GetActorValue(ActorValue::WATER_WALKING) || DoesFly())
            {
                if (headUnderwater)
                    SetMoveMode(0x800);
                else
                    ClearMoveMode(0x800);
                        if (pbhkCharCont->GetState() == 5 && !underwater)
                    pbhkCharCont->eWantState = HK_CHARACTER_ON_GROUND;
                else if (pbhkCharCont->GetState() != 5 && underwater && pbhkCharCont->OutVelocity(2) < 1.0f)
                    pbhkCharCont->eWantState = HK_CHARACTER_USER_STATE_0;
                if (pbhkCharCont->GetState() == 5 && pbhkCharCont->fVelocityTime < 0.01f)
                {
                    if (submerged && !headUnderwater)
                    {
                        float offset = pbhkCharCont->RotCenter(2);
                        float fJumpHeight = pbhkCharCont->GetProxyPosition()->z - offset + offset * 0.1f * pbhkCharCont->fScale;
                        float fdif = fJumpHeight - (pbhkCharCont->fWaterHeight - 5.0f) * 0.1428767293691635f;
                        if (fdif < 0.1f)
                        {
                            NiPoint3 force;
                            force.x = 0.0f;
                            force.y = 0.0f;
                            force.z = 5.0f;
                            pbhkCharCont->SetVelocityModifier(force, 1.0f);
                        }
                        else if (fdif > 0.1f)
                        {
                            NiPoint3 force;
                            force.x = 0.0f;
                            force.y = 0.0f;
                            force.z = -5.0f;
                            pbhkCharCont->SetVelocityModifier(force, 1.0f);
                        }
                    }
                }
            }
            else if (headUnderwater)
            {
                if (pCurrentProcess->GetCurrentTorch(1))
                    UnEquipObject(pCurrentProcess->GetCurrentTorch(1)->pContainerObj, 1, 0, false, false, false);
                SetMoveMode(0x800);
                pbhkCharCont->eWantState = HK_CHARACTER_USER_STATE_0;
            }
            else if (IsSwimming() || pbhkCharCont->GetState() == 5)
            {
                if (pbhkCharCont->QSupported())
                {
                    ClearMoveMode(0x800);
                    pbhkCharCont->eWantState = HK_CHARACTER_ON_GROUND;
                }
            }
            else if (benteringWater && pbhkCharCont->fFallTime > 0.5f && pbhkCharCont->OutVelocity(2) < -1.0f)
            {
                float speed = pbhkCharCont->OutVelocity(2);
                float volume = 1.0f;
                if (speed > -50.0f)
                    volume = speed * -1.0f / 50.0f;
                volume = NiPow((double)volume, 3.0f);
                AudioManager* pAudioManager = appMain->GetAudioManager();
                if (pAudioManager && Get3D())
                {
                    TESGameSoundHandle* phndl = pAudioManager->GetSoundHandleByEditorName("CWaterHumanoid", 0x102, true);
                    if (phndl && !phndl->IsPlaying())
                    {
                        NiPoint3 soundPos = GetLocationOnReference();
                        phndl->SetPosition(soundPos.x, soundPos.y, soundPos.z);
                        phndl->SetVolume(volume);
                        phndl->Play(false);
                        delete phndl;
                        if (GetParentCell() && GetParentCell()->GetWaterType()
                            && !GetParentCell()->GetWaterType()->GetDangerous())
                        {
                            GetParentCell()->GetWaterHeight();
                            UInt32 quad = GetParentCell()->GetQuadForRef(pPlayer);
                            NiNode* pparentnode = GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
                            g_processManager.AddTempEffect((BSTempEffect*)new BSTempEffectParticle(GetParentCell(), 1.0f, pparentnode,
                                sSplashParticles.uValue.str, NiPoint3::UNIT_Y, soundPos,
                                *fSplashScale1.GetFloatPtr(), 1));
                        }
                    }
                }
            }
            if (submerged && !DoesFly())
            {
                TESObjectCELL* pcell = GetParentCell();
                if (pcell)
                {
                    TESWaterForm* pwater = pcell->GetWaterType();
                    if (pwater && pwater->GetDangerous() && GetActorValue(ActorValue::RESIST_WATER_DAMAGE) <= 0)
                    {
                        float ftime = appTimer.GetSeconds();
                        float fdamage = pwater->GetAttackDamage() * ftime;
                        if (fdamage > 0.0f)
                        {
                            DoDamage(fdamage, 0.0f, 0);
                            TriggerPain(true, true);
                        }
                    }
                }
            }
        }
        bool bincombat = false;
        if (this != pPlayer)
            bincombat = IsInCombat(true);
        if (IsFleeing(0) || IsPc() || !GetAnimation() || !GetAnimation()->SpecialIdleDonePlaying()
            || IsUnConscious() || IsDead(false) || IsSleeping() || IsKnockedOut()
            || pPlayer->IsSneaking() || pCurrentProcess->IsRunningRunOnce() || pPlayer->IsTresPassing() || !IsNpc()
            || pCurrentProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE) || pCurrentProcess->GetGreetingFlag() || pPlayer->bGreetingPlayer)
        {
            if (pCurrentProcess && pCurrentProcess->GetGreetingFlag())
                pCurrentProcess->ProcessGreet(this, 0, 0, pCurrentProcess->GetMovementStoped(), bBackgroundLoadLipFiles.uValue.b);
        }
        else
        {
            bool blinesight;
            int idetection = GetDetectionLevelAgainstActor(0, pPlayer, blinesight, bincombat, 0, 0);
            if (idetection > 0 && this != pPlayer
                && GetCurrentTarget() != pPlayer && pCurrentProcess->CanSetActionHeadTrackTarget())
            {
                if (pPlayer->GetDistanceFromReference(this, 0) <= *fAIMinGreetingDistance.GetFloatPtr() && !pPlayer->IsPlayerCharacterInCombat(0)
                    && pCurrentProcess)
                {
                    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
                    if ((!ppack || !(ppack->GetSkipFalloutBehavior())) && !IsContinuingPackageforPC() && !IsInCombat(true)
                        && !IsAlarmed() && (!IsinDialogue() || IsMoving())
                        && pCurrentProcess->GetGreetingTimer() <= 0.0f && pPlayer)
                    {
                        TESTopic* pTopic = TESTopic::GetTopic(DT_CONVERSATION, 0);
                        if (pTopic)
                        {
                            BSSimpleList<QUEST_INFO*>* quests = &pTopic->m_listQuestInfo;
                            if (quests && !quests->IsEmpty())
                            {
                                pCurrentProcess->SetActionHeadTrackTarget(pPlayer);
                                pDialogueItemTarget = pPlayer;
                                pCurrentProcess->ProcessGreet(this, pTopic, 0, 1, bBackgroundLoadLipFiles.uValue.b);
                                if (!pCurrentProcess->GetSitSleepState())
                                    pCurrentProcess->CreateFollownoEscort(this, 1);
                            }
                        }
                    }
                }
            }
        }
        if (IsDying() && panim)
        {
            bool expired = true;
            bool bdeathAnim = TESAnimGroup::GetType(panim->GetGroup(AGS_LOWER_BODY)) == 0x20;
            if (pCurrentProcess->GetGreetingTimer() != 3.4028234663852886e+38)
            {
                if (pCurrentProcess->GetGreetingTimer() <= 0.0f)
                    DoDeathStuff();
                else
                {
                    float ftime = appTimer.GetSeconds();
                    pCurrentProcess->SetGreetingTimer(pCurrentProcess->GetGreetingTimer() - ftime);
                }
            }
            if (!bdeathAnim)
            {
                float hour = pCurrentProcess->GetLastTimeProcessed();
                float now = appCalendar.GetHour();
                float elapsed;
                if (hour <= now)
                    elapsed = now - hour;
                else
                    elapsed = hour + 23.0f - now;
                expired = elapsed < appCalendar.GetTimeScale() * 0.0024999999441206455f;
            }
            NiNode* pn1 = panim->GetAccumRoot();
            if (pn1)
            {
                NiNode* pniNode = pn1->IsNode();
                if (pniNode && bhkBlendCollisionObject::GetBipBlendValue(pniNode) <= 0.0f)
                {
                    if (IsPc())
                    {
                        pPlayer->GetAnimation(false)->SpecialIdleFree(1, 0);
                        pPlayer->GetAnimation(false)->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                        pPlayer->GetAnimation(false)->ClearAccumRootTranslate();
                        pPlayer->GetAnimation(true)->SpecialIdleFree(1, 0);
                        pPlayer->GetAnimation(true)->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                        pPlayer->GetAnimation(true)->ClearAccumRootTranslate();
                    }
                    else
                    {
                        panim->SpecialIdleFree(1, 0);
                        panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                        panim->ClearAccumRootTranslate();
                    }
                    pCurrentProcess->EndMoveMessage(this);
                }
            }
            if (panimData && !panimData->GetDead() && (!pCurrentProcess || !pCurrentProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE)))
                panimData->SetDead(1, 0);
            if (!expired)
            {
                bool reset = true;
                if (panim->GroupLoaded(0x20) && !GetActorType())
                    reset = HasRagDoll() != 0;
                SetHavokDeath(true);
                if (reset)
                    ClearInterpolators();
            }
        }
        else if (IsDead(false))
        {
            if (pCurrentProcess->GetGreetingTimer() == 3.4028234663852886e+38)
                pCurrentProcess->SetGreetingTimer(0.0f);
            float ftime = appTimer.GetSeconds();
            BaseProcess* pProcess = pCurrentProcess;
            pProcess->SetGreetingTimer(pProcess->GetGreetingTimer() - ftime);
        }
        pCurrentProcess->Update3dModel(this);
    }
    if (pCurrentProcess->GetShouldRefreshMagicShadersEffects())
        pCurrentProcess->RefreshMagicShaderEffects(this, 1, 1, 0);
    if (pPlayer != this || afDelta == 0.0f)
    {
        if (pCurrentProcess && !pCurrentProcess->GetProcessLevel())
            static_cast<HighProcess*>(pCurrentProcess)->FadeUpdate(this);
    }
    CheckInCombat();
    bhkCharacterController* pcon = pCurrentProcess ? pCurrentProcess->GetCharController() : NiPointer<bhkCharacterController>();
    NiNode* root = (NiNode*)Get3D();
    if (this != pPlayer && root)
    {
        NiAVObject* camera;
        NiPoint3 playerEye;
        if ((pPlayer->Is3rdPerson() && (camera = p3rdPersonCamera) != 0) || (camera = p1stPersonCamera) != 0)
            playerEye = camera->GetWorldTranslate();
        else
            playerEye = (*(&pPlayer->data.Location) + (pPlayer->GetEyeLevel() * NiPoint3::UNIT_Z));
        NiBound bound = root->GetWorldBound();
        float fdistance = (playerEye - bound.m_kCenter).Length() - bound.m_fRadius * 1.25f;
        bool bfar = false;
        if (NiRTTI::IsExactKindOf(&BSFadeNode::ms_RTTI, root))
        {
            float ffadeNodeDist = fdistance / (NiBSLODNode::GetFadeOutMultActors());
            ffadeNodeDist *= ffadeNodeDist;
            bfar = ((BSFadeNode*)root)->fFarDistSqr < ffadeNodeDist;
        }
        BSShaderAccumulator* accumulator = BSShaderManager::GetAccumulator();
        if (accumulator && accumulator->spBoundTestGeometry)
            accumulator->AddAndUpdateBoundVolume(GetFormID(), bound, !bfar && fdistance > 0.0f);
        if (pcon)
            pcon->SetFarAwayFlag(bfar);
    }
    if (pcon)
        pcon->SetQuickSimulateFlag(Main::GetSceneIsComplex());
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


extern SettingT<GameSettingCollection> fCheckPositionFallDistance;

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E8D90 XB1.2.1 ? PC1.2 0x005E8BE0 PC1.1 0x005D5630 PC1.0 0x005D5780 XB1.0 ?.
UInt32 Actor::GetChangeFlagsForPackage(TESPackage* apPackage)
{
    UInt32 iflags = 0;
    if (apPackage && pDataHandler->IsFormIDCreated(apPackage->GetFormID()))
    {
        iflags = 0x20000;
        if (apPackage->GetPackType() == 0x13 || apPackage->GetPackType() == 0x11)
            iflags = 0x30000;
    }
    return iflags;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E0330 XB1.2.1 ? PC1.2 0x005E0120 PC1.1 0x005D1E30 PC1.0 0x005D1FC0 XB1.0 ?.
TESPackage* Actor::GetPackage()
{
    return TESAIForm::GetCurrentPackage(this);
}

// Casts a ray down through a position and moves the character controller onto the ground it hits; fails
// when nothing is hit or the ground is deep under dangerous water.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005FA0A0 XB1.2.1 0x82394A60 PC1.2 0x005F9EE0 PC1.1 0x005E4AA0 PC1.0 0x005E4C00 XB1.0 ?.
bool Actor::IsLocationSafe(NiPoint3& aLocation)
{
    NiPoint3 kHit = aLocation;
    NiPoint3 kStart = aLocation;
    NiPoint3 kEnd = aLocation;
    kStart.z += (32.0f > this->GetHeight() * 0.25f) ? this->GetHeight() * 0.25f : 32.0f;
    kEnd.z -= fCheckPositionFallDistance.uValue.f;
    bhkPickData positionFinder;
    positionFinder.m_filterInfo = this->GetCollisionFilter().iFilter;
    positionFinder.SetFrom(kStart);
    const float dScale = 0.1428767293691635f;
    hkVector4 kTo;
    kTo(0) = kEnd.x * dScale;
    kTo(1) = kEnd.y * dScale;
    kTo(2) = kEnd.z * dScale;
    positionFinder.hkLength = hkVector4::getZero();
    positionFinder.m_to = kTo;
    TESObjectCELL* pcell = this->GetParentCell();
    if (pcell)
    {
#if OBLIVION_VERSION < OBLIVION_1_1_425 || defined(XENON)
        // 1.0 does not null-check the havok world.
        if (!(pcell->GetInterior() ? (bhkWorld*)pcell->ExtraData.GetBHKWorld() : (bhkWorld*)TESObjectCELL::spExteriorWorld)->PickObject(positionFinder))
            return false;
#else
        if (!(pcell->GetInterior() ? (bhkWorld*)pcell->ExtraData.GetBHKWorld() : (bhkWorld*)TESObjectCELL::spExteriorWorld)
            || !(pcell->GetInterior() ? (bhkWorld*)pcell->ExtraData.GetBHKWorld() : (bhkWorld*)TESObjectCELL::spExteriorWorld)->PickObject(positionFinder))
            return false;
#endif
    }
    positionFinder.CalcHitPoint(kHit);
    TESWaterForm* pWater;
    if (pcell && (pWater = pcell->GetWaterType()) && pWater->GetDangerous() && this->IsPointDeepUnderwater(kHit, pcell, 0.01f))
        return false;
    bhkCharacterController* pcon = this->GetCharController();
    if (pcon)
        return pcon->CheckGoodPos(kHit, 1, 1, 1);
    return true;
}

// GLOBAL PC1.2.1 0x00B37580 XB1.2.1 ? PC1.2 0x00B37580 PC1.1 0x00AF6D88 PC1.0 0x00ADDEF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fActorSwimBreathMult;
// GLOBAL PC1.2.1 0x00B37578 XB1.2.1 ? PC1.2 0x00B37578 PC1.1 0x00AF7074 PC1.0 0x00ADDCA0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fActorSwimBreathBase;
// Drowning damage.
// GLOBAL PC1.2.1 0x00B37588 XB1.2.1 ? PC1.2 0x00B37588 PC1.1 0x00AF6894 PC1.0 0x00ADDEC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fActorSwimBreathDamage;
// Whether the breath timer has not run past the maximum breath.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E01B0 XB1.2.1 ? PC1.2 0x005DFFA0 PC1.1 0x005D1C10 PC1.0 0x005D1DA0 XB1.0 ?.
bool Actor::CheckBreathTimer()
{
    bool bretval = true;
#ifdef VIBLIVION_OBSE
    float ffullbreathtime = OBSEHooks::MaxSwimBreath(this, GamePlayFormulas::SwimBreathTime(GetActorValue(ActorValue::ENDURANCE)));
#else
    float ffullbreathtime = GamePlayFormulas::SwimBreathTime(GetActorValue(ActorValue::ENDURANCE));
#endif
    if (pCurrentProcess && pCurrentProcess->GetBreathTimer() < ffullbreathtime)
        bretval = false;
    return bretval;
}

// INIT PC1.2.1 0x009FD330 XB1.2.1 ? PC1.2 0x009FD050 PC1.1 0x009CF3C0 PC1.0 0x009BF610 XB1.0 ?.
// DEST PC1.2.1 0x00A254B0 XB1.2.1 ? PC1.2 0x00A251D0 PC1.1 0x009F9D10 PC1.0 0x009E8690 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14974 XB1.2.1 ? PC1.2 0x00B14974 PC1.1 0x00AFD438 PC1.0 0x00AE3E38 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> ini_bActorLookWithHavok_General("bActorLookWithHavok:General", false);

// INIT PC1.2.1 0x009FD300 XB1.2.1 ? PC1.2 0x009FD020 PC1.1 0x009CF3A0 PC1.0 0x009BF5F0 XB1.0 ?.
// DEST PC1.2.1 0x00A254A0 XB1.2.1 ? PC1.2 0x00A251C0 PC1.1 0x009F9D00 PC1.0 0x009E8680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B7C8 XB1.2.1 ? PC1.2 0x00B3B7C8 PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fActorLookForce("fActorLookForce", 5e+02f);

// Actor code is its first reader.
#ifdef XENON
// Xbox: the three flag bytes are separate thread-locals (+0x38/+0x39/+0x3a after the Havok TLS; see TESDataHandler.h).
// Xbox-only thread-local. Name src: inferred
__declspec(thread) UInt8 g_tlsbAllowChanges;
// Xbox-only thread-local. Name src: inferred
__declspec(thread) UInt8 g_tlsbSaveLoad;
// Xbox-only thread-local. Name src: inferred
__declspec(thread) UInt8 g_tlsbLoadingTempData;
#else
// PC: consecutive bytes after BaseExtraList's thread-locals; the TLS template starts AllowChanges at 1.
// GLOBAL PC1.2.1 0x00BAC184 XB1.2.1 ? PC1.2 0x00BAC184 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
__declspec(thread) UInt8 g_tlsbSaveLoad;
// GLOBAL PC1.2.1 0x00BAC185 XB1.2.1 ? PC1.2 0x00BAC185 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
__declspec(thread) UInt8 g_tlsbAllowChanges = 1;
// GLOBAL PC1.2.1 0x00BAC186 XB1.2.1 ? PC1.2 0x00BAC186 PC1.1 0x00B70184 PC1.0 0x00B56184 XB1.0 ?. Name src: inferred
__declspec(thread) UInt8 g_tlsbLoadingTempData;
#endif


// Whether the merchant accepts the barter offer of an actor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E10F0 XB1.2.1 0x8238D3B0 PC1.2 0x005E0EE0 PC1.1 0x005D5040 PC1.0 0x005D5190 XB1.0 ?.
bool Actor::WillBuyObject(Actor* apActor)
{
    float fmercskil = GamePlayFormulas::GetLuckModifiedSkill(GetActorValue((ActorValue::Index)ActorValue::MERCANTILE), GetActorValue(ActorValue::LUCK));
    float ftargetmercskill = GamePlayFormulas::GetLuckModifiedSkill(apActor->GetActorValue((ActorValue::Index)ActorValue::MERCANTILE), apActor->GetActorValue(ActorValue::LUCK));
    SInt32 idisp = GetDisposition(apActor);
    float afhaggle = (float)pPlayer->ibuypercent;
    return GamePlayFormulas::GetBarterOfferChance((SInt32)fmercskil, (SInt32)ftargetmercskill, idisp, afhaggle);
}

// INIT PC1.2.1 0x009FD180 XB1.2.1 ? PC1.2 0x009FCEA0 PC1.1 0x009CF1C0 PC1.0 0x009BF410 XB1.0 ?.
// DEST PC1.2.1 0x00A253E0 XB1.2.1 ? PC1.2 0x00A25100 PC1.1 0x009F9CC0 PC1.0 0x009E8640 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B148F4 XB1.2.1 ? PC1.2 0x00B148F4 PC1.1 0x00AFD324 PC1.0 0x00AE3D24 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisableHeadTracking("bDisableHeadTracking:General", false);

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float HighProcess::GetVoiceTimer()
{
    return fVoiceTimer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HitCaster* PlayerCharacter::GetHitCaster()
{
    return pHitCaster;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Actor* SummonCreatureEffect::GetSummonedCreature()
{
    return pSummonedCreature;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESLevItem* TESActorBaseData::GetDeathItem()
{
    return pDeathItem;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float TESCreature::GetFootWeight()
{
    return this->fFootWeight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkCharacterController::QHitDamage()
{
    return GetFlag(HITDAMAGE);
}
