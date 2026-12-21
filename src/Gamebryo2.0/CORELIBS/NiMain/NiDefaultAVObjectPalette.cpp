// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.cpp).
#include <assert.h>
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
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
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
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
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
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
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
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
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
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
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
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

// INIT PC1.2.1 0x00A09DD0 XB1.2.1 ? PC1.2 0x00A05DE0 PC1.1 0x009DCAD0 PC1.0 0x009CB480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCB8 XB1.2.1 0x82A854EC PC1.2 0x00BA4BB8 PC1.1 0x00B627BC PC1.0 0x00B48B54 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiDefaultAVObjectPalette, NiAVObjectPalette);

// Declared in NiDefaultAVObjectPalette.h; defined here so unoptimized builds emit
// the destructor variants required by NiControllerManager's vtable.
template <>
NiTPointerMap<char const *, NiAVObject *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiDefaultAVObjectPalette::CopyMembers(
    NiDefaultAVObjectPalette* dest, NiCloningProcess& cloning)
{
    NiAVObjectPalette::CopyMembers(dest, cloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007169C0 XB1.2.1 0x8267E0D0 PC1.2 0x008E2340 PC1.1 0x007290F0 PC1.0 0x00729350 XB1.0 ?.
NiObject* NiDefaultAVObjectPalette::CreateClone(NiCloningProcess& kCloning)
{
    NiDefaultAVObjectPalette* pPalette = new NiDefaultAVObjectPalette;
    assert( pPalette );
    CopyMembers(pPalette, kCloning);
    return pPalette;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00716460 XB1.2.1 0x82609EA8 PC1.2 0x008E1AB0 PC1.1 0x00728B80 PC1.0 0x00728DE0 XB1.0 ?.
void NiDefaultAVObjectPalette::ProcessClone(NiCloningProcess& kCloning)
{
    NiAVObjectPalette::ProcessClone(kCloning);
    // Type location src: inferred.
    union CloneOrPosition
    {
        NiObject* clone;  // Name src: inferred
        NiTMapIterator kIter;  // Name src: inferred
    } temp;
    kCloning.m_pkCloneMap->GetAt(this, temp.clone);
    NiDefaultAVObjectPalette* pkDest =
        static_cast<NiDefaultAVObjectPalette*>(temp.clone);

    if (m_pkScene)
    {
        kCloning.m_pkCloneMap->GetAt(m_pkScene, temp.clone);
        pkDest->m_pkScene = static_cast<NiAVObject*>(temp.clone);
    }

    if (!m_kHash.IsEmpty())
    {
        temp.kIter = m_kHash.GetFirstPos();
        while (temp.kIter)
        {
            const char* pcKey;
            NiAVObject* pkValue;
            m_kHash.GetNext(temp.kIter, pcKey, pkValue);
            NiObject* pkClone;
            if (pcKey && pkValue &&
                kCloning.m_pkCloneMap->GetAt(pkValue, pkClone))
                pkDest->SetAVObject(pcKey, static_cast<NiAVObject*>(pkClone));
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007166B0 XB1.2.1 0x8260A378 PC1.2 0x008E1D50 PC1.1 0x00728DE0 PC1.0 0x00729040 XB1.0 ?.
void NiDefaultAVObjectPalette::LoadBinary(NiStream& stream)
{
    NiAVObjectPalette::LoadBinary(stream);

    m_pkScene = (NiAVObject*) stream.ResolveLinkID();

    unsigned int uiCount = 0;
    NiStreamLoadBinary(stream, uiCount);
    while (uiCount-- > 0)
    {
        char* pcString = NULL;
        stream.LoadCString(pcString);
        NiAVObject* pkObj = (NiAVObject*) stream.ResolveLinkID();

        if (pcString != NULL && pkObj != NULL)
        {
            SetAVObject(pcString, pkObj);
        }

        NiFree(pcString);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716760 XB1.2.1 0x8260A098 PC1.2 0x008E1E00 PC1.1 0x00728E90 PC1.0 0x007290F0 XB1.0 ?.
void NiDefaultAVObjectPalette::SaveBinary(NiStream& stream)
{
    NiAVObjectPalette::SaveBinary(stream);
    stream.SaveLinkID(m_pkScene);
    unsigned int uiCount = m_kHash.GetCount();
    NiStreamSaveBinary(stream, uiCount);
    if (!m_kHash.IsEmpty())
    {
        NiTMapIterator kIter = m_kHash.GetFirstPos();
        while (kIter != NULL)
        {
            const char* pcKey;
            NiAVObject* pkValue;
            m_kHash.GetNext(kIter, pcKey, pkValue);
            stream.SaveCString(pcKey);
            stream.SaveLinkID(pkValue);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716530 XB1.2.1 0x82609FD0 PC1.2 0x008E1B80 PC1.1 0x00728C50 PC1.0 0x00728EB0 XB1.0 ?.
bool NiDefaultAVObjectPalette::IsEqual(NiObject* pObject)
{
    if (!NiAVObjectPalette::IsEqual(pObject))
        return false;

    NiDefaultAVObjectPalette* pkDest = (NiDefaultAVObjectPalette*) pObject;
    if (pkDest->m_kHash.GetCount() != m_kHash.GetCount())
        return false;

    if (!m_kHash.IsEmpty())
    {
        NiTMapIterator kIter = m_kHash.GetFirstPos();
        while (kIter != NULL)
        {
            const char* pcKey;
            NiAVObject* pkValue;
            m_kHash.GetNext(kIter, pcKey, pkValue);
            
            NiAVObject* pkDestValue = pkDest->GetAVObject(pcKey);
            if (pkDestValue == NULL)
                return false;
        }
    }

    return true;
}

// NiDefaultAVObjectPalette.cpp.
// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00716830 XB1.2.1 0x8260A448 PC1.2 0x008E1FC0 PC1.1 0x00728F60 PC1.0 0x007291C0 XB1.0 ?.
void NiDefaultAVObjectPalette::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiAVObjectPalette::GetViewerStrings(pStrings);
    pStrings->Add(NiGetViewerString(ms_RTTI.GetName()));

    char* message = new char[0x60];
    sprintf(message, "m_pkScene = %s",
        m_pkScene->GetName() ? m_pkScene->GetName() : "UNKNOWN");
    pStrings->Add(message);

    if (!m_kHash.IsEmpty()) {
        NiTMapIterator kIter = m_kHash.GetFirstPos();
        while (kIter) {
            const char* pcKey;
            NiAVObject* pkValue;
            m_kHash.GetNext(kIter, pcKey, pkValue);
            message = new char[0x60];
            sprintf(message, "%s", pcKey);
            pStrings->Add(message);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716A40 XB1.2.1 ? PC1.2 0x008E23C0 PC1.1 0x00729160 PC1.0 0x007293C0 XB1.0 ?.
NiObject* NiDefaultAVObjectPalette::CreateObject()
{
    return new NiDefaultAVObjectPalette;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiDefaultAVObjectPalette::RegisterStreamables(NiStream& stream)
{
    return NiAVObjectPalette::RegisterStreamables(stream);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00716690 XB1.2.1 0x8260A330 PC1.2 0x008E1CE0 PC1.1 0x00728DB0 PC1.0 0x00729010 XB1.0 ?.
void NiDefaultAVObjectPalette::ResetAndFillFromScenegraph()
{
    if (m_pkScene)
    {
        m_kHash.RemoveAll();
        RecurseAndAddObjectsToPalette(m_pkScene, this);
    }
}

// The constructor is in NiControllerManager.cpp in 1.2.0416.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x007165B0 XB1.2.1 0x8260A1C0 PC1.2 0x008E1C00 PC1.1 0x00728CD0 PC1.0 0x00728F30 XB1.0 ?.
void RecurseAndAddObjectsToPalette(NiAVObject* apObj3D, NiAVObjectPalette* apPalette)
{
    if (!apObj3D || !apPalette)
        return;
    if (apObj3D->GetName())
        apPalette->SetAVObject(apObj3D->GetName(), apObj3D);
    NiNode* pnode = apObj3D->IsNode();
    if (!pnode)
        return;
    for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        RecurseAndAddObjectsToPalette(pnode->GetAt(i), apPalette);
}

// Clears the palette entries of an object and its whole subtree.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00716620 XB1.2.1 0x8260A278 PC1.2 0x008E1C70 PC1.1 0x00728D40 PC1.0 0x00728FA0 XB1.0 ?.
void RecurseAndRemoveObjectsFromPalette(NiAVObject* apObj3D, NiAVObjectPalette* apPalette)
{
    if (!apObj3D || !apPalette)
        return;
    if (apObj3D->GetName())
        apPalette->SetAVObject(apObj3D->GetName(), 0);
    NiNode* pnode = apObj3D->IsNode();
    if (!pnode)
        return;
    for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        RecurseAndRemoveObjectsFromPalette(pnode->GetAt(i), apPalette);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiDefaultAVObjectPalette::LinkObject(NiStream& stream)
{
    NiAVObjectPalette::LinkObject(stream);
}
