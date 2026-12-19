// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/MiddleHighProcess.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorld.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSFurnitureMarker.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include <hkmath/hkMath.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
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
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/Procedure.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/ParalysisEffect.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RagDollData.h"
#include "TESShared/Renderer.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESWorldSpace.h"
#include <xmmintrin.h>
#include "BSHavok/bhkConvert.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <new>
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include "TESShared/BSSimpleList.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00B36A50 XB1.2.1 0x82A71A1C PC1.2 0x00B36A50 PC1.1 0x00AF5F54 PC1.0 0x00ADCCB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeAlarmRecDistance;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629350 XB1.2.1 0x823E4918 PC1.2 0x00629140 PC1.1 0x0061B9D0 PC1.0 0x0061BC50 XB1.0 ?.
BSSimpleList<ActiveEffect*>* MiddleHighProcess::GetActiveEffectList()
{
    return (BSSimpleList<ActiveEffect*>*)pActiveEffectList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629360 XB1.2.1 0x823E4910 PC1.2 0x00629150 PC1.1 0x0061B9E0 PC1.0 0x0061BC60 XB1.0 ?.
MagicItem* MiddleHighProcess::GetCurrentSpell()
{
    return (MagicItem*)pCurrentSpell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629380 XB1.2.1 0x823E4900 PC1.2 0x00629170 PC1.1 0x0061BA00 PC1.0 0x0061BC80 XB1.0 ?.
MagicTarget* MiddleHighProcess::GetDesiredTarget()
{
    return pDesiredTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629390 XB1.2.1 0x823E48F8 PC1.2 0x00629180 PC1.1 0x0061BA10 PC1.0 0x0061BC90 XB1.0 ?.
void MiddleHighProcess::SetDesiredTarget(MagicTarget* apDesiredTarget)
{
    pDesiredTarget = apDesiredTarget;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006293A0 XB1.2.1 0x823E48F0 PC1.2 0x00629190 PC1.1 0x0061BA20 PC1.0 0x0061BCA0 XB1.0 ?.
bool MiddleHighProcess::GetShouldCheckMagicNode()
{
    return bCheckMagicNode;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006293D0 XB1.2.1 0x823E4AE0 PC1.2 0x006291C0 PC1.1 0x0061BA50 PC1.0 0x0061BCD0 XB1.0 ?.
bool MiddleHighProcess::IsCurrentWeaponStaff()
{
    return bWeaponStaff;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629400 XB1.2.1 0x823E4A90 PC1.2 0x006291F0 PC1.1 0x0061BA80 PC1.0 0x0061BD00 XB1.0 ?.
TESPackage* MiddleHighProcess::GetRunOncePackage()
{
    return pRunOncePackage;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064AD10 XB1.2.1 0x823F1650 PC1.2 0x0064A980 PC1.1 0x00637280 PC1.0 0x006374F0 XB1.0 ?.
bool MiddleHighProcess::GetWantWeaponDrawn()
{
    return bWantWeaponDrawn;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AD20 XB1.2.1 0x823F1658 PC1.2 0x0064A990 PC1.1 0x00637290 PC1.0 0x00637500 XB1.0 ?.
void MiddleHighProcess::SetWantWeaponDrawn(bool abWantDrawn)
{
    bWantWeaponDrawn = abWantDrawn;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629520 XB1.2.1 0x823E4B60 PC1.2 0x00629300 PC1.1 0x0061BB80 PC1.0 0x0061BE20 XB1.0 ?.
bool MiddleHighProcess::GetDoneOnce()
{
    return bDoneOnce;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064B0A0 XB1.2.1 0x823FD738 PC1.2 0x0064AD10 PC1.1 0x00638FE0 PC1.0 0x006391E0 XB1.0 ?.
FurnitureMark* MiddleHighProcess::GetFurnitureMarker()
{
    return &FurnitureMarker;
}

// FUNCTION PC1.2.1 0x0064B400 XB1.2.1 0x823F0CF8 PC1.2 0x0064B070 PC1.1 0x00639DA0 PC1.0 0x00639FA0 XB1.0 ?.
MiddleHighProcess::MiddleHighProcess()
{
    pCurrentSpell = 0;
    pDesiredTarget = 0;
    pWeapon = 0;
    pTorch = 0;
    pAmmo = 0;
    pShield = 0;
    pWeaponBone = 0;
    pTorchBone = 0;
    pShieldBone = 0;
    pSheathedWeaponBone = 0;
    pQuiverBone = 0;
    pArrowBone = 0;
    bWeaponBow = 0;
    bWeaponStaff = 0;
    iSoul = -1;
    pCommandingActor = 0;
    pLastBoundWeapon = 0;
    fWeaponValue = -1.0f;
    pActiveEffectList = new BSSimpleList<ActiveEffect*>;
    pPathSystem = 0;
    pRunOncePackage = 0;
    iRunOnceProcedureIndex = 0;
    pAnimation = 0;
    bWantWeaponDrawn = 0;
    bWeaponDrawn = 0;
    cKnockState = 0;
    iNumberItemsActivate = 0;
    cSitSleepState = 0;
    pCurrentFurniture = 0;
    cCurrentFurnitureIndex = 0x7F;
    (&FurnitureMarker)->SetHeading(0.0f);
    FurnitureMarker.cNumber = 0;
    FurnitureMarker.SetPosition(NiPoint3::ZERO);
    fPursueTimer = 0.0f;
    bBeenAttacked = 0;
    pLightingProperty = 0;
    fTorchEvalTimer = 0.0f;
    eUseItem = POTYPE_NONE;
    fEquippedWeight = 0.0f;
    pCurrentPackageSpell = 0;
    bCheckMagicNode = 0;
    fAlphaMult = 1.0f;
    pCurrentWeaponEffect = 0;
    fScriptRefractPower = 0.0f;
    m_pFaceAnimationData = 0;
    uiFlareFlags = 0;
    bRefreshFlareFlags = false;
    fEssentialDownTimer = 0.0f;
    bDoneOnce = 1;
    bPickPocketed = 0;
    bDoneClothesChange = 0;
    bRefreshMagicShaderEffects = false;
    pBSBound = 0;
    bDetectLifeDetected = 0;
    bSummonedCreature = false;
    bUpdate3dModel = 0;
    bForceNextUpdate = false;
    pAttachedArrowList = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064AD30 XB1.2.1 0x823F1660 PC1.2 0x0064A9A0 PC1.1 0x006372A0 PC1.0 0x00637510 XB1.0 ?.
bool MiddleHighProcess::GetWeaponDrawn()
{
    return bWeaponDrawn;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AD40 XB1.2.1 0x823F1668 PC1.2 0x0064A9B0 PC1.1 0x006372B0 PC1.0 0x00637520 XB1.0 ?.
void MiddleHighProcess::SetWeaponDrawn(bool abDrawn)
{
    bWeaponDrawn = abDrawn;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064ADA0 XB1.2.1 ? PC1.2 0x0064AA10 PC1.1 0x00637310 PC1.0 0x00637580 XB1.0 ?.
bool MiddleHighProcess::DidPathingFail()
{
    bool result = false;
    if (pPathSystem)
        result = pPathSystem->GetPathingFailed();
    return result;
}

// Procedure index of the current package.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064B020 XB1.2.1 0x823FB8B0 PC1.2 0x0064AC90 PC1.1 0x00638910 PC1.0 0x00638B80 XB1.0 ?.
SInt32 MiddleHighProcess::GetProcedureIndexPackingRunning()
{
    if (pRunOncePackage)
        return iRunOnceProcedureIndex;
    return iCurrentProcedureIndex;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B050 XB1.2.1 0x823FBAA8 PC1.2 0x0064ACC0 PC1.1 0x00638A60 PC1.0 0x00638CD0 XB1.0 ?.
void MiddleHighProcess::SetCurrentMovementComplete(bool abValue)
{
    bCompleteMovement = abValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B110 XB1.2.1 0x823FFBC0 PC1.2 0x0064AD80 PC1.1 0x00639720 PC1.0 0x00639920 XB1.0 ?.
NiNode* MiddleHighProcess::GetWeaponBone(BipedAnim* apBiped)
{
    if (!apBiped)
        return bWeaponBow ? pTorchBone : pWeaponBone;
    return ((BipedAnim*)apBiped)->GetParentBone(BIPED_BONE_WEAPON);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B150 XB1.2.1 0x823FFBF0 PC1.2 0x0064ADC0 PC1.1 0x00639760 PC1.0 0x00639960 XB1.0 ?.
NiNode* MiddleHighProcess::GetTorchBone(BipedAnim* apBiped)
{
    if (!apBiped)
        return pTorchBone;
    return ((BipedAnim*)apBiped)->GetParentBone(BIPED_BONE_TORCH);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B1B0 XB1.2.1 0x823FFC38 PC1.2 0x0064AE20 PC1.1 0x006397C0 PC1.0 0x006399C0 XB1.0 ?.
NiNode* MiddleHighProcess::GetShieldBone(BipedAnim* apBiped)
{
    if (!apBiped)
        return pShieldBone;
    return ((BipedAnim*)apBiped)->GetParentBone(BIPED_BONE_SHIELD);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B1D0 XB1.2.1 0x823FFCA0 PC1.2 0x0064AE40 PC1.1 0x00639830 PC1.0 0x00639A30 XB1.0 ?.
NiNode* MiddleHighProcess::GetQuiverBone(BipedAnim* apBiped)
{
    if (!apBiped)
        return pQuiverBone;
    return ((BipedAnim*)apBiped)->GetParentBone(BIPED_BONE_QUIVER);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064B220 XB1.2.1 0x823FFCE0 PC1.2 0x0064AE90 PC1.1 0x00639880 PC1.0 0x00639A80 XB1.0 ?.
bool MiddleHighProcess::HasBeenAttacked()
{
    return bBeenAttacked;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B230 XB1.2.1 0x823FFCE8 PC1.2 0x0064AEA0 PC1.1 0x00639890 PC1.0 0x00639A90 XB1.0 ?.
void MiddleHighProcess::SetBeenAttacked(bool abFlag)
{
    bBeenAttacked = abFlag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00634A20 XB1.2.1 0x823E47E0 PC1.2 0x006348E0 PC1.1 0x0061C150 PC1.0 0x0061C3E0 XB1.0 ?.
BSShaderPPLightingProperty* MiddleHighProcess::GetLightingShaderProperty()
{
    return (BSShaderPPLightingProperty*)(NiProperty*)pLightingProperty;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B240 XB1.2.1 0x82402B18 PC1.2 0x0064AEB0 PC1.1 0x00639BA0 PC1.0 0x00639DA0 XB1.0 ?.
ItemChange* MiddleHighProcess::GetCurrentWeapon(bool bworn)
{
    if (!bworn)
        return pWeapon;
    else
    {
        if (pWeapon && pWeapon->GetWorn(0))
            return pWeapon;
        return 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B270 XB1.2.1 0x82402B80 PC1.2 0x0064AEE0 PC1.1 0x00639BD0 PC1.0 0x00639DD0 XB1.0 ?.
ItemChange* MiddleHighProcess::GetCurrentTorch(bool bworn)
{
    if (!bworn)
        return pTorch;
    else
    {
        if (pTorch && pTorch->GetWorn(0))
            return pTorch;
        return 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B2A0 XB1.2.1 0x82402BE8 PC1.2 0x0064AF10 PC1.1 0x00639C00 PC1.0 0x00639E00 XB1.0 ?.
ItemChange* MiddleHighProcess::GetCurrentAmmo(bool bworn)
{
    if (!bworn)
        return pAmmo;
    else
    {
        if (pAmmo && pAmmo->GetWorn(0))
            return pAmmo;
        return 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B2D0 XB1.2.1 0x82402C50 PC1.2 0x0064AF40 PC1.1 0x00639C30 PC1.0 0x00639E30 XB1.0 ?.
ItemChange* MiddleHighProcess::GetCurrentShield(bool bworn)
{
    if (!bworn)
        return pShield;
    else
    {
        if (pShield && pShield->GetWorn(0))
            return pShield;
        return 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00651ED0 XB1.2.1 0x82403B88 PC1.2 0x00651A00 PC1.1 0x006421C0 PC1.0 0x00642400 XB1.0 ?.
void MiddleHighProcess::RemoveAttachedArrow(ArrowProjectile* apArrow)
{
    if (apArrow && pAttachedArrowList)
        this->pAttachedArrowList->Remove(apArrow);
}

// GLOBAL PC1.2.1 0x00B3BA98 XB1.2.1 0x82AF1614 PC1.2 0x00B3BA98 PC1.1 0x00AFDCC8 PC1.0 0x00AE45C8 XB1.0 ?. Name src: OR PDB
NiNode* p1stPersonArrowBone;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629500 XB1.2.1 0x823E4770 PC1.2 0x006292E0 PC1.1 0x0061BB60 PC1.0 0x0061BE00 XB1.0 ?.
float MiddleHighProcess::GetScriptRefractionPower()
{
    return fScriptRefractPower;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629640 XB1.2.1 0x823E4800 PC1.2 0x00629420 PC1.1 0x0061BCA0 PC1.0 0x0061BF40 XB1.0 ?.
UInt32 MiddleHighProcess::GetCurrentFurnitureIndex()
{
    return cCurrentFurnitureIndex;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629600 XB1.2.1 0x823E46D8 PC1.2 0x006293E0 PC1.1 0x0061BC60 PC1.0 0x0061BF00 XB1.0 ?.
BSSimpleList<ArrowProjectile*>* MiddleHighProcess::GetAttachedArrowList()
{
    return pAttachedArrowList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AD50 XB1.2.1 0x823F1670 PC1.2 0x0064A9C0 PC1.1 0x006372C0 PC1.0 0x00637530 XB1.0 ?.
void MiddleHighProcess::SetFurniture(TESObjectREFR* pref, UInt8 aiindex, FurnitureMark* apMarker)
{
    pCurrentFurniture = (TESObjectREFR*)pref;
    cCurrentFurnitureIndex = (UInt8)aiindex;
    FurnitureMarker.SetNumber(apMarker->QNumber());
    FurnitureMarker.SetPosition(apMarker->QPosition());
    FurnitureMarker.sHeading = apMarker->sHeading;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629420 XB1.2.1 0x823E4AF8 PC1.2 0x00629200 PC1.1 0x0061BA90 PC1.0 0x0061BD10 XB1.0 ?.
ObjectstoAquire* MiddleHighProcess::GetSavedAquireObject()
{
    return pSavedAquireObject;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629430 XB1.2.1 0x823E4AF0 PC1.2 0x00629210 PC1.1 F0x0076DF50 PC1.0 F0x0061BD20 XB1.0 ?.
void MiddleHighProcess::SetSavedAquireObject(ObjectstoAquire* apobject)
{
    pSavedAquireObject = apobject;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006294C0 XB1.2.1 0x823E4790 PC1.2 0x006292A0 PC1.1 0x0061BB20 PC1.0 0x0061BDC0 XB1.0 ?.
bool MiddleHighProcess::GetShouldRefreshMagicShadersEffects()
{
    return bRefreshMagicShaderEffects;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AE20 XB1.2.1 0x823F6ED8 PC1.2 0x0064AA30 PC1.1 0x00617AF0 PC1.0 0x00617C20 XB1.0 ?.
void MiddleHighProcess::ProcessNotify(Actor* apActor)
{
    if (!pTarget)
        SetTargetForPackage(apActor);
    AddToProcedureIndexRunning(apActor, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AE70 XB1.2.1 0x823F9520 PC1.2 0x0064AAE0 PC1.1 0x00637FA0 PC1.0 0x00638210 XB1.0 ?.
void MiddleHighProcess::TransferDisease(MagicCaster* apCaster, SpellItem* apSpell, MagicTarget* apDesiredTarget, bool abLoadCast)
{
    apCaster->MagicCaster::TransferDisease(apSpell, apDesiredTarget, abLoadCast);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AE90 XB1.2.1 0x823FB610 PC1.2 0x0064AB00 PC1.1 0x00638730 PC1.0 0x006389A0 XB1.0 ?.
bool MiddleHighProcess::SetCurrentTorch(ItemChange* aplight)
{
    if (pTorch)
        delete pTorch;
    pTorch = aplight;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AED0 XB1.2.1 0x823FB660 PC1.2 0x0064AB40 PC1.1 0x00638770 PC1.0 0x006389E0 XB1.0 ?.
bool MiddleHighProcess::SetCurrentAmmo(ItemChange* apammo)
{
    if (pAmmo)
        delete pAmmo;
    pAmmo = apammo;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AF10 XB1.2.1 0x823FB6B0 PC1.2 0x0064AB80 PC1.1 0x006387B0 PC1.0 0x00638A20 XB1.0 ?.
bool MiddleHighProcess::SetCurrentShield(ItemChange* apshield)
{
    if (pShield)
        delete pShield;
    pShield = apshield;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064F650 XB1.2.1 0x823FB748 PC1.2 0x0064F1E0 PC1.1 0x00638830 PC1.0 0x00638AA0 XB1.0 ?.
void MiddleHighProcess::ResetTarget()
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (pPack && pPack->GetPackageTarget() && pPack->GetPackageTarget()->GetTargReference())
    {
        TESObjectREFR* pref = pPack->GetPackageTarget()->GetTargReference();
        if (!pref->GetDelete() && pTarget && pref != pTarget)
            pTarget = pref;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064B040 XB1.2.1 0x823FB9E8 PC1.2 0x0064ACB0 PC1.1 0x006389F0 PC1.0 0x00638C60 XB1.0 ?.
TESPackage* MiddleHighProcess::GetPackageThatIsRunning()
{
    if (pRunOncePackage)
        return this->pRunOncePackage;
    return pCurrentPackage;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064B080 XB1.2.1 0x823FC798 PC1.2 0x0064ACF0 PC1.1 0x00638FC0 PC1.0 0x006391C0 XB1.0 ?.
KNOCK_STATE_ENUM MiddleHighProcess::GetKnockState()
{
    return (KNOCK_STATE_ENUM)((SInt8)cKnockState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064B090 XB1.2.1 0x823FD430 PC1.2 0x0064AD00 PC1.1 0x00638FD0 PC1.0 0x006391D0 XB1.0 ?.
SIT_SLEEP_STATE MiddleHighProcess::GetSitSleepState()
{
    return (SIT_SLEEP_STATE)cSitSleepState;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006293E0 XB1.2.1 0x823E4970 PC1.2 0x006291D0 PC1.1 0x0061BA60 PC1.0 0x0061BCE0 XB1.0 ?.
bool MiddleHighProcess::IsRunningRunOnce()
{
    return pRunOncePackage ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B170 XB1.2.1 0x823FFC08 PC1.2 0x0064ADE0 PC1.1 0x00639780 PC1.0 0x00639980 XB1.0 ?.
NiNode* MiddleHighProcess::GetRightWeaponBone(BipedAnim* apBiped)
{
    if (!apBiped)
        return pWeaponBone;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B190 XB1.2.1 0x823FFC20 PC1.2 0x0064AE00 PC1.1 0x006397A0 PC1.0 0x006399A0 XB1.0 ?.
NiNode* MiddleHighProcess::GetLeftWeaponBone(BipedAnim* apBiped)
{
    if (!apBiped)
        return pTorchBone;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B1F0 XB1.2.1 0x823FFCB8 PC1.2 0x0064AE60 PC1.1 0x00639850 PC1.0 0x00639A50 XB1.0 ?.
NiNode* MiddleHighProcess::GetArrowBone(BipedAnim* apBiped)
{
    if (apBiped == pPlayer->GetBiped(true))
        return p1stPersonArrowBone;
    return pArrowBone;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B350 XB1.2.1 0x824038C8 PC1.2 0x0064AFC0 PC1.1 0x00639CB0 PC1.0 0x00639EB0 XB1.0 ?.
BSFaceGenAnimationData* MiddleHighProcess::GetFaceAnimationData(Actor* apActor)
{
    if (!apActor->Get3D())
    {
        m_pFaceAnimationData = 0;
        return 0;
    }
    if (!m_pFaceAnimationData)
        m_pFaceAnimationData = apActor->TESObjectREFR::GetFaceAnimationData(0);
    return m_pFaceAnimationData;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006349C0 XB1.2.1 0x823E4B08 PC1.2 0x00634880 PC1.1 - PC1.0 - XB1.0 -.
void MiddleHighProcess::RemoveActorFromDeadList(Actor* apActor)
{
    DeadDetectList.Remove(apActor);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AE50 XB1.2.1 0x823F9510 PC1.2 0x0064AAC0 PC1.1 0x00637F80 PC1.0 0x006381F0 XB1.0 ?.
void MiddleHighProcess::CastAbility(MagicCaster* apCaster, SpellItem* apSpell, bool abLoadCast)
{
    apCaster->MagicCaster::CastAbility(apSpell, abLoadCast);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AF50 XB1.2.1 0x823FB700 PC1.2 0x0064ABC0 PC1.1 0x006387F0 PC1.0 0x00638A60 XB1.0 ?.
void MiddleHighProcess::SetTarget(TESObjectREFR* apRef)
{
    pTarget = apRef;
    if (apRef)
        apRef->SetTargeted(true);
    if (!pTarget && !bCompleteMovement)
        EndMoveMessage((Actor*)apRef);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064F760 XB1.2.1 0x823FBA00 PC1.2 0x0064F2F0 PC1.1 0x00638A00 PC1.0 0x00638C70 XB1.0 ?.
void MiddleHighProcess::SetProcedureIndexRunning(SInt32 ainumb)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (pRunOncePackage)
        iRunOnceProcedureIndex = ainumb;
    else
        iCurrentProcedureIndex = ainumb;
    if (pPack)
    {
        PACKAGE_PROCEDURE_TYPE idx = pPack->ePROCEDURE_TYPE;
        SInt32 irange = Procedure::GetProcedureCount(idx);
        if ((SInt32)GetProcedureIndexPackingRunning() >= irange)
            SetProcedureIndexRunning(irange - 1);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064F7D0 XB1.2.1 0x823FBAB0 PC1.2 0x0064F3C0 PC1.1 0x00638A70 PC1.0 0x00638D30 XB1.0 ?.
void MiddleHighProcess::CreatePathSystem()
{
    if (!pPathSystem)
    {
        pPathSystem = new PathMiddleHigh;
        pPathSystem->bTempPath = false;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064B0B0 XB1.2.1 0x823FD740 PC1.2 0x0064AD20 PC1.1 0x00638FF0 PC1.0 0x006391F0 XB1.0 ?.
bool MiddleHighProcess::LoadDynamicIdle(Actor* apActor)
{
    Animation* panim = apActor->GetAnimation();
    TESIdleForm* pidle = pIdleManager->GetIdleToPlay(apActor, pCurrentFurniture);
    if (pidle && panim)
    {
        panim->SpecialIdleReplace(pidle, apActor, pidle->GetIdleAnimGroupSection());
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006348E0 XB1.2.1 0x823E4A58 PC1.2 0x006347A0 PC1.1 0x0061C050 PC1.0 0x0061C2E0 XB1.0 ?.
NiPointer<bhkCharacterController> MiddleHighProcess::GetCharController()
{
    return spCharController;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B300 XB1.2.1 0x82402CB8 PC1.2 0x0064AF70 PC1.1 0x00639C60 PC1.0 0x00639E60 XB1.0 ?.
SInt32 MiddleHighProcess::GetCreatureSoul(Creature* apCreature)
{
    if (iSoul == -1)
    {
        TESCreature* pcreatureObject = (TESCreature*)apCreature->GetActorBase(false);
        iSoul = pcreatureObject->GetSoul();
    }
    return iSoul;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B340 XB1.2.1 0x82402D08 PC1.2 0x0064AFB0 PC1.1 0x00639CA0 PC1.0 0x00639EA0 XB1.0 ?.
void MiddleHighProcess::SetCreatureSoul(SInt32 aiSoul)
{
    iSoul = (SInt16)aiSoul;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00651E70 XB1.2.1 0x82403A90 PC1.2 0x006519A0 PC1.1 0x00642160 PC1.0 0x006423A0 XB1.0 ?.
void MiddleHighProcess::AddAttachedArrow(ArrowProjectile* apArrow)
{
    if (!apArrow)
        return;
    if (!pAttachedArrowList)
        this->pAttachedArrowList = new BSSimpleList<ArrowProjectile*>();
    if (!pAttachedArrowList->IsInList(apArrow))
        pAttachedArrowList->AddHead(apArrow);
}

// GLOBAL PC1.2.1 0x00B368E8 XB1.2.1 0x82A718B4 PC1.2 0x00B368E8 PC1.1 0x00AF5E48 PC1.0 0x00ADCC18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00650BA0 XB1.2.1 0x82400640 PC1.2 0x006506D0 PC1.1 0x0063FE50 PC1.0 0x00640090 XB1.0 ?.
void MiddleHighProcess::SetLocationForPackage(Actor* apActor)
{
    if (!pCurrentPackage->GetPackageLocation())
        return;
    PackageLocation* pLoc = pCurrentPackage->GetPackageLocation();
    if (!pLoc->GetLocType())
    {
        pGenericLocation = (TESObjectREFR*)pLoc->GetLocReference();
        return;
    }
    if (!pLoc->IsLocationGeneric())
        return;
    BSSimpleList<TESObjectREFR*>* plist = &GenericLocationsList;
    if (plist->IsEmpty())
    {
        TESObjectCELL* pCell = apActor->GetParentCell();
        NiPoint3 pointB = apActor->GetLocationOnReference();
        SInt32 etype = pLoc->GetLocType();
        if (etype == 4)
        {
            pObjectForLocation = (TESBoundObject*)pLoc->GetLocObject();
            eFormType = POTYPE_NONE;
        }
        else if (etype == 5)
        {
            pObjectForLocation = 0;
            eFormType = pLoc->GetLocObjectType();
        }
        pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, fAIAcquireObjectDistance.uValue.f, apActor->GetLocationOnReference(), fAIAcquireObjectDistance.uValue.f, EvaluateGenericLocation, (intptr_t)apActor);
        eFormType = POTYPE_NONE;
        pObjectForLocation = 0;
        while ((&TempLocList) && (&TempLocList)->GetItem())
        {
            plist->AddHead((&TempLocList)->m_item);
            (&TempLocList)->RemoveHead();
        }
        (&TempLocList)->RemoveAll();
    }
    if (!plist->IsEmpty())
    {
        pGenericLocation = (TESObjectREFR*)plist->m_item;
        plist->RemoveHead();
    }
    else
        AddToProcedureIndexRunning(apActor, 1);
}

// GLOBAL PC1.2.1 0x00B36C68 XB1.2.1 ? PC1.2 0x00B36C68 PC1.1 0x00AF5A58 PC1.0 0x00ADCBD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatRoundAmount;

// GLOBAL PC1.2.1 0x00B3BA84 XB1.2.1 ? PC1.2 0x00B3BA84 PC1.1 0x00AFDCB4 PC1.0 0x00AE45B4 XB1.0 ?. Name src: OR PDB
static NiNode* p1stPersonWeaponBone;
// GLOBAL PC1.2.1 0x00B3BA88 XB1.2.1 ? PC1.2 0x00B3BA88 PC1.1 0x00000014 PC1.0 0x00000014 XB1.0 ?. Name src: OR PDB
static NiNode* p1stPersonTorchBone;
// GLOBAL PC1.2.1 0x00B3BA8C XB1.2.1 ? PC1.2 0x00B3BA8C PC1.1 0x00AFDCBC PC1.0 0x00AE45BC XB1.0 ?. Name src: OR PDB
static NiNode* p1stPersonShieldBone;
// GLOBAL PC1.2.1 0x00B3BA90 XB1.2.1 ? PC1.2 0x00B3BA90 PC1.1 0x00AFDCC0 PC1.0 0x00AE45C0 XB1.0 ?. Name src: OR PDB
static NiNode* p1stPersonSheathedWeaponBone;
// GLOBAL PC1.2.1 0x00B3BA94 XB1.2.1 ? PC1.2 0x00B3BA94 PC1.1 0x00AFDCC4 PC1.0 0x00AE45C4 XB1.0 ?. Name src: OR PDB
static NiNode* p1stPersonQuiverBone;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00652A00 XB1.2.1 0x823F38D8 PC1.2 0x00652530 PC1.1 0x0063B960 PC1.0 0x0063BB70 XB1.0 ?.
void MiddleHighProcess::ProcessAccompanyOneHour(Actor* apActor)
{
    ProcessFollowOneHour(apActor, 3600.0f, 1);
}

// Picks the furniture or object to use, preferring an owned one.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006578B0 XB1.2.1 0x823F38E8 PC1.2 0x006573E0 PC1.1 0x00643B70 PC1.0 0x00643DB0 XB1.0 ?.
void MiddleHighProcess::ProcessSleep(Actor* apActor)
{
    if (apActor->IsNpc() && !GetSitSleepState() && !pCurrentFurniture && RefListChairBed.IsEmpty())
        MiddleHighProcess::FindBedChairs(apActor, 0);
    if (GetSitSleepState() != SIT_SLEEP_IS_SLEEPING && apActor->IsNpc())
    {
        if (!this->pCurrentFurniture)
        {
            BSSimpleList<TESObjectREFR*>* plist = &RefListChairBed;
            if (this->RefListChairBed.ItemsInList())
            {
                TESObjectREFR* ref = (TESObjectREFR*)plist->m_item;
                this->pCurrentFurniture = (TESObjectREFR*)ref;
                if (ref->GetOwner())
                    plist->Remove((TESObjectREFR*)this->pCurrentFurniture);
                else
                {
                    SInt32 count = plist->CountItems();
                    SInt32 index = Random() % count;
                    if (index >= count)
                        index = count;
                    BSSimpleList<TESObjectREFR*>* node = plist;
                    if (index > 0)
                    {
                        do
                            node = node->m_pkNext;
                        while (--index);
                    }
                    this->pCurrentFurniture = (TESObjectREFR*)node->m_item;
                }
            }
        }
        SetTarget((TESObjectREFR*)this->pCurrentFurniture);
        if (this->pCurrentFurniture)
            ProcessActivate(apActor, false);
        if (pPathSystem && pPathSystem->GetPathingFailed())
        {
            this->pCurrentFurniture = 0;
            (&FurnitureMarker)->SetHeading(0.0f);
            FurnitureMarker.cNumber = 0;
            FurnitureMarker.SetPosition(NiPoint3::ZERO);
        }
    }
    if ((apActor->IsNpc() && GetSitSleepState() == SIT_SLEEP_IS_SLEEPING) || (!this->pCurrentFurniture && this->RefListChairBed.IsEmpty()))
    {
        SetCurrentActionComplete(1);
        this->RefListChairBed.RemoveAll();
    }
    SetupSpecialIdle(apActor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00657A80 XB1.2.1 0x823F3C30 PC1.2 0x006575B0 PC1.1 0x00643D30 PC1.0 0x00643F70 XB1.0 ?.
void MiddleHighProcess::ProcessEat(Actor* apActor)
{
    GetPackageThatIsRunning();
    ItemChange* pfood = apActor->GetBestFoodItem();
    if (GetCurrentActionComplete())
    {
        SetupSpecialIdle(apActor);
        return;
    }
    if (apActor->IsNpc() && !GetSitSleepState() && !pCurrentFurniture && RefListChairBed.IsEmpty())
        MiddleHighProcess::FindBedChairs(apActor, 1);
    if (apActor->IsNpc() && GetSitSleepState() != SIT_SLEEP_IS_SITTING)
    {
        if (!this->pCurrentFurniture)
        {
            BSSimpleList<TESObjectREFR*>* plist = &RefListChairBed;
            if (plist->CountItems())
            {
                TESObjectREFR* ref = (TESObjectREFR*)plist->m_item;
                this->pCurrentFurniture = (TESObjectREFR*)ref;
                if (ref->GetOwner())
                    plist->Remove((TESObjectREFR*)this->pCurrentFurniture);
                else
                {
                    SInt32 count = plist->CountItems();
                    SInt32 index = Random() % count;
                    if (index >= count)
                        index = count;
                    BSSimpleList<TESObjectREFR*>* node = plist;
                    if (index > 0)
                    {
                        do
                            node = node->m_pkNext;
                        while (--index);
                    }
                    this->pCurrentFurniture = (TESObjectREFR*)node->m_item;
                    plist->Remove((TESObjectREFR*)this->pCurrentFurniture);
                }
            }
        }
        SetTarget((TESObjectREFR*)this->pCurrentFurniture);
        if (this->pCurrentFurniture)
            ProcessActivate(apActor, false);
        if (pPathSystem && pPathSystem->GetPathingFailed())
        {
            this->pCurrentFurniture = 0;
            (&FurnitureMarker)->SetHeading(0.0f);
            FurnitureMarker.cNumber = 0;
            FurnitureMarker.SetPosition(NiPoint3::ZERO);
        }
    }
    if ((apActor->IsNpc() && GetSitSleepState() == SIT_SLEEP_IS_SITTING) || (!this->pCurrentFurniture && this->RefListChairBed.IsEmpty()))
    {
        ExtraDataList* value = 0;
        if (pfood)
        {
            if (pfood->pExtraObjectList)
                value = pfood->pExtraObjectList->m_item;
            ExtraDataList* pextra = value;
            apActor->Eat(pfood->GetContainerObject(), pextra, 1);
        }
        SetCurrentActionComplete(1);
        this->RefListChairBed.RemoveAll();
    }
    SetupSpecialIdle(apActor);
    if (GetMoveMode() & 0x400)
        SetMoveMode(0x400, false);
}

// Runs a few rounds of combat with a nearby high process target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064F140 XB1.2.1 0x823FA9F8 PC1.2 0x0064ECD0 PC1.1 0x00638430 PC1.0 0x006386A0 XB1.0 ?.
void MiddleHighProcess::ProcessCombat(Actor* apActor)
{
    SInt32 inumber = (SInt32)fCombatRoundAmount.uValue.f;
    Actor* ptarget = dynamic_cast<Actor*>(pTarget);
    bool bflag = false;
    if (ptarget && !ptarget->GetDisabled())
    {
        if ((apActor->GetParentCell() && apActor->GetParentCell() == ptarget->GetParentCell())
            || apActor->GetDistanceFromReference(ptarget, false) < 300.0f)
        {
            if (ptarget->GetCurrentAIProcess() && ptarget->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
            {
                if (inumber)
                {
                    do
                    {
                        if (apActor->IsDead(0))
                            break;
                        apActor->PerformOneRoundofCombat();
                        ptarget = dynamic_cast<Actor*>(pTarget);
                        if (ptarget && !ptarget->IsDead(0) && ptarget->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
                        {
                            ptarget->PerformOneRoundofCombat();
                            bflag = true;
                        }
                    } while (--inumber);
                }
                if (bflag && ptarget)
                    ptarget->GetCurrentAIProcess()->ComputeLastTimeProcessed();
                return;
            }
        }
        ProcessFollow(apActor, 1, -1, 0);
    }
    else
        apActor->StopCombat(ptarget);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064F2D0 XB1.2.1 0x823FAC08 PC1.2 0x0064EE60 PC1.1 0x006385A0 PC1.0 0x00638810 XB1.0 ?.
bool MiddleHighProcess::ProcessCombatOneHour(Actor* apActor, float afTimeDelta)
{
    SInt32 inumber = (SInt32)(fCombatRoundAmount.uValue.f * 4.0f);
    if (!pTarget)
        SetTargetForPackage(apActor);
    Actor* ptarget = dynamic_cast<Actor*>(pTarget);
    if (pTarget && !pTarget->GetDisabled())
    {
        if (ptarget && apActor->GetDistanceFromReference(ptarget, false) < 250.0f && ptarget->GetCurrentAIProcess())
        {
            while (inumber)
            {
                if (apActor->IsDead(0))
                    break;
                apActor->PerformOneRoundofCombat();
                if (!ptarget->IsDead(0))
                    ptarget->PerformOneRoundofCombat();
                --inumber;
            }
        }
        else
            ProcessFollowOneHour(apActor, 3600.0f, 0);
        if (ptarget && !ptarget->IsDead(0))
            ptarget->GetCurrentAIProcess()->ComputeLastTimeProcessed();
    }
    else
    {
        apActor->StopCombat(ptarget);
        apActor->EndInterruptPackage();
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658550 XB1.2.1 0x823FB150 PC1.2 0x00658080 PC1.1 0x006438A0 PC1.0 0x00643AE0 XB1.0 ?.
bool MiddleHighProcess::SetCurrentWeapon(ItemChange* apweap, NiNode* ap3D)
{
    ItemChange* old = pWeapon;
    if (old != apweap)
    {
        if (old)
            delete old;
        pWeapon = apweap;
        bWeaponBow = 0;
        bWeaponStaff = 0;
        if (apweap)
        {
            TESObjectWEAP* pcurrentWeapon = (TESObjectWEAP*)apweap->GetContainerObject();
            if (pcurrentWeapon)
            {
                switch ((SInt8)pcurrentWeapon->GetWeaponType())
                {
                case 4:
                    bWeaponStaff = 1;
                    break;
                case 5:
                    bWeaponBow = 1;
                    break;
                }
            }
        }
    }
    if (pAnimation && pWeapon)
    {
        if (this->pAnimation->pAnimRoot)
            StoreBonePointers(pAnimation->GetControllerManager(), pAnimation->pAnimRoot);
        else
            StoreBonePointers(0, ap3D);
        if (pAnimation == pPlayer->GetAnimation(0))
        {
            Animation* firstPerson = pPlayer->GetAnimation(1);
            NiNode* root = firstPerson->pAnimRoot;
            StoreBonePointers(pPlayer->GetAnimation(1)->GetControllerManager(), root);
        }
    }
    else
    {
        pWeaponBone = 0;
        pTorchBone = 0;
        pShieldBone = 0;
        pSheathedWeaponBone = 0;
        pQuiverBone = 0;
        pArrowBone = 0;
        if (pPlayer && pPlayer->GetCurrentAIProcess() == this)
        {
            p1stPersonWeaponBone = 0;
            p1stPersonTorchBone = 0;
            p1stPersonShieldBone = 0;
            p1stPersonSheathedWeaponBone = 0;
            p1stPersonQuiverBone = 0;
            p1stPersonArrowBone = 0;
        }
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064F5E0 XB1.2.1 0x823FB588 PC1.2 0x0064F170 PC1.1 0x006386C0 PC1.0 0x00638930 XB1.0 ?.
bool MiddleHighProcess::SetArrowBone(Animation* apAnim)
{
    if (apAnim && pWeapon)
    {
        Animation* playerAnim = pPlayer->GetAnimation(1);
        if (apAnim == playerAnim)
        {
            NiNode* p3d = apAnim->pAnimRoot;
            p1stPersonArrowBone = (NiNode*)BSUtilities::GetObjectByName(p3d, "ArrowBone");
        }
        else
        {
            NiNode* p3d = apAnim->pAnimRoot;
            pArrowBone = (NiNode*)BSUtilities::GetObjectByName(p3d, "ArrowBone");
        }
    }
    else
        pArrowBone = 0;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064AF90 XB1.2.1 0x823FB7F0 PC1.2 0x0064AC00 PC1.1 0x00638880 PC1.0 0x00638AF0 XB1.0 ?.
void MiddleHighProcess::SetRunOncePackage(TESPackage* apPack)
{
    if (!apPack || (pRunOncePackage && pRunOncePackage->GetIsCreated()))
    {
        if (this->pRunOncePackage && !apPack)
        {
            if (pSaveLoadGame->GetLoading())
                pSaveLoadGame->DeleteForm(this->pRunOncePackage);
            else if (this->pRunOncePackage)
                delete this->pRunOncePackage;
        }
        pTarget = 0;
    }
    this->pRunOncePackage = apPack;
    iRunOnceProcedureIndex = 0;
    ClearMovementStoped();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00634910 XB1.2.1 0x823E4A18 PC1.2 0x006347D0 PC1.1 0x0061C080 PC1.0 0x0061C310 XB1.0 ?.
void MiddleHighProcess::SetCharController(NiPointer<bhkCharacterController> apControl)
{
    spCharController = apControl;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064F6A0 XB1.2.1 0x823FB8D0 PC1.2 0x0064F230 PC1.1 0x00638930 PC1.0 0x00638BA0 XB1.0 ?.
void MiddleHighProcess::AddToProcedureIndexRunning(Actor* apActor, SInt32 ainumb)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    SetAnimationActiveFlag(0);
    if (pRunOncePackage)
        iRunOnceProcedureIndex += ainumb;
    else
        iCurrentProcedureIndex += ainumb;
    if ((SInt32)this->iCurrentProcedureIndex < 0)
        this->iCurrentProcedureIndex = 0;
    if (pPack)
    {
        PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE = pPack->ePROCEDURE_TYPE;
        SInt32 irange = Procedure::GetProcedureCount(ePROCEDURE_TYPE);
        if ((SInt32)GetProcedureIndexPackingRunning() >= irange)
        {
            SetProcedureIndexRunning(irange - 1);
            UInt32 procedureIndex2 = pPack->ePROCEDURE_TYPE;
            if (Procedure_Action[procedureIndex2][GetProcedureIndexPackingRunning()] == 0x2C)
                Script::SetActionFlag(pPack, apActor->GetExtra(), 0x400);
        }
    }
}

// Checks whether the actor carries the current package's target item.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064F840 XB1.2.1 0x823FBB58 PC1.2 0x0062FF40 PC1.1 0x00638AD0 PC1.0 0x00619750 XB1.0 ?.
bool MiddleHighProcess::CheckIfHasObject(Actor* apActor, SInt32 ainumb)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    PackageTarget* ptarg = pPack->GetPackageTarget();
    if (!ptarg)
        return false;
    UInt32 etype = ptarg->GetTargType();
    if (ptarg->GetTargType() == 0)
    {
        TESObjectREFR* ref = ptarg->GetTargReference();
        UInt32 id = ptarg->GetTargReference()->GetFormID();
        return apActor->HasObjects(ref->GetObjectReference(), POTYPE_NONE, 1, id, (PACKAGE_OBJECT_TYPE&)eUseItem);
    }
    if (etype == 1)
        return apActor->HasObjects((TESBoundObject*)ptarg->GetTargObject(), POTYPE_NONE, ainumb, 0, (PACKAGE_OBJECT_TYPE&)this->eUseItem);
    return apActor->HasObjects(0, ptarg->GetTargObjectType(), ainumb, 0, (PACKAGE_OBJECT_TYPE&)this->eUseItem);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B060 XB1.2.1 0x823FBC40 PC1.2 0x0064ACD0 PC1.1 0x00638B90 PC1.0 0x00638D90 XB1.0 ?.
void MiddleHighProcess::ProcessSteal(Actor* apActor)
{
    ProcessActivate(apActor, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0064B060 XB1.2.1 ? PC1.2 F0x0064ACD0 PC1.1 F0x00638B90 PC1.0 F0x00638D90 XB1.0 ?.
void MiddleHighProcess::ProcessPickPocket(Actor* apActor)
{
    ProcessActivate(apActor, false);
}

// Updates the actor's dialogue package.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064FF30 XB1.2.1 0x823FC658 PC1.2 0x0064FA60 PC1.1 0x00638F00 PC1.0 0x00639100 XB1.0 ?.
void MiddleHighProcess::ProcessDialogue(Actor* apActor)
{
    DialoguePackage* pdpack = (DialoguePackage*)GetPackageThatIsRunning();
    Actor* ptargetcon = pdpack->GetTargetOfConversation();
    Actor* pconact = pdpack->GetActorStartedConversation();
    if (apActor == pconact)
        pconact = ptargetcon;
    if (pdpack->flistentimer > 0.0f)
    {
        pdpack->flistentimer -= appTimer.GetSeconds();
        return;
    }
    if (GetCurrentActionComplete())
    {
        apActor->EndDialogue();
        if (pconact->GetCurrentPackage() == apActor->GetCurrentPackage())
            pconact->EndDialogue();
        SetCurrentActionComplete(0);
        return;
    }
    pdpack->Speak(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00654C70 XB1.2.1 0x823FD328 PC1.2 0x006547A0 PC1.1 0x0063E750 PC1.0 0x0063E990 XB1.0 ?.
void MiddleHighProcess::ClearKnockState(Actor* apActor)
{
    if (cKnockState)
    {
        if (!(apActor->GetFatigue() < 0.0f) && !apActor->IsParalyzed())
        {
            NiAVObject* pobj = (NiAVObject*)apActor->m_spData3D;
            NiNode* node = (NiNode*)pobj;
            bhkRigidBody::SetFixed(node, 0);
            bhkBlendController::DoGetUp(node, 1.0f);
            apActor->GetExtra()->SetRagDollData(0);
            BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
            if (panimData)
                panimData->SetDead(0, 0);
            this->cKnockState = 0;
        }
    }
}

// Sets the sit or sleep state and hides the nodes that go with it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00654D00 XB1.2.1 0x823FD438 PC1.2 0x00654830 PC1.1 0x0063E7D0 PC1.0 0x0063EA10 XB1.0 ?.
void MiddleHighProcess::SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState, TESObjectREFR* apFurnitureRef, UInt8 acFurnitureIndex)
{
    NiNode* node;
    if (apActor && (node = (NiNode*)apActor->Get3D()) != 0 && apActor != pPlayer)
    {
        bool bwasDown = cSitSleepState == 9 || cSitSleepState == 4;
        bool bisDown = aeState == SIT_SLEEP_IS_SLEEPING || aeState == SIT_SLEEP_IS_SITTING;
        if (!GetProcessLevel() && bwasDown && !bisDown)
            bhkWorld::AdjustForceAddCount(node, 0, 1, 0);
        else if (!GetProcessLevel() && bisDown && !bwasDown && !apActor->GetHorse())
            bhkWorld::AdjustForceAddCount(node, 1, 1, 0);
    }
    if (pAnimation)
    {
        NiAVObject* pav;
        switch (aeState)
        {
        case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
        case SIT_SLEEP_IS_SITTING:
        case SIT_SLEEP_WANT_TO_STAND:
            pav = this->pAnimation->GetControllerManager()->GetObjectPalette()->GetAVObject(bipedBoneName[4]);
            if (pav)
                pav->SetAppCulled(true);
            pav = pAnimation->GetControllerManager()->GetObjectPalette()->GetAVObject(bipedBoneName[6]);
            if (pav)
                pav->SetAppCulled(true);
            break;
        default:
            pav = pAnimation->GetControllerManager()->GetObjectPalette()->GetAVObject(bipedBoneName[4]);
            if (pav)
                pav->SetAppCulled(false);
            pav = pAnimation->GetControllerManager()->GetObjectPalette()->GetAVObject(bipedBoneName[6]);
            if (pav)
                pav->SetAppCulled(false);
            break;
        }
    }
    if (apActor)
        apActor->SetLooking(apActor->GetAngleX());
    this->cSitSleepState = aeState;
    pCurrentFurniture = apFurnitureRef;
    cCurrentFurnitureIndex = acFurnitureIndex;
}

// Clears the target and the queued lists, then resets the furniture marker.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00650A00 XB1.2.1 0x82400428 PC1.2 0x00650530 PC1.1 0x0063FD10 PC1.0 0x0063FF50 XB1.0 ?.
void MiddleHighProcess::ClearCurrentDataforProcess(Actor* apActor)
{
    SetCurrentActionComplete(0);
    SetCurrentMovementComplete(1);
    pTarget = 0;
    ClearMovementStoped();
    pCurrentPackageSpell = 0;
    if (pAquireObject)
        ::operator delete((void*)pAquireObject);
    pAquireObject = 0;
    bDoneClothesChange = 0;
    BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
    while (list->m_pkNext || list->m_item)
    {
        ObjectstoAquire* pobj = list->m_item;
        if (pobj)
            ::operator delete(pobj);
        list->Remove(pobj);
    }
    FreeUpSpecialIdle(apActor);
    RefListChairBed.RemoveAll();
    GenericLocationsList.RemoveAll();
    pGenericLocation = 0;
    if (!apActor->GetHorse() && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING))
    {
        apActor->InitiateGetUpPackage();
        return;
    }
    if (!apActor->GetHorse() && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING))
    {
        apActor->InitiateGetUpPackage();
        return;
    }
    pCurrentFurniture = 0;
    (&FurnitureMarker)->SetHeading(0.0f);
    FurnitureMarker.cNumber = 0;
    FurnitureMarker.SetPosition(NiPoint3::ZERO);
    cCurrentFurnitureIndex = 0x7F;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00651D60 XB1.2.1 0x82403948 PC1.2 0x00651890 PC1.1 0x006420F0 PC1.0 0x00642330 XB1.0 ?.
bool MiddleHighProcess::ShouldCheckFlare(BSSimpleList<ActiveEffect*>* apList, MagicSystem::FlareType aeFlareType)
{
    if (bRefreshFlareFlags)
    {
        BSSimpleList<ActiveEffect*>* plist = apList;
        uiFlareFlags = 0;
        for (; plist && !(plist->m_pkNext == 0 && plist->m_item == 0); plist = plist->m_pkNext)
            uiFlareFlags |= MagicSystem::CheckEffectFlares((MagicSystem::EffectID)plist->m_item->GetEffectItem()->GetEffectSetting()->GetEffectID());
        bRefreshFlareFlags = 0;
    }
    return MagicSystem::CheckFlareFlag(aeFlareType, uiFlareFlags);
}

// Resets the scale of the attached nodes.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00651DD0 XB1.2.1 0x824039F8 PC1.2 0x00651900 PC1.1 0x00639D00 PC1.0 0x00639F00 XB1.0 ?.
void MiddleHighProcess::ForceBoneScale()
{
    if (bBipedAnimUpdateSkins)
        return;
    float fScale = 1.0f;
    if (pWeaponBone)
        pWeaponBone->SetScale(fScale);
    if (pTorchBone)
        pTorchBone->SetScale(fScale);
    if (pShieldBone)
        pShieldBone->SetScale(fScale);
    if (pSheathedWeaponBone)
        pSheathedWeaponBone->SetScale(fScale);
    if (pQuiverBone)
        pQuiverBone->SetScale(fScale);
    if (pArrowBone)
        ((NiAVObject*)pArrowBone)->SetScale(fScale);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00651EF0 XB1.2.1 0x82403C48 PC1.2 0x00651A20 PC1.1 0x006421E0 PC1.0 0x00642420 XB1.0 ?.
void MiddleHighProcess::MoveAttachedArrowsToParentCell(TESObjectREFR* apAttachedRef)
{
    if (apAttachedRef && pAttachedArrowList && !(pAttachedArrowList->m_pkNext == 0 && pAttachedArrowList->m_item == 0))
    {
        TESObjectCELL* pcell = apAttachedRef->GetParentCell();
        for (BSSimpleList<ArrowProjectile*>* plist = this->pAttachedArrowList;
             plist && !(plist->m_pkNext == 0 && plist->m_item == 0); plist = plist->m_pkNext)
        {
            TESObjectREFR* parrow = plist->m_item;
            if (parrow && parrow->GetParentCell() != pcell && pcell)
            {
                pcell->AddReferenceSimple(parrow);
                g_processManager.AddActorToTempChangeList((MobileObject*)parrow);
            }
        }
    }
}

// Finds the furniture marker extra data on a model.

// Moves the actor towards the package location or target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064D530 XB1.2.1 0x823F4FB0 PC1.2 0x0064D1A0 PC1.1 0x00637590 PC1.0 0x00637800 XB1.0 ?.
void MiddleHighProcess::ProcessFleeNonCombat(Actor* apActor)
{
    TESPackage* ppackage = GetPackageThatIsRunning();
    if (!pTarget)
        SetTargetForPackage(apActor);
    SetLocationForPackage(apActor);
    float fradius;
    if (ppackage->GetPackageTarget())
        fradius = (float)ppackage->GetPackageTarget()->GetTargValue();
    else
        fradius = (float)ppackage->GetLocationRadius();
    if (pTarget && apActor->GetDistanceFromReference(pTarget, false) > fradius)
    {
        apActor->InitiateFlee(apActor, true, 1, 0, 0);
        FleePackage* pPack = dynamic_cast<FleePackage*>(GetPackageThatIsRunning());
        Actor* pact = dynamic_cast<Actor*>(pTarget);
        if (pPack && pact)
            pPack->AddPursuingActor(pact);
        return;
    }
    if (!pTarget && !ppackage->IsActorAtLocation(apActor, false, -1.0f))
    {
        TESObjectCELL* pcell = ppackage->GetLocationCell(apActor);
        NiPoint3 point = ppackage->GetLocationCoord(apActor);
        if (bCompleteMovement)
        {
            ((BaseProcess*)this)->SetupPathFinding(apActor, point, pcell, apActor->GetWorldSpace());
            return;
        }
        SetActorsAnimation(apActor, 0x201);
        MoveActorTowardsGoal(apActor, point, pcell, apActor->GetWorldSpace(), fradius);
        return;
    }
    if (!this->bCompleteMovement)
        EndMoveMessage(apActor);
}

// Casts the current spell at the target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064ADC0 XB1.2.1 0x823F6E28 PC1.2 0x0064AA60 PC1.1 0x00637F20 PC1.0 0x00638190 XB1.0 ?.
void MiddleHighProcess::ProcessCast(Actor* apActor)
{
    if (pTarget)
    {
        MagicCaster* pCaster = apActor->GetMagicCaster();
        MagicTarget* pMagicTarget = pTarget ? pTarget->GetMagicTarget() : 0;
        pCaster->CastSpell((MagicItem*)GetCurrentSpell(), pMagicTarget, 0);
    }
    AddToProcedureIndexRunning(apActor, 1);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00654EA0 XB1.2.1 0x823FD688 PC1.2 0x006549D0 PC1.1 0x0063E940 PC1.0 0x0063EB80 XB1.0 ?.
UInt32 MiddleHighProcess::GetFurnitureMarkerID()
{
    if (pCurrentFurniture && cCurrentFurnitureIndex != 0x7F)
    {
        BSFurnitureMarker* pmarkdata = BSFurnitureMarker::Find(((TESObjectREFR*)this->pCurrentFurniture)->Get3D());
        if (pmarkdata)
        {
            FurnitureMark marker = pmarkdata->aMarks.GetAt(this->cCurrentFurnitureIndex);
            return marker.cNumber;
        }
    }
    return 0;
}

// Casts the package spell at the package location.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00650920 XB1.2.1 0x824002E8 PC1.2 0x00650450 PC1.1 0x006398A0 PC1.0 0x00639AA0 XB1.0 ?.
void MiddleHighProcess::ProcessChooseSpell(Actor* apActor)
{
    TESPackage* ppack = GetPackageThatIsRunning();
    if (!ppack)
        return;
    if (!pCurrentPackageSpell)
        SetTargetForPackage(apActor);
    SetLocationForPackage(apActor);
    TESObjectREFR* ploc = ppack->GetLocationReference(apActor);
    if (pCurrentPackageSpell)
    {
        EffectItem* peffectitem = ((MagicItem*)pCurrentPackageSpell)->GetCostliestEffect((MagicSystem::Range)3, 0);
        if (peffectitem->data.iRange == MagicSystem::TARGET)
        {
            apActor->InitiateCastTargetSpellPackage((MagicItem*)pCurrentPackageSpell, ploc, 0);
            pCurrentPackageSpell = 0;
        }
        else if (peffectitem->data.iRange == MagicSystem::TOUCH)
        {
            apActor->InitiateCastTouchSpellPackage((MagicItem*)pCurrentPackageSpell, ploc);
            pCurrentPackageSpell = 0;
        }
        else
            ProcessCast(apActor);
    }
    if (ppack->GetOncePerDay() && !ppack->GetPackageSchedule()->GetDuration())
        AddToProcedureIndexRunning(apActor, 1);
}

// Opens the door the actor is waiting at.
// Free furniture markers found so far, and whether only markers of the sitting kind count.
// GLOBAL PC1.2.1 0x00B3BA9C XB1.2.1 ? PC1.2 0x00B3BA9C PC1.1 0x00AFDCCC PC1.0 0x00AE45CC XB1.0 ?. Name src: OR PDB
BSSimpleList<TESObjectREFR*> MiddleHighTempRefListChairBed;
// GLOBAL PC1.2.1 0x00B3BA80 XB1.2.1 ? PC1.2 0x00B3BA80 PC1.1 0x00AFDCB0 PC1.0 0x00AE45B0 XB1.0 ?. Name src: OR PDB
bool bSitFlag;

// Re-equips the default outfit of the actor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064BAC0 XB1.2.1 0x823F14F0 PC1.2 0x0064B730 PC1.1 0x00637180 PC1.0 0x006373F0 XB1.0 ?.
void MiddleHighProcess::ProcessRemoveWorn(Actor* apActor, bool bInterateindex, bool bOnlyifClothes)
{
    TESNPC* pnpc = dynamic_cast<TESNPC*>(apActor->GetObjectReference());
    TESCreature* pcreature = dynamic_cast<TESCreature*>(apActor->GetObjectReference());
    bool abwearweapon = true;
    bool abweararmor = true;
    if (pCurrentPackage)
    {
        if (this->pCurrentPackage->GetPackType() == 4)
        {
            bOnlyifClothes = true;
            abwearweapon = false;
            abweararmor = false;
        }
        else
        {
            if (pCurrentPackage->GetForceUnequipArmor())
                abwearweapon = false;
            if (pCurrentPackage->GetForceUnequipWeapon())
                abweararmor = false;
        }
    }
    if (pnpc)
        pnpc->InitDefaultWorn(apActor, abwearweapon, abweararmor, bOnlyifClothes, true);
    else if (pcreature)
        pcreature->InitDefaultWorn(apActor, abwearweapon, abweararmor, 1);
    if (apActor->GetCurrentAIProcess())
        apActor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
    if (bInterateindex)
        AddToProcedureIndexRunning(apActor, 1);
}

// Gathers the free furniture markers around the package location into the marker list, unowned ones first.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006553E0 XB1.2.1 0x823FE6D0 PC1.2 0x00654F10 PC1.1 0x006439E0 PC1.0 0x00643C20 XB1.0 ?.
void MiddleHighProcess::FindBedChairs(Actor* apActor, bool abSit)
{
    bSitFlag = abSit;
    TESObjectCELL* pCell = apActor->GetParentCell();
    NiPoint3 pointB = apActor->GetLocationOnReference();
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return;
    PackageLocation* pLocation = pPack->GetPackageLocation();
    float fdist;
    if (pLocation && pLocation->GetLocType() == PLT_CELL && pLocation->GetLocCell()->GetInterior())
        fdist = 3.402823466e+38F;
    else
        fdist = 8000.0f;
    pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, fdist, pPack->GetLocationCoord(apActor), fdist, MiddleHighProcess::EvaluateReferenceforSitSleep, (intptr_t)apActor);
    BSSimpleList<TESObjectREFR*>* plist = (BSSimpleList<TESObjectREFR*>*)&RefListChairBed;
    plist->RemoveAll();
    BSSimpleList<TESObjectREFR*>* node = &MiddleHighTempRefListChairBed;
    while (node && node->GetItem())
    {
        plist->AddHead(node->m_item);
        node = node->m_pkNext;
    }
    MiddleHighTempRefListChairBed.RemoveAll();
    BSSimpleList<TESObjectREFR*>* pFirst = (BSSimpleList<TESObjectREFR*>*)&RefListChairBed;
    if (!pFirst)
        return;
    SInt32 iCount = pFirst->ItemsInList();
    bool bSwappedItems = true;
    if (!iCount)
        return;
    do
    {
        if (!bSwappedItems)
            return;
        bSwappedItems = false;
        for (BSSimpleList<TESObjectREFR*>* pSecond = pFirst; pSecond; pSecond = pSecond->m_pkNext)
        {
            TESObjectREFR* pFirstData = pFirst->m_item;
            TESObjectREFR* pSecondData = pSecond->m_item;
            if (!pFirstData->GetOwner() && pSecondData->GetOwner())
            {
                if (pSecondData)
                    pFirst->m_item = pSecondData;
                if (pFirstData)
                    pSecond->m_item = pFirstData;
                bSwappedItems = true;
            }
        }
        pFirst = pFirst->m_pkNext;
    } while (--iCount);
}

// Collects a free furniture marker reference an actor could use.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006505D0 XB1.2.1 0x823FE918 PC1.2 0x00650100 PC1.1 0x0063EE40 PC1.0 0x0063F080 XB1.0 ?.
bool MiddleHighProcess::EvaluateReferenceforSitSleep(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    if (!apRef || apRef->GetDelete() || apRef->GetTemporary() || apRef->GetDisabled())
        return false;
    if (aiFilterData && !MiddleHighTempRefListChairBed.IsInList(apRef) && apRef->IsFurniture() && apRef->HasFreeMarker()
        && (!apRef->GetOwner() || apRef->IsAnOwner((Actor*)aiFilterData, true))
        && apRef->GetSpace() == ((Actor*)aiFilterData)->GetSpace())
    {
        TESFurniture* pFurniture = (TESFurniture*)apRef->GetObjectReference();
        if (bSitFlag)
        {
            if (pFurniture->CanSitOn())
            {
                MiddleHighTempRefListChairBed.AddHead(apRef);
                return false;
            }
            if (bSitFlag)
                return false;
        }
        if (pFurniture->CanSleepOn())
            MiddleHighTempRefListChairBed.AddHead(apRef);
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006506C0 XB1.2.1 0x823FEA80 PC1.2 0x006501F0 PC1.1 0x00639530 PC1.0 0x00639730 XB1.0 ?.
void MiddleHighProcess::ProcessMovementBlockedWait(Actor* apActor)
{
    if (!bCompleteMovement)
    {
        fPursueTimer = 0.0f;
        EndMoveMessage(apActor);
    }
    if (!pTarget)
        SetTargetForPackage(apActor);
    TESObjectDOOR* pdoor = pTarget ? dynamic_cast<TESObjectDOOR*>(pTarget->GetObjectReference()) : 0;
    if (pdoor)
    {
        REFR_LOCK* pLock = pTarget->GetLock();
        if (!pLock || !pLock->IsLocked())
            AddToProcedureIndexRunning(apActor, 1);
    }
    Animation* panim = apActor->GetAnimation();
    if (panim && panim->SpecialIdleDonePlaying() && !apActor->GetCurrentAIProcess()->GetProcessLevel())
        SetupSpecialIdle(apActor);
    this->fPursueTimer = appTimer.GetSeconds() + this->fPursueTimer;
    if (this->fPursueTimer >= 30.0f)
    {
        apActor->EndInterruptPackage();
        this->fPursueTimer = 0.0f;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006508D0 XB1.2.1 0x823FFC50 PC1.2 0x00650400 PC1.1 0x006397E0 PC1.0 0x006399E0 XB1.0 ?.
NiNode* MiddleHighProcess::GetSheathedWeaponBone(BipedAnim* apBiped)
{
    if (apBiped && pWeapon)
    {
        SInt32 type = (SInt8)((TESObjectWEAP*)pWeapon->GetContainerObject())->GetWeaponType();
        if (type == 1 || (type > 2 && type <= 5))
            return apBiped->GetParentBone(BIPED_BONE_BACK_WEAPON);
        return apBiped->GetParentBone(BIPED_BONE_SIDE_WEAPON);
    }
    return pSheathedWeaponBone;
}

// GLOBAL PC1.2.1 0x00B37E98 XB1.2.1 ? PC1.2 0x00B37E98 PC1.1 0x00AF75CC PC1.0 0x00ADE2E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionPowerMax;
// GLOBAL PC1.2.1 0x00B37EB8 XB1.2.1 ? PC1.2 0x00B37EB8 PC1.1 0x00AF730C PC1.0 0x00ADE358 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionIncorporealMult;
// GLOBAL PC1.2.1 0x00B37EC0 XB1.2.1 ? PC1.2 0x00B37EC0 PC1.1 0x00AF74E8 PC1.0 0x00ADE538 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionIncorporealTime;

// Applies an impulse to the nodes of a scene graph.

// Takes over the state of the process being replaced.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064B650 XB1.2.1 0x823F11D8 PC1.2 0x0064B2C0 PC1.1 0x00639FD0 PC1.0 0x0063A1E0 XB1.0 ?.
void MiddleHighProcess::MiddleHighCopy(MiddleHighProcess* apProcess)
{
    this->bCompleteMovement = apProcess->bCompleteMovement;
    this->pRunOncePackage = apProcess->pRunOncePackage;
    apProcess->pRunOncePackage = 0;
    iRunOnceProcedureIndex = apProcess->GetProcedureIndexPackingRunning();
    lastSeenPostion.x = apProcess->lastSeenPostion.x;
    this->lastSeenPostion.y = apProcess->lastSeenPostion.y;
    lastSeenPostion.z = apProcess->lastSeenPostion.z;
    pAnimation = apProcess->pAnimation;
    apProcess->pAnimation = 0;
    if (this->pAnimation)
        pAnimation->ClearGroup(AGS_WHOLE_BODY, 0.0f);
    pWeapon = apProcess->pWeapon;
    pTorch = apProcess->pTorch;
    pAmmo = apProcess->pAmmo;
    pShield = apProcess->pShield;
    fWeaponValue = apProcess->fWeaponValue;
    bWeaponBow = apProcess->bWeaponBow;
    bWeaponStaff = apProcess->bWeaponStaff;
    bWantWeaponDrawn = apProcess->GetWantWeaponDrawn();
    bWeaponDrawn = apProcess->GetWeaponDrawn();
    cKnockState = apProcess->cKnockState;
    pArrowBone = apProcess->pArrowBone;
    pCurrentPackageSpell = apProcess->pCurrentPackageSpell;
    bWeaponStaff = apProcess->bWeaponStaff;
    pWeaponBone = apProcess->pWeaponBone;
    pTorchBone = apProcess->pTorchBone;
    pShieldBone = apProcess->pShieldBone;
    pSheathedWeaponBone = apProcess->pSheathedWeaponBone;
    pQuiverBone = apProcess->pQuiverBone;
    bPickPocketed = apProcess->bPickPocketed;
    bDoneClothesChange = apProcess->bDoneClothesChange;
    apProcess->pWeapon = 0;
    apProcess->pTorch = 0;
    apProcess->pAmmo = 0;
    apProcess->pShield = 0;
    apProcess->bWeaponBow = 0;
    apProcess->bWeaponStaff = 0;
    this->eUseItem = apProcess->eUseItem;
    this->fTorchEvalTimer = apProcess->fTorchEvalTimer;
    this->fEquippedWeight = apProcess->fEquippedWeight;
    BSSimpleList<TESObjectREFR*>* pitem = &apProcess->DeadDetectList;
    while (pitem)
    {
        if (!pitem->GetItem())
            break;
        TESObjectREFR* ref = pitem->m_item;
        DeadDetectList.AddHead(ref);
        pitem = pitem->m_pkNext;
    }
    bBeenAttacked = apProcess->HasBeenAttacked();
    cSitSleepState = apProcess->cSitSleepState;
    pCurrentFurniture = apProcess->pCurrentFurniture;
    cCurrentFurnitureIndex = apProcess->cCurrentFurnitureIndex;
    FurnitureMarker = apProcess->FurnitureMarker;
    pLightingProperty = (BSShaderPPLightingProperty*)apProcess->GetLightingShaderProperty();
    ((BSSimpleList<ActiveEffect*>*)pActiveEffectList)->RemoveAll();
    for (BSSimpleList<ActiveEffect*>* pitem = (BSSimpleList<ActiveEffect*>*)apProcess->GetActiveEffectList(); pitem; pitem = pitem->m_pkNext)
    {
        if (pitem->IsEmpty())
            break;
        ActiveEffect* effect = pitem->m_item->Copy();
        ((BSSimpleList<ActiveEffect*>*)this->pActiveEffectList)->AddHead(effect);
    }
    iSoul = apProcess->iSoul;
    pCommandingActor = apProcess->pCommandingActor;
    pLastBoundWeapon = apProcess->pLastBoundWeapon;
    spCharController = apProcess->spCharController;
    bCheckMagicNode = apProcess->bCheckMagicNode;
    pCurrentWeaponEffect = apProcess->pCurrentWeaponEffect;
    fAlphaMult = apProcess->fAlphaMult;
    fScriptRefractPower = apProcess->fScriptRefractPower;
    this->pBSBound = apProcess->pBSBound;
    bDetectLifeDetected = apProcess->bDetectLifeDetected;
    bUpdate3dModel = apProcess->bUpdate3dModel;
    bForceNextUpdate = apProcess->bForceNextUpdate;
    pAttachedArrowList = apProcess->pAttachedArrowList;
    apProcess->pAttachedArrowList = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00654420 XB1.2.1 0x823FC7A8 PC1.2 0x00653F50 PC1.1 0x0063DF70 PC1.0 0x0063E1E0 XB1.0 ?.
void MiddleHighProcess::KnockExplosion(Actor* apActor, NiPoint3 aSourceLocation, float afMagnitude)
{
    if (cKnockState || apActor->IsDead(false))
        return;
    if (!apActor->HasRagDoll())
    {
        bhkCharacterController* controller = apActor->GetCharController();
        NiPoint3 position;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        controller->GetPosition(position);
#else // 1.2 change: the position goes through the NiPoint3 GetPosition wrapper.
        {
            hkVector4 kPosition;
            controller->GetPosition(kPosition);
            HK2NI(&position, &kPosition);
        }
#endif
        NiPoint3 dir(position.x - aSourceLocation.x, position.y - aSourceLocation.y, 0.0f);
        dir.Unitize();
        dir *= fMagicExplosionIncorporealMult.uValue.f * (afMagnitude / fMagicExplosionPowerMax.uValue.f);
        controller->SetVelocityModifier(dir, afMagnitude / fMagicExplosionPowerMax.uValue.f * fMagicExplosionIncorporealTime.uValue.f);
        return;
    }
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
    if (GetSitSleepState())
    {
        if (apActor->GetHorse())
            apActor->GetOffHorseQuick();
        else
            apActor->GetOutofFurnitureQuick();
    }
#endif
    this->cKnockState = 2;
    ComputeLastTimeProcessed();
    NiNode* node = apActor == pPlayer ? (NiNode*)pPlayer->Get3D(false) : (NiNode*)(NiAVObject*)apActor->m_spData3D;
    bhkWorld::SetMotion(node, hkMotion::MOTION_DYNAMIC, true, false);
    node->Update(0.0f, false);
    hkVector4 loc;
    loc(0) = aSourceLocation.x * 0.1428767293691635f;
    loc(1) = aSourceLocation.y * 0.1428767293691635f;
    loc(2) = aSourceLocation.z * 0.1428767293691635f;
    TESHavokUtilities::AddExplosionImpulse(node, loc, afMagnitude);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006507C0 XB1.2.1 0x823FEC68 PC1.2 0x006502F0 PC1.1 0x00639620 PC1.0 0x00639820 XB1.0 ?.
void MiddleHighProcess::ProcessGetUpOneHour(Actor* apActor)
{
    if (pCurrentFurniture)
    {
        ((TESObjectREFR*)this->pCurrentFurniture)->SetMarkerUsed(cCurrentFurnitureIndex, 0);
        BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
        if (panimData)
            panimData->SetDead(false, 0);
        SetSitSleepState(apActor, SIT_SLEEP_NORMAL, this->pCurrentFurniture, 0x7F);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        apActor->ModHeading(-((TESFurniture*)((TESObjectREFR*)this->pCurrentFurniture)->GetObjectReference())->GetMarkerHeadingOffset(FurnitureMarker.QNumber()));
#else
        UInt32 marker = FurnitureMarker.cNumber;
        apActor->ModHeading(-((TESFurniture*)((TESObjectREFR*)this->pCurrentFurniture)->GetObjectReference())->GetMarkerHeadingOffset(marker));
#endif
        apActor->SetHeading((float)(apActor->GetHeading() + 3.1415927410125732f));
        (&FurnitureMarker)->SetHeading(0.0f);
        FurnitureMarker.cNumber = 0;
        FurnitureMarker.SetPosition(NiPoint3::ZERO);
        this->pCurrentFurniture = 0;
        apActor->SetChaseBip(false);
    }
    else
        DismountTheHorse(apActor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00650F50 XB1.2.1 0x82400BD0 PC1.2 0x00650A80 PC1.1 0x0063FFD0 PC1.0 0x00640210 XB1.0 ?.
UInt16 MiddleHighProcess::GetSaveSize(UInt32 aiFlags, MobileObject* pmob)
{
    Actor* pactor = dynamic_cast<Actor*>((MobileObject*)pmob);
    UInt16 isize = MiddleLowProcess::GetSaveSize(aiFlags, pmob);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 2;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x34)
        isize += 5;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4D)
        isize += 4;
    if (aiFlags & CHANGE_ACTOR_RUNONCE_PACKAGE)
    {
        isize += 4;
        if (pRunOncePackage)
            isize += this->pRunOncePackage->GetSaveSize() + 5;
    }
    isize += 0x33;
    if (aiFlags & CHANGE_REFR_ANIMATION)
        isize += Animation::GetAnimationSaveSize(pmob, pAnimation);
    isize += ActiveEffect::GetActiveEffectListSaveSize((BSSimpleList<ActiveEffect*>*)pActiveEffectList, pactor) + 8;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
        isize += 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x49)
        isize += 2;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x65)
    {
        isize += 0xA;
        UInt32 count = DeadDetectList.ItemsInList();
        isize += count * 4;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6D)
        isize += 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        isize += 4;
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0x19AB, 0x19A5, 0x199C), ".\\AI\\MiddleHighProcess.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00651140 XB1.2.1 0x82400E08 PC1.2 0x00650C70 PC1.1 0x00640170 PC1.0 0x006403B0 XB1.0 ?.
void MiddleHighProcess::SaveGame(UInt32 aiFlags, MobileObject* pmob)
{
    Actor* pactor = dynamic_cast<Actor*>(pmob);
    MiddleLowProcess::SaveGame(aiFlags, pmob);
    {
        SAVE_BLOCK_BEGIN_LOG();
        pSaveLoadGame->SaveGameData(&bWantWeaponDrawn, 1);
        pSaveLoadGame->SaveGameData(&bWeaponDrawn, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x34)
        {
            pSaveLoadGame->SaveGameData(&bCheckMagicNode, 1);
            pSaveLoadGame->SaveGameData(&fAlphaMult, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x4D)
            pSaveLoadGame->SaveGameData(&fScriptRefractPower, 4);
        if (aiFlags & CHANGE_ACTOR_RUNONCE_PACKAGE)
        {
            UInt32 ipackageID = 0;
            if (pRunOncePackage)
                ipackageID = this->pRunOncePackage->GetFormID();
            pSaveLoadGame->SaveNumericID(&ipackageID, 4);
            if (ipackageID)
            {
                if (!pDataHandler->IsFormIDCreated(ipackageID))
                    MessageHandler::pHandler->Assert("Uncreated run once package is being saved!");
                UInt8 cpacktype = this->pRunOncePackage->GetPackType();
                if (cpacktype == 0x13)
                    MessageHandler::pHandler->Assert("Run once package is a Spectator Package, this shouldn't happen.");
                pSaveLoadGame->SaveGameData(&cpacktype, 1);
                this->pRunOncePackage->SaveGame();
                pSaveLoadGame->SaveGameData(&iRunOnceProcedureIndex, 4);
            }
        }
        UInt32 icommandingActorID = 0;
        if (pCommandingActor)
            icommandingActorID = pCommandingActor->GetFormID();
        pSaveLoadGame->SaveNumericID(&icommandingActorID, 4);
        pSaveLoadGame->SaveGameData(&eUseItem, 4);
        pSaveLoadGame->SaveGameData(&bBeenAttacked, 1);
        pSaveLoadGame->SaveGameData(&lastSeenPostion, 0xC);
        pSaveLoadGame->SaveGameData(&fEquippedWeight, 4);
        pSaveLoadGame->SaveGameData(&iSoul, 2);
        pSaveLoadGame->SaveGameData(&cSitSleepState, 1);
        pSaveLoadGame->SaveGameData(&cCurrentFurnitureIndex, 1);
        UInt32 ifurnitureID = 0;
        if (pCurrentFurniture)
            ifurnitureID = ((TESForm*)this->pCurrentFurniture)->GetFormID();
        pSaveLoadGame->SaveNumericID(&ifurnitureID, 4);
        float fheading = FurnitureMarker.sHeading / 1000.0f;
        UInt8 cnumber = FurnitureMarker.cNumber;
        NiPoint3 position = FurnitureMarker.Position;
        pSaveLoadGame->SaveGameData(&fheading, 4);
        pSaveLoadGame->SaveGameData(&cnumber, 1);
        pSaveLoadGame->SaveGameData(&position, 0xC);
        pSaveLoadGame->SaveGameData(&cKnockState, 1);
        if (aiFlags & CHANGE_REFR_ANIMATION)
            Animation::SaveAnimation((Actor*)pmob, pAnimation);
        UInt32 icurrentSpellID = 0;
        if (pCurrentSpell)
            icurrentSpellID = ((MagicItem*)pCurrentSpell)->GetMagicItemFormID();
        pSaveLoadGame->SaveNumericID(&icurrentSpellID, 4);
        UInt32 idesiredTargetID = 0;
        if (pDesiredTarget)
            idesiredTargetID = pDesiredTarget->GetMagicTargetFormID();
        pSaveLoadGame->SaveNumericID(&idesiredTargetID, 4);
        ActiveEffect::SaveActiveEffectList(pActiveEffectList, pactor);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
            pSaveLoadGame->SaveGameData(&bDoneOnce, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x49)
        {
            pSaveLoadGame->SaveGameData(&bPickPocketed, 1);
            pSaveLoadGame->SaveGameData(&bDoneClothesChange, 1);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x65)
        {
            pSaveLoadGame->SaveGameData(&fPursueTimer, 4);
            pSaveLoadGame->SaveGameData(&fTorchEvalTimer, 4);
            UInt16 icount = 0;
            UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
            pSaveLoadGame->SaveGameData(&icount, 2);
            for (BSSimpleList<TESObjectREFR*>* plist = &DeadDetectList; plist; plist = plist->m_pkNext)
            {
                if (plist->IsEmpty())
                    break;
                UInt32 irefID = 0;
                TESObjectREFR* pref = plist->m_item;
                if (pref)
                    irefID = pref->GetFormID();
                pSaveLoadGame->SaveNumericID(&irefID, 4);
                icount++;
            }
            *pcount = icount;
#ifdef XENON  // saves are little-endian
            NiEndian::Swap16((char*)pcount, 1);
#endif
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x6D)
            pSaveLoadGame->SaveGameData(&bSummonedCreature, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        {
            UInt32 icurrentPackageSpellID = 0;
            if (pCurrentPackageSpell)
                icurrentPackageSpellID = ((MagicItem*)pCurrentPackageSpell)->GetMagicItemFormID();
            pSaveLoadGame->SaveNumericID(&icurrentPackageSpellID, 4);
        }
        SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x1A47, 0x1A41, 0x1A38), ".\\AI\\MiddleHighProcess.cpp");
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006564C0 XB1.2.1 0x824013E0 PC1.2 0x00655FF0 PC1.1 0x00640710 PC1.0 0x00640950 XB1.0 ?.
void MiddleHighProcess::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob)
{
    Actor* actor = dynamic_cast<Actor*>(pmob);
    MiddleLowProcess::LoadGame(aiFlags, aiCurrentFlags, pmob);
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x1A56, 0x1A50, 0x1A47), ".\\AI\\MiddleHighProcess.cpp");
    pSaveLoadGame->LoadGameData(&bWantWeaponDrawn, 1);
    pSaveLoadGame->LoadGameData(&bWeaponDrawn, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x34)
    {
        pSaveLoadGame->LoadGameData(&bCheckMagicNode, 1);
        pSaveLoadGame->LoadGameData(&fAlphaMult, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4D)
        pSaveLoadGame->LoadGameData(&fScriptRefractPower, 4);
    if ((aiFlags & (CHANGE_REFR_INVENTORY | CHANGE_ACTOR_EQUIPMENT)) || (aiCurrentFlags & 0x28000000))
    {
        bool bweaponIsBow = false;
        if (!bWeaponBow && pmob->m_spData3D && BSUtilities::GetObjectByName(pmob->m_spData3D, "ArrowBone"))
            bweaponIsBow = true;
        RemoveAndAttachItems(pmob);
        if (!bWeaponBow && bweaponIsBow)
            actor->ReloadTargets(0);
        if (pmob->m_spData3D)
        {
            NiAVObject* pobj = (NiAVObject*)pmob->m_spData3D;
            NiNode* node = (NiNode*)pobj;
            if (pmob == pPlayer && !pPlayer->Is3rdPerson())
                node = (NiNode*)node->GetAt(0);
            actor->InitLightingPropertyPtr(node);
        }
    }
    if (aiFlags & CHANGE_ACTOR_RUNONCE_PACKAGE)
    {
        UInt32 ipackageID;
        UInt8 cpacktype;
        pSaveLoadGame->LoadNumericID(&ipackageID, 4);
        if (ipackageID)
        {
            pSaveLoadGame->LoadGameData(&cpacktype, 1);
            if (!actor)
                MessageHandler::pHandler->Assert("Package being created on non-actor!");
            TESPackage* ppack = pSaveLoadGame->CreatePackage(ipackageID, actor, cpacktype);
            ppack->LoadGame();
            pRunOncePackage = ppack;
            pSaveLoadGame->LoadGameData(&iRunOnceProcedureIndex, 4);
            if (this->iRunOnceProcedureIndex >= Procedure::GetProcedureCount(this->pRunOncePackage->GetProcedureType()))
                this->iRunOnceProcedureIndex = 0;
        }
    }
    UInt32 icommandingActorID;
    pSaveLoadGame->LoadNumericID(&icommandingActorID, 4);
    pCommandingActor = (Actor*)(uintptr_t)icommandingActorID;
    pSaveLoadGame->LoadGameData(&eUseItem, 4);
    pSaveLoadGame->LoadGameData(&bBeenAttacked, 1);
    {
    if (pSaveLoadGame->GetCurrentVersion() < 0x18)
    {
        bool btemp;
        pSaveLoadGame->LoadGameData(&btemp, 1);
    }
    pSaveLoadGame->LoadGameData(&lastSeenPostion, 0xC);
    pSaveLoadGame->LoadGameData(&fEquippedWeight, 4);
    pSaveLoadGame->LoadGameData(&iSoul, 2);
    pSaveLoadGame->LoadGameData(&cSitSleepState, 1);
    pSaveLoadGame->LoadGameData(&cCurrentFurnitureIndex, 1);
    UInt32 ifurnitureID;
    pSaveLoadGame->LoadNumericID(&ifurnitureID, 4);
    pCurrentFurniture = (TESObjectREFR*)(uintptr_t)ifurnitureID;
        float fheading;
        UInt8 cnumber;
        NiPoint3 position;
        pSaveLoadGame->LoadGameData(&fheading, 4);
        pSaveLoadGame->LoadGameData(&cnumber, 1);
        pSaveLoadGame->LoadGameData(&position, 0xC);
        FurnitureMark* marker = &FurnitureMarker;
        marker->SetHeading(fheading);
        FurnitureMarker.SetNumber(cnumber);
        marker->SetPosition(position);
    char ctempKnockState;
    pSaveLoadGame->LoadGameData(&ctempKnockState, 1);
    if (!ctempKnockState)
    {
        Actor* pactor = dynamic_cast<Actor*>(pmob);
        ClearKnockState(pactor);
    }
    else if (!(aiFlags & CHANGE_REFR_HAVOK_MOVE) && pSaveLoadGame->GetCurrentVersion() < 0x2F)
    {
        bool btemp;
        pSaveLoadGame->LoadGameData(&btemp, 1);
        if (btemp)
        {
            RagDollData* pragdoll = new RagDollData;
            pragdoll->LoadGame();
            delete pragdoll;
        }
    }
    cKnockState = ctempKnockState;
    if (aiFlags & CHANGE_REFR_ANIMATION)
        Animation::LoadAnimation((Actor*)pmob, pAnimation);
    UInt32 icurrentSpellID;
    pSaveLoadGame->LoadNumericID(&icurrentSpellID, 4);
    pCurrentSpell = (MagicItem*)(uintptr_t)icurrentSpellID;
    UInt32 idesiredTargetID;
    pSaveLoadGame->LoadNumericID(&idesiredTargetID, 4);
    pDesiredTarget = (MagicTarget*)(uintptr_t)idesiredTargetID;
    ActiveEffect::LoadActiveEffectList(pActiveEffectList, actor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
        pSaveLoadGame->LoadGameData(&bDoneOnce, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x49)
    {
        pSaveLoadGame->LoadGameData(&bPickPocketed, 1);
        pSaveLoadGame->LoadGameData(&bDoneClothesChange, 1);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x65)
    {
        if (pSaveLoadGame->GetCurrentVersion() < 0x68)
            pSaveLoadGame->AdvanceBuffer(4);
        pSaveLoadGame->LoadGameData(&fPursueTimer, 4);
        pSaveLoadGame->LoadGameData(&fTorchEvalTimer, 4);
        if (pSaveLoadGame->GetCurrentVersion() < 0x68)
            pSaveLoadGame->AdvanceBuffer(4);
        UInt16 icount;
        pSaveLoadGame->LoadGameData(&icount, 2);
        for (UInt32 irange = 0; irange < icount; irange++)
        {
            UInt32 irefID;
            pSaveLoadGame->LoadNumericID(&irefID, 4);
            DeadDetectList.AddHead((TESObjectREFR*)(uintptr_t)irefID);
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6D)
        pSaveLoadGame->LoadGameData(&bSummonedCreature, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        UInt32 icurrentPackageSpellID;
        pSaveLoadGame->LoadNumericID(&icurrentPackageSpellID, 4);
        pCurrentPackageSpell = (MagicItem*)(uintptr_t)icurrentPackageSpellID;
    }
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x1B28, 0x1B22, 0x1B19), ".\\AI\\MiddleHighProcess.cpp");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00651AD0 XB1.2.1 0x82402D10 PC1.2 0x00651600 PC1.1 0x00641960 PC1.0 0x00641BA0 XB1.0 ?.
UInt16 MiddleHighProcess::GetCharControllerSaveSize(MobileObject* pmob)
{
    UInt16 isize = 0;
    bhkCharacterController* pcon = GetCharController();
    if (pcon && !pmob->IsDead(false))
    {
        isize = 0xC;
        if (pcon->iFlags & bhkCharacterController::CHASEBIP)
            isize = 0x18;
        isize += 0x2C;
        if (pmob->IsActor())
            isize += 0xC;
        else
            isize += 8;
        if (pSaveLoadGame->GetCurrentVersion() >= 0x77)
            isize += 8;
    }
    return isize;
}

// GLOBAL PC1.2.1 0x00B37038 XB1.2.1 ? PC1.2 0x00B37038 PC1.1 0x00AF6480 PC1.0 0x00ADD608 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAICombatFleeScoreThreshold;
// Combat range formulas.

// GLOBAL PC1.2.1 0x00B36A78 XB1.2.1 ? PC1.2 0x00B36A78 PC1.1 0x00AF5ACC PC1.0 0x00ADCFC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberActorsInCombatPlayer;

// Starts combat with the target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064BBC0 XB1.2.1 0x823F22F8 PC1.2 0x0064B830 PC1.1 0x0063AAD0 PC1.0 0x0063ACE0 XB1.0 ?.
bool MiddleHighProcess::EnterCombat(Actor* apActor, Actor* apTarget, bool absendalarm, bool abfleeing, bool abForceFlee, bool abIsAggressor, char acTeam, bool bforcecombat, bool bIgnoreDefensivePackage, bool abCastSpell)
{
    if (!apTarget)
        return false;
    if (apActor->GetCurrentProccesType() != apTarget->GetCurrentProccesType() && !apActor->Get3D())
        LowProcess::EnterCombat(apActor, apTarget, absendalarm, abfleeing, abForceFlee, abIsAggressor, acTeam, bIgnoreDefensivePackage, 0, 1);
    acTeam = abIsAggressor;
    TESPackage* pPack = GetPackageThatIsRunning();
    ClearMovementStoped();
    if (apActor->IsRestrained() || apActor->IsUnConscious())
        return false;
    if (apActor->GetRider())
        return false;
    if (apActor->GetCombatController() && apActor->GetCombatController()->IsActoraCombatTarget(apTarget))
        return false;
    if (!apActor->GetCombatController() && !bforcecombat)
    {
        float fscore = 0.0f;
        if (CombatController::ChooseStrategy(apActor, GetCurrentWeapon(true), apTarget, &fscore, 0, 1) == 7 && *fAICombatFleeScoreThreshold.GetFloatPtr() < fscore)
        {
            if ((apActor->GetHorse() || apActor->GetRider()) && apActor->GetCurrentPackage()
                && !Procedure_Action[pPack->ePROCEDURE_TYPE][GetProcedureIndexPackingRunning()])
                return false;
            apActor->InitiateFlee(apTarget, true, 1, 0, 0);
            if (apTarget == pPlayer)
                pPlayer->AddActorToPlayerCombatList(apActor);
            return true;
        }
    }
    if (apTarget == pPlayer && !bforcecombat)
    {
        if (pPlayer->GetNumberActorsInCombat() >= iNumberActorsInCombatPlayer.uValue.i)
            return false;
        pPlayer->ModNumberActorsInCombat(1);
    }
    bool btargetSwimming = apTarget->IsSwimming();
    if (!apActor->FightsInWater() && btargetSwimming)
        return false;
    if (apActor->SwimsOnly())
    {
        if (!btargetSwimming)
            return false;
        if (!GetProcessLevel() && !PathHigh::CheckForStraightPath(apActor, apActor->GetLocationOnReference(), apTarget->GetLocationOnReference()))
        {
            AStarGrid tempastar;
            if (tempastar.BuildFullPath(apActor->GetLocationOnReference(), apTarget->GetLocationOnReference(), apActor, false)
                && !tempastar.CheckEndPoints(apActor))
                return false;
        }
    }
    TESPackage* current = pPack;
    if (this->pCurrentPackage && this->pCurrentPackage->IsInterruptPackage())
        current = apActor->GetExtra()->GetPackageExtra();
    NiPoint3 dest = GetCurrentDestinationCoordinate(apActor, false);
    if (current && ((current->PackData.iPackFlags >> 22) & 1) && !bforcecombat && !bIgnoreDefensivePackage)
    {
        float fdistancepack = (float)current->GetLocationRadius();
        if (fdistancepack < 1.0f)
            fdistancepack = 600.0f;
        Actor* ptarg = dynamic_cast<Actor*>(pTarget);
        SInt8 type = pPack->GetPackType();
        if ((type == 1 || type == 2 || type == 7) && bCompleteMovement)
            dest = apActor->GetLocationOnReference();
        if (!(apTarget->GetDistanceFromPoint(dest) <= fdistancepack))
        {
            if (!(ptarg && ptarg->GetCombatController() && ptarg->GetCombatController()->IsActoraCombatTarget(apTarget))
                && !(ptarg == pPlayer && apTarget->GetCombatController() && apTarget->GetCombatController()->IsActoraCombatTarget(pPlayer)))
            {
                SetDetectAlert(1);
                return false;
            }
        }
        SetDetectAlert(0);
        apActor->EndDialogue();
        pSavedAquireObject = pAquireObject;
        pAquireObject = 0;
    }
    else if (!apActor->GetCombatController())
    {
        apActor->EndDialogue();
        pSavedAquireObject = pAquireObject;
        pAquireObject = 0;
        if (apActor->IsActoraGuard() || (apTarget->IsInCombat(true) && apTarget->GetCombatController()
            && apTarget->GetCombatController()->IsActoraCombatTarget(apActor)))
            acTeam = 0;
    }
    else if (apActor->GetCombatController()->IsActoraCombatTarget(apTarget))
        return true;
    SetIsAggressor(abIsAggressor);
    if (!Main::GetSceneIsComplex())
    {
        BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, apTarget);
        SpectatorEvent* pevent = 0;
        for (BSSimpleList<SpectatorEvent*>* phead = peventlist; phead;)
        {
            if (!phead->m_item)
                break;
            pevent = phead->m_item;
            phead = phead->m_pkNext;
            if (pevent && (pevent->IsActorInEvent(apTarget, 0)->bBadGuy || abIsAggressor))
                pevent->AddActorToEvent(apActor, abIsAggressor, -1);
            else
            {
                BSSimpleList<SpectatorEvent*>* ptemplist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, apActor);
                pevent = ptemplist->m_item;
                if (pevent)
                    pevent->AddActorToEvent(apTarget, !abIsAggressor, -1);
                else
                    pevent = 0;
                ptemplist->RemoveAll();
                delete ptemplist;
            }
        }
        if (!pevent)
        {
            pevent = new SpectatorEvent;
            pevent->eEventType = PTYPE_COMBAT;
            SpectatorEventsRunning.AddEvent(pevent);
            pevent->AddActorToEvent(apActor, abIsAggressor, -1);
            pevent->AddActorToEvent(apTarget, !abIsAggressor, -1);
        }
        peventlist->RemoveAll();
        delete peventlist;
    }
    SInt32 priority = 0;
    if (bforcecombat)
        priority = 0xC8;
    bool bchange = false;
    if (this->pCurrentPackage && (this->pCurrentPackage->GetPackType() == 4 || this->pCurrentPackage->GetForceUnequipWeapon()
        || this->pCurrentPackage->GetForceUnequipArmor()))
        bchange = true;
    apActor->StartCombat(apTarget, bforcecombat, acTeam, abfleeing, priority, abCastSpell);
    if (apTarget == pPlayer)
        pPlayer->AddActorToPlayerCombatList(apActor);
    if (bchange)
        ProcessRemoveWorn(apActor, false, false);
    return true;
}

// GLOBAL PC1.2.1 0x00B36AA0 XB1.2.1 ? PC1.2 0x00B36AA0 PC1.1 0x00AF5C98 PC1.0 0x00ADD098 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior;
// GLOBAL PC1.2.1 0x00B36A98 XB1.2.1 ? PC1.2 0x00B36A98 PC1.1 0x00AF5BE8 PC1.0 0x00ADCDD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior;

// Gives the package item to the target or places it at the location.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064C350 XB1.2.1 0x823F2EA0 PC1.2 0x0064BFC0 PC1.1 0x0063B210 PC1.0 0x0063B420 XB1.0 ?.
void MiddleHighProcess::ProcessEscort(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pTarget)
        SetTargetForPackage(apActor);
    ItemChange* pitem = apActor->GetItemBeingEscorted();
    if (!pitem && (!pTarget || (!pTarget->IsActor() && !apActor->HasObjectId(pTarget->GetFormID()))))
    {
        AddToProcedureIndexRunning(apActor, 1);
        if (!bCompleteMovement)
            EndMoveMessage(apActor);
        return;
    }
    {
        bool bIsActor = false;
        if (pTarget && pTarget->IsActor() && pTarget != apActor)
        {
            bIsActor = true;
            Actor* ptarg = dynamic_cast<Actor*>(pTarget);
            TESPackage* prun = ptarg->GetCurrentAIProcess()->pCurrentPackage;
            if (pTarget != pPlayer && (!prun || (prun->GetPackType() != 1 && !prun->GetIsCreated())))
            {
                SetProcedureIndexRunning(0);
                return;
            }
        }
        NiPoint3 diff = apActor->GetLocationOnReference() - apActor->GetLocationOnReference();
        float fwaitdistance = 0.0f;
        TESObjectREFR* pref = 0;
        if (bIsActor)
        {
            diff = apActor->GetLocationOnReference() - pTarget->GetLocationOnReference();
            pref = pTarget;
            SInt32 idistpack = pPack->GetPackageTarget()->GetTargValue();
            if (idistpack <= 0)
                idistpack = 200;
            if (pTarget == pPlayer)
                fwaitdistance = (float)idistpack;
            else if (apActor->GetParentCell()->GetInterior())
                fwaitdistance = fAIEscortWaitDistanceInterior.uValue.f;
            else
                fwaitdistance = (float)idistpack * fAIEscortWaitDistanceExterior.uValue.f;
        }
        if (pPack->GetPackageLocation() && pPack->IsActorAtLocation(apActor, false, -1.0f))
        {
            if (!bIsActor)
            {
                ItemChange* pescortedItem = apActor->GetItemBeingEscorted();
                if (pescortedItem)
                {
                    ExtraDataList* plist = 0;
                    if (pescortedItem->pExtraObjectList)
                        plist = pescortedItem->pExtraObjectList->m_item;
                    UInt32 id = 0;
                    if (plist && plist->GetReferencePointer())
                        id = plist->GetReferencePointer()->GetFormID();
                    TESObjectREFR* ref = pPack->GetPackageLocation()->GetLocReference();
                    if (!ref)
                        ref = (TESObjectREFR*)pGenericLocation;
                    if (ref && ref->HasContainer())
                        apActor->PutItemInReference(pescortedItem->GetContainerObject(), plist, ref, pPack->GetPackageTarget()->GetTargValue(), id);
                    else
                    {
                        if (pescortedItem->pExtraObjectList)
                            plist = pescortedItem->pExtraObjectList->m_item;
                        NiPoint3* ppoint = 0;
                        if (pPack->GetPackageLocation())
                        {
                            TESObjectREFR* pcont = pPack->GetPackageLocation()->GetLocReference();
                            if (!pcont)
                                pcont = (TESObjectREFR*)pGenericLocation;
                            if (pcont && (pcont->GetObjectReference() == pXMarker || pcont->GetObjectReference() == pXMarkerHeading))
                            {
                                NiPoint3 point = pcont->GetLocationOnReference();
                                ppoint = new NiPoint3(point.x, point.y, point.z);
                            }
                        }
                        apActor->DropObject(pescortedItem->GetContainerObject(), plist, pPack->GetPackageTarget()->GetTargValue(), ppoint, 0);
                    }
                    delete pescortedItem;
                }
                AddToProcedureIndexRunning(apActor, 1);
            }
            else if (diff.Length() <= fwaitdistance)
            {
                AddToProcedureIndexRunning(apActor, 1);
                Actor* pact = (Actor*)pTarget;
                if (pact->GetCurrentAIProcess()->GetPackageThatIsRunning())
                {
                    pact->GetCurrentAIProcess()->AddToProcedureIndexRunning(apActor, 1);
                    if (pact->GetCurrentAIProcess()->GetPackageThatIsRunning()->GetIsCreated())
                    {
                        delete pact->GetCurrentAIProcess()->GetPackageThatIsRunning();
                        pact->GetCurrentAIProcess()->pCurrentPackage = 0;
                        pact->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                        if (pact->IsMoving())
                            pact->EndMovement();
                        CheckforNewPackage(apActor, false);
                        return;
                    }
                }
            }
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return;
        }
        if (bIsActor)
        {
            NiPoint3 actorOffset = apActor->GetLocationOnReference() - pPack->GetLocationCoord(apActor);
            NiPoint3 targetOffset = pref->GetLocationOnReference() - pPack->GetLocationCoord(apActor);
            if ((diff.Length() > fwaitdistance && actorOffset.Length() <= targetOffset.Length())
                || (pref != pPlayer && ((Actor*)pref)->GetCurrentPackage()
                    && ((Actor*)pref)->GetCurrentPackage()->IsInterruptPackage()))
            {
                if (!this->bCompleteMovement)
                {
                    SetCurrentMovementComplete(1);
                    AddToProcedureIndexRunning(apActor, -1);
                    return;
                }
            }
        }
        if (this->bCompleteMovement)
        {
            if (!bIsActor || diff.Length() <= fwaitdistance)
            {
                if (!SetupPathFinding(apActor, pPack->GetLocationCoord(apActor), pPack->GetLocationCell(apActor), pPack->GetLocationWorld(apActor)))
                    return;
            }
            if (this->bCompleteMovement)
                return;
        }
        TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
        float fhour = appCalendar.GetHour();
        if (fhour < apActor->GetLastTimeProcessed())
            fhour += 24.0f;
        float ftimedelta = fhour - apActor->GetLastTimeProcessed();
        float scale = ptimescale->GetValue();
        ftimedelta = 3600.0f / scale * ftimedelta;
        MoveActorTowardsGoalTimeDelta(apActor, pPack->GetLocationCoord(apActor), pPack->GetLocationCell(apActor), pPack->GetLocationWorld(apActor), ftimedelta, pPack->GetRadiusofPackage(apActor, 1));
        return;
    }
}

// GLOBAL PC1.2.1 0x00B36B28 XB1.2.1 0x82A71AF4 PC1.2 0x00B36B28 PC1.1 0x00AF5A7C PC1.0 0x00ADD0B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDistanceRadiusMinLocation;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00652210 XB1.2.1 0x823F16A8 PC1.2 0x00651D40 PC1.1 0x0063A390 PC1.0 0x0063A5A0 XB1.0 ?.
bool MiddleHighProcess::ProcessActivate(Actor* apActor, bool abInterateindex)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pTarget || pTarget->GetDelete())
        SetTargetForPackage(apActor);
    if (!pTarget)
    {
        AddToProcedureIndexRunning(apActor, 1);
        return false;
    }
    {
        TESObjectREFR* pref = pPack->GetLocationReference(apActor);
        if (pref && pref->IsFurniture()
            && (pTarget->GetObjectReference() == pXMarkerHeading || pTarget->GetObjectReference() == pXMarker))
        {
            SetActionHeadTrackTarget(pref);
            return true;
        }
    }
    if (pPack->GetPackType() == 9)
    {
        SInt32 iambushdistance = (SInt32)pTarget->GetDistanceFromPoint(pPack->GetLocationCoord(apActor));
        if ((float)iambushdistance > (float)pPack->GetLocationRadius() + 300.0f)
            AddToProcedureIndexRunning(apActor, -1);
    }
    bool batRef = false;
    DoorTeleportData* pTel = pTarget->GetTeleport();
    if (pTel)
    {
        NiPoint3 dist = pTarget->GetLinkedDoorTeleportPosition() - apActor->GetLocationOnReference();
        if (dist.Length() <= (float)iAIDistanceRadiusMinLocation.uValue.i)
            batRef = true;
    }
    else if (pTarget->IsFurniture() && GetSitSleepState())
        batRef = true;
    else if (pTarget->IsFurniture() && !GetSitSleepState() && pTarget->GetMarkerUsed(cCurrentFurnitureIndex) && !bCompleteMovement)
    {
        pCurrentFurniture = 0;
        FurnitureMarker.SetHeading(0.0f);
        FurnitureMarker.SetNumber(0);
        FurnitureMarker.SetPosition(NiPoint3::ZERO);
        cCurrentFurnitureIndex = 0x7F;
        EndMoveMessage(apActor);
        pTarget = 0;
        return false;
    }
    else if (pPack->IsActorAtRefTarget(apActor))
        batRef = true;
    if (!batRef)
    {
        if (!DidPathingFail())
        {
            if (!apActor->GetHorse() && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING))
            {
                apActor->InitiateGetUpPackage();
                return true;
            }
            if (this->bCompleteMovement)
            {
                DoorTeleportData* pTeleport = pTarget->GetTeleport();
                if (!pTeleport)
                {
                    if (!SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                        return false;
                }
                else if (pTarget->IsFurniture())
                {
                    UInt32 iindex = 0;
                    NiPoint3 point = apActor->GetLocationOnReference();
                    if (pTarget->GetClosestFreeMarker(point, 1, 1, FurnitureMarker, iindex))
                    {
                        if (!SetupPathFinding(apActor, *(NiPoint3*)&FurnitureMarker, pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                            return false;
                        this->cCurrentFurnitureIndex = (UInt8)iindex;
                    }
                    else
                    {
                        pCurrentFurniture = 0;
                        FurnitureMarker.SetHeading(0.0f);
                        FurnitureMarker.SetNumber(0);
                        FurnitureMarker.SetPosition(NiPoint3::ZERO);
                        cCurrentFurnitureIndex = 0x7F;
                        EndMoveMessage(apActor);
                        pTarget = 0;
                        return false;
                    }
                }
                else if (!SetupPathFinding(apActor, pTarget->GetLinkedDoorTeleportPosition(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                    return false;
            }
            if (!this->bCompleteMovement)
            {
                {
                    TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
                    float fhour = appCalendar.GetHour();
                    if (fhour < apActor->GetLastTimeProcessed())
                        fhour += 24.0f;
                    float ftimedelta = fhour - apActor->GetLastTimeProcessed();
                    TESObjectREFR* pobj = pTarget;
                    float scale = ptimescale->GetValue();
                    MoveActorTowardsGoalTimeDelta(apActor, pobj->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace(), 3600.0f / scale * ftimedelta, (pPack->GetRadiusofPackage(apActor, 2)));
                }
                if (apActor->GetCurrentProccesType() != PROCESS_TYPE_MIDDLE_HIGH || apActor->GetDesiredProcessLevel() != PROCESS_TYPE_MIDDLE_HIGH)
                    return false;
                batRef = pPack->IsActorAtRefTarget(apActor);
            }
        }
        if (!batRef && !DidPathingFail())
            return false;
    }
    if (!this->bCompleteMovement)
        EndMoveMessage(apActor);
    if (this->pCurrentPackage->GetPackType() == 0x12 && DidPathingFail())
    {
        apActor->EndDialogue();
        return false;
    }
    {
        TESObjectREFR* pobj = pTarget;
        if (abInterateindex)
        {
            if (!DidPathingFail() && !((UInt8)(pPack->PackData.iPackFlags >> 2) & 1))
                AddToProcedureIndexRunning(apActor, 1);
            if (!DidPathingFail())
            {
                if (pTarget->IsFurniture())
                {
                    if (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
                    {
                        AddToProcedureIndexRunning(apActor, 1);
                        SetTargetActivated(1);
                        return true;
                    }
                    if (!SitOrSleep(apActor))
                    {
                        AddToProcedureIndexRunning(apActor, 1);
                        EndMoveMessage(apActor);
                        return true;
                    }
                }
                else if (pAquireObject)
                    pTarget->Activate(apActor, 1, ((ObjectstoAquire*)pAquireObject)->pObject, 1);
                else if (!pTarget->IsActor() && !pTarget->Activate(apActor, 1, 0, 1) && ((UInt8)(pPack->PackData.iPackFlags >> 2) & 1))
                    AddToProcedureIndexRunning(apActor, -1);
            }
        }
        else if (!DidPathingFail())
        {
            if (pTarget->IsFurniture())
            {
                if (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
                {
                    SetTargetActivated(1);
                    return true;
                }
                if (!SitOrSleep(apActor))
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    EndMoveMessage(apActor);
                    return true;
                }
            }
            else if (pAquireObject)
                pTarget->Activate(apActor, 0, ((ObjectstoAquire*)pAquireObject)->pObject, 1);
            else
                pTarget->Activate(apActor, 0, 0, 1);
        }
        if (pobj)
            pobj->RunScript();
    }
    if (pAquireObject)
        ::operator delete((void*)pAquireObject);
    pAquireObject = 0;
    pTarget = 0;
    if (DidPathingFail())
        return false;
    return true;
}

UInt32 GetNewCollisionSystemGroup();

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064CB10 XB1.2.1 0x823F4040 PC1.2 0x0064C780 PC1.1 0x0063B980 PC1.0 0x0063BB90 XB1.0 ?.
bool MiddleHighProcess::CheckforNewPackage(Actor* apActor, bool abFlag)
{
    if (apActor->IsInCombat(true) || apActor->IsinDialogue() || apActor->IsAlarmed() || apActor->IsRunningRunOnce())
        return false;
    UInt32 state = GetSitSleepState();
    if (state != 0 && state != 4 && state != 9)
        return false;
    if (pRunOncePackage)
        SetRunOncePackage(0);
    float fhour = appCalendar.GetHour();
    bool bnewPackage = false;
    TESPackage* prev = apActor->GetCurrentPackage();
    bool bRedress = false;
    if (prev)
    {
        if (prev->GetPackType() == 4)
            bRedress = true;
        else
        {
            UInt32 flags = prev->PackData.iPackFlags;
            if (((flags >> 20) & 1) ? true : false)
                bRedress = true;
            else if (((flags >> 21) & 1) ? true : false)
                bRedress = true;
        }
    }
    if (abFlag || !pCurrentPackage || iHourPackageEvaluated != (SInt32)fhour)
    {
        bnewPackage = LowProcess::CheckforNewPackage(apActor, abFlag);
        iHourPackageEvaluated = (SInt32)fhour;
        if (bnewPackage)
        {
            SetContinuingPackage(0);
            SetCurrentActionComplete(0);
            SetTargetActivated(0);
            BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
            while (list->m_pkNext || list->m_item)
            {
                ObjectstoAquire* pobj = list->m_item;
                if (pobj)
                    delete pobj;
                list->Remove(pobj);
            }
            if (bRedress)
            {
                TESNPC* pnpc = dynamic_cast<TESNPC*>(apActor->GetObjectReference());
                TESCreature* pcreature = dynamic_cast<TESCreature*>(apActor->GetObjectReference());
                bool abweararmor = true;
                bool abwearweapon = true;
                TESPackage* pPack = this->pCurrentPackage;
                if (pPack)
                {
                    UInt32 flags = pPack->PackData.iPackFlags;
                    if (((flags >> 20) & 1) ? true : false)
                        abweararmor = false;
                    if (((flags >> 21) & 1) ? true : false)
                        abwearweapon = false;
                }
                if (pnpc)
                    pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, false, true);
                else if (pcreature)
                    pcreature->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
            }
        }
    }
    return bnewPackage;
}

// Runs the alarm package procedure.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0064F400 XB1.2.1 0x823FADE8 PC1.2 0x0064EF90 PC1.1 0x0063D7C0 PC1.0 0x0063DA30 XB1.0 ?.
void MiddleHighProcess::ProcessAlarm(Actor* apActor)
{
    AlarmPackage* ppack = (AlarmPackage*)this->pCurrentPackage;
    TESObjectREFR* pcrimeAct = ppack->GetPackageTarget()->GetTargReference();
    bool bcombatflag = false;
    if (!apActor->GetClass()->IsGuard())
    {
        for (BSSimpleList<Crime*>* plist = ppack->GetCrimeList(); plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            Crime* pcrime = plist->GetItem();
            TESObjectREFR* pcrimeRef = pcrime->GetCrimeTarget();
            Actor* pactor = 0;
            if (pcrimeRef && pcrimeRef->IsActor())
                pactor = dynamic_cast<Actor*>(pcrimeRef);
            if (!pcrime->GetReportedflag())
                pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), (float)iCrimeAlarmRecDistance.uValue.i, apActor->GetLocationOnReference(), (float)iCrimeAlarmRecDistance.uValue.i, HighProcess::FindDoorsToSendYellAlarm, (intptr_t)pcrime);
            if (!bcombatflag)
            {
                if ((SInt32)pcrime->GetCrimeType() > TESPackage::CRIME_TYPE_TRESPASS)
                {
                    if (pactor && AiFormulas::WantsEngageCombat(apActor->GetDisposition((Actor*)pcrimeAct), apActor->GetDisposition(pactor), apActor->GetActorValue(ActorValue::AGGRESSION), apActor->GetDistanceFromReference(pcrimeAct, 0), 1, 0, 0, 100) > 0)
                        bcombatflag = true;
                }
                else if (AiFormulas::WantsEngageCombat(apActor->GetDisposition((Actor*)pcrimeAct), 0, apActor->GetActorValue(ActorValue::AGGRESSION), apActor->GetDistanceFromReference(pcrimeAct, 0), 0, 0, 0, 100) > 0)
                    bcombatflag = true;
            }
        }
        if (bcombatflag)
        {
            EnterCombat(apActor, (Actor*)pcrimeAct, 0, 0, 0, 0, 0, 0, 0, 1);
            return;
        }
        AddToProcedureIndexRunning(apActor, 3);
    }
    else
        AddToProcedureIndexRunning(apActor, 1);
}

// Restores the collision of the rider and the horse after dismounting.
// Runs the dismount procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00655BF0 XB1.2.1 0x823FF610 PC1.2 0x00655720 PC1.1 0x0063F4E0 PC1.0 0x0063F720 XB1.0 ?.
bool MiddleHighProcess::DismountTheHorse(Actor* apActor)
{
    Creature* phorse = apActor->GetHorse();
    if (!phorse)
        return false;
    if (phorse->GetCurrentAIProcess() && phorse->GetCurrentAIProcess()->GetPackageThatIsRunning() && phorse->GetCurrentAIProcess()->GetPackageThatIsRunning()->GetPackType() == 0x1E)
        return true;
    BaseProcess* phorseProcess = phorse->GetCurrentAIProcess();
    Animation* phorseAnim = phorse->GetAnimation();
    Animation* panim = apActor->GetAnimation();
    NiNode* phorse3D = (NiNode*)phorse->Get3D();
    NiNode* prider3D = (NiNode*)apActor->Get3D();
    if (!phorse3D || !prider3D)
    {
        phorse->SetRider(0);
        apActor->SetHorse(0);
        return false;
    }
    switch (cSitSleepState)
    {
    default:
        phorse->SetRider(0);
        apActor->SetHorse(0);
        return false;
    case 5:
    {
        if (phorseAnim->SpecialIdleLoaded() && (!panim->GetCurrentSequence(AGS_LOWER_BODY)
            || ((NiControllerSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY))->GetState() == 1))
        {
            phorseAnim->cSkipNextBlend = 1;
            phorseAnim->SpecialIdlePlay(phorse);
            phorseAnim->cSkipNextBlend = 1;
            apActor->SetChaseBip(false);
            return true;
        }
        if (!phorseAnim->SpecialIdleDonePlaying())
            return true;
        SetSitSleepState(apActor, SIT_SLEEP_NORMAL, 0, 0x7F);
        NiPoint3 entryPoint = phorse->GetEntryPoint();
        apActor->SetPosition(entryPoint);
        panim->ClearDelta();
        apActor->SetHorse(0);
        phorse->SetRider(0);
        phorse->ReloadTargets(false);
        Animation* priderAnim = apActor->GetAnimation();
        if (priderAnim)
            priderAnim->UpdateBipOnly(priderAnim->GetTime(), 0, 1);
        AddToProcedureIndexRunning(apActor, 1);
        {
            NiNode* node;
            bhkCharacterController* pcon;
            if (apActor == pPlayer)
            {
                pPlayer->ClearSitHeadingDelta();
                node = (NiNode*)phorse->Get3D();
                pcon = phorse->GetCharController();
            }
            else
            {
                node = (NiNode*)apActor->Get3D();
                pcon = apActor->GetCharController();
            }
            UInt32 group = GetNewCollisionSystemGroup();
            pcon->SetCollisionGroup(group);
            bhkWorld::SetGroup(node, group, true, false);
        }
        phorse->GetCurrentAIProcess()->AddToProcedureIndexRunning(phorse, 1);
        phorse->SetPackageStartLocation(phorse->GetWorldSpace(), phorse->GetParentCell(), phorse->GetLocationOnReference(), phorse->GetData()->Angle.z);
        return true;
    }
    case 4:
    {
        phorse->ClearMoveMode(0x3F);
        phorseProcess->SetSitSleepState(phorse, SIT_SLEEP_WANT_TO_STAND, 0, 0x7F);
        SetSitSleepState(apActor, SIT_SLEEP_WANT_TO_STAND, 0, 0x7F);
        TESIdleForm* pidle = pIdleManager->GetIdleToPlay(phorse, pCurrentFurniture);
        phorseProcess->SetSitSleepState(phorse, SIT_SLEEP_NORMAL, 0, 0x7F);
        if (!pidle)
        {
            phorse->SetRider(0);
            phorseProcess->pCurrentPackage = 0;
            apActor->SetHorse(0);
            SetSitSleepState(apActor, SIT_SLEEP_NORMAL, this->pCurrentFurniture, 0x7F);
            {
                NiNode* node;
                bhkCharacterController* pcon;
                if (apActor == pPlayer)
                {
                    pPlayer->ClearSitHeadingDelta();
                    node = (NiNode*)phorse->Get3D();
                    pcon = phorse->GetCharController();
                }
                else
                {
                    node = (NiNode*)apActor->Get3D();
                    pcon = apActor->GetCharController();
                }
                UInt32 group = GetNewCollisionSystemGroup();
                pcon->SetCollisionGroup(group);
                bhkWorld::SetGroup(node, group, true, false);
            }
            apActor->SetChaseBip(false);
            return false;
        }
        phorseAnim->SpecialIdleQueue(pidle, pidle->GetIdleAnimGroupSection());
        return true;
    }
    }
}

// The hand may also hold a torch, and the sheath may contain a scabbard.
// Detaching either leaves a hole in NiNode's child array.
static NiAVObject* FindAttachedWeapon(NiNode* apBone, BipedAnim* apBiped, TESObjectWEAP* apWeapon)
{
    if (!apBiped)
        return BipedAnim::FindNamedWeapon(apBone, apWeapon);

    BIPOBJECT* slot = apBiped->GetBipObject(BO_WEAPON);
    if (slot->pParent != apWeapon || !slot->pPartClone)
        return 0;
    for (UInt32 i = 0; i < apBone->GetArrayCount(); ++i)
    {
        NiAVObject* child = apBone->GetAt(i);
        if (child == slot->pPartClone)
            return child;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00656270 XB1.2.1 0x823FFF78 PC1.2 0x00655DA0 PC1.1 0x0063FAD0 PC1.0 0x0063FD10 XB1.0 ?.
void MiddleHighProcess::ForceWeaponDrawnSheathed(bool abDrawn, BipedAnim* apBiped, Animation* apAnim, Actor* apActor)
{
    ForceBoneScale();
    if (pWeapon)
    {
        TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(pWeapon->GetContainerObject());
        NiNode* pweaponBone = bWeaponBow ? GetTorchBone(apBiped) : GetWeaponBone(apBiped);
        NiNode* pweaponLocation = GetSheathedWeaponBone(apBiped);
        if (pweaponBone && weapon)
        {
            if (pweaponLocation)
            {
                NiNode* source = abDrawn ? pweaponLocation : pweaponBone;
                NiNode* destination = abDrawn ? pweaponBone : pweaponLocation;
                NiAVObject* pobj = FindAttachedWeapon(source, apBiped, weapon);
                if (pobj)
                    destination->AttachChild(pobj, true);
                else
                    pobj = FindAttachedWeapon(destination, apBiped, weapon);
                if (pobj)
                {
                    NiMatrix3 rot = NiMatrix3::IDENTITY;
                    NiPoint3 pos = NiPoint3::ZERO;
                    switch (weapon->GetWeaponType())
                    {
                    case WEAPON_STAFF:
                        if (!abDrawn)
                            rot.MakeXRotation(3.1415927f);
                        break;
                    case WEAPON_MARKSMAN_BOW:
                        if (!abDrawn)
                        {
                            rot.MakeXRotation(0.1164658219f);
                            pos.y = 26.726f;
                        }
                        break;
                    }
                    pobj->SetRotate(rot);
                    pobj->SetTranslate(pos);
                }
            }
            else if (!abDrawn)
            {
                if (!pSaveLoadGame->GetLoading())
                {
                    // Unequipping removes the model through its owner and can be declined.
                    apActor->UnEquipObject(weapon, 1, 0, false, false, false);
                }
                else if (NiAVObject* attached = FindAttachedWeapon(pweaponBone, apBiped, weapon))
                {
                    // Inventory retains the worn item. Clear the visual slot so the next
                    // rebuild can load its model again when a sheath is available.
                    if (apBiped)
                        apBiped->RemovePart(apBiped->GetBipObject(BO_WEAPON), true, 0);
                    else
                    {
                        SetDeviceThreadMode(3);
                        BSShaderManager::GetShadowSceneNode(0)->RemoveObject(attached);
                        pweaponBone->DetachChild(attached);
                        SetDeviceThreadMode(2);
                        pModelLoader->ReleaseFile(weapon->GetModel());
                    }
                }
            }
        }
    }
    if (apActor->IsNpc() && apAnim && !Tile::GetMenuByClass(Interface::eRaceSexMenu))
    {
        if (abDrawn)
            apAnim->LoadPowerAttacks(apActor, 0);
        else
            apAnim->FreePowerAttacks();
    }
    apActor->SetHavokWeapon(abDrawn);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00650D20 XB1.2.1 0x824008F0 PC1.2 0x00650850 PC1.1 0x00639980 PC1.0 0x00639B80 XB1.0 ?.
void MiddleHighProcess::RemoveAndAttachItems(MobileObject* apMob)
{
    Actor* pactor = dynamic_cast<Actor*>(apMob);
    if (!pactor)
        return;
    if (!pactor->GetUseWeaponShield())
        return;
    InventoryChanges* pinventory = apMob->GetExtra()->GetContainerChanges();
    if (!pinventory)
        return;
    if (IsCurrentWeaponBow())
        pactor->ReloadTargets(false);
    SetCurrentWeapon(pinventory->GetWornItem(BO_WEAPON, false), 0);
    SetCurrentAmmo(pinventory->GetWornItem(BO_QUIVER, false));
    SetCurrentShield(pinventory->GetWornItem(BO_SHIELD, false));
    SetCurrentTorch(pinventory->GetWornItem(BO_TORCH, false));
    apMob->RemoveWeapon();
    if (pWeapon)
        apMob->AttachWeapon((TESObjectWEAP*)pWeapon->GetContainerObject());
    apMob->RemoveAmmo();
    if (pAmmo)
        apMob->AttachAmmo((TESAmmo*)pAmmo->GetContainerObject());
    apMob->RemoveShield(0);
    if (pShield)
        apMob->AttachShield((TESObjectARMO*)pShield->GetContainerObject());
    apMob->RemoveTorch();
    if (pTorch)
        apMob->AttachTorch((TESObjectLIGH*)pTorch->GetContainerObject());
    Actor* pmobAsActor = dynamic_cast<Actor*>(apMob);
    if (pmobAsActor)
    {
        TESForm* item = 0;
        if (pShield)
            item = pShield->GetContainerObject();
        else if (pTorch)
            item = pTorch->GetContainerObject();
        TESBoundObject* pobject = (TESBoundObject*)item;
        pmobAsActor->CheckShieldTorch(pobject, 1);
    }
    ItemChange* pleftRing = pinventory->GetWornItem(BO_LEFT_RING, false);
    ItemChange* prightRing = pinventory->GetWornItem(BO_RIGHT_RING, false);
    ItemChange* pamulet = pinventory->GetWornItem(BO_AMULET, false);
    apMob->RemoveRing(true);
    if (pleftRing)
    {
        apMob->AttachRing((TESObjectCLOT*)pleftRing->GetContainerObject(), true);
        delete pleftRing;
    }
    apMob->RemoveRing(false);
    if (prightRing)
    {
        apMob->AttachRing((TESObjectCLOT*)prightRing->GetContainerObject(), false);
        delete prightRing;
    }
    apMob->RemoveAmulet();
    if (pamulet)
    {
        apMob->AttachAmulet((TESObjectCLOT*)pamulet->GetContainerObject());
        delete pamulet;
    }
}

// Resolves the form IDs read by the load.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006516D0 XB1.2.1 0x82401D30 PC1.2 0x00651200 PC1.1 0x00640F10 PC1.0 0x00641150 XB1.0 ?.
void MiddleHighProcess::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob)
{
    Actor* pactor = dynamic_cast<Actor*>((MobileObject*)pmob);
    LowProcess::InitLoadGame(aiFlags, aiOldFlags, pmob);
    if (pRunOncePackage && (aiFlags & CHANGE_ACTOR_RUNONCE_PACKAGE))
        this->pRunOncePackage->InitLoadGame();
    UInt32 icommandingActorID = (UInt32)(uintptr_t)pCommandingActor;
    if (icommandingActorID)
        pCommandingActor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(icommandingActorID));
    UInt32 ifurnitureID = (UInt32)(uintptr_t)pCurrentFurniture;
    if (ifurnitureID)
        this->pCurrentFurniture = (TESObjectREFR*)dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(ifurnitureID));
    UInt32 icurrentSpellID = (UInt32)(uintptr_t)pCurrentSpell;
    if (icurrentSpellID)
        pCurrentSpell = (MagicItem*)MagicItem::GetMagicItemByNumericID(icurrentSpellID);
    UInt32 idesiredTargetID = (UInt32)(uintptr_t)pDesiredTarget;
    if (idesiredTargetID)
        pDesiredTarget = MagicTarget::GetMagicTargetByNumericID(idesiredTargetID);
    ActiveEffect::InitLoadGameActiveEffectList(pActiveEffectList, pactor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x65)
    {
        BSSimpleList<TESObjectREFR*>* plastList = 0;
        BSSimpleList<TESObjectREFR*>* plist = &DeadDetectList;
        while (plist && !plist->IsEmpty())
        {
            TESObjectREFR* item = plist->m_item;
            bool bRemove = true;
            if (item)
            {
                TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)item));
                if (pref)
                {
                    plist->m_item = pref;
                    bRemove = false;
                }
            }
            if (bRemove)
            {
                if (!plastList)
                    plist->RemoveHead();
                else
                {
                    plastList->Remove(item);
                    plist = plastList->m_pkNext;
                }
            }
            else
            {
                plastList = plist;
                plist = plist->m_pkNext;
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        UInt32 icurrentPackageSpellID = (UInt32)(uintptr_t)pCurrentPackageSpell;
        if (icurrentPackageSpellID)
            pCurrentPackageSpell = (MagicItem*)MagicItem::GetMagicItemByNumericID(icurrentPackageSpellID);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00651880 XB1.2.1 0x82402830 PC1.2 0x006513B0 PC1.1 0x00641720 PC1.0 0x00641960 XB1.0 ?.
void MiddleHighProcess::Revert(UInt32 aiFlags, MobileObject* pmob)
{
    Actor* pactor = dynamic_cast<Actor*>(pmob);
    MiddleLowProcess::Revert(aiFlags, pmob);
    if (aiFlags & CHANGE_REFR_INVENTORY)
    {
        if (pWeapon)
        {
            TESBoundObject* type = (TESBoundObject*)pWeapon->GetContainerObject();
            TESObjectWEAP* pweap = dynamic_cast<TESObjectWEAP*>(type);
            if ((UInt8)pweap->GetWeaponType() == 5)
                pactor->ReloadTargets(false);
        }
        SetCurrentWeapon(0, 0);
        SetCurrentAmmo(0);
        SetCurrentShield(0);
        SetCurrentTorch(0);
        pCurrentWeaponEffect = 0;
    }
    if (aiFlags & CHANGE_ACTOR_RUNONCE_PACKAGE)
    {
        if (pRunOncePackage && pRunOncePackage->GetIsCreated())
            pSaveLoadGame->DeleteForm(this->pRunOncePackage);
        this->pRunOncePackage = 0;
    }
    if (pSaveLoadGame->GetRevertBefore())
    {
        if ((aiFlags & CHANGE_REFR_ANIMATION) && pAnimation)
            this->pAnimation->Revert((Actor*)pmob);
        ActiveEffect::RevertActiveEffectList(pActiveEffectList, pactor);
        if (pactor)
            EndMoveMessage(pactor);
        bWantWeaponDrawn = 0;
        SetSitSleepState(pactor, SIT_SLEEP_NORMAL, 0, 0x7F);
        pCurrentFurniture = 0;
        cCurrentFurnitureIndex = 0x7F;
        DeadDetectList.RemoveAll();
        bWeaponBow = 0;
        bWeaponStaff = 0;
        iSoul = -1;
        pCommandingActor = 0;
        pLastBoundWeapon = 0;
        fWeaponValue = -1.0f;
        pPathSystem = 0;
        iRunOnceProcedureIndex = 0;
        bWeaponDrawn = 0;
        iNumberItemsActivate = 0;
        fPursueTimer = 0.0f;
        bBeenAttacked = 0;
        fTorchEvalTimer = 0.0f;
        eUseItem = POTYPE_NONE;
        fEquippedWeight = 0.0f;
        bCheckMagicNode = 0;
        pCurrentWeaponEffect = 0;
        fAlphaMult = 1.0f;
        fScriptRefractPower = 0.0f;
        uiFlareFlags = 0;
        bRefreshFlareFlags = false;
        bDoneOnce = 1;
        fEssentialDownTimer = 0.0f;
        bPickPocketed = 0;
        bDoneClothesChange = 0;
        bRefreshMagicShaderEffects = false;
        pSavedAquireObject = 0;
        bDetectLifeDetected = 0;
        RefListChairBed.RemoveAll();
        if (pAttachedArrowList)
        {
            this->pAttachedArrowList->RemoveAll();
            delete pAttachedArrowList;
            pAttachedArrowList = 0;
        }
    }
}

// Whether paths are built in the background.
// GLOBAL PC1.2.1 0x00B15800 XB1.2.1 0x82A75108 PC1.2 0x00B15800 PC1.1 0x00AFE9AC PC1.0 0x00AE512C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseBackgroundPathing;

// The path space holding a point of a cell or worldspace.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void* GetPathSpace(TESObjectCELL* cell, TESWorldSpace* world, NiPoint3* pos)
{
    void* space = 0;
    if (cell)
    {
        space = cell->GetSubSpaceForPoint(*pos);
        if (!space)
            space = cell;
    }
    else if (world)
    {
        space = world->GetSubSpaceForPoint(*pos);
        if (!space)
            space = world;
    }
    return space;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064CD60 XB1.2.1 0x823F43D8 PC1.2 0x0064C9D0 PC1.1 0x00637350 PC1.0 0x006375C0 XB1.0 ?.
bool MiddleHighProcess::SetupPathFinding(Actor* apActor, NiPoint3 aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld)
{
    if (apDestIntCell && !apDestIntCell->GetInterior())
        apDestIntCell = 0;
    bool bsuccess = false;
    if (!this->GetPackageThatIsRunning() && !apActor)
        return true;
    if (!apDestIntCell && !apDestWorld)
        return true;
    TESObjectCELL* pactorintcell = apActor->GetParentCell();
    TESWorldSpace* pactorworld = apActor->GetWorldSpace();
    if ((!pactorintcell || !pactorintcell->GetInterior()) && !pactorworld)
        return true;
    bool changed = false;
    TESForm* pactorspace = apActor->GetSpace();
    if (pactorspace != GetPathSpace(apDestIntCell, apDestWorld, &aDestPoint))
        changed = true;
    NiPoint3 pdestPoint = aDestPoint;
    TESObjectREFR* ptarget = (TESObjectREFR*)this->GetTarget();
    if (!apActor->IsSwimming() && ptarget && ptarget->IsActor() && ((Actor*)ptarget)->IsSwimming())
        pdestPoint.z = pdestPoint.z - apActor->GetHeight();
    if (this->pPathSystem && !changed)
    {
        this->pPathSystem->ExtendPathToNewTarget(apActor, pdestPoint);
        bsuccess = true;
    }
    else
    {
        if (!this->pPathSystem)
            this->CreatePathSystem();
        else
            this->pPathSystem->ClearLowPathTargets();
        bool built = false;
        bool bPending = false;
        if (bUseBackgroundPathing.uValue.b)
        {
            pPathBuilder->BuildPathForActor(apActor, apDestIntCell, apDestWorld, pdestPoint, pPlayer->IsSleepingorResting());
            bool bgoodpath = false;
            if (!pPathBuilder->CheckPathForActor(apActor, bgoodpath))
                bPending = true;
            else
                built = bgoodpath;
        }
        else
            built = this->pPathSystem->BuildLowPathForActor(apActor, pdestPoint, apDestIntCell, apDestWorld);
        if (!bPending)
        {
            if (built)
            {
                bsuccess = true;
                aDestPoint = this->pPathSystem->GetCurrentLowTargetCoord();
                this->pPathSystem->BuildPathToPoint(apActor, aDestPoint, false);
            }
            else
                apActor->InitiateMovementBlockedPackage(0, 0);
        }
    }
    if (this->pPathSystem)
        this->pPathSystem->SetPathingFailed(false);
    if (bsuccess)
        this->bCompleteMovement = 0;
    return bsuccess;
}

// Runs a package that uses or acquires its target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064F900 XB1.2.1 0x823FBC58 PC1.2 0x0064F430 PC1.1 0x0063DC10 PC1.0 0x0063DE80 XB1.0 ?.
void MiddleHighProcess::ProcessAquire(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return;
    SInt32 ainumb = 1;
    if (pPack->GetPackageTarget() && pPack->GetPackageTarget()->GetTargValue())
        ainumb = pPack->GetPackageTarget()->GetTargValue();
    PackageTarget* ptarg = pPack->GetPackageTarget();
    if (!pPack->GetPackType() && ptarg && (ptarg->GetTargObjectType() == 0x15 || ptarg->GetTargObjectType() == 0x16))
    {
        ProcessActivate(apActor, true);
        if ((SInt32)iCurrentProcedureIndex <= 1)
            return;
        BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
        if ((list->m_pkNext || list->GetItem()) ? true : false)
        {
            AddToProcedureIndexRunning(apActor, -1);
            pAquireObject = (ObjectstoAquire*)list->m_item;
            list->Remove((ObjectstoAquire*)pAquireObject);
            pTarget = ((ObjectstoAquire*)pAquireObject)->pRef;
            return;
        }
        AddToProcedureIndexRunning(apActor, 1);
        if (apActor->IsNpc())
        {
            TESNPC* pnpc = dynamic_cast<TESNPC*>(static_cast<TESBoundObject*>(apActor->GetObjectReference()));
            if (pnpc)
                pnpc->InitDefaultWorn(apActor, true, true, false, true);
        }
        else
        {
            TESCreature* pcrea = dynamic_cast<TESCreature*>(static_cast<TESBoundObject*>(apActor->GetObjectReference()));
            if (pcrea)
                pcrea->InitDefaultWorn(apActor, true, true, 1);
        }
        return;
    }
    if (CheckIfHasObject(apActor, ainumb))
    {
        EndMoveMessage(apActor);
        if (pRunOncePackage)
        {
            if (pPack->ePROCEDURE_TYPE == 0x1A)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
        }
        else if (pPack->IsActorAtLocation(apActor, false, -1.0f) || pPack->GetPackType() == 2)
        {
            if (pPack->ePROCEDURE_TYPE == 0x1A)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
        }
        else
            SetProcedureIndexRunning(0);
        return;
    }
    if (!pTarget || (((pTarget->GetFormFlags() >> 5) & 1) ? true : false) || (((pTarget->GetFormFlags() >> 11) & 1) ? true : false))
        SetTargetForPackage(apActor);
    if (!pTarget)
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (pTarget->IsActor())
    {
        if (pAquireObject)
        {
            if (((ObjectstoAquire*)pAquireObject)->eType == 4)
                ProcessPickPocket(apActor);
            else
                ProcessBuyObject(apActor);
        }
    }
    else if (pAquireObject)
    {
        if (((ObjectstoAquire*)pAquireObject)->eType == 3)
            ProcessSteal(apActor);
        else
            ProcessActivate(apActor, false);
    }
    else
    {
        if (!pPack->GetPackageTarget() || pPack->GetPackageTarget()->GetTargReference() != pTarget)
        {
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
        ProcessActivate(apActor, true);
    }
    if (apActor->GetCurrentProccesType() == PROCESS_TYPE_MIDDLE_HIGH && apActor->GetDesiredProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH && CheckIfHasObject(apActor, ainumb))
    {
        EndMoveMessage(apActor);
        if (this->pRunOncePackage)
        {
            if (pPack->ePROCEDURE_TYPE == 0x1A)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
        }
        else if (pPack->IsActorAtLocation(apActor, false, -1.0f) || pPack->GetPackType() == 2)
        {
            if (pPack->ePROCEDURE_TYPE == 0x1A)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
        }
        else
            SetProcedureIndexRunning(0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00651B90 XB1.2.1 0x82402E10 PC1.2 0x006516C0 PC1.1 0x00641A20 PC1.0 0x00641C60 XB1.0 ?.
void MiddleHighProcess::SaveCharController(MobileObject* pmob)
{
    bhkCharacterController* pcon = GetCharController();
    if (!pcon || pmob->IsDead(false))
        return;
    hkCharacterStateType charState = pcon->getState();
    pSaveLoadGame->SaveGameData(&charState, 4);
    pSaveLoadGame->SaveGameData(&pcon->eWantState, 4);
    {
        UInt32 iflags = pcon->iFlags;
        pSaveLoadGame->SaveGameData(&iflags, 4);
        if (iflags & 0x800)
        {
            NiPoint3 pos;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            pcon->GetPosition(pos);
#else // 1.2 change: the position goes through the NiPoint3 GetPosition wrapper.
            {
                hkVector4 kPosition;
                pcon->GetPosition(kPosition);
                HK2NI(&pos, &kPosition);
            }
#endif
            pSaveLoadGame->SaveGameData(&pos, 0xC);
        }
    }
    pSaveLoadGame->SaveGameData(&pcon->OutVelocity, 0x10);
    pSaveLoadGame->SaveGameData(&pcon->VelocityMod, 0x10);
    NiPoint3 linearVelocity;
    if (pcon->phkObject)
        HK2NI(&linearVelocity, &((hkCharacterProxy*)pcon->phkObject)->getLinearVelocity());
    pSaveLoadGame->SaveGameData(&linearVelocity, 0xC);
    if (pmob->IsActor())
    {
        pSaveLoadGame->SaveGameData(&pcon->fJumpHeight, 4);
        pSaveLoadGame->SaveGameData(&pcon->fDamageTime, 4);
        pSaveLoadGame->SaveGameData(&pcon->fFallTime, 4);
    }
    else
    {
        pSaveLoadGame->SaveGameData(&pcon->fGravity, 4);
        pSaveLoadGame->SaveGameData(&pcon->fFallTime, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x77)
    {
        pSaveLoadGame->SaveGameData(&pcon->fPitchAngle, 4);
        pSaveLoadGame->SaveGameData(&pcon->fPitchMult, 4);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00657340 XB1.2.1 0x82402FE8 PC1.2 0x00656E70 PC1.1 0x00641C00 PC1.0 0x00641E40 XB1.0 ?.
void MiddleHighProcess::LoadCharController(MobileObject* pmob)
{
    bhkCharacterController* pcon = GetCharController();
    if (pcon && !pmob->IsDead(false))
    {
        hkCharacterStateType charState;
        pSaveLoadGame->LoadGameData(&charState, 4);
        pcon->m_currentState = charState;
        pSaveLoadGame->LoadGameData(&pcon->eWantState, 4);
        UInt32 iflags;
        pSaveLoadGame->LoadGameData(&iflags, 4);
        UInt32 uiFlags = iflags;
        pcon->iFlags = 0;
        pcon->SetFlag(uiFlags, true);
        if ((uiFlags & 0x800) && pSaveLoadGame->GetCurrentVersion() >= 0x23)
        {
            NiPoint3 pos;
            pSaveLoadGame->LoadGameData(&pos, 0xC);
            if (GetSitSleepState() && GetFurnitureMarker() && (!pmob->IsActor() || !((Actor*)pmob)->GetHorse()))
                pos = *(NiPoint3*)GetFurnitureMarker();
            pcon->SetPosition(pos);
        }
        if (!GetSitSleepState())
            pmob->SetChaseBip(false);
        pSaveLoadGame->LoadGameData(&pcon->OutVelocity, 0x10);
        pSaveLoadGame->LoadGameData(&pcon->VelocityMod, 0x10);
        NiPoint3 linearVelocity;
        pSaveLoadGame->LoadGameData(&linearVelocity, 0xC);
        pcon->SetLinearVelocity(&linearVelocity);
        if (pmob->IsActor())
        {
            pSaveLoadGame->LoadGameData(&pcon->fJumpHeight, 4);
            pSaveLoadGame->LoadGameData(&pcon->fDamageTime, 4);
            pSaveLoadGame->LoadGameData(&pcon->fFallTime, 4);
        }
        else if (pSaveLoadGame->GetCurrentVersion() >= 0x20)
        {
            pSaveLoadGame->LoadGameData(&pcon->fGravity, 4);
            pSaveLoadGame->LoadGameData(&pcon->fFallTime, 4);
        }
        if (charState == HK_CHARACTER_IN_AIR)
        {
            UInt32 uiCurFlags = pcon->iFlags;
            bool bFlag100 = (uiCurFlags >> 8) & 1;
            bool bFlag200 = (uiCurFlags >> 9) & 1;
            if (bFlag100 || bFlag200)
                pcon->fDamageTime = 0.0f;
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x77)
        {
            pSaveLoadGame->LoadGameData(&pcon->fPitchAngle, 4);
            pSaveLoadGame->LoadGameData(&pcon->fPitchMult, 4);
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0064B3A0 XB1.2.1 0x82403D20 PC1.2 0x0064B010 PC1.1 0x00637130 PC1.0 0x006373A0 XB1.0 ?.
void bhkCharacterController::SetLinearVelocity(const NiPoint3* apDirection)
{
    if (this && phkObject)
    {
        hkVector4 kVelocity;
        kVelocity(0) = (float)(apDirection->x * 0.1428767293691635f);
        kVelocity(1) = (float)(apDirection->y * 0.1428767293691635f);
        kVelocity(2) = (float)(apDirection->z * 0.1428767293691635f);
        static_cast<hkCharacterProxy*>(phkObject)->setLinearVelocity(kVelocity);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006575B0 XB1.2.1 0x82403520 PC1.2 0x006570E0 PC1.1 0x00641E70 PC1.0 0x006420B0 XB1.0 ?.
void MiddleHighProcess::RefreshMagicShaderEffects(Actor* apActor, bool abWeapon, bool abBody, bool abLoading)
{
    bRefreshMagicShaderEffects = false;
    if (abBody)
    {
        MagicHitEffect* peffect = g_processManager.FindActiveShaderHitEffect(apActor);
        if (peffect)
            peffect->Init();
    }
    if (!abWeapon)
        return;
    SetWeaponEnchantmentVisuals(0);
    BaseProcess* process = apActor->GetCurrentAIProcess();
    if (process && process->GetCurrentWeapon(1) && !apActor->GetCurrentAIProcess()->IsCurrentWeaponStaff())
    {
        EnchantmentItem* penchant = TESEnchantableForm::GetFormEnchanting(GetCurrentWeapon(1)->GetContainerObject());
        if (penchant)
        {
            double charge = apActor->GetCurrentAIProcess()->GetCurrentWeapon(1)->GetItemCharge();
            if (static_cast<EffectItemList*>(penchant)->GetCost(apActor) <= charge)
            {
                EffectSetting* pes = penchant->GetAVEffect((MagicSystem::Range)0);
                if (pes && pes->GetEnchantEffectShader())
                    SetWeaponEnchantmentVisuals(pes->GetEnchantEffectShader());
            }
        }
    }
    bool bcreated = false;
    MagicShaderHitEffect* peffect = g_processManager.FindAndCleanupWeaponShaderHitEffect(apActor, GetWeaponEnchantmentVisuals());
    if (peffect)
        peffect->Init();
    else if (GetWeaponEnchantmentVisuals())
    {
        MagicShaderHitEffect* pweapEffect = new MagicShaderHitEffect(apActor, GetWeaponEnchantmentVisuals(), -1.0f);
        pweapEffect->bWeaponEnchantment = 1;
        if (abLoading)
            pweapEffect->fAlphaTimer = 100.0f;
        if (pweapEffect->Init())
        {
            g_processManager.AddTempEffect(pweapEffect);
            if (!abLoading)
                bcreated = true;
        }
    }
    if (apActor != pPlayer || !pPlayer->spInventoryPC)
        return;
    TESEffectShader* shader = GetWeaponEnchantmentVisuals();
    MagicShaderHitEffect* pinventory = (MagicShaderHitEffect*)pPlayer->GetInventoryWeaponEffect();
    if (shader)
    {
        if (pinventory && pinventory->GetEffectShader() != shader)
        {
            delete pinventory;
            pinventory = 0;
        }
        if (!pinventory)
        {
            pinventory = new MagicShaderHitEffect(pPlayer, shader, -1.0f);
            pinventory->bWeaponEnchantment = 1;
            pPlayer->SetInventoryWeaponEffect(pinventory);
            if (!bcreated)
                pinventory->fAlphaTimer = 100.0f;
        }
    }
    else if (!shader && pinventory)
    {
        delete pinventory;
        pinventory = 0;
        pPlayer->SetInventoryWeaponEffect(pinventory);
    }
    if (pinventory && !pinventory->Init())
    {
        delete pinventory;
        pinventory = 0;
        pPlayer->SetInventoryWeaponEffect(pinventory);
    }
}

// GLOBAL PC1.2.1 0x00B368E8 XB1.2.1 0x82A718B4 PC1.2 0x00B368E8 PC1.1 0x00AF5E48 PC1.0 0x00ADCC18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064DF40 XB1.2.1 0x823F7A60 PC1.2 0x0064DBB0 PC1.1 0x0063CB50 PC1.0 0x0063CD60 XB1.0 ?.
void MiddleHighProcess::SetTargetForPackage(Actor* apActor)
{
    pTarget = 0;
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return;
    SInt32 etype = (SInt8)pPack->GetPackType();
    if (etype > 0 && (etype <= 2 || etype == 7) && pPack->IsTargetAnActor())
        pPack->SetEscortTargetForPackage(apActor);
    else
    {
        PackageTarget* ptarget = pPack->GetPackageTarget();
        if (pPack->GetPackageTarget())
        {
            if (!ptarget->GetTargType())
            {
                if (ptarget->GetTargReference()->IsDead(true))
                {
                    pPack->SetNeverRun(pTarget, true);
                    apActor->InitiateDeadReaction((Actor*)pTarget);
                    return;
                }
                SetTarget(ptarget->GetTargReference());
                if (pTarget && pTarget->GetDelete() && !pTarget->IsActor())
                {
                    if (pTarget->GetExtra())
                        SetTarget(pTarget->GetExtra()->GetReferencePointer());
                }
            }
            else
            {
                if (ObjectList.IsEmpty())
                {
                    if (!pRunOncePackage && (((pPack->PackData.iPackFlags >> 2) & 1) ? true : false))
                    {
                        TESObjectCELL* pCell = apActor->GetParentCell();
                        NiPoint3 pointB = apActor->GetLocationOnReference();
                        PackageTarget* ptarg = pPack->GetPackageTarget();
                        SInt32 targetType = ptarg->GetTargType();
                        iNumberItemsActivate = ptarget->GetTargValue();
                        if (targetType == 1)
                        {
                            pObjecttoAquire = (TESBoundObject*)ptarg->GetTargObject();
                            eFormType = POTYPE_NONE;
                        }
                        else if (targetType == 2)
                        {
                            pObjecttoAquire = 0;
                            eFormType = ptarg->GetTargObjectType();
                        }
                        pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, *fAIAcquireObjectDistance.GetFloatPtr(), apActor->GetLocationOnReference(),
                                                   *fAIAcquireObjectDistance.GetFloatPtr(), EvaluateReferenceforAquire, (intptr_t)apActor);
                        eFormType = POTYPE_NONE;
                        pObjecttoAquire = 0;
                        EvaluateOrderAquireList(apActor);
                    }
                    else
                        AddToProcedureIndexRunning(apActor, 1);
                }
                BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
                if (!list->IsEmpty())
                {
                    ObjectstoAquire* entry = (ObjectstoAquire*)list->m_item;
                    pAquireObject = (ObjectstoAquire*)entry;
                    if (entry->eType == 2)
                    {
                        if (entry->pRef->IsActor())
                            SetTarget(((ObjectstoAquire*)pAquireObject)->pRef);
                        else
                        {
                            TESNPC* pnpc = dynamic_cast<TESNPC*>(((ObjectstoAquire*)pAquireObject)->pRef->GetOwner());
                            if (pnpc)
                                SetTarget(g_processManager.GetActorRefInHigh((TESNPC*)pnpc));
                        }
                    }
                    else
                        SetTarget(entry->pRef);
                    list->Remove((ObjectstoAquire*)pAquireObject);
                }
            }
        }
    }
    if (pTarget)
    {
        lastSeenPostion = pTarget->GetLocationOnReference();
        pTarget->SetTargeted(true);
    }
}

// GLOBAL PC1.2.1 0x00B36A80 XB1.2.1 0x82A71A4C PC1.2 0x00B36A80 PC1.1 0x00AF5E68 PC1.0 0x00ADCCD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;
// GLOBAL PC1.2.1 0x00B36A88 XB1.2.1 ? PC1.2 0x00B36A88 PC1.1 0x00AF5D80 PC1.0 0x00ADCF20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath;

// Follows the package target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064DB20 XB1.2.1 0x823F57F0 PC1.2 0x0064D790 PC1.1 0x00637B70 PC1.0 0x00637DE0 XB1.0 ?.
void MiddleHighProcess::ProcessFollow(Actor* apActor, bool abflag, SInt32 emovemode, bool abpursuit)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (pPack && (pPack->GetWaiting()))
    {
        if (pPlayer->IsPlayerFollower(apActor) || pPlayer->GetNumberOfFollowers() >= iNumberActorsAllowedToFollowPlayer.uValue.i)
            return;
        pPack->SetWaiting(false);
    }
    if (!pTarget || pTarget->GetDelete())
    {
        SetTargetForPackage(apActor);
        if (pTarget)
            lastSeenPostion = pTarget->GetLocationOnReference();
    }
    if (!pTarget)
    {
        if ((UInt8)abflag)
            AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    float fdistance = apActor->GetDistanceFromReference(pTarget, false);
    if (apActor->GetWorldSpace() != pTarget->GetWorldSpace() && pPathSystem)
        fdistance = apActor->GetDistanceFromPoint(pPathSystem->GetCurrentLowTargetCoord());
    float followDistance = pPack->GetRadiusofPackage(apActor, 2);
    TESObjectREFR* ptarg = pTarget;
    if (ptarg && !(pPack->GetPackType() == 1 && pPack->pPackLoc && pPack->pPackLoc->GetLocType() < PLT_CURRLOC
        && pPack->IsActorAtLocation(apActor, false, -1.0f)))
    {
        float* targetPos = ((float*)&pTarget->GetLocationOnReference());
        NiPoint3 moved( this->lastSeenPostion.x - targetPos[0], this->lastSeenPostion.y - targetPos[1], this->lastSeenPostion.z - targetPos[2] );
        float fcurrentdistance = (float)sqrt(moved.x * moved.x + moved.y * moved.y + moved.z * moved.z);
        if (fcurrentdistance > fAIMoveDistanceToRecalcFollowPath.uValue.f || (fdistance > followDistance && this->bCompleteMovement))
        {
            if (!SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                return;
            lastSeenPostion = pTarget->GetLocationOnReference();
        }
        if (!this->bCompleteMovement)
        {
            TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
            float fhour = appCalendar.GetHour();
            if (fhour < apActor->GetLastTimeProcessed())
                fhour += 24.0f;
            float ftimedelta = fhour - apActor->GetLastTimeProcessed();
            float scale = ptimescale->GetValue();
            TESObjectREFR* followed = pTarget;
            MoveActorTowardsGoalTimeDelta(apActor, followed->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace(), 3600.0f / scale * ftimedelta, pPack->GetRadiusofPackage(apActor, 1));
        }
    }
    else
    {
        if ((UInt8)abflag)
        {
            AddToProcedureIndexRunning(apActor, 1);
            if (pPack->GetIsCreated())
            {
                if (pRunOncePackage)
                    this->pRunOncePackage = 0;
                else
                    this->pCurrentPackage = 0;
                if (pPack)
                    delete pPack;
                apActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                CheckforNewPackage(apActor, false);
                return;
            }
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
        }
    }
    if (apActor->GetDistanceFromReference(ptarg, false) < followDistance && !this->bCompleteMovement)
    {
        CombatController* pcombatController;
        if (!apActor->IsInCombat(true) || (pcombatController = apActor->GetCombatController()) == 0 || !pcombatController->IsTargetMovingAway())
            apActor->EndMovement();
    }
}

// Walks the actor to the package target until it is within the package radius.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064EC50 XB1.2.1 0x823FA258 PC1.2 0x0064E7E0 PC1.1 0x00637FC0 PC1.0 0x00638230 XB1.0 ?.
bool MiddleHighProcess::ProcessFollowOneHour(Actor* apActor, float afDelta, bool abInterateIndex)
{
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (!pTarget || pTarget->GetDelete())
    {
        if (abInterateIndex)
            AddToProcedureIndexRunning(apActor, 1);
        return false;
    }
    TESPackage* pPack = GetPackageThatIsRunning();
    if (pPack && ((pPack->PackData.iPackFlags >> 16) & 1))
    {
        if (pPlayer->IsPlayerFollower(apActor) || pPlayer->GetNumberOfFollowers() >= iNumberActorsAllowedToFollowPlayer.uValue.i)
            return false;
        pPack->SetWaiting(false);
    }
    if (!apActor->IsInCombat(true))
    {
        bool bTravel = false;
        if (pTarget)
        {
            PackageLocation* location = pCurrentPackage->GetPackageLocation();
            bTravel = !location || location->GetLocType() >= PLT_CURRLOC || !this->pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f);
        }
        if (!bTravel)
        {
            if (abInterateIndex)
                AddToProcedureIndexRunning(apActor, 1);
            if (pCurrentPackage->GetIsCreated())
            {
                if (pCurrentPackage)
                    delete pCurrentPackage;
                pCurrentPackage = 0;
                apActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                CheckforNewPackage(apActor, false);
                return false;
            }
        }
    }
    SInt32 distance = pPack->GetRadiusofPackage(apActor, 2);
    if (pTarget && apActor->GetDistanceFromReference(pTarget, false) > distance)
        MoveActorTowardsGoalTimeDelta(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace(), pPack->GetRadiusofPackage(apActor, 1), -1.0f);
    return false;
}

// GLOBAL PC1.2.1 0x00B36C58 XB1.2.1 ? PC1.2 0x00B36C58 PC1.1 0x00AF59D0 PC1.0 0x00ADD130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFleeIsSafeTimer;
// Name & args src: OR PDB. GLOBAL PC1.2.1 0x00B37028 XB1.2.1 ? PC1.2 0x00B37028 PC1.1 0x00AF6008 PC1.0 0x00ADD190 XB1.0 ?
extern SettingT<GameSettingCollection> fFleeDistanceExterior;
// GLOBAL PC1.2.1 0x00B37030 XB1.2.1 ? PC1.2 0x00B37030 PC1.1 0x00AF620C PC1.0 0x00ADD394 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFleeDistanceInterior;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064D710 XB1.2.1 0x823F52A8 PC1.2 0x0064D380 PC1.1 0x00637760 PC1.0 0x006379D0 XB1.0 ?.
void MiddleHighProcess::ProcessFlee(Actor* apActor)
{
    FleePackage* pPack = dynamic_cast<FleePackage*>(GetPackageThatIsRunning());
    TESObjectREFR* pRef = 0;
    bool interior = false;
    if (GetCurrentPackageSpell())
    {
        if (GetCurrentPackageSpell()->IsLoaded())
        {
            apActor->CastSpell((MagicItem*)GetCurrentPackageSpell(), apActor ? static_cast<MagicTarget*>(apActor) : 0, 0);
            GetCurrentPackageSpell()->Unload(0);
            SetCurrentPackageSpell(0);
        }
        else
        {
            if (!GetCurrentPackageSpell()->IsLoading())
                GetCurrentPackageSpell()->Preload(0);
            return;
        }
    }
    if (!pPack)
        return;
    pPack->CheckForCombatStatusofList();
    if (pPack->pPackTarg && pPack->pPackTarg->GetTargReference())
        pRef = pPack->GetPackageTarget()->GetTargReference();
    if (pPack->busehorse && apActor->GetSitSleepState() != SIT_SLEEP_IS_SITTING)
        MountTheHorse(apActor);
    if (!pRef)
        return;
    float fFleetime = pPack->GetFleeTimer();
    Actor* pactor = pPack->GetClosesActor(apActor);
    if (!pactor)
    {
        pPack->bFleeSucceeded = 1;
        pPack->fFleeTimer += appTimer.GetSeconds();
        if (fFleetime >= fFleeIsSafeTimer.uValue.f)
            AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    TESObjectCELL* pcell = apActor->GetParentCell();
    if (!pcell)
        return;
    pPack->fFleeTimer -= appTimer.GetSeconds();
    float fDistance = apActor->GetDistanceFromReference(pactor, false);
    NiPoint3 point = pPack->GetFleePoint();
    float safeDistance;
    if (pcell->GetInterior())
    {
        safeDistance = *fFleeDistanceInterior.GetFloatPtr();
        interior = true;
    }
    else
        safeDistance = *fFleeDistanceExterior.GetFloatPtr();
    if (fDistance < safeDistance && this->bCompleteMovement)
    {
        if (apActor->GetCrimeGold() == 0.0f)
            pPack->FindGuardFriend(apActor);
        TESObjectREFR* guard = (TESObjectREFR*)pPack->pActorRunTo;
        bool expired = false;
        if (fEssentialDownTimer <= 0.0f)
            expired = true;
        else
            fEssentialDownTimer -= appTimer.GetSeconds();
        bool built;
        if (!guard)
        {
            if (interior)
                point = pPack->CalculateFleePointInterior(apActor, pactor, expired);
            else
                point = pPack->CalculateFleePointExterior(apActor, pactor, expired);
            built = SetupPathFinding(apActor, point, pcell, apActor->GetWorldSpace());
        }
        else
            built = SetupPathFinding(apActor, guard->GetLocationOnReference(), guard->GetParentCell(), guard->GetWorldSpace());
        if (!built)
            return;
        float& fleeTimer = pPack->fFleeTimer;
        pPack->fFleeTimer = pPack->GetFleeTimer() - fleeTimer;
        pPack->bFleeSucceeded = 0;
    }
    if (!this->bCompleteMovement)
    {
        TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
        float fhour = appCalendar.GetHour();
        if (fhour < apActor->GetLastTimeProcessed())
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fhour += 24.0f;
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fhour += 24.0f;
#else
            fhour += 24.0;
#endif
#endif
        float ftimedelta = fhour - apActor->GetLastTimeProcessed();
        float scale = ptimescale->GetValue();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        MoveActorTowardsGoalTimeDelta(apActor, point, pcell, apActor->GetWorldSpace(), 3600.0f / scale * ftimedelta, -1.0f);
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        MoveActorTowardsGoalTimeDelta(apActor, point, pcell, apActor->GetWorldSpace(), 3600.0f / scale * ftimedelta, -1.0f);
#else
        MoveActorTowardsGoalTimeDelta(apActor, point, pcell, apActor->GetWorldSpace(), 3600.0 / scale * ftimedelta, -1.0f);
#endif
#endif
        return;
    }
    pPack->bFleeSucceeded = 1;
    pPack->fFleeTimer += appTimer.GetSeconds();
    if (fFleetime >= *fFleeIsSafeTimer.GetFloatPtr())
        AddToProcedureIndexRunning(apActor, 1);
}

// Rates the owned objects the actor has noticed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00653520 XB1.2.1 0x823F7EF0 PC1.2 0x00653050 PC1.1 0x00642D10 PC1.0 0x00642F50 XB1.0 ?.
void MiddleHighProcess::EvaluateOrderAquireList(Actor* apActor)
{
    BSSimpleList<ObjectstoAquire*>* list = &TempObjectList;
    BSSimpleList<ObjectstoAquire*>* pRefItem = &TempObjectList;
    while (pRefItem)
    {
        ObjectstoAquire* pObject = pRefItem->m_item;
        if (!pObject)
            break;
        TESObjectREFR* pRef = pObject->pRef;
        TESBoundObject* pObj = pObject->pObject;
        bool badd = true;
        bool bRemove = false;
        if (pRef->GetOwner() || pRef->IsActor())
        {
            SInt32 ikillvalue = -1;
            SInt32 ivalue = TESValueForm::GetFormValue(pObj);
            bool bEvaluateTheft = true;
            if (!pRef->IsDead(false) && apActor->GetGoldAmount() >= ivalue)
            {
                Actor* pbuyactor = 0;
                if (pRef->IsNPC())
                    pbuyactor = (Actor*)pRef;
                else
                {
                    TESNPC* pnpc = dynamic_cast<TESNPC*>(pRef->GetOwner());
                    if (pnpc)
                        pbuyactor = g_processManager.GetActorRefInHigh((TESNPC*)pnpc);
                }
                if (pbuyactor && pbuyactor->GetActorBase(false)->SellBuysItem(pObj)
                    && apActor->GetGoldAmount() >= TESValueForm::GetFormValue(pObject->pObject))
                {
                    if (!apActor->IsInCombat(true))
                    {
                        pObject->eType = (AQUIRE_TYPE)2;
                        pObject->iWantValue = (SInt32)apActor->GetDistanceFromReference(pRef);
                        bEvaluateTheft = false;
                    }
                    else
                        badd = false;
                }
            }
            if (bEvaluateTheft)
            {
                SInt32 istealvalue = 0;
                if (!pRef->IsActor())
                    istealvalue = AiFormulas::WantstoStealFromGround((SInt32)apActor->GetLuckModifiedSkillValue(ActorValue::SNEAK), apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                else if (!pRef->IsDead(false) && pRef->IsNPC())
                {
                    istealvalue = AiFormulas::WantstoPickPocket((SInt32)apActor->GetLuckModifiedSkillValue(ActorValue::SNEAK), apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                    SInt32 icombatlevel = AiFormulas::WantsEngageCombat(apActor->GetDisposition((Actor*)pRef), 0, apActor->GetActorValue(ActorValue::AGGRESSION),
                                                                 apActor->GetDistanceFromReference(pRef), 0, 0, 0, 100);
                    ikillvalue = AiFormulas::WantstoKillForItem(icombatlevel, apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                }
                if (istealvalue > 0 || ikillvalue > 0)
                {
                    if (!pRef->IsActor())
                    {
                        if (pObject->eType == 1)
                        {
                            pObject->eType = (AQUIRE_TYPE)4;
                            PACKAGE_OBJECT_TYPE eUseItemObjectType = POTYPE_NONE;
                            if (!apActor->HasObjects((TESBoundObject*)pLockpick, (PACKAGE_OBJECT_TYPE)POTYPE_NONE, 1, 0, eUseItemObjectType) && !apActor->HasObjects((TESBoundObject*)pSkeletonKey, POTYPE_NONE, 1, 0, eUseItemObjectType) && pRef->GetLock())
                                badd = false;
                        }
                        else
                            pObject->eType = (AQUIRE_TYPE)3;
                    }
                    else
                    {
                        if (ikillvalue > istealvalue)
                        {
                            if (!apActor->IsInCombat(true))
                                pObject->eType = (AQUIRE_TYPE)5;
                            else
                                badd = false;
                        }
                        else
                        {
                            if (!apActor->IsInCombat(true))
                                pObject->eType = (AQUIRE_TYPE)4;
                            else
                                badd = false;
                        }
                    }
                    pObject->istealvalue = istealvalue;
                    pObject->ikillvalue = ikillvalue;
                    if (!badd)
                        bRemove = true;
                }
                else
                {
                    if (apActor->IsCreature() || !pRef->IsActor() || pRef->IsNPC() || pRef->GetOwner() == apActor->GetObjectReference())
                        bRemove = true;
                    else
                        pObject->eType = (AQUIRE_TYPE)5;
                }
            }
        }
        else
            pObject->iWantValue = (SInt32)apActor->GetDistanceFromReference(pRef);
        if (!bRemove)
        {
            pObject->pRef->SetTargeted(true);
            ((BSSimpleList<ObjectstoAquire*>*)&ObjectList)->AddTail(pObject);
        }
        else
            delete pObject;
        pRefItem = pRefItem->m_pkNext;
    }
    SortObjectListByType();
    SortObjectListByDistance();
    list->RemoveAll();
}

// Steal procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064FBF0 XB1.2.1 0x823FC120 PC1.2 0x0064F720 PC1.1 0x00638BB0 PC1.0 0x00638DB0 XB1.0 ?.
void MiddleHighProcess::ProcessBuyObject(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (!pTarget || pTarget->GetDelete() || pTarget->GetDisabled())
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (!pAquireObject)
        return;
    if ((TESForm*)((ObjectstoAquire*)pAquireObject)->pObject == ((ObjectstoAquire*)pAquireObject)->pRef->GetObjectReference())
    {
        pTarget = ((ObjectstoAquire*)pAquireObject)->pRef;
        return;
    }
    bool batRef;
    DoorTeleportData* pTel = pTarget->GetTeleport();
    if (pTel)
    {
        NiPoint3 dist = pTarget->GetLinkedDoorTeleportPosition() - apActor->GetLocationOnReference();
        batRef = dist.Length() <= 128.0f;
    }
    else
        batRef = this->pCurrentPackage->IsActorAtRefTarget(apActor);
    if (batRef || DidPathingFail())
    {
        if (!bCompleteMovement)
            EndMoveMessage(apActor);
        if (!DidPathingFail())
        {
            Actor* pact = 0;
            if (!((ObjectstoAquire*)pAquireObject)->pRef->IsActor())
            {
                TESNPC* npc = dynamic_cast<TESNPC*>(((ObjectstoAquire*)pAquireObject)->pRef->GetOwner());
                if (npc)
                    pact = g_processManager.GetActorRefInHigh((TESNPC*)npc);
                ((ObjectstoAquire*)pAquireObject)->pRef->Activate(apActor, 0, ((ObjectstoAquire*)pAquireObject)->pObject, 1);
            }
            else
            {
                pact = (Actor*)pTarget;
                pact->RemoveItem(((ObjectstoAquire*)pAquireObject)->pObject, 0, 1, 0, 0, apActor, 0, 0, 1, 0);
            }
            if (pact)
            {
                SInt32 ivalue = TESValueForm::GetFormValue((TESForm*)((ObjectstoAquire*)pAquireObject)->pObject);
                apActor->PayGoldToActor(apActor, ivalue * ((ObjectstoAquire*)pAquireObject)->iamount);
            }
            Script::SetActionFlag(pact, ((ObjectstoAquire*)pAquireObject)->pExtra, 0x4000);
        }
        if (pAquireObject)
            ::operator delete((void*)pAquireObject);
        pTarget = 0;
        pAquireObject = 0;
        this->bCompleteMovement = 0;
        return;
    }
    if (this->bCompleteMovement)
    {
        DoorTeleportData* pTeleport = pTarget->GetTeleport();
        if (!pTeleport)
        {
            if (!SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                return;
        }
        else if (!SetupPathFinding(apActor, pTarget->GetLinkedDoorTeleportPosition(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
            return;
    }
    if (this->bCompleteMovement)
        return;
    TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
    float fhour = appCalendar.GetHour();
    if (fhour < apActor->GetLastTimeProcessed())
        fhour += 24.0f;
    float ftimedelta = fhour - apActor->GetLastTimeProcessed();
    float scale = ptimescale->GetValue();
    MoveActorTowardsGoalTimeDelta(apActor, pTarget->GetLinkedDoorTeleportPosition(), pTarget->GetParentCell(), pTarget->GetWorldSpace(), ftimedelta * (3600.0f / scale), pPack->GetRadiusofPackage(apActor, 2));
}

// Heading tolerances in degrees.

// Heading tolerances in degrees.
// GLOBAL PC1.2.1 0x00B36C10 XB1.2.1 ? PC1.2 0x00B36C10 PC1.1 0x00AF5BA4 PC1.0 0x00ADCD88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActorTurnDegree;
// GLOBAL PC1.2.1 0x00B36C18 XB1.2.1 ? PC1.2 0x00B36C18 PC1.1 0x00AF5DE0 PC1.0 0x00ADCF80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActorKeepTurnDegree;
// Time a trespasser is warned before the alarm.
// GLOBAL PC1.2.1 0x00B36B30 XB1.2.1 ? PC1.2 0x00B36B30 PC1.1 0x00AF5B08 PC1.0 0x00ADCFC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAITrespassWarningTimer;

// Confronts the target about trespassing or its crime gold.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064CFB0 XB1.2.1 0x823F4738 PC1.2 0x0064CC20 PC1.1 0x0063BBC0 PC1.0 0x0063BDD0 XB1.0 ?.
void MiddleHighProcess::ProcessPursue(Actor* apActor, bool abNewpackage, bool abInterateIndex, SInt32 emovemode)
{
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (pTarget == pPlayer && pPlayer->GetControlsDisabled())
    {
        EndMoveMessage(apActor);
        return;
    }
    TrespassPackage* pTresPack = dynamic_cast<TrespassPackage*>(GetPackageThatIsRunning());
    Actor* apact = (Actor*)pTarget;
    Actor* pact = apact;
    if (pTresPack && pact && !pact->IsTresPassing())
    {
        AddToProcedureIndexRunning(pact, 2);
        return;
    }
    if (apActor->GetDistanceFromReference(pTarget, false) > 200.0f)
    {
        ProcessFollow(apActor, 0, emovemode, 1);
        return;
    }
    if (!bCompleteMovement)
        EndMoveMessage(apActor);
    BaseProcess* pprocess;
    if (pTarget && dynamic_cast<HighProcess*>(apActor->GetCurrentAIProcess()) && (pprocess = apActor->GetCurrentAIProcess()) != 0 && !pprocess->GetSitSleepState())
    {
        NiPoint3 movedir = (*((NiPoint3*)&pTarget->GetLocationOnReference()) - apActor->GetLocationOnReference());
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore = 0.0f;
        float fdiff = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
        float fangledif = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369f);
        if (apActor->IsTurning())
            fangledif = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f);
        fdiff = (float)fabs(fdiff);
        if (fdiff > fangledif)
            PathHigh::RotateActor(apActor, ftargetangle, 1);
        else
            apActor->ClearMoveMode(0x30);
    }
    if (pTresPack)
    {
        Actor* ptargetactor = dynamic_cast<Actor*>(pTarget);
        if (ptargetactor && !ptargetactor->IsTresPassing())
        {
            AddToProcedureIndexRunning(apActor, 2);
            return;
        }
        if ((!pTresPack->GetWarningMaxLevel() || (pTresPack->GetWarning() > pTresPack->GetWarningMaxLevel() && pTresPack->fwarningtimer <= 0.0f)) && pact)
        {
            if (apActor->IsActoraGuard())
            {
                if (pTresPack->GetCrimeNumber() != -1)
                {
                    Crime* pcrime = g_processManager.GetCrimeinGlobalCrimeList(TESPackage::CRIME_TYPE_TRESPASS, pTresPack->GetCrimeNumber());
                    if (pcrime && !pcrime->GetGuardResponding())
                        ptargetactor->TrespassAlarm(apActor, pTresPack->pOwner, pTresPack->GetCrimeNumber());
                }
                else
                    pTresPack->iCrimeNumber = ptargetactor->TrespassAlarm(apActor, pTresPack->pOwner, -1);
                return;
            }
            apActor->GetCurrentAIProcess()->EnterCombat(apActor, ptargetactor, 0, 0, 0, 0, 0, 0, 0, 1);
            return;
        }
        if (pTresPack->GetWarningTimer() <= 0.0f)
        {
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
        pTresPack->ModWarningTimer(appTimer.GetSeconds() + appTimer.GetSeconds());
        if (fAITrespassWarningTimer.uValue.f < pTresPack->GetWarningTimer())
        {
            float fDelta = pTresPack->GetWarningTimer() * -1.0f;
            pTresPack->ModWarningTimer(fDelta);
        }
    }
    Character* pchar = dynamic_cast<Character*>(pTarget);
    Actor* ptargetactor = dynamic_cast<Actor*>(pTarget);
    if (!apActor->IsAlarmed() || !ptargetactor)
        return;
    if (pchar == pPlayer)
    {
        if (pTarget == pPlayer && pPlayer->IsSleepingorResting() && !pPlayer->btransporting)
        {
            pPlayer->SetSleeping(0, true);
            return;
        }
        if (!GetTalkingtoPC())
        {
            if (!pPlayer->IsPlayerResistingArrest())
            {
                if (pPlayer->Activate(apActor, 0, 0, 1))
                    AddToProcedureIndexRunning(apActor, 1);
                return;
            }
        }
        else if (!pPlayer->IsPlayerResistingArrest())
            return;
        if (EnterCombat(apActor, pPlayer, 0, 0, 0, 0, 0, 0, 0, 1))
            return;
        BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pPlayer);
        BSSimpleList<SpectatorEvent*>* phead = peventlist;
        for (; peventlist;)
        {
            SpectatorEvent* event = peventlist->m_item;
            if (!event)
                break;
            peventlist = peventlist->m_pkNext;
            if (event->GetActorCount())
            {
                apActor->EndInterruptPackage();
                break;
            }
        }
        phead->RemoveAll();
        delete phead;
        return;
    }
    if (pchar && (double)pchar->GetGoldAmount() >= pchar->GetCrimeGold())
    {
        pchar->PayGoldToActor(apActor, (SInt32)pchar->GetCrimeGold());
        pchar->PayFine();
        pchar->RemoveFleeTarget(apActor);
        AddToProcedureIndexRunning(apActor, 2);
        return;
    }
    AddToProcedureIndexRunning(apActor, 2);
    EnterCombat(apActor, ptargetactor, 0, 0, 0, 0, 0, 0, 0, 1);
}

// Runs the furniture sit and sleep procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00650030 XB1.2.1 0x823FD868 PC1.2 0x0064FB60 PC1.1 0x00639050 PC1.0 0x00639250 XB1.0 ?.
bool MiddleHighProcess::SitOrSleep(Actor* apActor)
{
    TESPackage* ppack = GetPackageThatIsRunning();
    if ((!pCurrentFurniture || !((TESObjectREFR*)pCurrentFurniture)->Get3D()) && (!ppack || ppack->GetPackType() != 0x1B))
        return false;
    if (GetWeaponDrawn() && !GetAlert())
    {
        SetWantWeaponDrawn(0);
        return true;
    }
    pGenericLocation = 0;
    Animation* panim = apActor->GetAnimation();
    SInt32 eAction = apActor->GetAnimAction();
    if (eAction >= 0 && eAction <= 9)
        return true;
    bool bsleeping = false;
    if (this->pCurrentFurniture)
        bsleeping = ((TESFurniture*)((TESObjectREFR*)this->pCurrentFurniture)->GetObjectReference())->IsSleepMarker(FurnitureMarker.QNumber());
    if (!cSitSleepState)
    {
        if (bsleeping)
        {
            TESPackage* current = this->pCurrentPackage;
            if (!current || current->GetPackType() != 0x1B)
                ProcessRemoveWorn(apActor, false, false);
        }
        SetMoveMode(0x400, false);
        if (apActor != pPlayer)
            EndMoveMessage(apActor);
        if (!apActor->IsFeeding() && ((TESObjectREFR*)this->pCurrentFurniture)->GetMarkerUsed(cCurrentFurnitureIndex))
        {
            SetSitSleepState(apActor, SIT_SLEEP_NORMAL, 0, 0x7F);
            return true;
        }
        if (!apActor->IsFeeding())
        {
            if (bsleeping)
                SetSitSleepState(apActor, SIT_SLEEP_LOAD_SLEEP_IDLE, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
            else
                SetSitSleepState(apActor, SIT_SLEEP_LOAD_SIT_IDLE, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
            if (!LoadDynamicIdle(apActor))
                Warning("Missing furniture dynamic idle for marker %d in the editor's idle manager.", FurnitureMarker.QNumber());
        }
        if (bsleeping)
            SetSitSleepState(apActor, SIT_SLEEP_WANT_TO_SLEEP, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
        else
            SetSitSleepState(apActor, SIT_SLEEP_WANT_TO_SIT, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
        TESIdleForm* pidle = pIdleManager->GetIdleToPlay(apActor, this->pCurrentFurniture);
        if (!pidle)
        {
            this->cSitSleepState = 0;
            return false;
        }
        panim->SpecialIdleQueue(pidle, pidle->GetIdleAnimGroupSection());
        apActor->SetPosition(FurnitureMarker.Position);
        panim->ClearDelta();
        ((TESObjectREFR*)this->pCurrentFurniture)->SetMarkerUsed(this->cCurrentFurnitureIndex, 1);
        apActor->SetChaseBip(true);
    }
    switch (this->cSitSleepState)
    {
    case 2:
    case 7:
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float heading = (float)(FurnitureMarker.sHeading * 0.001f);
#else
        float heading = (float)(FurnitureMarker.sHeading / 1000.0f);
#endif
        float fignore = 0.0f;
        float fdiff = (float)fabs(PathHigh::GetActorAngleDelta(apActor, heading, fignore));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fangledif = (float)(iActorKeepTurnDegree.uValue.i * 0.017453292f);
#else
        float fangledif = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f);
#endif
        if (fdiff > fangledif)
        {
            PathHigh::RotateActor(apActor, heading, 1);
            return true;
        }
        apActor->ClearMoveMode(0x30);
        apActor->SetHeading(heading);
        apActor->SetPosition(FurnitureMarker.Position);
        panim->ClearDelta();
        if (bsleeping)
        {
            SetSitSleepState(apActor, SIT_SLEEP_WAITING_FOR_SLEEP_ANIM, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
            return true;
        }
        SetSitSleepState(apActor, SIT_SLEEP_WAITING_FOR_SIT_ANIM, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
        return true;
    }
    case 3:
    case 8:
        if (panim->SpecialIdleLoaded() && GetAnimAction() == ANIM_ACTION_NONE && (!panim->GetCurrentSequence(AGS_LOWER_BODY)
            || ((NiControllerSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY))->GetState() == 1))
        {
            panim->cSkipNextBlend = 1;
            panim->ClearDelta();
            apActor->SetPosition(FurnitureMarker.Position);
            panim->SpecialIdlePlay(apActor);
            apActor->PickAnimations(1.0f, 1.0f);
            panim->cSkipNextBlend = 1;
            return true;
        }
        if (!panim->SpecialIdleDonePlaying())
            return true;
        if (apActor->IsFeeding())
        {
            SetSitSleepState(apActor, SIT_SLEEP_NORMAL, 0, 0x7F);
            apActor->SetChaseBip(false);
            return false;
        }
        apActor->ModHeading(((TESFurniture*)((TESObjectREFR*)this->pCurrentFurniture)->GetObjectReference())->GetMarkerHeadingOffset(FurnitureMarker.QNumber()));
        panim->cSkipNextBlend = 1;
        if (bsleeping)
        {
            BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
            if (panimData)
                panimData->SetDead(true, 0);
            SetSitSleepState(apActor, SIT_SLEEP_IS_SLEEPING, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
            return true;
        }
        SetSitSleepState(apActor, SIT_SLEEP_IS_SITTING, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
        apActor->CheckShieldTorch(0, 0);
        return true;
    }
    return true;
}

// Runs the mount procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00655590 XB1.2.1 0x823FEE18 PC1.2 0x006550C0 PC1.1 0x0063EF30 PC1.0 0x0063F170 XB1.0 ?.
bool MiddleHighProcess::MountTheHorse(Actor* apActor)
{
    Creature* phorse = apActor->GetHorse();
    if (!phorse)
        return false;
    if (phorse->GetCurrentAIProcess() && phorse->GetCurrentAIProcess()->GetRunOncePackage() && ((TESPackage*)phorse->GetCurrentAIProcess()->GetRunOncePackage())->GetPackType() == 0x1E)
        return true;
    BaseProcess* phorseProcess = phorse->GetCurrentAIProcess();
    Animation* phorseAnim = phorse->GetAnimation();
    Animation* priderAnim = apActor->GetAnimation();
    NiNode* phorse3D = (NiNode*)phorse->Get3D();
    NiNode* actor3D = (NiNode*)apActor->Get3D();
    if (!phorse3D || !actor3D)
        return false;
    NiAVObject* pobj = phorseAnim->GetControllerManager()->GetObjectPalette()->GetAVObject("ActorParent");
    NiPoint3 entryPoint = phorse->GetEntryPoint();
    if (!pobj)
    {
        Warning("Missing 'ActorParent' node for horse '%s'.", TESModel::GetModel(phorse->GetObjectReference()));
        return false;
    }
    float scale = (float)(1.0f / apActor->GetScale());
    scale = (float)fabs(scale);
    pobj->m_kLocal.m_fScale = scale;
    NiNode* pparent = pobj->IsNode();
    switch (cSitSleepState)
    {
    case 3:
        if (phorseAnim->SpecialIdleLoaded() && GetAnimAction() == ANIM_ACTION_NONE && (!priderAnim->GetCurrentSequence(AGS_LOWER_BODY)
            || ((NiControllerSequence*)priderAnim->GetCurrentSequence(AGS_LOWER_BODY))->GetState() == 1))
        {
            priderAnim->ClearGroup(AGS_LOWER_BODY, 0.0f);
            priderAnim->cSkipNextBlend = 1;
            pparent->AttachChild(actor3D, true);
            if (apActor->GetParentCell() != phorse->GetParentCell())
            {
                if (phorse->GetParentCell())
                    phorse->GetParentCell()->AddReference(apActor);
                else if (apActor->GetParentCell())
                    apActor->GetParentCell()->RemoveReference(apActor);
            }
            phorseAnim->SetTime(priderAnim->GetTime());
            phorse->ReloadTargets(true);
            NiNode* node;
            UInt32 group;
            bhkCharacterController* pcon;
            if (apActor == pPlayer)
            {
                NiNode* player3D = (NiNode*)pPlayer->Get3D(1);
                player3D->m_kLocal.m_Translate = NiPoint3::ZERO;
                pparent->AttachChild(player3D, true);
                group = pPlayer->GetCollisionFilter().GetGroup();
                node = (NiNode*)phorse->Get3D();
                pcon = phorse->GetCharController();
            }
            else
            {
                group = phorse->GetCollisionFilter().GetGroup();
                node = (NiNode*)apActor->Get3D();
                pcon = apActor->GetCharController();
            }
            pcon->SetCollisionGroup(group);
            bhkWorld::SetGroup(node, group, true, false);
            phorseAnim->cSkipNextBlend = 1;
            if (phorseAnim->SpecialIdlePlay(phorse))
            {
                phorseAnim->cSkipNextBlend = 1;
                phorseAnim->Update(phorse, 0.0f, -1.0f);
                phorseAnim->UpdateMovement(phorse);
                return true;
            }
            return true;
        }
        if (!phorseAnim->SpecialIdleDonePlaying())
            return true;
        phorseAnim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
        phorseAnim->cSkipNextBlend = 1;
        phorse->PickAnimations(1.0f, 1.0f);
        AddToProcedureIndexRunning(apActor, 1);
        apActor->SetHeading(0.0f);
        SetSitSleepState(apActor, SIT_SLEEP_IS_SITTING, 0, 0x7F);
        return true;
    case 2:
    {
        float ftargetangle = phorse->GetHeading() + 1.5707963705062866f;
        if (ftargetangle < 0.0f)
            ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465f;
        else if (ftargetangle >= 6.2831854820251465f)
            ftargetangle = fmod(ftargetangle, 6.2831855f);
        float fignore = 0.0f;
        float fdiff = (float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore));
        float fangledif = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f);
        if (fdiff > fangledif)
        {
            PathHigh::RotateActor(apActor, ftargetangle, 1);
            return true;
        }
        apActor->ClearMoveMode(0x30);
        apActor->SetHeading(ftargetangle);
        apActor->SetPosition(entryPoint);
        priderAnim->ClearDelta();
        SetSitSleepState(apActor, SIT_SLEEP_WAITING_FOR_SIT_ANIM, 0, 0x7F);
        return true;
    }
    case 0:
    {
        if (phorse->IsDead(false) || phorse->GetRider() != apActor)
            break;
        SetMoveMode(0x400, false);
        if (apActor != pPlayer)
            EndMoveMessage(apActor);
        phorseProcess->SetSitSleepState(phorse, SIT_SLEEP_WANT_TO_SIT, 0, 0x7F);
        TESIdleForm* pidle = pIdleManager->GetIdleToPlay(phorse, pCurrentFurniture);
        phorseProcess->SetSitSleepState(phorse, SIT_SLEEP_NORMAL, 0, 0x7F);
        if (!pidle)
        {
            apActor->SetHorse(0);
            phorse->SetRider(0);
            phorseProcess->pCurrentPackage = 0;
            return false;
        }
        phorseAnim->SpecialIdleQueue(pidle, pidle->GetIdleAnimGroupSection());
        apActor->SetPosition(entryPoint);
        priderAnim->ClearDelta();
        SetSitSleepState(apActor, SIT_SLEEP_WANT_TO_SIT, 0, 0x7F);
        apActor->SetChaseBip(true);
        return true;
    }
    default:
        return true;
    }
    SetRunOncePackage(0);
    apActor->SetHorse(0);
    phorse->SetHorse(0);
    phorseProcess->pCurrentPackage = 0;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00656C90 XB1.2.1 0x82401F88 PC1.2 0x006567C0 PC1.1 0x006410D0 PC1.0 0x00641310 XB1.0 ?.
void MiddleHighProcess::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob)
{
    BaseProcess::FinishInitLoadGame(aiFlags, aiOldFlags, pmob);
    Actor* pactor = dynamic_cast<Actor*>(pmob);
    BSFaceGenAnimationData* panimData = pmob->GetFaceAnimationData(0);
    if (panimData && cKnockState)
    {
        if (cKnockState >= 1 && cKnockState <= 4)
            panimData->SetDead(true, 0);
        else
            panimData->SetDead(false, 0);
    }
    if (pactor)
    {
        if (pactor == pPlayer)
        {
            ForceWeaponDrawnSheathed(bWeaponDrawn, pPlayer->GetBiped(true), pPlayer->GetAnimation(true), pPlayer);
            ForceWeaponDrawnSheathed(bWeaponDrawn, pPlayer->GetBiped(false), pPlayer->GetAnimation(false), pPlayer);
        }
        else if (GetWeaponBone(pactor->GetBiped()) && GetSheathedWeaponBone(pactor->GetBiped()))
            ForceWeaponDrawnSheathed(bWeaponDrawn, pactor->GetBiped(), pactor->GetAnimation(), pactor);
    }
    NiNode* root;
    if (pmob == pPlayer)
        root = (NiNode*)pPlayer->Get3D(false);
    else
        root = (NiNode*)(NiAVObject*)pmob->m_spData3D;
    if (pactor)
    {
        bool bReset = false;
        if (pactor->m_spData3D && pCurrentFurniture && !pactor->IsDead(false))
        {
            BSFurnitureMarker* pmarkdata = 0;
            TESFurniture* pfurniture = 0;
            if (pactor->GetParentCell() != ((TESObjectREFR*)this->pCurrentFurniture)->GetParentCell() || GetMoveMode())
                bReset = true;
            else
            {
                pfurniture = dynamic_cast<TESFurniture*>((TESBoundObject*)((TESObjectREFR*)this->pCurrentFurniture)->GetObjectReference());
                if (pfurniture)
                {
                    pmarkdata = BSFurnitureMarker::Find(((TESObjectREFR*)this->pCurrentFurniture)->Get3D());
                    if (!pmarkdata || cCurrentFurnitureIndex >= pmarkdata->QNumMarks())
                        bReset = true;
                }
            }
            if (!bReset)
            {
                UInt8 state = cSitSleepState;
                switch (state)
                {
                case 1:
                case 2:
                case 3:
                case 4:
                    if (pAnimation)
                    {
                        NiAVObject* pobj = this->pAnimation->GetControllerManager()->GetObjectPalette()->GetAVObject(bipedBoneName[4]);
                        if (pobj)
                            pobj->SetAppCulled(true);
                        pobj = pAnimation->GetControllerManager()->GetObjectPalette()->GetAVObject(bipedBoneName[6]);
                        if (pobj)
                            pobj->SetAppCulled(true);
                    }
                    this->cSitSleepState = 1;
                    break;
                case 6:
                case 7:
                case 8:
                case 9:
                    this->cSitSleepState = 6;
                    break;
                }
                if (this->cSitSleepState)
                {
                    ((TESObjectREFR*)this->pCurrentFurniture)->SetMarkerUsed(this->cCurrentFurnitureIndex, 1);
                    if (pactor == pPlayer)
                    {
                        if (pPlayer->Is3rdPerson())
                            LoadDynamicIdle(pPlayer);
                        pPlayer->SetFirstPerson(pPlayer->Is3rdPerson());
                        if (pPlayer->Is3rdPerson())
                            LoadDynamicIdle(pPlayer);
                        pPlayer->SetFirstPerson(pPlayer->Is3rdPerson());
                    }
                    else
                        LoadDynamicIdle(pactor);
                }
                this->cSitSleepState = state;
                if ((state == 4 || state == 9) && pfurniture)
                {
                    if (pmarkdata && this->cCurrentFurnitureIndex < pmarkdata->QNumMarks())
                    {
                        FurnitureMark mark = pmarkdata->QMark(this->cCurrentFurnitureIndex);
                        NiPoint3 rotatedLocation;
                        NiMatrix3::TransformVertices(((TESObjectREFR*)this->pCurrentFurniture)->GetOrientation(),
                                                     ((TESObjectREFR*)this->pCurrentFurniture)->GetLocationOnReference(), 1, &mark.Position, &rotatedLocation);
                        FurnitureMarker.SetNumber(mark.QNumber());
                        FurnitureMarker.SetPosition(rotatedLocation);
                        FurnitureMarker.SetHeading(mark.GetHeading() + ((TESObjectREFR*)this->pCurrentFurniture)->GetData()->Angle.z);
                    }
                    UInt32 uiNumber = FurnitureMarker.QNumber();
                    NiPoint3 markerOffset = pfurniture->GetMarkerTargetOffset(uiNumber, pactor->GetScale());
                    NiMatrix3 rot;
                    rot.MakeZRotation(FurnitureMarker.GetHeading());
                    markerOffset = rot * markerOffset;
                    markerOffset.x = FurnitureMarker.Position.x + markerOffset.x;
                    markerOffset.y = FurnitureMarker.Position.y + markerOffset.y;
                    markerOffset.z = FurnitureMarker.Position.z + markerOffset.z;
                    pactor->SetPosition(markerOffset);
                    UInt8 saved = this->cSitSleepState;
                    this->cSitSleepState = 0;
                    if (pactor != pPlayer)
                    {
                        pactor->SetHeading(FurnitureMarker.GetHeading());
                        pactor->ModHeading(pfurniture->GetMarkerHeadingOffset(FurnitureMarker.QNumber()));
                    }
                    this->cSitSleepState = saved;
                    if (pactor->GetCharController())
                        pactor->GetCharController()->SetPosition(FurnitureMarker.Position);
                }
                if (!GetProcessLevel() && (this->cSitSleepState == 9 || this->cSitSleepState == 4) && !pactor->GetHorse())
                    bhkWorld::AdjustForceAddCount(root, 1, 1, 0);
            }
        }
        if (bReset)
        {
            this->pCurrentFurniture = 0;
            this->cSitSleepState = 0;
            if (pactor == pPlayer)
                pPlayer->ClearSitHeadingDelta();
        }
        if (this->cSitSleepState && !pactor->GetHorse() && !this->pCurrentFurniture)
        {
            this->cSitSleepState = 0;
            if (pactor == pPlayer)
                pPlayer->ClearSitHeadingDelta();
        }
    }
    if ((root && this->cKnockState == 2) || this->cKnockState == 1)
    {
        bhkWorld::SetMotion(root, hkMotion::MOTION_DYNAMIC, true, false);
        root->Update(0.0f, false);
    }
    ActiveEffect::FinishInitLoadGameActiveEffectList((BSSimpleList<ActiveEffect*>*)pActiveEffectList, pactor);
    bRefreshFlareFlags = true;
    if (pactor)
        RefreshMagicShaderEffects(pactor, true, false, false);
    if (bSummonedCreature && !pCommandingActor)
        pSaveLoadGame->AddFormToDeferredDeletionsList((TESObjectREFR*)pmob);
}

// Velocity of a ragdoll root.

// Whether a ragdoll bone lies face down.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006545E0 XB1.2.1 0x823FC9D0 PC1.2 0x00654110 PC1.1 0x0063E100 PC1.0 0x0063E340 XB1.0 ?.
void MiddleHighProcess::UpdateKnockState(Actor* apActor)
{
    Animation* panim = apActor->GetAnimation();
    if (apActor == pPlayer && panim == pPlayer->GetAnimation(true))
        return;
    if (apActor->IsDead(false) && apActor->GetLifeState() != ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
    {
        cKnockState = 0;
        return;
    }
    if (apActor->GetFatigue() < 0.0f || apActor->IsParalyzed() || apActor->GetLifeState() == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
    {
        if (!this->cKnockState)
        {
            if (GetSitSleepState())
            {
                if (apActor->GetHorse())
                    apActor->GetOffHorseQuick();
                else
                    apActor->GetOutofFurnitureQuick();
            }
            apActor->InterruptCast();
            if (apActor->IsParalyzed())
            {
                this->cKnockState = 3;
                bhkWorld::SetMotion(apActor->m_spData3D, hkMotion::MOTION_DYNAMIC, true, false);
                bhkRigidBody::SetFixed(apActor->m_spData3D, true);
                panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                panim->ZeroGlobalTransform();
                EndMoveMessage(apActor);
            }
            else
            {
                this->cKnockState = 4;
                NiPoint3 dr;
                panim->GetDelta(&dr, apActor, true, 0);
                dr = -dr / (float)(appTimer.GetSeconds() * 50.0f);
                bhkBlendController::DoKnockDown(apActor->m_spData3D, dr, false, 0.0f, 0);
                bhkRigidBody::SetFixed(apActor->m_spData3D, false);
                Script::SetActionFlag(0, apActor->GetExtra(), 0x40);
            }
        }
        else if (this->cKnockState == 2 || this->cKnockState == 1)
            Script::SetActionFlag(0, apActor->GetExtra(), 0x40);
    }
    switch ((SInt8)this->cKnockState)
    {
    case 2:
    case 4:
    {
        if (panim->GetAccumRoot() && !(bhkBlendCollisionObject::GetBipBlendValue(panim->GetAccumRoot()) <= 0.0f))
            return;
        apActor->StopCurrentDialogue();
        this->cKnockState = (this->cKnockState == 4) ? 3 : 1;
        BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
        if (panimData)
            panimData->SetDead(true, 0);
        panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
        panim->ZeroGlobalTransform();
        EndMoveMessage(apActor);
        return;
    }
    case 3:
    {
        if (!(apActor->GetFatigue() >= 0.0f) || apActor->IsParalyzed() || apActor->GetLifeState() == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
        {
            apActor->GetLifeState();
            return;
        }
        TESIdleForm* pidle = pIdleManager->GetIdleToPlay(apActor, 0);
        if (pidle)
        {
            panim->SpecialIdleQueue(pidle, AGS_WHOLE_BODY);
            BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
            if (panimData)
                panimData->SetDead(false, 0);
            this->cKnockState = 5;
            return;
        }
        Warning("No 'GetUp' animation found for actor '%s'.", apActor->GetFullName());
        ClearKnockState(apActor);
        return;
    }
    case 1:
    {
        float ftime = GetLastTimeProcessed();
        float fcurrent = appCalendar.GetHour();
        float fdif;
        if (fcurrent < ftime)
            fdif = ftime + 23.0f - fcurrent;
        else
            fdif = fcurrent - ftime;
        bool bmin = fdif > appCalendar.GetTimeScale() * 0.0006600000197067857f;
        bool bmax = fdif > appCalendar.GetTimeScale() * 0.001500000013038516f;
        if (!(apActor->GetFatigue() >= 0.0f) || apActor->IsParalyzed() || !bmin)
            return;
        if (!bmax && !apActor->IsCloseToGround(16.0f))
            return;
        UInt8 saved = this->cKnockState;
        this->cKnockState = 3;
        TESIdleForm* pidle = pIdleManager->GetIdleToPlay(apActor, 0);
        this->cKnockState = saved;
        BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
        if (panimData)
            panimData->SetDead(false, 0);
        this->cKnockState = 5;
        if (pidle)
        {
            panim->SpecialIdleQueue(pidle, AGS_WHOLE_BODY);
            return;
        }
        Warning("No 'GetUp' animation found for actor '%s'.", apActor->GetFullName());
        ClearKnockState(apActor);
        return;
    }
    case 5:
    {
        if (!panim->SpecialIdleLoaded() || (panim->GetCurrentSequence((ANIM_GROUP_SECTION)AGS_LOWER_BODY) && ((NiControllerSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY))->GetState() != 1))
        {
            if (!panim->pAnimIdle && !panim->pAnimIdleQueued)
                this->cKnockState = 3;
            return;
        }
        if (apActor->IsSwimming())
            panim->SpecialIdleFree(1, 0);
        else if (!panim->SpecialIdlePlay(apActor))
            panim->SpecialIdleFree(1, 0);
        NiNode* node = (NiNode*)(NiAVObject*)apActor->m_spData3D;
        NiAVObject* proot = panim->GetAccumRoot();
        if (proot)
        {
            proot = ((NiNode*)proot)->GetAt(0);
            NiAVObject* phead = apActor->GetActorBone(proot, "Bip01 Head");
            if (!phead)
                phead = (NiAVObject*)BSUtilities::GetObjectByName((NiNode*)proot, "Bip01 Neck");
            if (!phead)
                phead = (NiAVObject*)BSUtilities::GetObjectByName((NiNode*)proot, "Bip01 Spine1");
            if (phead)
            {
                NiPoint3 movedir = (phead->GetWorldTransform().m_Translate - proot->GetWorldTransform().m_Translate);
                bool standing = !GetCharController()->QQuadruped();
                if (standing)
                {
                    NiAVObject* pspine = apActor->GetActorBone(node, "Bip01 Spine");
                    if (pspine && bhkNiCollisionObject::GetFaceUp(pspine, 0))
                    {
                        movedir *= -1.0f;
                    }
                }
                float ftargetAngle = PathHigh::GetZAngleFromVector(movedir);
                this->cKnockState = 0;
                apActor->SetHeading(ftargetAngle);
            }
        }
        bhkRigidBody::SetFixed(node, false);
        bhkBlendController::DoGetUp(node, 0.0f);
        apActor->GetExtra()->SetRagDollData(0);
        this->cKnockState = 6;
        return;
    }
    case 6:
        if (panim->SpecialIdleDonePlaying())
            this->cKnockState = 0;
        return;
    default:
        return;
    }
}

// Runs the current package procedure.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00653930 XB1.2.1 0x823F86B0 PC1.2 0x00653460 PC1.1 0x006430B0 PC1.0 0x006432F0 XB1.0 ?.
void MiddleHighProcess::Update(MobileObject* apRef, float afTimeDelta)
{
    if (!apRef)
        return;
    Actor* apActor = dynamic_cast<Actor*>((MobileObject*)apRef);
    bool bevalflag = true;
    if (apActor)
    {
        CheckforNewPackage(apActor, false);
        TESPackage* pPack = GetPackageThatIsRunning();
        ResetTarget();
        if (!(!pPack || pPack->ePROCEDURE_TYPE == -1))
        {
            if (!((pPlayer->GetisInJail() || pPlayer->bEscapedfromJail) && ((UInt8)(pPack->PackData.iPackFlags >> 16) & 1)))
            {
                do
                {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                    // 1.2 change: every pass re-reads the running package; before, the package from before the loop was kept.
                    pPack = GetPackageThatIsRunning();
                    if (!pPack)
                        break;
#endif
                    SInt32 idistpack = pPack->ePROCEDURE_TYPE;
                    switch (Procedure_Action[idistpack][GetProcedureIndexPackingRunning()])
                    {
                    case 0:
                    {
                        TESObjectREFR* pRef = 0;
                        if (pPack->GetPackageLocation())
                            pRef = pPack->pPackLoc->GetLocReference();
                        if (pGenericLocation && !pRunOncePackage)
                            pRef = (TESObjectREFR*)pGenericLocation;
                        if (GetSitSleepState() && !apActor->GetCurrentPackage()->IsActorAtLocation(apActor, false, -1.0f))
                            ProcessGetUpOneHour(apActor);
                        ProcessTravel(apActor, 1, 1, -1);
                        if (!apActor->GetSitSleepState() && apActor->GetCurrentPackage() && apActor->GetCurrentPackage()->GetPackType() != 6
                            && apActor->GetCurrentPackage()->IsActorAtLocation(apActor, false, -1.0f) && apActor->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH
                            && (!pRef || !pRef->IsFurniture()))
                        {
                            bevalflag = true;
                            break;
                        }
                        bevalflag = false;
                        break;
                    }
                    case 2:
                        bevalflag = ProcessActivateOneHour(apActor);
                        break;
                    case 41:
                        ProcessMovementBlockedWait(apActor);
                        bevalflag = false;
                        break;
                    case 12:
                        ProcessDialogue(apActor);
                        bevalflag = false;
                        break;
                    case 43:
                        AddToProcedureIndexRunning(apActor, 2);
                        break;
                    case 27:
                        ProcessAim(apActor);
                        bevalflag = false;
                        break;
                    case 28:
                        ProcessNotify(apActor);
                        bevalflag = false;
                        break;
                    case 37:
                        ProcessRemoveWorn(apActor, true, false);
                        bevalflag = false;
                        break;
                    case 26:
                        ProcessCast(apActor);
                        break;
                    case 29:
                        ProcessAccompanyOneHour(apActor);
                        bevalflag = false;
                        break;
                    case 30:
                        ProcessUseItemAt(apActor);
                        bevalflag = false;
                        break;
                    case 13:
                    {
                        if (!pTarget)
                            SetTargetForPackage(apActor);
                        if (pTarget && !pTarget->GetDelete())
                        {
                            float distance = (float)pCurrentPackage->GetLocationRadius();
                            if (distance < 1.0f)
                                distance = 400.0f;
                            if (!(apActor->GetDistanceFromReference(pTarget, false) <= distance))
                            {
                                bevalflag = false;
                                break;
                            }
                        }
                        this->iCurrentProcedureIndex++;
                        bevalflag = false;
                        break;
                    }
                    case 14:
                        if (!pTarget)
                            SetTargetForPackage(apActor);
                        if (!pTarget)
                            this->iCurrentProcedureIndex++;
                        if (pTarget && pTarget->IsActor() && pPack->GetPackType() == 2)
                            CreateFollowforEscort(apActor, this->pCurrentPackage, 1);
                        ProcessActivateOneHour(apActor);
                        if (apActor->GetCurrentPackage() && apActor->GetCurrentPackage()->IsActorAtRefTarget(apActor) && apActor->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
                        {
                            bevalflag = true;
                            break;
                        }
                        bevalflag = false;
                        break;
                    case 1:
                    case 4:
                        iCurrentProcedureIndex++;
                        break;
                    case 5:
                        bevalflag = ProcessEatOneHour(apActor);
                        break;
                    case 6:
                        if (GetSitSleepState())
                            ProcessGetUpOneHour(apActor);
                        bevalflag = ProcessFollowOneHour(apActor, 3600.0f, 1);
                        break;
                    case 7:
                        if (GetSitSleepState())
                            ProcessGetUpOneHour(apActor);
                        bevalflag = ProcessEscortOneHour(apActor);
                        break;
                    case 9:
                        bevalflag = ProcessCombatOneHour(apActor, afTimeDelta);
                        break;
                    case 8:
                        if (GetSitSleepState())
                            ProcessGetUpOneHour(apActor);
                        ProcessAlarm(apActor);
                        bevalflag = false;
                        break;
                    case 15:
                        if (GetSitSleepState())
                            ProcessGetUpOneHour(apActor);
                        ProcessPursue(apActor, 0, 1, -1);
                        bevalflag = false;
                        break;
                    case 10:
                        if (GetSitSleepState())
                            ProcessGetUpOneHour(apActor);
                        ProcessFlee(apActor);
                        bevalflag = false;
                        break;
                    case 18:
                    case 23:
                        AddToProcedureIndexRunning(apActor, 1);
                        bevalflag = false;
                        break;
                    case 35:
                    case 44:
                        bevalflag = false;
                        break;
                    default:
                        bevalflag = false;
                        break;
                    }
                    if (apActor->GetCurrentProccesType() == PROCESS_TYPE_MIDDLE_HIGH)
                    {
                        TESPackage* ptemp = GetPackageThatIsRunning();
                        if (ptemp && Procedure_Action[idistpack = ptemp->ePROCEDURE_TYPE][GetProcedureIndexPackingRunning()] == 0x2C)
                        {
                            if (ptemp->ePROCEDURE_TYPE == 0)
                            {
                                if (!ptemp->IsActorAtLocation(apActor, false, -1.0f))
                                {
                                    AddToProcedureIndexRunning(apActor, -1);
                                    return;
                                }
                            }
                            else if (ptemp->ePROCEDURE_TYPE == 3 || ptemp->GetPackType() == 3 || ptemp->GetPackType() == 4)
                            {
                                AddToProcedureIndexRunning(apActor, -1);
                                return;
                            }
                            EndMoveMessage(apActor);
                            Script::SetActionFlag(ptemp, apActor->GetExtra(), 0x400);
                            if (ptemp->GetOncePerDay())
                                apActor->GetExtra()->SetRunOnceExtraPackage(ptemp, appCalendar.GetDay());
                            if (!ptemp->packSched.GetDuration())
                            {
                                pTarget = 0;
                                if (this->pRunOncePackage && !ContinuingPackageforPC())
                                {
                                    if (this->pRunOncePackage)
                                        delete this->pRunOncePackage;
                                    this->pRunOncePackage = 0;
                                }
                                else if (pCurrentPackage->GetIsCreated())
                                {
                                    TESPackage* ref = pCurrentPackage;
                                    if (ref->IsInterruptPackage())
                                    {
                                        apActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                                        if (apActor->GetExtra()->GetPackageExtra())
                                        {
                                            BaseProcess* process = apActor->GetCurrentAIProcess();
                                            process->pCurrentPackage = apActor->GetExtra()->GetPackageExtra();
                                            apActor->AddChangeFlagsForPackage(apActor->GetCurrentAIProcess()->pCurrentPackage);
                                            process = apActor->GetCurrentAIProcess();
                                            process->iCurrentProcedureIndex = apActor->GetExtra()->GetPackageExtraIndex();
                                            process = apActor->GetCurrentAIProcess();
                                            process->SetTarget(apActor->GetExtra()->GetPackageExtraTarget());
                                            apActor->SetActionComplete(apActor->GetExtra()->GetPackageExtraComplete());
                                            process = apActor->GetCurrentAIProcess();
                                            process->SetTargetActivated(apActor->GetExtra()->GetPackageExtraActivate());
                                            apActor->GetExtra()->RemovePackageExtra();
                                        }
                                        else
                                        {
                                            apActor->GetCurrentAIProcess()->pCurrentPackage = 0;
                                            apActor->GetCurrentAIProcess()->iCurrentProcedureIndex = 0;
                                            apActor->GetCurrentAIProcess()->SetTarget(0);
                                            apActor->SetActionComplete(0);
                                            apActor->GetCurrentAIProcess()->SetTargetActivated(0);
                                            apActor->GetCurrentAIProcess()->CheckforNewPackage(apActor, false);
                                        }
                                    }
                                    else
                                        pCurrentPackage = 0;
                                    if (ref)
                                        delete ref;
                                    if (!bCompleteMovement)
                                        EndMoveMessage(apActor);
                                }
                                if (pAquireObject)
                                    operator delete((void*)pAquireObject);
                                pAquireObject = 0;
                                pItemBeingUsed = 0;
                                BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
                                while (list->m_pkNext || list->m_item)
                                {
                                    ObjectstoAquire* pobj = list->m_item;
                                    if (pobj)
                                        delete pobj;
                                    list->Remove(pobj);
                                }
                                pGenericLocation = 0;
                                GenericLocationsList.RemoveAll();
                            }
                        }
                    }
                } while (bevalflag);
            }
        }
    }
    if (bUseBackgroundPathing.uValue.b && apActor && pPathBuilder && pPathBuilder->ActorHasPathQueued(apActor))
        return;
    apRef->GetCurrentAIProcess()->ComputeLastTimeProcessed();
}

// Updates the sleep state of an actor.
// Shader of detected life.
// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

// Mouse position of the debug text.
// Name & args src: OR PDB. GLOBAL PC1.2.1 0x00B1399C XB1.2.1 ? PC1.2 0x00B1399C PC1.1 0x00AFAC54 PC1.0 0x00AE1704 XB1.0 ?
extern SettingT<INISettingCollection> iConsoleTextXPos;
// GLOBAL PC1.2.1 0x00B139A4 XB1.2.1 ? PC1.2 0x00B139A4 PC1.1 0x00AFABD8 PC1.0 0x00AE1688 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iConsoleTextYPos;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00657CC0 XB1.2.1 0x823F6F48 PC1.2 0x006577F0 PC1.1 0x006424E0 PC1.0 0x00642720 XB1.0 ?.
void MiddleHighProcess::Update(MobileObject* apRef)
{
    char string[300];
    char stringBuffer[300];
    Actor* object = (Actor*)apRef;
    if (!apRef)
        return;
    if (!apRef->Get3D() || apRef->GetDeleted() || apRef->GetDisabled() || !apRef->GetParentCell()
        || !apRef->GetParentCell()->GetLoaded())
    {
        ComputeLastTimeProcessed();
        return;
    }
    Actor* apActor = dynamic_cast<Actor*>((MobileObject*)apRef);
    if (apActor)
    {
        if (bDetectLifeDetected)
            bDetectLifeDetected = DetectLifeEffect::CheckActorDetected(apActor, bDetectLifeDetected);
        bool bNewPackage = CheckforNewPackage(apActor, false);
        TESPackage* pPack = GetPackageThatIsRunning();
        if (bNewPackage || (!pPack && !bCompleteMovement))
            ClearCurrentDataforProcess(apActor);
        pPack = GetPackageThatIsRunning();
        ResetTarget();
        if (bNewPackage)
        {
            apActor->AlertAccompanyToPackageChange();
            SetLocationForPackage(apActor);
        }
        if (pPack && pPack->ePROCEDURE_TYPE != -1
            && (!((pPlayer->GetisInJail() || pPlayer->bEscapedfromJail) && (pPack->GetWaiting()))))
        {
        DebugText* pdText = DebugText::Instance(1);
        const char* pText = pdText->GetDebugText((float)iConsoleTextXPos.uValue.i, (float)(iConsoleTextYPos.uValue.i- iConsoleLineSpacing), 1);
        SInt32 index = pPack->ePROCEDURE_TYPE;
        switch (Procedure_Action[index][GetProcedureIndexPackingRunning()])
        {
        case 0:
            ProcessTravel(apActor, bNewPackage, 1, 0x101);
            break;
        case 41:
            ProcessMovementBlockedWait(apActor);
            break;
        case 2:
            ProcessActivate(apActor, true);
            break;
        case 43:
            AddToProcedureIndexRunning(apActor, 2);
            break;
        
        case 27:
            ProcessAim(apActor);
            break;
        case 35:
            ProcessChooseSpell(apActor);
            break;
        case 32:
            ProcessAmbushWait(apActor);
            break;
        case 40:
            ProcessSummonCreatureDefend(apActor);
            break;
        case 9:
            ProcessCombat(apActor);
            break;
        case 28:
            ProcessNotify(apActor);
            break;
        case 26:
            ProcessCast(apActor);
            break;
        case 37:
            ProcessRemoveWorn(apActor, true, false);
            break;
        case 36:
            ProcessFleeNonCombat(apActor);
            break;
        case 3:
            ProcessAquire(apActor);
            break;
        case 30:
            ProcessUseItemAt(apActor);
            break;
        case 29:
            ProcessAccompany(apActor);
            break;
        case 17:
            if (!pTarget)
            {
                SetTargetForPackage(apActor);
                if (!pTarget)
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    if (!this->bCompleteMovement)
                        EndMoveMessage(apActor);
                }
            }
            CreateFollowforEscort(apActor, pPack, 1);
            AddToProcedureIndexRunning(apActor, 1);
            break;
        case 13:
            if (!pTarget)
                SetTargetForPackage(apActor);
            if (!pTarget || pTarget->GetDelete())
                AddToProcedureIndexRunning(apActor, 1);
            if (!pPack->GetWaiting())
            {
                if (apActor->GetCurrentPackage()->GetPackType() == 1)
                {
                    float distance = (float)(SInt32)pCurrentPackage->pPackTarg->GetTargValue();
                    if (apActor->GetDistanceFromReference(pTarget, false) <= distance)
                        AddToProcedureIndexRunning(apActor, 1);
                }
                else
                {
                    SInt32 idistpack = pPack->pPackTarg->GetTargValue();
                    if (idistpack <= 0)
                        idistpack = 200;
                    float fwaitdistance;
                    if (apActor->GetParentCell()->GetInterior())
                        fwaitdistance = *fAIEscortWaitDistanceInterior.GetFloatPtr();
                    else
                        fwaitdistance = idistpack * *fAIEscortWaitDistanceExterior.GetFloatPtr();
                    if (apActor->GetDistanceFromReference(pTarget, false) <= fwaitdistance * 0.5f)
                        AddToProcedureIndexRunning(apActor, 1);
                }
            }
            else if (!pPlayer->IsPlayerFollower(apActor) && pPlayer->GetNumberOfFollowers() < iNumberActorsAllowedToFollowPlayer.uValue.i)
                pPack->SetWaiting(false);
            break;
        case 22:
            ProcessGetUp(apActor);
            if (!GetSitSleepState())
                AddToProcedureIndexRunning(apActor, 1);
            break;
        case 14:
            ProcessActivate(apActor, false);
            break;
        case 4:
            if (Interface::GetTargetREFR() == apActor)
            {
                sprintf(string, "%s is sleeping ", apActor->GetFullName(), PackageTypeNames[(SInt8)this->pCurrentPackage->GetPackType()]);
                if (!pText || _mbsicmp((unsigned char*)string, (unsigned char*)pText))
                    Interface::PrintLine(string);
            }
            break;
        case 5:
            ProcessEat(apActor);
            break;
        case 6:
            ProcessFollow(apActor, 1, -1, 0);
            break;
        case 7:
            ProcessEscort(apActor);
            break;
        case 12:
            ProcessDialogue(apActor);
            break;
        case 8:
            ProcessAlarm(apActor);
            break;
        case 15:
            ProcessPursue(apActor, 0, 1, -1);
            break;
        case 23:
            MountTheHorse(apActor);
            break;
        case 10:
            ProcessFlee(apActor);
        case 44:
            if (pPack->GetPackType() == 3 || pPack->GetPackType() == 4)
            {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
            if (!pPack->IsActorAtLocation(apActor, false, -1.0f))
            {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
            Script::SetActionFlag(pPack, apActor->GetExtra(), 0x400);
            if (pPack->GetOncePerDay())
                apActor->GetExtra()->SetRunOnceExtraPackage(pPack, appCalendar.GetDay());
            if (Interface::GetTargetREFR() == apActor)
            {
                sprintf(stringBuffer, "%s is done with %s", apActor->GetFullName(), PackageTypeNames[(SInt8)pCurrentPackage->GetPackType()]);
                if (!pText || _mbsicmp((unsigned char*)stringBuffer, (unsigned char*)pText))
                    Interface::PrintLine(stringBuffer);
            }
            if (pPack->packSched.GetDuration())
                break;
            pTarget = 0;
            if (pRunOncePackage)
            {
                delete this->pRunOncePackage;
                this->pRunOncePackage = 0;
            }
            else if (pCurrentPackage->GetIsCreated())
            {
                apActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                if (pCurrentPackage)
                    delete pCurrentPackage;
                pCurrentPackage = 0;
                if (!this->bCompleteMovement)
                    EndMoveMessage(apActor);
            }
            if (pAquireObject)
                operator delete((void*)pAquireObject);
            pAquireObject = 0;
            while (!ObjectList.IsEmpty())
            {
                ObjectstoAquire* pobj = ObjectList.m_item;
                if (pobj)
                    delete pobj;
                ObjectList.Remove(pobj);
            }
            pGenericLocation = 0;
            GenericLocationsList.RemoveAll();
            break;
        }
        }
    }
    if (bUseBackgroundPathing.uValue.b && apActor && pPathBuilder)
    {
        if (pPathBuilder->ActorHasPathQueued(apActor))
            return;
        pPathBuilder->RemovePathForActor(apActor);
    }
    object->GetCurrentAIProcess()->ComputeLastTimeProcessed();
}

// GLOBAL PC1.2.1 0x00B36A88 XB1.2.1 ? PC1.2 0x00B36A88 PC1.1 0x00AF5D80 PC1.0 0x00ADCF20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath;

// FUNCTION PC1.2.1 0x00651F70 XB1.2.1 0x823F0F58 PC1.2 0x00651AA0 PC1.1 0x00642260 PC1.0 0x006424A0 XB1.0 ?.
MiddleHighProcess::~MiddleHighProcess()
{
    BSSimpleList<ActiveEffect*>* plist = (BSSimpleList<ActiveEffect*>*)pActiveEffectList;
    if (plist)
    {
        BSSimpleList<ActiveEffect*>* node = plist;
        while (node && node->GetItem())
        {
            delete node->m_item;
            node = node->m_pkNext;
        }
        ((BSSimpleList<ActiveEffect*>*)pActiveEffectList)->RemoveAll();
        delete (BSSimpleList<ActiveEffect*>*)pActiveEffectList;
    }
    delete pWeapon;
    delete pTorch;
    delete pAmmo;
    delete pShield;
    pWeapon = 0;
    pTorch = 0;
    pAmmo = 0;
    pShield = 0;
    spCharController = 0;
    if (this->pRunOncePackage)
    {
        if (pSaveLoadGame->GetLoading())
            pSaveLoadGame->DeleteForm(this->pRunOncePackage);
        else if (this->pRunOncePackage)
            delete this->pRunOncePackage;
    }
    if (!DeadDetectList.IsEmpty())
        DeadDetectList.RemoveAll();
    delete pAnimation;
    this->pAnimation = 0;
    pLightingProperty = 0;
    RefListChairBed.RemoveAll();
    BSSimpleList<ArrowProjectile*>* arrows = pAttachedArrowList;
    if (arrows)
    {
        BSSimpleList<ArrowProjectile*>* node = arrows;
        while (node && !node->IsEmpty())
        {
            ArrowProjectile* parrow = node->m_item;
            if (parrow)
                parrow->ClearAttachedRef();
            node = node->m_pkNext;
        }
        this->pAttachedArrowList->RemoveAll();
        delete pAttachedArrowList;
    }
    pAttachedArrowList = 0;
}

// Runs the travel procedure and uses the furniture at its end.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00652A20 XB1.2.1 0x823F5DC8 PC1.2 0x00652550 PC1.1 0x0063C100 PC1.0 0x0063C310 XB1.0 ?.
void MiddleHighProcess::ProcessTravel(Actor* apActor, bool abNewpackage, bool abInterateindex, SInt32 aemovemode)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    if (abNewpackage || (bCompleteMovement && !pPackage->IsActorAtLocation(apActor, false, -1.0f)
                 && !DidPathingFail()))
    {
        if (!SetupPathFinding(apActor, pPackage->GetLocationCoord(apActor), pPackage->GetLocationCell(apActor), pPackage->GetLocationWorld(apActor)))
            return;
    }
    float fdistance = apActor->GetDistanceFromPoint(pPackage->GetLocationCoord(apActor));
    float radius = pPackage->GetRadiusofPackage(apActor, 1);
    TESObjectREFR* pRef = 0;
    if (pPackage->pPackLoc)
        pRef = pPackage->pPackLoc->GetLocReference();
    if (pGenericLocation && !pRunOncePackage)
        pRef = (TESObjectREFR*)pGenericLocation;
    if (pRef && pRef == apActor->GetHorse() && pRef->IsDead(false))
    {
        SetRunOncePackage(0);
        apActor->SetHorse(0);
        ((Actor*)pRef)->SetRider(0);
    }
    if (pPackage->GetPackType() == 5)
        radius = 20.0f;
    bool batRef = false;
    if (pRef && pRef->IsFurniture() && pPackage->GetPackType() != 5)
    {
        if (!pCurrentFurniture)
            this->pCurrentFurniture = (TESObjectREFR*)pRef;
        if (GetSitSleepState())
            batRef = true;
        else if (!GetSitSleepState() && ((TESObjectREFR*)this->pCurrentFurniture)->GetMarkerUsed(cCurrentFurnitureIndex) && !this->bCompleteMovement)
        {
            this->pCurrentFurniture = 0;
            (&FurnitureMarker)->SetHeading(0.0f);
            FurnitureMarker.cNumber = 0;
            FurnitureMarker.Position = NiPoint3::ZERO;
            this->cCurrentFurnitureIndex = 0x7F;
            EndMoveMessage(apActor);
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
    }
    if (!batRef && !(pPackage->IsActorAtLocation(apActor, false, -1.0f) || DidPathingFail()))
    {
        if (!apActor)
            return;
        if (!apActor->GetHorse() && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING))
        {
            apActor->InitiateGetUpPackage();
            return;
        }
        if (pRef && pRef->IsFurniture())
        {
            NiPoint3 point = apActor->GetLocationOnReference();
            UInt32 inum = 0;
            if (!this->pCurrentFurniture)
                this->pCurrentFurniture = (TESObjectREFR*)pRef;
            if (((TESObjectREFR*)this->pCurrentFurniture)->GetClosestFreeMarker(point, 1, 1, FurnitureMarker, inum))
            {
                if (!SetupPathFinding(apActor, FurnitureMarker.Position, pPackage->GetLocationCell(apActor), pPackage->GetLocationWorld(apActor)))
                    return;
                this->pCurrentFurniture = (TESObjectREFR*)pRef;
                this->cCurrentFurnitureIndex = (UInt8)inum;
            }
            else
            {
                EndMoveMessage(apActor);
                SetProcedureIndexRunning(Procedure::GetProcedureCount(pPackage->GetProcedureType()) - 1);
            }
        }
        else if (pPackage->pPackLoc && pPackage->pPackLoc->GetLocReference())
        {
            Actor* plocactor = dynamic_cast<Actor*>(pPackage->pPackLoc->GetLocReference());
            if (plocactor)
            {
                float fcurrentdistance = ((lastSeenPostion - plocactor->GetLocationOnReference())).Length();
                if (fcurrentdistance > *fAIMoveDistanceToRecalcFollowPath.GetFloatPtr() || (fdistance > radius && this->bCompleteMovement))
                {
                    if (!SetupPathFinding(apActor, plocactor->GetLocationOnReference(), plocactor->GetParentCell(), plocactor->GetWorldSpace()))
                        return;
                    this->lastSeenPostion = plocactor->GetLocationOnReference();
                }
            }
        }
        {
            TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
            float fhour = appCalendar.GetHour();
            if (fhour < apActor->GetLastTimeProcessed())
                fhour += 24.0f;
            float ftimedelta = fhour - apActor->GetLastTimeProcessed();
            float scale = ptimescale->GetValue();
            MoveActorTowardsGoalTimeDelta(apActor, pPackage->GetLocationCoord(apActor), pPackage->GetLocationCell(apActor), pPackage->GetLocationWorld(apActor),
                    3600.0f / scale * ftimedelta, pPackage->GetRadiusofPackage(apActor, 1));
            return;
        }
    }
    if (!bLockedLocation)
    {
        if (pPackage->GetLockDoorsAtLocation())
            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                       LowProcess::LockDoorsatLocation, (intptr_t)apActor);
        bLockedLocation = 1;
    }
    if (pPackage->GetUnlockDoorsAtLocation())
        pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                   LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
    if ((!bDoneClothesChange && pPackage->GetForceUnequipArmor()) || pPackage->GetForceUnequipWeapon())
    {
        bDoneClothesChange = 1;
        if (pPackage->GetForceUnequipArmor())
        {
            TESNPC* pnpc = dynamic_cast<TESNPC*>(apActor->GetObjectReference());
            TESCreature* pcreature = dynamic_cast<TESCreature*>(apActor->GetObjectReference());
            bool abweararmor = true;
            bool abwearweapon = true;
            if (this->pCurrentPackage)
            {
                if (this->pCurrentPackage->GetForceUnequipArmor())
                    abweararmor = false;
                if (this->pCurrentPackage->GetForceUnequipWeapon())
                    abwearweapon = false;
            }
            if (pnpc)
                pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, 0, 1);
            else if (pcreature)
                pcreature->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
        }
        else
        {
            ItemChange* pweapon = GetCurrentWeapon(true);
            if (pweapon)
                apActor->UnEquipObject(pweapon->pContainerObj, 1, pweapon->pExtraObjectList->m_item, 0, 0, 0);
        }
    }
    if (pRef)
    {
        if (pRef->IsFurniture())
        {
            if (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            {
                if (abInterateindex)
                    AddToProcedureIndexRunning(apActor, 1);
                EndMoveMessage(apActor);
                return;
            }
            if (pPlayer->IsSleepingorResting())
            {
                TESFurniture* pFurniture = dynamic_cast<TESFurniture*>(pRef->GetObjectReference());
                FurnitureMark* pweapon = (FurnitureMark*)GetFurnitureMarker();
                apActor->SetChaseBip(true);
                apActor->SetHeading((float)(pweapon->sHeading / 1000.0f));
                NiPoint3 markerOffset = pFurniture->GetMarkerTargetOffset(pweapon->QNumber(), apActor->GetScale());
                NiMatrix3 rot;
                rot.MakeZRotation((float)(pweapon->sHeading / 1000.0f));
                markerOffset = rot * markerOffset;
                pRef->SetMarkerUsed(this->cCurrentFurnitureIndex, 1);
                apActor->SetPosition((pweapon->Position + markerOffset));
                apActor->ModHeading(pFurniture->GetMarkerHeadingOffset(pweapon->QNumber()));
                bool bed = false;
                if (pPackage->GetPackType() == 4)
                {
                    bed = true;
                    SetSitSleepState(apActor, SIT_SLEEP_LOAD_SLEEP_IDLE, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
                    apActor->GetCurrentAIProcess()->SetProcedureIndexRunning(1);
                    apActor->GetCurrentAIProcess()->ProcessRemoveWorn(apActor, 0);
                }
                else
                    SetSitSleepState(apActor, SIT_SLEEP_LOAD_SIT_IDLE, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
                if (!LoadDynamicIdle(apActor))
                    return;
                if (bed)
                {
                    BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
                    if (panimData)
                        panimData->SetDead(true, 0);
                    SetSitSleepState(apActor, SIT_SLEEP_IS_SLEEPING, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
                    return;
                }
                SetSitSleepState(apActor, SIT_SLEEP_IS_SITTING, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
                return;
            }
            else
            {
                SitOrSleep(apActor);
                return;
            }
        }
    }
    if ((pRef && pRef->GetObjectReference() == pXMarkerHeading)
        || (pPackage->pPackLoc && pPackage->pPackLoc->GetLocType() == PLT_EDITORLOC))
    {
        if (!DidPathingFail() && !apActor->GetSitSleepState())
        {
            float ftargetangle;
            if (pRef)
                ftargetangle = pRef->GetData()->Angle.z;
            else
                ftargetangle = apActor->GetStartingAngle().z;
            apActor->SetHeading(ftargetangle);
        }
    }
    EndMoveMessage(apActor);
    if (!abInterateindex)
        return;
    if (DidPathingFail() && pPackage->GetMustComplete())
        return;
    AddToProcedureIndexRunning(apActor, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064E240 XB1.2.1 ? PC1.2 0x0062D790 PC1.1 0x0061E9B0 PC1.0 0x0063D040 XB1.0 ?.
void MiddleHighProcess::SortObjectListByType()
{
    BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
    if (!list)
        return;
    UInt32 count = list->ItemsInList();
    bool swapped = true;
    for (BSSimpleList<ObjectstoAquire*>* node = list; count && swapped; count--, node = node->m_pkNext)
    {
        swapped = false;
        for (BSSimpleList<ObjectstoAquire*>* other = node; other; other = other->m_pkNext)
        {
            ObjectstoAquire* a = (ObjectstoAquire*)node->m_item;
            ObjectstoAquire* b = (ObjectstoAquire*)other->m_item;
            if ((SInt32)a->eType > (SInt32)b->eType)
            {
                node->m_item = b;
                other->m_item = a;
                swapped = true;
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0064E2B0 XB1.2.1 ? PC1.2 0x0062D800 PC1.1 0x0063CE30 PC1.0 0x0063D0A0 XB1.0 ?.
void MiddleHighProcess::SortObjectListByDistance()
{
    BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
    if (!list)
        return;
    UInt32 count = list->ItemsInList();
    bool swapped = true;
    for (BSSimpleList<ObjectstoAquire*>* node = list; count && swapped; count--, node = node->m_pkNext)
    {
        swapped = false;
        for (BSSimpleList<ObjectstoAquire*>* other = node; other; other = other->m_pkNext)
        {
            ObjectstoAquire* a = (ObjectstoAquire*)node->m_item;
            ObjectstoAquire* b = (ObjectstoAquire*)other->m_item;
            if (a->iWantValue > b->iWantValue)
            {
                node->m_item = b;
                other->m_item = a;
                swapped = true;
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00655FE0 XB1.2.1 0x823FFCF0 PC1.2 0x00655B10 PC1.1 0x0063F860 PC1.0 0x0063FAA0 XB1.0 ?.
float MiddleHighProcess::CalculateLightValue(Actor* apActor, bool abIgnoreTorch)
{
    Actor* actor = apActor;
    float total = 0.0f;
    BSShaderLightingProperty* property = (BSShaderLightingProperty*)(NiProperty*)pLightingProperty;
    if (pLightingProperty)
    {
        NiPointer<NiLight> spLight;
        total = 0.0f;
        float ambient = 0.0f;
        float other = 0.0f;
#ifdef VIBLIVION
        // The player's value comes from the scene's lights below; its list only decides the refresh. That list and
        // its iterator are the first person model's, which the render thread may be lighting: main leaves both alone.
        bool bRtSkip = actor == pPlayer && RenderThreadBusyOnMain();
        // Others use a local iterator: the render thread uses the property's own (an NPC's can be its hair).
        NiTListItem<ShadowSceneLight*>* pLightPos = bRtSkip ? NULL : property->kLights.GetHeadPos();
        ShadowSceneLight* light = pLightPos ? property->kLights.GetNext(pLightPos) : 0;
#else
        ShadowSceneLight* light = property->GetFirstLight();
#endif
        NiLight* ownLight = 0;
        if ((UInt8)abIgnoreTorch)
        {
            REFR_LIGHT* data = actor->GetLight();
            if (data)
                ownLight = (NiPointLight*)data->spLight;
        }
#ifdef VIBLIVION
        if (!light && actor == pPlayer && !bRtSkip)
#else
        if (!light && actor == pPlayer)
#endif
        {
            NiNode* pPlayer3D = (NiNode*)pPlayer->Get3D(true);
            ShadowSceneNode::UpdateQueuedObjectLightingList(pPlayer3D, 0);
            light = ((BSShaderLightingProperty*)(NiProperty*)this->pLightingProperty)->GetFirstLight();
        }
        UInt8 ucSceneIndex = ((BSShaderLightingProperty*)(NiProperty*)pLightingProperty)->ulFlags >> 28;
        ShadowSceneNode* scene = BSShaderManager::GetShadowSceneNode(ucSceneIndex);
        if (!scene)
        {
            actor->InitLightingPropertyPtr(actor->m_spData3D);
            total = 0.0f;
        }
        else
        {
            ShadowSceneLight* sun = scene->pSunLight;
            SInt32 count = 0;
            NiPoint3 point = actor->GetLocationOnReference();
            float half = actor->GetBoundMax().z - actor->GetBoundMin().z - 1.0f;
            half = half * 0.5f;
            point.z = point.z + half;
            if (actor == pPlayer)
            {
                total = scene->GetLuminanceAtPoint(point, count, ambient, other, ownLight);
            }
            else
            {
                while (light)
                {
                    total = light->GetLuminanceAtPoint(point, ownLight) + total;
#ifdef VIBLIVION
                    light = pLightPos ? property->kLights.GetNext(pLightPos) : 0;
#else
                    light = ((BSShaderLightingProperty*)(NiProperty*)pLightingProperty)->GetNextLight();
#endif
                    count++;
                }
            }
            if (actor->GetParentCell() && actor->GetParentCell()->GetInterior())
                total = ambient + total;
            else if (sun)
                total = sun->GetLuminanceAtPoint(point, 0) + total;
            total = total * 100.0f;
        }
    }
    if (total > 100.0f)
        total = 100.0f;
    else if (total < 0.0f)
        total = 0.0f;
    return total;
}

// FUNCTION PC1.2.1 0x0064AC60 XB1.2.1 ? PC1.2 0x0064A8A0 PC1.1 0x00636B40 PC1.0 0x00636D90 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00637090 PC1.0 0x00637300 XB1.0 ?.
// FUNCTION PC1.2.1 0x0064ACF0 XB1.2.1 0x823F0B78 PC1.2 0x0064A960 PC1.1 0x006370E0 PC1.0 0x00637350 XB1.0 ?.
template class NiTMap<LowProcess *, LP_LOCK_DATA >;


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064FFF0 XB1.2.1 ? PC1.2 0x0064FB20 PC1.1 0x0063DF30 PC1.0 0x0063E1A0 XB1.0 ?.
void MiddleHighProcess::SetAnimation(Animation* apAnim)
{
    Animation* pOld = pAnimation;
    if (pOld)
    {
        if (pOld == apAnim)
            return;
        delete pOld;
    }
    this->pAnimation = apAnim;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0064EE20 XB1.2.1 ? PC1.2 0x0064E9B0 PC1.1 0x0063D780 PC1.0 0x0063D9F0 XB1.0 ?.
bool MiddleHighProcess::ProcessEatOneHour(Actor* apActor)
{
    ItemChange* pfood = apActor->GetBestFoodItem();
    if (pfood)
    {
        ExtraDataList* pExtra = 0;
        if (pfood->pExtraObjectList)
            pExtra = pfood->pExtraObjectList->m_item;
        apActor->Eat(pfood->pContainerObj, pExtra, 1);
        iCurrentProcedureIndex++;
    }
    return false;
}

// Biped node names.

// Caches the weapon, sheath and back nodes for the current weapon type.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006541A0 XB1.2.1 0x823FB2B0 PC1.2 0x00653CD0 PC1.1 0x0063D9A0 PC1.0 0x0063DC10 XB1.0 ?.
void MiddleHighProcess::StoreBonePointers(NiControllerManager* apManager, NiNode* ap3D)
{
    bool bFirst = false;
    SInt32 ibone = 5;
    SInt32 iType = ((TESObjectWEAP*)pWeapon->pContainerObj)->GetWeaponType();
    if (iType == 1 || (iType > 2 && iType <= 5))
        ibone = 4;
    if (apManager)
    {
        if (pPlayer->GetAnimation(1) && apManager == pPlayer->GetAnimation(1)->GetControllerManager())
        {
            p1stPersonWeaponBone = (NiNode*)apManager->GetObjectPalette()->GetAVObject(bipedBoneName[3]);
            p1stPersonSheathedWeaponBone = (NiNode*)apManager->GetObjectPalette()->GetAVObject(bipedBoneName[ibone]);
            p1stPersonTorchBone = (NiNode*)apManager->GetObjectPalette()->GetAVObject(bipedBoneName[8]);
            p1stPersonShieldBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[7]);
            p1stPersonQuiverBone = (NiNode*)apManager->GetObjectPalette()->GetAVObject(bipedBoneName[6]);
            bFirst = true;
        }
        else
        {
            pWeaponBone = (NiNode*)apManager->GetObjectPalette()->GetAVObject(bipedBoneName[3]);
            pSheathedWeaponBone = (NiNode*)apManager->GetObjectPalette()->GetAVObject(bipedBoneName[ibone]);
            pTorchBone = (NiNode*)apManager->GetObjectPalette()->GetAVObject(bipedBoneName[8]);
            pShieldBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[7]);
            pQuiverBone = (NiNode*)apManager->GetObjectPalette()->GetAVObject(bipedBoneName[6]);
        }
    }
    else if (ap3D)
    {
        if (pPlayer->GetAnimation(1) && ap3D == pPlayer->GetAnimation(1)->pAnimRoot)
        {
            p1stPersonWeaponBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[3]);
            p1stPersonSheathedWeaponBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[ibone]);
            p1stPersonTorchBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[8]);
            p1stPersonShieldBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[7]);
            p1stPersonQuiverBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[6]);
            bFirst = true;
        }
        else
        {
            pWeaponBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[3]);
            pSheathedWeaponBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[ibone]);
            pTorchBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[8]);
            pShieldBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[7]);
            pQuiverBone = (NiNode*)BSUtilities::GetObjectByName(ap3D, bipedBoneName[6]);
        }
    }
    if (bFirst)
    {
        p1stPersonArrowBone = 0;
        RemoveScabard(p1stPersonWeaponBone);
    }
    else
    {
        pArrowBone = 0;
        RemoveScabard(pWeaponBone);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00654F10 XB1.2.1 0x823FE010 PC1.2 0x00654A40 PC1.1 0x0063E9B0 PC1.0 0x0063EBF0 XB1.0 ?.
bool MiddleHighProcess::ProcessGetUp(Actor* apActor)
{
    Animation* panim = apActor->GetAnimation();
    if (!panim)
        return false;
    if (!pCurrentFurniture)
    {
        SetSitSleepState(apActor, SIT_SLEEP_NORMAL, 0, 0x7F);
        AddToProcedureIndexRunning(apActor, 1);
        return false;
    }
    bool bSleep = ((TESFurniture*)((TESObjectREFR*)pCurrentFurniture)->GetObjectReference())->IsSleepMarker(FurnitureMarker.QNumber());
    UInt8 ucState = cSitSleepState;
    if (cSitSleepState == 4 && bSleep)
        return false;
    if (cSitSleepState == 9 && !bSleep)
        return false;
    switch (ucState)
    {
    case 4:
    case 9:
    {
        if (bSleep)
        {
            BSFaceGenAnimationData* pFaceData = apActor->GetFaceAnimationData();
            if (pFaceData)
                pFaceData->SetDead(false, 0);
            SetSitSleepState(apActor, SIT_SLEEP_WANT_TO_WAKE, this->pCurrentFurniture, cCurrentFurnitureIndex);
        }
        else
            SetSitSleepState(apActor, SIT_SLEEP_WANT_TO_STAND, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
        TESIdleForm* pIdle = pIdleManager->GetIdleToPlay(apActor, this->pCurrentFurniture);
        if (!pIdle)
        {
            ((TESObjectREFR*)this->pCurrentFurniture)->SetMarkerUsed(this->cCurrentFurnitureIndex, 0);
            panim->cSkipNextBlend = 1;
            SetSitSleepState(apActor, SIT_SLEEP_NORMAL, this->pCurrentFurniture, 0x7F);
            apActor->CheckShieldTorch(0, 0);
            UInt32 marker = FurnitureMarker.cNumber;
            apActor->ModHeading(-((TESFurniture*)((TESObjectREFR*)this->pCurrentFurniture)->GetObjectReference())->GetMarkerHeadingOffset(marker));
            apActor->SetHeading((float)(apActor->GetHeading() + 3.1415927410125732f));
            (&FurnitureMarker)->SetHeading(0.0f);
            FurnitureMarker.cNumber = 0;
            FurnitureMarker.Position = NiPoint3::ZERO;
            this->pCurrentFurniture = 0;
            apActor->SetChaseBip(false);
            if (bSleep)
            {
                bool bArmor = true;
                bool bWeapon = true;
                TESPackage* pPackage = GetPackageThatIsRunning();
                if (pPackage)
                {
                    if (pPackage->GetForceUnequipArmor())
                        bArmor = false;
                    if (pPackage->GetForceUnequipWeapon())
                        bWeapon = false;
                }
                if (apActor->IsNpc())
                {
                    TESNPC* pNPC = dynamic_cast<TESNPC*>(apActor->GetObjectReference());
                    if (pNPC)
                        pNPC->InitDefaultWorn(apActor, bArmor, bWeapon, false, true);
                }
                else
                {
                    TESCreature* pCreature = dynamic_cast<TESCreature*>(apActor->GetObjectReference());
                    if (pCreature)
                        pCreature->InitDefaultWorn(apActor, bArmor, bWeapon, 1);
                }
            }
            return false;
        }
        panim->SpecialIdleQueue(pIdle, pIdle->GetIdleAnimGroupSection());
        return true;
    }
    case 5:
    case 10:
        if (panim->SpecialIdleLoaded()
            && (!panim->GetCurrentSequence((ANIM_GROUP_SECTION)AGS_LOWER_BODY) || ((NiControllerSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY))->GetState() == 1))
        {
            panim->cSkipNextBlend = 1;
            SIT_SLEEP_STATE eOld = (SIT_SLEEP_STATE)this->cSitSleepState;
            SetSitSleepState(apActor, SIT_SLEEP_NORMAL, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
            UInt32 marker = FurnitureMarker.cNumber;
            apActor->ModHeading(-((TESFurniture*)((TESObjectREFR*)this->pCurrentFurniture)->GetObjectReference())->GetMarkerHeadingOffset(marker));
            SetSitSleepState(apActor, eOld, this->pCurrentFurniture, this->cCurrentFurnitureIndex);
            panim->SpecialIdlePlay(apActor);
            panim->cSkipNextBlend = 1;
            return true;
        }
        if (panim->SpecialIdleDonePlaying())
        {
            ((TESObjectREFR*)this->pCurrentFurniture)->SetMarkerUsed(this->cCurrentFurnitureIndex, 0);
            panim->cSkipNextBlend = 1;
            SetSitSleepState(apActor, SIT_SLEEP_NORMAL, 0, 0x7F);
            apActor->CheckShieldTorch(0, 0);
            apActor->SetHeading((float)(apActor->GetHeading() + 3.1415927410125732f));
            (&FurnitureMarker)->SetHeading(0.0f);
            FurnitureMarker.cNumber = 0;
            FurnitureMarker.Position = NiPoint3::ZERO;
            apActor->SetChaseBip(false);
            bhkCharacterController* pcon = GetCharController();
            if (pcon)
                pcon->SetPosition(apActor->GetData()->Location);
        }
        return true;
    default:
        this->cSitSleepState = bSleep ? 9 : 4;
        return true;
    }
}

// Follow distances of escort packages.
// GLOBAL PC1.2.1 0x00B36AA0 XB1.2.1 ? PC1.2 0x00B36AA0 PC1.1 0x00AF5C98 PC1.0 0x00ADD098 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior;
// GLOBAL PC1.2.1 0x00B36A98 XB1.2.1 ? PC1.2 0x00B36A98 PC1.1 0x00AF5BE8 PC1.0 0x00ADCDD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior;

// Escort and deliver step of a package. Without an item it first makes sure there is a target (an actor, or a
// reference the actor knows), else the step ends. An escorted actor that is not following (no package, or one that
// is neither an escort nor created) stops the step. At the package location an escort finishes once the target is
// within the follow distance and no farther along the path, ending a created package of the target; a delivery
// hands the item and every queued item over (re-equipping the default outfit when the package wants it). Otherwise
// the actor moves on to the location, unless the target is already within the package radius.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064E320 XB1.2.1 0x823F9538 PC1.2 0x0064DEB0 PC1.1 0x0063CE90 PC1.0 0x0063D100 XB1.0 ?.
bool MiddleHighProcess::ProcessEscortOneHour(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    ItemChange* pitem = apActor->GetItemBeingEscorted();
    if (!pitem)
    {
        if (!pTarget || (!pTarget->IsActor() && !apActor->HasObjectId(pTarget->GetFormID())))
        {
            SetTargetForPackage(apActor);
            bool bIsActor = pTarget && (pTarget->IsActor() || apActor->HasObjectId(pTarget->GetFormID()));
            if (!bIsActor)
            {
                AddToProcedureIndexRunning(apActor, 1);
                if (!bCompleteMovement)
                    EndMoveMessage(apActor);
                return false;
            }
        }
        ObjectstoAquire* pEntry = (ObjectstoAquire*)pAquireObject;
        if (pEntry && pEntry->pRef == apActor)
            pitem = apActor->GetInventoryItem(pEntry->pObject, 0);
    }
    bool bIsActor = false;
    if (pTarget && pTarget->IsActor() && pTarget != apActor)
    {
        bIsActor = true;
        Actor* ptarg = dynamic_cast<Actor*>(pTarget);
        TESPackage* prun = ptarg->GetCurrentAIProcess()->pCurrentPackage;
        if (pTarget != (TESObjectREFR*)pPlayer && (!prun || (prun->GetPackType() != 1 && !prun->GetIsCreated())))
        {
            SetProcedureIndexRunning(0);
            return false;
        }
    }
    NiPoint3 distance = apActor->GetLocationOnReference();
    if (bIsActor)
    {
        NiPoint3* pTargetPos = (NiPoint3*)&pTarget->GetLocationOnReference();
        distance = apActor->GetLocationOnReference() - *pTargetPos;
    }
    float fwaitdistance = 0.0f;
    NiPoint3 kActorToPath;
    NiPoint3 kTargetToPath;
    if (bIsActor)
    {
        TESObjectREFR* ptargetAsActor = pTarget;
        SInt32 idistance = pPack->pPackTarg->GetTargValue();
        if (idistance <= 0)
            idistance = 200;
        if (pTarget == (TESObjectREFR*)pPlayer)
            fwaitdistance = (float)idistance;
        else if (apActor->GetParentCell()->GetInterior())
            fwaitdistance = fAIEscortWaitDistanceInterior.uValue.f;
        else
            fwaitdistance = idistance * fAIEscortWaitDistanceExterior.uValue.f;
        if (PathHigh* phighpath = dynamic_cast<PathHigh*>((PathLow*)apActor->GetCurrentAIProcess()->GetPathSystem()))
        {
            const NiPoint3* pGoal = &phighpath->GetCurrentLowTargetCoord();
            kActorToPath = apActor->GetLocationOnReference() - *pGoal;
            pGoal = &phighpath->GetCurrentLowTargetCoord();
            kTargetToPath = ptargetAsActor->GetLocationOnReference() - *pGoal;
        }
    }
    if (pPack->pPackLoc && pPack->IsActorAtLocation(apActor, false, -1.0f))
    {
        if (!bIsActor)
        {
            PackageLocation* ppackloc = pPack->pPackLoc;
            PackageTarget* ppacktarg = pPack->pPackTarg;
            if (pitem)
            {
                ExtraDataList* plist = 0;
                if (pitem->pExtraObjectList)
                    plist = pitem->pExtraObjectList->m_item;
                UInt32 id = 0;
                if (plist && plist->GetReferencePointer())
                    id = plist->GetReferencePointer()->GetFormID();
                TESObjectREFR* pcont = pPack->pPackLoc->GetLocReference();
                if (!pcont)
                    pcont = (TESObjectREFR*)pGenericLocation;
                if (pcont && pcont->HasContainer())
                {
                    TESForm* pType = (TESForm*)pitem->GetContainerObject();
                    apActor->PutItemInReference((TESBoundObject*)pType, plist, pcont, pPack->pPackTarg->GetTargValue(), id);
                }
                else
                {
                    if (pitem->pExtraObjectList)
                        plist = pitem->pExtraObjectList->m_item;
                    NiPoint3* ppoint = 0;
                    if (ppackloc)
                    {
                        TESObjectREFR* pref = ppackloc->GetLocReference();
                        if (!pref)
                            pref = (TESObjectREFR*)pGenericLocation;
                        if (pref && (pref->GetObjectReference() == pXMarker || pref->GetObjectReference() == pXMarkerHeading))
                        {
                            NiPoint3 point = pref->GetLocationOnReference();
                            ppoint = new NiPoint3(point.x, point.y, point.z);
                        }
                    }
                    UInt32 uiCount = 1;
                    if (!ppacktarg->GetTargReference())
                        uiCount = pPack->pPackTarg->GetTargValue();
                    apActor->DropObject(pitem->pContainerObj, plist, uiCount, ppoint, 0);
                }
                delete pitem;
                UInt32 uiType = ppacktarg->GetTargObjectType();
                if (uiType == 0xD || (ppacktarg->GetTargObjectType() >= POTYPE_COMBATWEAR && ppacktarg->GetTargObjectType() <= POTYPE_WEAP_RANGED))
                {
                    // Hand over the queued items too, then put the default outfit back on.
                    while (!ObjectList.IsEmpty())
                    {
                        ObjectstoAquire* pFirst = ObjectList.m_item;
                        pAquireObject = (ObjectstoAquire*)pFirst;
                        ObjectList.Remove(pFirst);
                        SetTarget(((ObjectstoAquire*)pAquireObject)->pRef);
                        ItemChange* pQueued = apActor->GetInventoryItem(((ObjectstoAquire*)pAquireObject)->pObject, 0);
                        if (pAquireObject)
                            operator delete((void*)pAquireObject);
                        pAquireObject = 0;
                        if (pcont && pcont->HasContainer())
                        {
                            TESForm* pType = (TESForm*)pQueued->GetContainerObject();
                            apActor->PutItemInReference((TESBoundObject*)pType, plist, pcont, pPack->pPackTarg->GetTargValue(), id);
                        }
                        else
                        {
                            if (pQueued->pExtraObjectList)
                                plist = pQueued->pExtraObjectList->m_item;
                            NiPoint3* ppoint = 0;
                            if (ppackloc)
                            {
                                TESObjectREFR* pref = ppackloc->GetLocReference();
                                if (!pref)
                                    pref = (TESObjectREFR*)pGenericLocation;
                                if (pref && (pref->GetObjectReference() == pXMarker || pref->GetObjectReference() == pXMarkerHeading))
                                {
                                    NiPoint3 point = pref->GetLocationOnReference();
                                    ppoint = new NiPoint3(point);
                                }
                            }
                            UInt32 uiCount = 1;
                            if (!ppacktarg->GetTargReference())
                                uiCount = pPack->pPackTarg->GetTargValue();
                            apActor->DropObject(pQueued->pContainerObj, plist, uiCount, ppoint, 0);
                        }
                        delete pQueued;
                    }
                    bool abweararmor = true;
                    bool abwearweapon = true;
                    if (pCurrentPackage)
                    {
                        if (pCurrentPackage->GetForceUnequipArmor())
                            abweararmor = false;
                        if (pCurrentPackage->GetForceUnequipWeapon())
                            abwearweapon = false;
                    }
                    if (apActor->IsNpc())
                    {
                        if (TESNPC* pnpc = dynamic_cast<TESNPC*>(apActor->GetObjectReference()))
                            pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, false, true);
                    }
                    else if (TESCreature* pcrea = dynamic_cast<TESCreature*>(apActor->GetObjectReference()))
                        pcrea->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
                }
                SetCurrentActionComplete(1);
            }
            AddToProcedureIndexRunning(apActor, 1);
        }
        else
        {
            if (!(!(distance.Length() <= fwaitdistance)))
            {
                double dActor = kActorToPath.Length();
                if (dActor <= kTargetToPath.Length())
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    Actor* ptargetAsActor = (Actor*)pTarget;
                    if (ptargetAsActor->GetCurrentAIProcess()->GetPackageThatIsRunning())
                    {
                        ptargetAsActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(apActor, 1);
                        if (!(!ptargetAsActor->GetCurrentAIProcess()->GetPackageThatIsRunning()->GetIsCreated()))
                        {
                            if (TESPackage* pfollow = ptargetAsActor->GetCurrentAIProcess()->GetPackageThatIsRunning())
                                delete pfollow;
                            ptargetAsActor->GetCurrentAIProcess()->pCurrentPackage = 0;
                            ptargetAsActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                            if (ptargetAsActor->IsMoving())
                                ptargetAsActor->EndMovement();
                            SetCurrentActionComplete(1);
                            CheckforNewPackage(apActor, false);
                            return false;
                        }
                    }
                }
            }
        }
        if (!this->bCompleteMovement)
            EndMoveMessage(apActor);
        return false;
    }
    SInt32 ipackdist = (SInt32)pCurrentPackage->GetRadiusofPackage(apActor, 2);
    if (pTarget && pTarget->IsActor() && !(apActor->GetDistanceFromReference(pTarget, false) > (float)ipackdist))
        return false;
    MoveActorTowardsGoalTimeDelta(apActor, pCurrentPackage->GetLocationCoord(apActor), pCurrentPackage->GetLocationCell(apActor),
        pCurrentPackage->GetLocationWorld(apActor), 3600.0f, (float)ipackdist);
    return false;
}

// Travel step of a package: moves the actor towards the target (or the door the target teleports through) and,
// once there, activates it. Being woken from sleep by the player cancels the step.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0064EE60 XB1.2.1 0x823FA550 PC1.2 0x0064E9F0 PC1.1 0x00638180 PC1.0 0x006383F0 XB1.0 ?.
bool MiddleHighProcess::ProcessActivateOneHour(Actor* apActor)
{
    TESPackage* ppack = GetPackageThatIsRunning();
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (!pTarget || ((UInt8)(pTarget->GetFormFlags() >> 5) & 1))
    {
        iCurrentProcedureIndex++;
        return false;
    }
    if (ppack->GetPackType() == 9)
    {
        SInt32 iambushdistance = (SInt32)pTarget->GetDistanceFromPoint(ppack->GetLocationCoord(apActor));
        if ((float)iambushdistance > (float)ppack->GetLocationRadius() + 300.0f)
            AddToProcedureIndexRunning(apActor, -1);
    }
    bool batRef;
    DoorTeleportData* pTel = pTarget->GetTeleport();
    if (pTel)
    {
        float* pPos = ((float*)&apActor->GetLocationOnReference());
        const NiPoint3* pDoor = &pTarget->GetLinkedDoorTeleportPosition();
        NiPoint3 dist = *pDoor - *(NiPoint3*)pPos;
        float fLength = dist.x * dist.x + dist.y * dist.y + dist.z * dist.z;
        float fDistance = sqrtf(fLength);
        batRef = fDistance <= 128.0f;
    }
    else
        batRef = pCurrentPackage->IsActorAtRefTarget(apActor);
    if (!batRef)
    {
        if (GetSitSleepState())
            ProcessGetUpOneHour(apActor);
        DoorTeleportData* pTeleport = pTarget->GetTeleport();
        NiPoint3 dest = !pTeleport ? pTarget->GetLocationOnReference()
            : pTarget->GetLinkedDoorTeleportPosition();
        MoveActorTowardsGoalTimeDelta(apActor, dest, pTarget->GetParentCell(), pTarget->GetWorldSpace(), 3600.0f,
            -1.0f);
        return false;
    }
    if (pTarget == pPlayer && pPlayer->IsSleepingorResting() && !pPlayer->btransporting)
    {
        pPlayer->SetSleeping(0, true);
        AddToProcedureIndexRunning(apActor, -2);
        return false;
    }
    if (!pTarget->IsActor())
    {
        SetTargetActivated(1);
        pTarget->Activate(apActor, 0, 0, 1);
        AddToProcedureIndexRunning(apActor, 1);
        return true;
    }
    if (pTarget == pPlayer && pPlayer->IsSleepingorResting() && !pPlayer->btransporting)
    {
        pPlayer->SetSleeping(0, true);
        AddToProcedureIndexRunning(apActor, -1);
        return false;
    }
    SetTargetActivated(1);
    AddToProcedureIndexRunning(apActor, 1);
    return true;
}

// FUNCTION PC1.2.1 0x0064ACD0 XB1.2.1 0x823E5478 PC1.2 0x0064A940 PC1.1 0x00636BF0 PC1.0 0x00636E60 XB1.0 ?.

// FUNCTION PC1.2.1 0x00657890 XB1.2.1 0x823F0EF8 PC1.2 0x006573C0 PC1.1 0x00643B50 PC1.0 0x00643D90 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00629EE0 XB1.2.1 ? PC1.2 0x0064F360 PC1.1 F0x006170F0 PC1.0 0x00638CE0 XB1.0 ?.
void MiddleHighProcess::EndMoveMessage(Actor* apActor)
{
    SetCurrentMovementComplete(1);
    ClearPathSystem(apActor);
    if (apActor)
    {
        Creature* phorse = apActor->GetHorse();
        if (phorse)
        {
            BaseProcess* process = phorse->GetCurrentAIProcess();
            if (process)
                process->EndMoveMessage(phorse);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006436C0 XB1.2.1 ? PC1.2 F0x006432D0 PC1.1 F0x00637330 PC1.0 F0x006375A0 XB1.0 ?.
void MiddleHighProcess::ProcessAccompany(Actor* apActor)
{
    ProcessFollow(apActor, 1, -1, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006436C0 XB1.2.1 0x823E7C30 PC1.2 0x006432D0 PC1.1 0x00637330 PC1.0 0x006375A0 XB1.0 ?.
void LowProcess::ProcessAccompany(Actor* apActor)
{
    ProcessFollow(apActor, 1, -1, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetInventoryWeaponEffect(MagicShaderHitEffect* aInventoryWeaponEffect)
{
    pInventoryWeaponEffect = aInventoryWeaponEffect;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0064AE20 XB1.2.1 ? PC1.2 F0x0064AA30 PC1.1 F0x00617AF0 PC1.0 F0x00617C20 XB1.0 ?.
void MiddleHighProcess::ProcessAim(Actor* apActor)
{
    if (!pTarget)
        SetTargetForPackage(apActor);
    AddToProcedureIndexRunning(apActor, 1);
}
