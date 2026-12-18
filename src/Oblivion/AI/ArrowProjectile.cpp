// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/ArrowProjectile.cpp).
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRefObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkUtilFunctions.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkTransform.h>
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
#include "Oblivion/AI/bhkCharacterListenerArrow.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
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
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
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
#include "TESShared/CombatFormulas.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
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
#include "TESShared/RegionSystem/TESRegion.h"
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
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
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
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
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
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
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
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00B3B7D0 XB1.2.1 0x82AF15DC PC1.2 0x00B3B7D0 PC1.1 0x00AFD4C0 PC1.0 0x00AE3EC0 XB1.0 ?. Name src: OR PDB
SInt32 ArrowProjectile::iArrowCount;

void AddAlphaProperties(NiAVObject* apObject);

// Globals the code reaches by their executable address.

// Defined in TESShared/GlobalFunc.cpp.
bhkNiCollisionObject* GetCollisionObjectByIndexInSceneGraph(NiNode* node, SInt32 index, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows);

// GLOBAL PC1.2.1 0x00B370E8 XB1.2.1 ? PC1.2 0x00B370E8 PC1.1 0x00AF616C PC1.0 0x00ADD2F4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMultClutter;
// GLOBAL PC1.2.1 0x00B370F8 XB1.2.1 ? PC1.2 0x00B370F8 PC1.1 0x00AF60E8 PC1.0 0x00ADD270 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMultBiped;
// GLOBAL PC1.2.1 0x00B370F0 XB1.2.1 ? PC1.2 0x00B370F0 PC1.1 0x00AF65A8 PC1.0 0x00ADD730 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMultProp;
// GLOBAL PC1.2.1 0x00B37100 XB1.2.1 ? PC1.2 0x00B37100 PC1.1 0x00AF63F0 PC1.0 0x00ADD578 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMultTrap;
// GLOBAL PC1.2.1 0x00B37108 XB1.2.1 ? PC1.2 0x00B37108 PC1.1 0x00AF63E8 PC1.0 0x00ADD570 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileKnockMinMass;
// GLOBAL PC1.2.1 0x00B370E0 XB1.2.1 ? PC1.2 0x00B370E0 PC1.1 0x00AF631C PC1.0 0x00ADD4A4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fProjectileCollisionImpulseScale;

// GLOBAL PC1.2.1 0x00B3B7D4 XB1.2.1 0x82AF15E0 PC1.2 0x00B3B7D4 PC1.1 0x00AFD4C4 PC1.0 0x00AE3EC4 XB1.0 ?. Name src: OR PDB
UInt32 ArrowProjectile::iarrowGroup;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00607B90 XB1.2.1 0x8239B3D8 PC1.2 0x006079C0 PC1.1 0x005F9270 PC1.0 0x005F9340 XB1.0 ?.
void ArrowProjectile::DeleteAttachedArrows(TESObjectREFR* apRef, bool abInstant)
{
    if (!apRef || apRef->IsProjectile())
        return;
    bool bdoMiddleHigh = true;
    bool bLevel1 = false;
    BaseProcess* pprocess;
    if (apRef->IsActor() && (pprocess = ((Actor*)apRef)->GetCurrentAIProcess()) != 0)
    {
        if (pprocess->GetAttachedArrowList())
        {
            for (BSSimpleList<ArrowProjectile*>* plist = pprocess->GetAttachedArrowList(); plist; plist = plist->m_pkNext)
            {
                if (plist->IsEmpty())
                    break;
                ArrowProjectile* parrow = plist->m_item;
                if (parrow)
                {
                    if (parrow->GetAttachedRef() == apRef)
                    {
                        parrow->ClearAttachedRef();
                        if (!parrow->GetDelete())
                        {
                            if ((UInt8)abInstant)
                                parrow->SetDelete(true);
                            else
                                parrow->eState = ArrowProjectile::STATE_DELETING;
                        }
                    }
                    if (parrow->GetDelete())
                        parrow->Set3D(0);
                }
            }
            pprocess->GetAttachedArrowList()->RemoveAll();
        }
        if (!pprocess->GetProcessLevel())
            bdoMiddleHigh = false;
        else if (pprocess->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
            bLevel1 = true;
    }
    if (!bLevel1)
    {
        BSSimpleList<MobileObject*>* plast = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        BSSimpleList<MobileObject*>* plist = plast;
        while (plist)
        {
            if (plist->IsEmpty())
                break;
            MobileObject* pmob = plist->m_item;
            bool bremoved = false;
            if (pmob->IsProjectile())
            {
                ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pmob);
                if (parrow)
                {
                    if (parrow->GetAttachedRef() == apRef)
                    {
                        parrow->ClearAttachedRef();
                        if (!pmob->GetDelete())
                        {
                            if ((UInt8)abInstant)
                            {
                                parrow->SetDelete(true);
                                bremoved = true;
                            }
                            else
                            {
                                parrow->eState = ArrowProjectile::STATE_DELETING;
                            }
                        }
                    }
                    if (parrow->GetDelete())
                        parrow->Set3D(0);
                }
            }
            if (bremoved)
            {
                if (plist != plast)
                    plist = plast->m_pkNext;
            }
            else
            {
                plast = plist;
                plist = plist->m_pkNext;
            }
        }
    }
    if (!bdoMiddleHigh)
        return;
    {
        BSSimpleList<MobileObject*>* plast = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        BSSimpleList<MobileObject*>* plist = plast;
        while (plist)
        {
            if (plist->IsEmpty())
                break;
            MobileObject* pmob = plist->m_item;
            bool bremoved = false;
            if (pmob->IsProjectile())
            {
                ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pmob);
                if (parrow)
                {
                    if (parrow->GetAttachedRef() == apRef)
                    {
                        parrow->ClearAttachedRef();
                        if (!pmob->GetDelete())
                        {
                            parrow->SetDelete(true);
                            bremoved = true;
                        }
                    }
                    if (parrow->GetDelete())
                        parrow->Set3D(0);
                }
            }
            if (bremoved)
            {
                if (plist != plast)
                    plist = plast->m_pkNext;
            }
            else
            {
                plast = plist;
                plist = plist->m_pkNext;
            }
        }
    }
}

// Marks or deletes the arrows stuck to the given object.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00607E90 XB1.2.1 0x8239B830 PC1.2 0x00607CC0 PC1.1 0x005F9550 PC1.0 0x005F9620 XB1.0 ?.
void ClearArrowsStuckTo(void* apOwner, bool abDelete)
{
    BSSimpleList<MobileObject*>* pPrev = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    BSSimpleList<MobileObject*>* pNode = pPrev;
    while (pNode && (!pNode->IsEmpty()))
    {
        ArrowProjectile* pArrow = dynamic_cast<ArrowProjectile*>((MobileObject*)pNode->m_item);
        if (pArrow && pArrow->psCollisionData && pArrow->psCollisionData->pClosestObject == apOwner)
        {
            if (abDelete)
            {
                delete pArrow;
                if (pNode != pPrev)
                    pNode = pPrev->m_pkNext;
                continue;
            }
            pArrow->SetState(ArrowProjectile::STATE_DELETING);
        }
        pPrev = pNode;
        pNode = pNode->m_pkNext;
    }

    pPrev = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
    pNode = pPrev;
    while (pNode && (!pNode->IsEmpty()))
    {
        Actor* pItem = (Actor*)pNode->m_item;
        ArrowProjectile* pArrow = dynamic_cast<ArrowProjectile*>((MobileObject*)pItem);
        if (pArrow && pArrow->psCollisionData && pArrow->psCollisionData->pClosestObject == apOwner)
        {
            delete pArrow;
            if (pNode != pPrev)
                pNode = pPrev->m_pkNext;
        }
        else
        {
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00608280 XB1.2.1 0x8239BD98 PC1.2 0x006080B0 PC1.1 0x005F7AA0 PC1.0 0x005F7B80 XB1.0 ?.
float ArrowProjectile::GetGravity(Actor* apShooter)
{
    float fgravityScale = CombatFormulas::GetArrowGravity(1.0f, (float)apShooter->GetActorValue((ActorValue::Index)ActorValue::MARKSMAN), apShooter->GetActorValue(ActorValue::LUCK));
#if OBLIVION_VERSION < OBLIVION_1_1_425  // 1.0: the world is fetched but never null-tested
    apShooter->GetCharController()->GethkWorld();
    return (float)(apShooter->GetCharController()->GethkWorld()->getGravity()(2) * 6.999040126800537f) * fgravityScale;
#else
    float fgrav = 1.0f;
    if (apShooter->GetCharController()->GethkWorld())
        fgrav = (float)(apShooter->GetCharController()->GethkWorld()->getGravity()(2) * 6.999040126800537f) * fgravityScale;
    return fgrav;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006088B0 XB1.2.1 0x8239CD98 PC1.2 0x006086E0 PC1.1 0x005F81E0 PC1.0 0x005F82B0 XB1.0 ?.
void ArrowProjectile::Revert(UInt32 aiFlags)
{
    MobileObject::Revert(aiFlags);
    if (pSaveLoadGame->GetRevertBefore())
    {
        if (psCollisionData)
            delete psCollisionData;
        psCollisionData = 0;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00607710 XB1.2.1 0x8239D080 PC1.2 0x00607560 PC1.1 0x005F83C0 PC1.0 0x005F8490 XB1.0 ?.
NiAVObject* ArrowProjectile::Load3D()
{
    NiNode* pobj3D = (NiNode*)MobileObject::Load3D();
    if (pobj3D)
    {
        pobj3D->SetName("Arrow");
    }
    return pobj3D;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006088F0 XB1.2.1 0x8239D928 PC1.2 0x00608720 PC1.1 0x005F83E0 PC1.0 0x005F84B0 XB1.0 ?.
void ArrowProjectile::ApplyCollisionForce(NiPoint3 aContactPoint, NiPoint3 aDirection, bhkRigidBody* apTargetBody)
{
    if (!apTargetBody || bPostForce)
        return;
    if (apTargetBody->GethkWorld())
    {
        hkRigidBody* pBody = (hkRigidBody*)apTargetBody->phkObject;
        float fforce = this->fSpeed;
        hkCollidable* pCollidable = pBody ? pBody->getCollidable() : 0;
        UInt32 uiLayer = pCollidable ? pCollidable->getBroadPhaseHandle()->getCollisionFilterInfo() : 0;
        switch (CFilter(uiLayer).GetLayer())
        {
        case L_BIPED:
            fforce = fforce * fProjectileKnockMultBiped.GetFloatPtr()[0];
            break;
        case L_PROPS:
            fforce = fProjectileKnockMultProp.GetFloatPtr()[0] * fforce;
            break;
        default:
            fforce = fforce * fProjectileKnockMultClutter.GetFloatPtr()[0];
            break;
        case L_TRAP:
            fforce = fProjectileKnockMultTrap.GetFloatPtr()[0] * fforce;
            break;
        }
        float fmass = apTargetBody->GetMass();
        if (fmass < fProjectileKnockMinMass.uValue.f)
            fforce *= fmass / fProjectileKnockMinMass.uValue.f;
        fforce *= fProjectileCollisionImpulseScale.uValue.f;
        hkRigidBody* pRigid = (hkRigidBody*)apTargetBody->phkObject;
        hkVector4 impulse;
        impulse(0) = NI2HK(aDirection.x);
        impulse(1) = NI2HK(aDirection.y);
        impulse(2) = NI2HK(aDirection.z);
        hkVector4 location;
        location(0) = NI2HK(aContactPoint.x);
        location(1) = NI2HK(aContactPoint.y);
        location(2) = NI2HK(aContactPoint.z);
        impulse.normalize3();
        impulse.mul4(fforce);
        pRigid->activate();
        pRigid->getRigidMotion()->applyPointImpulse(impulse, location);
    }
    this->bPostForce = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00607730 XB1.2.1 ? PC1.2 0x00607580 PC1.1 0x005F85B0 PC1.0 0x005F8680 XB1.0 ?.
void ArrowProjectile::ClearAttachedRef()
{
    if (psCollisionData)
        psCollisionData->pCollidee = 0;
}

bhkCollisionObject* FindFirstCollisionObject(NiAVObject* object);

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060BE90 XB1.2.1 0x8239A2F0 PC1.2 0x0060BCC0 PC1.1 0x005FBDD0 PC1.0 0x005FBEA0 XB1.0 ?.
bool ArrowProjectile::ProcessCollision()
{
    bool bsuccess = false;
    if (!psCollisionData)
        return false;
    bhkCollisionObject* pcol = Get3D() ? FindFirstCollisionObject(Get3D()) : 0;
    if (!pcol)
    {
        Warning("No collision data was found on this arrow");
        delete psCollisionData;
        psCollisionData = 0;
        return false;
    }
    bhkRigidBody* parrowRB = (bhkRigidBody*)&*pcol->GetWorldObject();
    switch (psCollisionData->eCollisionType)
    {
    case ArrowProjectile::STATE_STICK_ACTOR:
        bsuccess = ArrowProjectile::ProcessCollisionActor(parrowRB);
        break;
    case ArrowProjectile::STATE_STICK_REF:
        bsuccess = ArrowProjectile::ProcessCollisionReference(parrowRB);
        break;
    case ArrowProjectile::STATE_STICK_GROUND:
        bsuccess = ProcessCollisionTerrain(parrowRB);
        break;
    case ArrowProjectile::STATE_BOUNCE:
        bsuccess = ArrowProjectile::ProcessBounce(parrowRB);
        break;
    case ArrowProjectile::STATE_SIMULATE:
        bsuccess = ArrowProjectile::ProcessSimulate(parrowRB);
        break;
    }
    if (!bsuccess)
    {
        if (psCollisionData)
        {
            delete psCollisionData;
            psCollisionData = 0;
        }
        eState = ArrowProjectile::STATE_FLYING;
    }
    return bsuccess;
}

// Ray cast request with an all-hits collector.
NiAVObject* GetAVObjectForCollidable(hkCollidable* apCollidable);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060CD70 XB1.2.1 0x823979C0 PC1.2 0x0060CBA0 PC1.1 0x005FC9E0 PC1.0 0x005FCAB0 XB1.0 ?.
void ArrowProjectile::Process(float afDelta)
{
    Update(appTimer.GetSeconds());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006072E0 XB1.2.1 0x8239B238 PC1.2 0x00607120 PC1.1 0x005F7930 PC1.0 0x005F7A20 XB1.0 ?.
bool ArrowProjectile::ChangeProcessLevel()
{
    bool result = true;
    bool bchange = false;
    PROCESS_TYPE eoldLevel = pCurrentProcess->GetProcessLevel();
    PROCESS_TYPE enewLevel = PROCESS_TYPE_LOW;
    TESObjectCELL* pcell = GetParentCell();
    if (eState == 2 && psCollisionData && psCollisionData->pCollidee)
    {
        if (psCollisionData->pCollidee == pPlayer)
        {
            if (eoldLevel)
                MovetoHigh();
            return true;
        }
        pcell = psCollisionData->pCollidee->GetParentCell();
    }
    if (Get3D() || pModelLoader->IsReferenceQueued(this))
    {
        if (tes->IsCellLoaded(pcell, true))
            enewLevel = PROCESS_TYPE_HIGH;
        else if (tes->IsCellLoaded(pcell, false))
            enewLevel = PROCESS_TYPE_MIDDLE_HIGH;
    }
    if (eState == 0)
        bchange = true;
    if (eoldLevel == enewLevel)
        return true;
    switch (enewLevel)
    {
    case 0:
        MovetoHigh();
        break;
    case 1:
        if (!bchange)
        {
            MovetoMiddleHigh();
            break;
        }
    default:
        delete this;
        result = false;
        break;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00608310 XB1.2.1 0x8239BE88 PC1.2 0x00608140 PC1.1 0x005F7B20 PC1.0 0x005F7BF0 XB1.0 ?.
UInt16 ArrowProjectile::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = MobileObject::GetSaveSize(aiFlags);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 0x30;
    bool hasCollision = false;
    if (psCollisionData)
        hasCollision = true;
    isize += 1;
    if (hasCollision)
    {
        isize += 0x28;
        if (pSaveLoadGame->GetCurrentVersion() >= 0x50)
            isize += 0x10;
        if (psCollisionData->eCollisionType == STATE_STICK_REF || psCollisionData->eCollisionType == STATE_STICK_ACTOR)
            isize += 8;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x54)
        isize += 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x55)
        isize += 1;
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0x87A, 0x87A, 0x875), ".\\AI\\ArrowProjectile.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00607420 XB1.2.1 0x8239C8E8 PC1.2 0x00607270 PC1.1 0x005F80D0 PC1.0 0x005F81A0 XB1.0 ?.
void ArrowProjectile::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    MobileObject::InitLoadGame(aiFlags, aiOldFlags);
    UInt32 ishooterID = (UInt32)(uintptr_t)pShooter;
    if (ishooterID)
        this->pShooter = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(ishooterID));
    UInt32 ienchantmentID = (UInt32)(uintptr_t)pEnchantment;
    if (ienchantmentID)
        this->pEnchantment = dynamic_cast<EnchantmentItem*>(TESForm::GetFormByNumericID(ienchantmentID));
    UInt32 ipoisonID = (UInt32)(uintptr_t)pPoison;
    if (ipoisonID)
        this->pPoison = dynamic_cast<AlchemyItem*>(TESForm::GetFormByNumericID(ipoisonID));
    if (psCollisionData && (psCollisionData->eCollisionType == STATE_STICK_REF || psCollisionData->eCollisionType == STATE_STICK_ACTOR))
    {
        UInt32 icollideeID = (UInt32)(uintptr_t)psCollisionData->pCollidee;
        if (icollideeID)
            psCollisionData->pCollidee = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(icollideeID));
    }
    g_processManager.RemoveReference(this, GetCurrentProccesType());
    g_processManager.AddReference(this, GetCurrentProccesType(), 0, 0, 0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00607530 XB1.2.1 0x8239CE28 PC1.2 0x00607380 PC1.1 0x005F8220 PC1.0 0x005F82F0 XB1.0 ?.
bool ArrowProjectile::MovetoHigh()
{
    if (pCurrentProcess && pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_HIGH)
        return true;
    PROCESS_TYPE aeCurrentList = (PROCESS_TYPE)this->GetCurrentAIProcess()->GetProcessLevel();
    g_processManager.RemoveReference(this, aeCurrentList);
    HighProcess* pNewProcess = new HighProcess;
    pNewProcess->Copy(this->GetCurrentAIProcess());
    if (this->pCurrentProcess)
        delete this->pCurrentProcess;
    this->pCurrentProcess = pNewProcess;
    g_processManager.AddReference(this, PROCESS_TYPE_HIGH, 0, 0, 0);
    MoveHavok(0);
    this->GetCurrentAIProcess()->SetLastSeenLocation();
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00607620 XB1.2.1 0x8239CF48 PC1.2 0x00607470 PC1.1 0x005F82F0 PC1.0 0x005F83C0 XB1.0 ?.
bool ArrowProjectile::MovetoMiddleHigh()
{
    if (pCurrentProcess && pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
        return true;
    PROCESS_TYPE aeCurrentList = (PROCESS_TYPE)this->GetCurrentAIProcess()->GetProcessLevel();
    g_processManager.RemoveReference(this, aeCurrentList);
    MiddleHighProcess* pNewProcess = new MiddleHighProcess;
    pNewProcess->Copy(this->GetCurrentAIProcess());
    if (this->pCurrentProcess)
        delete this->pCurrentProcess;
    this->pCurrentProcess = pNewProcess;
    g_processManager.AddReference(this, PROCESS_TYPE_MIDDLE_HIGH, 0, 0, 0);
    MoveHavok(0);
    this->GetCurrentAIProcess()->SetLastSeenLocation();
    return true;
}

// Casts a ray from the player's eye to the arrow and hits the first reference on it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060C5B0 XB1.2.1 0x8239D0C8 PC1.2 0x0060C3E0 PC1.1 0x005FC2A0 PC1.0 0x005FC370 XB1.0 ?.
void ArrowProjectile::CheckShotBehindWall()
{
    NiNode* pav = (NiNode*)Get3D();
    if (pShooter != pPlayer || !pav)
        return;
    bhkPickData pd;
    NiPoint3 arrowPos = GetLocationOnReference();
    NiPoint3 origin = pPlayer->GetLocationOnReference();
    origin.z = pPlayer->GetScale() * pPlayer->GetEyeHeight() + origin.z;
    arrowPos = arrowPos - origin;
    bhkCharacterController* pcon = GetCharController();
    CFilter filter;
    if (pcon)
        filter = pcon->GetCollisionFilter();
    else
        filter = pPlayer->GetCollisionFilter();
    pd.m_filterInfo = filter.iFilter;
    pd.SetFrom(origin);
    pd.SetTo(arrowPos + origin);
    hkAllRayHitCollector pcollector;
    pd.SetAllCollector(&pcollector);
    TESObjectCELL* cell = pPlayer->GetParentCell();
    bhkWorld* world;
    if (cell->GetInterior())
        world = (bhkWorld*)cell->GetExtra()->GetBHKWorld();
    else
        world = (bhkWorld*)TESObjectCELL::ExteriorWorld();
    if (!world->PickObject(pd))
        return;
    bool searching = true;
    for (int i = 0; searching; i++)
    {
        if (i >= pcollector.m_hits.getSize())
            break;
        hkWorldRayCastOutput point = pcollector.m_hits[i];
        NiAVObject* pavObject = GetAVObjectForCollidable((hkCollidable*)point.m_rootCollidable);
        if (!pavObject)
            continue;
        TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pavObject);
        if (!pref || pref == pPlayer || pref == this)
            continue;
        NiPoint3 hitPos = arrowPos * point.m_hitFraction + origin;
        hkVector4 hkPos;
        NI2HK(&hkPos, &hitPos);
        bhkCharacterListenerArrow::ProcessCollision(this, point.m_rootCollidable, hkPos, *(const hkVector4*)&point);
        ProcessCollision();
        searching = false;
    }
}

// Defined in TESShared/GlobalFunc.cpp.
UInt32 GetCollisionObjectCountInSceneGraph(NiNode* node, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows);
SInt32 GetCollisionObjectIndexInSceneGraph(NiNode* node, NiCollisionObject* object, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00607400 XB1.2.1 ? PC1.2 0x00607250 PC1.1 0x005F7A50 PC1.0 0x005F7B30 XB1.0 ?.
EnchantmentItem* ArrowProjectile::GetBowEnchantment()
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    return pBowEnchantment;
#else
    // 1.1 change: the bow enchantment getter returned the arrow's own enchantment.
    return pEnchantment;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00607410 XB1.2.1 ? PC1.2 0x00607260 PC1.1 0x005F7A60 PC1.0 0x005F7B40 XB1.0 ?.
AlchemyItem* ArrowProjectile::GetPoison()
{
    return pPoison;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006099D0 XB1.2.1 0x8239BFB8 PC1.2 0x00609800 PC1.1 0x005F9930 PC1.0 0x005F9A00 XB1.0 ?.
void ArrowProjectile::SaveGame(UInt32 aiFlags)
{
    MobileObject::SaveGame(aiFlags);
    SAVE_BLOCK_BEGIN_LOG();
    pSaveLoadGame->SaveGameData(&eState, 4);
    SaveGameData(&fFadeAlpha, 4);
    SaveGameData(&fAge, 4);
    SaveGameData(&fSpeed, 4);
    SaveGameData(&fDamage, 4);
    SaveGameData(&fWaterSpeed, 4);
    SaveGameData(&DeltaS, 0xC);
    UInt32 ishooterID = 0;
    if (pShooter)
        ishooterID = this->pShooter->GetFormID();
    SaveNumericID(&ishooterID, 4);
    UInt32 ienchantmentID = 0;
    if (pEnchantment)
        ienchantmentID = this->pEnchantment->GetFormID();
    SaveNumericID(&ienchantmentID, 4);
    UInt32 ipoisonID = 0;
    if (pPoison)
        ipoisonID = this->pPoison->GetFormID();
    SaveNumericID(&ipoisonID, 4);
    bool bsaveCollisionData = false;
    if (psCollisionData)
        bsaveCollisionData = true;
    SaveGameData(&bsaveCollisionData, 1);
    if (bsaveCollisionData)
    {
        pSaveLoadGame->SaveGameData(psCollisionData, 4);
        SaveGameData(&psCollisionData->Point, 0xC);
        SaveGameData(&psCollisionData->Normal, 0xC);
        SaveGameData(&psCollisionData->Velocity, 0xC);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x50)
        {
            NiQuaternion quat;
            quat.FromRotation(psCollisionData->Rotation);
            pSaveLoadGame->SaveGameData(&quat, 0x10);
        }
        if (psCollisionData->eCollisionType == STATE_STICK_REF || psCollisionData->eCollisionType == STATE_STICK_ACTOR)
        {
            UInt32 icollideeID = 0;
            if (psCollisionData->pCollidee)
                icollideeID = psCollisionData->pCollidee->GetFormID();
            SaveNumericID(&icollideeID, 4);
            UInt16 icollisionObjectCount = 0;
            SInt16 icollisionObjectIndex = -1;
            if (psCollisionData->pCollidee && psCollisionData->pClosestObject)
            {
                if (!bNeedsFinishInitLoadGame)
                {
                    bool bignoreWeaponBoneAndFadeNodes = psCollisionData->eCollisionType == STATE_STICK_ACTOR;
                    icollisionObjectCount = GetCollisionObjectCountInSceneGraph((NiNode*)(NiAVObject*)psCollisionData->pCollidee->m_spData3D, bignoreWeaponBoneAndFadeNodes, bignoreWeaponBoneAndFadeNodes, true);
                    NiCollisionObject* pcol = bhkNiCollisionObject::GetbhkNiCollisionObject(psCollisionData->pClosestObject);
                    icollisionObjectIndex = GetCollisionObjectIndexInSceneGraph((NiNode*)(NiAVObject*)psCollisionData->pCollidee->m_spData3D, pcol, bignoreWeaponBoneAndFadeNodes, bignoreWeaponBoneAndFadeNodes, true);
                }
                else
                {
                    UInt32 iblockHeader = (UInt32)(uintptr_t)psCollisionData->pClosestObject;
                    icollisionObjectCount = iblockHeader >> 16;
                    icollisionObjectIndex = iblockHeader & 0xFFFF;
                }
            }
            SaveGameData(&icollisionObjectCount, 2);
            SaveGameData(&icollisionObjectIndex, 2);
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x54)
        SaveGameData(&bAddedToInventory, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x55)
        SaveGameData(&bBowIgnoresWeaponsResist, 1);
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x8E6, 0x8E6, 0x8E1), ".\\AI\\ArrowProjectile.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF1A0 XB1.2.1 ? PC1.2 0x004EF180 PC1.1 0x005F7A40 PC1.0 F0x005F7B30 XB1.0 ?.
EnchantmentItem* ArrowProjectile::GetEnchantment()
{
    return pEnchantment;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00608410 XB1.2.1 0x8239C400 PC1.2 0x00608240 PC1.1 0x005F7C10 PC1.0 0x005F7CE0 XB1.0 ?.
void ArrowProjectile::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    MobileObject::LoadGame(aiFlags, aiCurrentFlags);
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x8F1, 0x8F1, 0x8EC), ".\\AI\\ArrowProjectile.cpp");
    pSaveLoadGame->LoadGameData(&eState, 4);
    LoadGameData(&fFadeAlpha, 4);
    LoadGameData(&fAge, 4);
    LoadGameData(&fSpeed, 4);
    LoadGameData(&fDamage, 4);
    LoadGameData(&fWaterSpeed, 4);
    LoadGameData(&DeltaS, 0xC);
    UInt32 ishooterID;
    LoadNumericID(&ishooterID, 4);
    pShooter = (Actor*)(uintptr_t)ishooterID;
    UInt32 ienchantmentID;
    LoadNumericID(&ienchantmentID, 4);
    pEnchantment = (EnchantmentItem*)(uintptr_t)ienchantmentID;
    UInt32 ipoisonID;
    LoadNumericID(&ipoisonID, 4);
    pPoison = (AlchemyItem*)(uintptr_t)ipoisonID;
    if (pSaveLoadGame->GetCurrentVersion() < 0x20)
        pSaveLoadGame->AdvanceBuffer(8);
    bool bsaveCollisionData = false;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x20)
        LoadGameData(&bsaveCollisionData, 1);
    if (pSaveLoadGame->GetCurrentVersion() < 0x20)
        bsaveCollisionData = eState == 1 || eState == 2;
    if (bsaveCollisionData)
    {
        psCollisionData = new ArrowProjectile::CollisionInfo;
        psCollisionData->pClosestObject = 0;
        psCollisionData->pCollidee = 0;
        psCollisionData->Rotation = NiMatrix3::IDENTITY;
        pSaveLoadGame->LoadGameData(psCollisionData, 4);
        LoadGameData(&psCollisionData->Point, 0xC);
        LoadGameData(&psCollisionData->Normal, 0xC);
        LoadGameData(&psCollisionData->Velocity, 0xC);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x50)
        {
            NiQuaternion quat;
            pSaveLoadGame->LoadGameData(&quat, 0x10);
            quat.ToRotation(psCollisionData->Rotation);
        }
        if (psCollisionData->eCollisionType == STATE_STICK_REF || psCollisionData->eCollisionType == STATE_STICK_ACTOR)
        {
#ifdef VIBLIVION  // 4-byte form ID into the pointer-sized slot: a 0 ID left stack bytes in the high half
            UInt32 icollideeID = 0;
            LoadNumericID(&icollideeID, 4);
            psCollisionData->pCollidee = (TESObjectREFR*)(uintptr_t)icollideeID;
#else
            TESObjectREFR* ref;
            LoadNumericID((UInt32*)&ref, 4);
            psCollisionData->pCollidee = ref;
#endif
            if (pSaveLoadGame->GetCurrentVersion() >= 0x20)
            {
                UInt16 icollisionObjectCount;
                LoadGameData(&icollisionObjectCount, 2);
                SInt16 icollisionObjectIndex;
                LoadGameData(&icollisionObjectIndex, 2);
                psCollisionData->pClosestObject = (NiAVObject*)(uintptr_t)((icollisionObjectCount << 16) + icollisionObjectIndex);
            }
            if (pSaveLoadGame->GetCurrentVersion() < 0x20)
            {
                UInt8 clength;
                LoadGameData(&clength, 1);
                UInt32 itemp = clength;
                ++itemp;
                char* pstring = (char*)g_formHeap.AllocateMemory(itemp, 1);
                memset(pstring, 0, clength + 1);
                LoadGameData(pstring, clength);
                psCollisionData->pClosestObject = (NiAVObject*)pstring;
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x54)
        LoadGameData(&bAddedToInventory, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x55)
        LoadGameData(&bBowIgnoresWeaponsResist, 1);
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x961, 0x961, 0x95C), ".\\AI\\ArrowProjectile.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060BF70 XB1.2.1 0x8239CA70 PC1.2 0x0060BDA0 PC1.1 0x005FBC20 PC1.0 0x005FBCF0 XB1.0 ?.
void ArrowProjectile::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    SetStillLoading(false);
    if (!m_spData3D)
    {
        if (psCollisionData)
        {
            TESObjectREFR* ref = psCollisionData->pCollidee;
            if (ref && ref->GetDisabled() && ref->GetDelete())
            {
                SetDelete(true);
                psCollisionData->pClosestObject = 0;
                return;
            }
        }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: arrows stuck in low-process actors are deleted.
        if (psCollisionData && psCollisionData->pCollidee && psCollisionData->pCollidee->IsActor())
        {
            BaseProcess* pprocess = static_cast<MobileObject*>(psCollisionData->pCollidee)->GetCurrentAIProcess();
            if (pprocess && (SInt32)pprocess->GetProcessLevel() > PROCESS_TYPE_MIDDLE_HIGH)
            {
                SetDelete(true);
                ClearAttachedRef();
                psCollisionData->pClosestObject = 0;
                return;
            }
        }
#endif
        bNeedsFinishInitLoadGame = 1;
        iLoadGameFlags = aiFlags;
        return;
    }
    InitHavok(pShooter, 1.0f);
    MobileObject::FinishInitLoadGame(aiFlags, aiOldFlags);
    if (psCollisionData)
    {
        UInt32 type = psCollisionData->eCollisionType;
        if (type == 1 || type == 0)
        {
        if (pSaveLoadGame->GetCurrentVersion() >= 0x20)
        {
            bool bignoreWeaponBoneAndFadeNodes = type == 0;
            UInt16 icollisionObjectCount = (UInt16)((UInt32)(uintptr_t)psCollisionData->pClosestObject >> 16);
            SInt16 icollisionObjectIndex = (SInt16)(UInt32)(uintptr_t)psCollisionData->pClosestObject;
            psCollisionData->pClosestObject = 0;
            TESObjectREFR* ref = psCollisionData->pCollidee;
            if (ref)
            {
                if (icollisionObjectCount != (UInt16)GetCollisionObjectCountInSceneGraph((NiNode*)(NiAVObject*)ref->m_spData3D, bignoreWeaponBoneAndFadeNodes, bignoreWeaponBoneAndFadeNodes, true))
                    Warning("Collision object count has changed on object %s %08",
                        psCollisionData->pCollidee->GetFormEditorID(), psCollisionData->pCollidee->GetFormID());
                else if (icollisionObjectIndex != -1)
                {
                    bhkNiCollisionObject* pcol = GetCollisionObjectByIndexInSceneGraph((NiNode*)(NiAVObject*)psCollisionData->pCollidee->m_spData3D, icollisionObjectIndex, bignoreWeaponBoneAndFadeNodes, bignoreWeaponBoneAndFadeNodes, true);
                    if (pcol)
                        psCollisionData->pClosestObject = pcol->GetTargetObject();
                }
            }
        }
        if (pSaveLoadGame->GetCurrentVersion() < 0x20)
        {
            const char* pstring = (const char*)psCollisionData->pClosestObject;
            if (psCollisionData->pCollidee)
                psCollisionData->pClosestObject = BSUtilities::GetObjectByName(psCollisionData->pCollidee->m_spData3D, pstring);
            else
                psCollisionData->pClosestObject = 0;
            g_formHeap.FreeIfNotNull((void*)pstring);
        }
        if (!psCollisionData->pClosestObject)
            psCollisionData->eCollisionType = STATE_BOUNCE;
        }
    }
    pSaveLoadGame->QueueFormForFinalization(this);
}

// Creates the character controller of the arrow: a small sphere phantom at the arrow's position in the Havok world of
// its cell, with the arrow listener attached, then registers it with the world.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060A230 XB1.2.1 0x82397538 PC1.2 0x0060A060 PC1.1 0x005FA160 PC1.0 0x005FA230 XB1.0 ?.
void ArrowProjectile::InitHavok(Actor* apShooter, float afPower)
{
    if (!pCurrentProcess || pCurrentProcess->GetProcessLevel())
        return;
    bhkCharacterController* pcon = GetCharController();
    TESObjectCELL* pcell = GetParentCell();
    bhkWorld* pw;
    if (pcell)
    {
        if (pcell->GetInterior())
            pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
        else
            pw = TESObjectCELL::ExteriorWorld();
    }
    else
        pw = 0;
    if (!pcon)
    {
        bhkCharacterControllerCinfo info(true);
        info.SetAcrobatics(0.0f);
        if (apShooter)
            info.SetGravity(CombatFormulas::GetArrowGravity(afPower, (float)apShooter->GetActorValue((ActorValue::Index)ActorValue::MARKSMAN), apShooter->GetActorValue(ActorValue::LUCK)));
        info.SetObject(Get3D());
        info.SetPosition(GetLocationOnReference());
        info.pWorld = (bhkWorld*)pw;
        info.SetShape(new bhkSphereShape(0.1f, true));
        info.SetAvoidBox(false);
        UInt32 igroup;
        if (apShooter)
            igroup = apShooter->GetCollisionFilter().GetGroup();
        else
            igroup = GetArrowGroup();
        info.SetColFilter(L_PROJECTILE, igroup);
        info.SetStartState(HK_CHARACTER_USER_STATE_1);
        pcon = new bhkCharacterListenerArrow(&info, this);
        pcon->fFallTime = 1.0f;
        pcon->SetQuickSimulate(Main::GetSceneIsComplex());
        pcon->iFlags |= 0x80000;
        this->pCurrentProcess->SetCharController(pcon);
        pcon->SetMOBObject(this);
    }
    if (pcell && pw)
        pcon->fWaterHeight = pcell->GetWaterHeight() * 0.1428767293691635f;
    else
        pcon->fWaterHeight = -4.8618427e+37f;
    hkCharacterProxy* pHkObject = (hkCharacterProxy*)pcon->GethkObject();
    ahkWorld* pWorldObject = (ahkWorld*)(pHkObject ? pHkObject->getShapePhantom() : 0)->getWorld();
    bhkWorld* poldW;
    if (pWorldObject)
        poldW = (bhkWorld*)pWorldObject->getUserData();
    else
        poldW = 0;
    pcon->SetWorld(pw);
    NiNode* pNode = (NiNode*)Get3D();
    if (pcon->GetNiObject() != pNode)
    {
        pcon->SetNiObject(pNode);
        if (pw && pw->bDebugDisplay)
            pcon->BuildDisplayGeometry(0);
        bhkWorld::SetMotion(pNode, hkMotion::MOTION_KEYFRAMED, true, false);
    }
    NiPoint3 pos = GetLocationOnReference();
    if (poldW != pw)
    {
        if (poldW)
            bhkWorld::RemoveObjects(pNode, true, false);
        pos.z += 8.0f;
    }
    if (pw)
    {
        pcon->SetPosition(pos);
        CFilter kFilter = pcon->GetCollisionFilter();
        pw->AddObjects(pNode, 1, 0, kFilter.iFilter >> 16, 0);
    }
}

extern SettingT<GameSettingCollection> fArrowAgeMax;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060C170 XB1.2.1 0x823979D0 PC1.2 0x0060BFA0 PC1.1 0x005FBEB0 PC1.0 0x005FBF80 XB1.0 ?.
void ArrowProjectile::Update(float afDelta)
{
    if (bNeedsFinishInitLoadGame)
    {
        ArrowProjectile::CollisionInfo* pCollision = psCollisionData;
        if (!pCollision || (pCollision->eCollisionType != STATE_STICK_REF && pCollision->eCollisionType != STATE_STICK_ACTOR) || !pCollision->pCollidee ||
            pCollision->pCollidee->m_spData3D)
        {
            this->bNeedsFinishInitLoadGame = 0;
            FinishInitLoadGame(iLoadGameFlags, 0);
            pSaveLoadGame->FinalizeQueuedForms();
        }
    }
    NiNode* p3d = (NiNode*)Get3D();
    if (!(!(afDelta >= 0.0f)))
    {
        fAge += afDelta;
        if (fAge > fArrowAgeMax.uValue.f)
            eState = ArrowProjectile::STATE_DELETING;
        if (GetDelete())
            return;
        if (eState == 0 && GetCharController())
        {
            NiPoint3 rdeltaMove;
            rdeltaMove.x = 0.0f;
            rdeltaMove.y = afDelta * fSpeed;
            rdeltaMove.z = 0.0f;
            NiPoint3 oldLoc = GetLocationOnReference();
            float len = HK2NI(GetCharController()->fWaterHeight);
            if (len >= GetLocationOnReference().z)
            {
                float ratio = (fWaterSpeed - afDelta) / fWaterSpeed;
                fSpeed = ratio * fSpeed;
                fDamage *= ratio;
                GetCharController()->fFallTime = ratio;
                fWaterSpeed -= afDelta;
                if (fWaterSpeed < 0.5f)
                {
                    Simulate(0);
                    ProcessCollision();
                }
            }
            Move(afDelta, rdeltaMove, 0xF);
            if (eState)
            {
                UInt32 uiState = (eState == 3) + 2;
                if (ProcessCollision())
                {
                    if (p3d)
                        SetLocationOnReference(p3d->GetLocalTransform().m_Translate);
                    eState = (ArrowProjectile::ArrowState)uiState;
                    return;
                }
            }
            NiPoint3 newLoc = GetLocationOnReference();
            if (!p3d)
                return;
            p3d->SetTranslate(newLoc);
            NiMatrix3 rot = p3d->GetLocalTransform().m_Rotate;
            float fz;
            float fx;
            float fy;
            rot.ToEulerAnglesZXY(fz, fx, fy);
            DeltaS = newLoc - oldLoc;
            fx = -NiASin(DeltaS.z / DeltaS.Length());
            rot.FromEulerAnglesZXY(fz, fx, fy);
            p3d->SetRotate(rot);
        }
        else if (eState == 2 && psCollisionData)
        {
            if (!p3d)
                return;
            if (psCollisionData->eCollisionType == STATE_STICK_ACTOR)
            {
                SetLocationOnReference(p3d->GetWorldTransform().m_Translate);
                TESObjectCELL* pcell = 0;
                if (psCollisionData->pCollidee)
                    pcell = psCollisionData->pCollidee->GetParentCell();
                if (pcell != GetParentCell())
                {
                    if (!pcell)
                        SetDelete(true);
                    else
                        g_processManager.AddActorToTempChangeList(this);
                }
            }
            else if (psCollisionData->eCollisionType == STATE_STICK_REF)
            {
                if (!psCollisionData->pCollidee || !psCollisionData->pCollidee->m_spData3D)
                    SetDelete(true);
            }
        }
        else if (eState == 3)
        {
            fFadeAlpha -= afDelta / 3.0f;
            if (fFadeAlpha <= 0.0f)
            {
                fFadeAlpha = 0.0f;
                SetDelete(true);
            }
            if (!p3d)
                return;
            NiBSLODNode::RecursiveSetMaterialAlpha(p3d, fFadeAlpha);
        }
    }
    if (p3d)
        p3d->Update(afDelta, true);
}

// FUNCTION PC1.2.1 0x0060A210 XB1.2.1 0x82396D08 PC1.2 0x0060A040 PC1.1 0x005FA140 PC1.0 0x005FA210 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00607990 XB1.2.1 ? PC1.2 0x006077C0 PC1.1 0x005FCAA0 PC1.0 0x005FCB70 XB1.0 ?.
float ArrowProjectile::GetAcrobatics()
{
    return 1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00607B60 XB1.2.1 ? PC1.2 0x00607990 PC1.1 0x005F7A70 PC1.0 0x005F7B50 XB1.0 ?.
UInt32 ArrowProjectile::GetArrowGroup()
{
    if (!iarrowGroup)
    {
        iarrowGroup = bhkCollisionFilter::GetNewSystemGroup();
    }
    return iarrowGroup;
}

// Hands the arrow its rigid body and sets it flying.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006079A0 XB1.2.1 0x8239A060 PC1.2 0x006077D0 PC1.1 0x005F7770 PC1.0 0x005F7860 XB1.0 ?.
void ArrowProjectile::Simulate(Actor* apCollidee)
{
    if (psCollisionData)
    {
        psCollisionData->eCollisionType = STATE_SIMULATE;
    }
    else
    {
        psCollisionData = new ArrowProjectile::CollisionInfo;
        psCollisionData->eCollisionType = STATE_SIMULATE;
        psCollisionData->pClosestObject = 0;
        psCollisionData->pCollidee = apCollidee;
        psCollisionData->Normal = NiPoint3::ZERO;
        psCollisionData->Point = NiPoint3::ZERO;
        psCollisionData->Rotation = NiMatrix3::IDENTITY;
        psCollisionData->Velocity = NiPoint3::ZERO;
        if (GetCharController())
        {
            bhkCharacterController* pController = GetCharController();
            hkVector4 kVelocity = pController->GethkLinearVelocity();
            float fX;
            _mm_store_ss(&fX, kVelocity.getQuad());
            if (fX == -NI_INFINITY)
            {
                if (Get3D())
                {
                    float fSpeed = this->fSpeed;
                    psCollisionData->Velocity = Get3D()->GetWorldRotate() * (NiPoint3::UNIT_Y * fSpeed);
                }
            }
            else
            {
                HK2NI(&psCollisionData->Velocity, &kVelocity);
            }
        }
    }
    eState = ArrowProjectile::STATE_COLLISION;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060BAC0 XB1.2.1 0x82399728 PC1.2 0x0060B8F0 PC1.1 0x005FB780 PC1.0 0x005FB850 XB1.0 ?.
void ArrowProjectile::CollideTerrain(const NiPoint3& aContactPoint, const NiPoint3& aContactNormal)
{
    psCollisionData = new ArrowProjectile::CollisionInfo;
    NiPoint3 move = DeltaS;
    NiPoint3::UnitizeVector(move);
    move.x *= 24.0f;
    move.y *= 24.0f;
    move.z *= 24.0f;
    psCollisionData->eCollisionType = STATE_STICK_GROUND;
    psCollisionData->pClosestObject = 0;
    psCollisionData->pCollidee = 0;
    psCollisionData->Normal = aContactNormal;
    psCollisionData->Point = aContactPoint + move;
    psCollisionData->Rotation = NiMatrix3::IDENTITY;
    psCollisionData->Velocity = NiPoint3::ZERO;
    if (GetCharController())
    {
        bhkCharacterController* pController = GetCharController();
        hkVector4 kVelocity = pController->GethkLinearVelocity();
        float fX;
        _mm_store_ss(&fX, kVelocity.getQuad());
        if (fX == -NI_INFINITY)
        {
            if (Get3D())
            {
                float fSpeed = this->fSpeed;
                psCollisionData->Velocity = Get3D()->GetWorldRotate() * (NiPoint3::UNIT_Y * fSpeed);
            }
        }
        else
        {
            HK2NI(&psCollisionData->Velocity, &kVelocity);
        }
    }
    MATERIAL_TYPE emat = tes->GetLandMaterialType(aContactPoint);
    switch (emat)
    {
    case MT_STONE:
    case MT_GLASS:
    case MT_METAL:
    case MT_HEAVYSTONE:
    case MT_HEAVYMETAL:
    case MT_CHAIN:
    case MT_STONESTAIRS:
    case MT_GLASSSTAIRS:
    case MT_METALSTAIRS:
    case MT_HEAVYSTONESTAIRS:
    case MT_HEAVYMETALSTAIRS:
    case MT_CHAINSTAIRS:
    case MT_ELEVATOR:
        Bounce(aContactPoint, aContactNormal);
        break;
    }
    eState = ArrowProjectile::STATE_COLLISION;
    PlayArrowCollisionSound(psCollisionData->Velocity.Length(), aContactPoint, 0, emat);
    if (pShooter && pShooter->GetCombatController())
        this->pShooter->GetCombatController()->ProjectileHitObstruction(aContactPoint, false);
    if (pShooter)
    {
        if (pEnchantment)
        {
            pShooter->SetCurrentSpell(this->pEnchantment);
            pShooter->SetDesiredTarget(0);
            pShooter->ReleaseCast(GetObjectReference());
        }
        if (pPoison)
        {
            pShooter->SetCurrentSpell(this->pPoison);
            pShooter->SetDesiredTarget(0);
            pShooter->ReleaseCast(GetObjectReference());
        }
        if (pBowEnchantment)
        {
            pShooter->SetCurrentSpell(this->pBowEnchantment);
            pShooter->SetDesiredTarget(0);
            pShooter->ReleaseCast(GetObjectReference());
        }
    }
    if (pEnchantment)
        eState = ArrowProjectile::STATE_DELETING;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006098C0 XB1.2.1 0x8239B0B0 PC1.2 0x006096F0 PC1.1 0x005F9140 PC1.0 0x005F9210 XB1.0 ?.
bool ArrowProjectile::ProcessSimulate(bhkRigidBody* apArrowRB)
{
    DetachCharController();
    bhkWorld::SetMotion(Get3D(), hkMotion::MOTION_DYNAMIC, true, false);
    Actor* pactor = dynamic_cast<Actor*>(psCollisionData->pCollidee);
    UInt32 group;
    if (pactor && pactor->GetCharController())
    {
        group = pactor->GetCharController()->GetCollisionGroup();
        UInt32 filter = (group << 16) | 4;
        apArrowRB->SetCollisionFilter(CFilter(filter));
        apArrowRB->UpdateCFilter();
    }
    else
    {
        group = GetArrowGroup();
        UInt32 filter = (group << 16) | 4;
        apArrowRB->SetCollisionFilter(CFilter(filter));
        apArrowRB->UpdateCFilter();
    }
    apArrowRB->SetLinearVelocity(psCollisionData->Velocity);
    apArrowRB = (bhkRigidBody*)apArrowRB->GethkObject();
    bhkNiCollisionObject* pcol = (bhkNiCollisionObject*)bhkCollisionObject::Getbhk((hkRigidBody*)apArrowRB);
    if (pcol)
        pcol->m_uFlags |= 0xC;
    return true;
}

// Number of live arrow projectiles.

bhkCollisionObject* FindFirstCollisionObject(NiAVObject* object);

// GLOBAL PC1.2.1 0x00B37050 XB1.2.1 ? PC1.2 0x00B37050 PC1.1 0x00AF62F0 PC1.0 0x00ADD478 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowBounceRotateSpeed;
// GLOBAL PC1.2.1 0x00B37058 XB1.2.1 ? PC1.2 0x00B37058 PC1.1 0x00AF6458 PC1.0 0x00ADD5E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowBounceLinearSpeed;
// Normalizes a point in place and returns its length.

// FUNCTION PC1.2.1 0x00608B60 XB1.2.1 0x82397240 PC1.2 0x00608990 PC1.1 0x005F8640 PC1.0 0x005F8710 XB1.0 ?.
ArrowProjectile::~ArrowProjectile()
{
    ArrowProjectile::iArrowCount--;
    ((BSSimpleList<void*>*)g_processManager.GetProjectilePostProcessList())->Remove(this);
    NiAVObject* pav = m_spData3D;
    if (pav && psCollisionData && psCollisionData->eCollisionType == STATE_STICK_REF)
    {
        bhkCollisionObject* pcol = FindFirstCollisionObject(pav);
        if (pcol)
        {
            void* collisionObject = (bhkWorldObject*)pcol->GetWorldObject();
            if (collisionObject)
            {
                hkVector4 centerOfMass;
                bhkRigidBody* parrowRB = (bhkRigidBody*)collisionObject;
                parrowRB->GetCenterOfMassInWorld(centerOfMass);
                TESArrowTargetListener::RemoveArrowTarget(centerOfMass, psCollisionData->pClosestObject);
            }
        }
    }
    if (!bNeedsFinishInitLoadGame && psCollisionData && psCollisionData->eCollisionType == STATE_STICK_ACTOR && psCollisionData->pCollidee
        && psCollisionData->pCollidee->IsActor())
    {
        Actor* pactor = (Actor*)psCollisionData->pCollidee;
        if (pactor && pactor->GetCurrentAIProcess())
            pactor->GetCurrentAIProcess()->RemoveAttachedArrow(this);
    }
    void* projectileData = psCollisionData;
    delete projectileData;
    TESObjectREFR::Set3D(0);
    if (!pDataHandler->GetClearingData())
        CleanUpOtherMobileObjects(false);
}

// FUNCTION PC1.2.1 0x006078E0 XB1.2.1 ? PC1.2 0x00607710 PC1.1 0x005F76D0 PC1.0 0x005F77C0 XB1.0 ?.
ArrowProjectile::ArrowProjectile()
{
    SetStillLoading(true);
    pCurrentProcess = new HighProcess;
    psCollisionData = 0;
    bNeedsFinishInitLoadGame = 0;
    iLoadGameFlags = 0;
    bAddedToInventory = 0;
    bPostForce = 0;
    ArrowProjectile::iArrowCount++;
}

// Bounces the arrow off the hit surface.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006095B0 XB1.2.1 0x8239ABA8 PC1.2 0x006093E0 PC1.1 0x005F8E90 PC1.0 0x005F8F60 XB1.0 ?.
bool ArrowProjectile::ProcessBounce(bhkRigidBody* apArrowRB)
{
    DetachCharController();
    if (!pSaveLoadGame->GetLoading())
    {
        NiPoint3* vton = &psCollisionData->Point;
        Get3D()->SetTranslate(*vton);
        Get3D()->Update(0.0f, 0);
    }
    bhkWorld::SetMotion(Get3D(), hkMotion::MOTION_DYNAMIC, true, false);
    UInt32 filter = (GetArrowGroup() << 16) | 4;
    apArrowRB->SetCollisionFilter(CFilter(filter));
    apArrowRB->UpdateCFilter();
    if (!pSaveLoadGame->GetLoading())
    {
        NiPoint3 accum;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        accum.x = DeltaS.x * -1.0f;
        accum.y = this->DeltaS.y * -1.0f;
        accum.z = this->DeltaS.z * -1.0f;
#else
        accum.x = DeltaS.x * -1.0;
        accum.y = this->DeltaS.y * -1.0;
        accum.z = this->DeltaS.z * -1.0;
#endif
        NiPoint3::UnitizeVector(accum);
        NiPoint3::UnitizeVector(psCollisionData->Normal);
        float fnormalDotDirection = accum.y * psCollisionData->Normal.y + accum.x * psCollisionData->Normal.x + accum.z * psCollisionData->Normal.z;
        accum += (psCollisionData->Normal * fnormalDotDirection - accum) * 2.0;
        apArrowRB->SetLinearVelocity(accum * (this->fSpeed * fArrowBounceLinearSpeed.uValue.f));
        NiMatrix3 invrot;
        Get3D()->GetWorldRotate().Inverse(invrot);
        NiPoint3 angle = invrot * psCollisionData->Normal;
        if (fabs(angle.y) > fabs(angle.z))
            angle.z = NiSign(angle.z) * fabs(angle.y);
        angle.y = 0.0f;
        NiPoint3::UnitizeVector(angle);
        NiPoint3 force = Get3D()->GetWorldRotate() * NiPoint3(fArrowBounceRotateSpeed.uValue.f * angle.z, 0.0f, -angle.x * fArrowBounceRotateSpeed.uValue.f);
        apArrowRB->SetAngularVelocity(force);
    }
    bhkCollisionObject* pcol = FindFirstCollisionObject(Get3D());
    if (pcol)
    {
        pcol->SetNotify(true);
        pcol->SetSetLocal(true);
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B37040 XB1.2.1 ? PC1.2 0x00B37040 PC1.1 0x00AF60C4 PC1.0 0x00ADD24C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowSpeedMult;
// GLOBAL PC1.2.1 0x00B37090 XB1.2.1 ? PC1.2 0x00B37090 PC1.1 0x00AF6410 PC1.0 0x00ADD598 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowWeakSpeed;
// GLOBAL PC1.2.1 0x00B370D0 XB1.2.1 ? PC1.2 0x00B370D0 PC1.1 0x00AF6518 PC1.0 0x00ADD6A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iArrowMaxRefCount;
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void ArrowProjectile::Init3D()
{
    NiNode* pNode = (NiNode*)MobileObject::Load3D();
    if (pNode)
        pNode->SetName("Arrow");
}

// Fires an arrow of a quiver stack from a bow stack. Name src: OR PDB.
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0060C940 XB1.2.1 0x82396D68 PC1.2 0x0060C770 PC1.1 0x005FC610 PC1.0 0x005FC6E0 XB1.0 ?.
ArrowProjectile::ArrowProjectile(Actor* apShooter, NiPoint3 aOrigin, float afZAngle, float afXAngle, float afPower,
    ItemChange* apArrowItem, ItemChange* apBowItem)
{
    TESAmmo* parrow = static_cast<TESAmmo*>(apArrowItem->GetContainerObject());
    fFadeAlpha = 1.0f;
    psCollisionData = 0;
    eState = ArrowProjectile::STATE_FLYING;
    float fAmmoSpeed = parrow->data.fSpeed;
    float fSpeed = fArrowSpeedMult.uValue.f * fAmmoSpeed;
    this->fSpeed = fSpeed;
    this->fSpeed = fSpeed * (afPower + (1.0f - afPower) * fArrowWeakSpeed.uValue.f);
    pShooter = apShooter;
    this->fWaterSpeed = 1.0f;
    fAge = 0.0f;
    DeltaS = NiPoint3::ZERO;
    bNeedsFinishInitLoadGame = 0;
    iLoadGameFlags = 0;
    bAddedToInventory = 0;
    bBowIgnoresWeaponsResist = 0;
    bPostForce = 0;
    if (apBowItem && apShooter)
    {
        double fBowDamage = apBowItem->GetModifiedAttackDamage(apShooter, 1.0f);
        float fDamage = fBowDamage + apArrowItem->GetModifiedAttackDamage(apShooter, 1.0f);
        this->fDamage = fDamage * afPower;
        pPoison = apBowItem->GetPoison();
        if (this->pPoison)
            apBowItem->RemovePoison();
        pEnchantment = parrow->GetFormEnchanting();
        TESObjectWEAP* pbow = dynamic_cast<TESObjectWEAP*>(apBowItem->GetContainerObject());
        this->bBowIgnoresWeaponsResist = pbow ? pbow->GetIgnoreResist() : false;
        pBowEnchantment = 0;
        EnchantmentItem* pbowEnch = pbow ? pbow->GetFormEnchanting() : 0;
        if (pbowEnch)
        {
            float fcharge = apBowItem->GetItemCharge();
            float fcost = pbowEnch->GetCost(apShooter);
            if (fcharge >= fcost)
            {
                apBowItem->SetItemCharge(fcharge - fcost, apShooter->GetExtra()->GetContainerChanges(),
                apBowItem->pExtraObjectList->GetItem());
                if (apShooter->GetCurrentAIProcess() && apBowItem->GetItemCharge() < pbowEnch->GetCost(apShooter))
                    apShooter->GetCurrentAIProcess()->RefreshMagicShaderEffects(apShooter, true, false, false);
                this->pBowEnchantment = pbowEnch;
            }
            this->bBowIgnoresWeaponsResist = 1;
        }
        EnchantmentItem* penchant = this->pEnchantment ? this->pEnchantment : this->pBowEnchantment;
        if (penchant)
        {
            EffectSetting* pes = penchant->GetAVEffect((MagicSystem::Range)0);
            if (pes)
            {
                TESEffectShader* peffect = pes->GetEnchantEffectShader();
                if (pes->GetEnchantEffectShader())
                {
                    MagicShaderHitEffect* pshaderEffect = new MagicShaderHitEffect(this, peffect, -1.0f);
                    if (pshaderEffect->Init())
                        g_processManager.AddTempEffect(pshaderEffect);
                    else
                        delete pshaderEffect;
                }
            }
        }
    }
    SetLocationOnReference(aOrigin);
    this->pCurrentProcess = new HighProcess;
    SetAngleOnReferenceZ(afZAngle);
    SetAngleOnReferenceX(afXAngle);
    SetAngleOnReferenceY(0.0f);
    if (apShooter)
        SetParentCell(apShooter->GetParentCell());
    SetObjectReference(parrow);
    Load3D();
    OnModelAttached();
    InitHavok(apShooter, afPower);
    hkVector4 startVelocity;
    startVelocity.set(-NI_INFINITY, 0.0f, 0.0f, 0.0f);
    bhkCharacterController* pController = GetCharController();
    hkCharacterProxy* pProxy;
    if (pController && (pProxy = static_cast<hkCharacterProxy*>(pController->GethkObject())) != 0)
        pProxy->setLinearVelocity(startVelocity);
    GetParentCell()->AddReference(this);
    CheckShotBehindWall();
    if (++ArrowProjectile::iArrowCount > iArrowMaxRefCount.uValue.i)
        LimitArrows(iArrowMaxRefCount.uValue.i, false);
}
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00609DF0 XB1.2.1 0x8239D4B0 PC1.2 0x00609C20 PC1.1 0x005F9D60 PC1.0 0x005F9E30 XB1.0 ?.
NiAVObject* ArrowProjectile::PickSceneGraph(NiAVObject* apObject, NiPoint3 aPickFrom, NiPoint3 aDirection, float& afPickLength,
    bool abIgnoreHead)
{
    bool bhit = false;
    if (apObject)
    {
        bhkNiCollisionObject* pcol = (bhkNiCollisionObject*)bhkCollisionObject::GetbhkCollisionObject(apObject);
        if (pcol)
        {
            bhkRigidBody* prb = (bhkRigidBody*)pcol->GetWorldObject();
            if (prb)
            {
                bhkShape* pshape = prb->GetShape();
                if (pshape)
                {
                    hkCollidable* pCollidable = prb->GetCollidable();
                    UInt32 uiInfo = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
                    if (((UInt8)uiInfo & 0x3F) == 8 && (prb->GetCollisionFilter().iFilter & 0x1F00) != 0x1600
                        && (prb->GetCollisionFilter().iFilter & 0x1F00) != 0x1200 && (prb->GetCollisionFilter().iFilter & 0x1F00) != 0x1300
                        && (prb->GetCollisionFilter().iFilter & 0x1F00) != 0x1400 && (prb->GetCollisionFilter().iFilter & 0x1F00) != 0x1500
                        && (!abIgnoreHead || (prb->GetCollisionFilter().iFilter & 0x1F00) != 0x100))
                    {
                        hkVector4 from;
                        NI2HK(&from, &aPickFrom);
                        float fFraction = afPickLength;
                        NiPoint3 kEnd = aPickFrom + aDirection * fFraction;
                        hkVector4 to;
                        NI2HK(&to, &kEnd);
                        hkShapeRayCastOutput rco;
                        rco.m_hitFraction = 1.0f;
                        hkShapeRayCastInput rci;
                        rci.m_filterInfo = 0;
                        rci.m_rayShapeCollectionFilter = 0;
                        hkTransform hkt;
                        if (NiRTTI::IsObjectOfRTTIType(&bhkBlendCollisionObject::ms_RTTI, pcol))
                        {
                            if (prb->IsAddedToWorld() && ((bhkBlendCollisionObject*)pcol)->QHeirGain() != 1.0f)
                                prb->GetTransform(hkt);
                            else
                            {
                                NI2HK(&hkt, &apObject->GetWorldTransform());
                                if (NiRTTI::IsObjectOfRTTIType(&bhkRigidBodyT::ms_RTTI, prb))
                                {
                                    hkTransform hkworld(hkt);
                                    hkTransform hklocal;
                                    hklocal.getRotation().set(((bhkRigidBodyT*)prb)->LocalRot);
                                    hklocal.getTranslation().getQuad() = ((bhkRigidBodyT*)prb)->LocalPos.getQuad();
                                    hkt.setMul(hkworld, hklocal);
                                }
                            }
                        }
                        else
                            prb->GetTransform(hkt);
                        rci.m_from.setTransformedInversePos(hkt, from);
                        rci.m_to.setTransformedInversePos(hkt, to);
                        ((const hkShape*)pshape->GethkObject())->castRay(rci, rco);
                        if (rco.hasHit())
                        {
                            afPickLength = rco.m_hitFraction * afPickLength;
                            bhit = true;
                        }
                    }
                }
            }
        }
        NiNode* pnode = apObject->IsNode();
        if (pnode)
        {
            for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
            {
                NiAVObject* ptarget = PickSceneGraph(pnode->GetAt(i), aPickFrom, aDirection, afPickLength, abIgnoreHead);
                if (ptarget)
                    return ptarget;
            }
        }
        if (bhit)
            return apObject;
    }
    return 0;
}

// Sticks the arrow into the actor it hit: moves its 3D under the hit node with the recorded local transform (scale
// relative to the node), registers it with the shadow scene, drops its object extra data and tells the actor's process.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00608FC0 XB1.2.1 0x8239A438 PC1.2 0x00608DF0 PC1.1 0x005F8A40 PC1.0 0x005F8B10 XB1.0 ?.
bool ArrowProjectile::ProcessCollisionActor(bhkRigidBody* apArrowRB)
{
    NiNode* pNode = (NiNode*)Get3D();
    DetachCharController();
    if (!psCollisionData->pCollidee || !psCollisionData->pCollidee->IsActor())
    {
        Warning("An arrow thinks it is colliding with an Actor, but there is no Actor in the collision data!");
        return false;
    }
    NiNode* pTarget = (NiNode*)psCollisionData->pClosestObject;
    if (!pTarget)
        return false;
    bhkWorld::RemoveObjects(pNode, true, false);
    TESHavokUtilities::RemoveHavokFromSceneGraph(pNode);
    float fScale = pNode->GetLocalTransform().m_fScale;
    pNode->SetTranslate(psCollisionData->Point);
    pNode->SetRotate(psCollisionData->Rotation);
    pNode->SetScale(fScale / pTarget->GetWorldTransform().m_fScale);
    ShadowSceneNode* pShadowScene = BSShaderManager::GetShadowSceneNode(0);
    pShadowScene->RemoveObject(pNode);
    pTarget->AttachChild(pNode, true);
    pShadowScene->AddObject(pNode);
    for (UInt32 ui = 0; ui < pNode->GetExtraDataSize(); )
    {
        NiExtraData* pdata = pNode->m_ppkExtra[(UInt16)ui];
        TESObjectExtraData* pObjectExtra = 0;
        if (pdata)
            pObjectExtra = (TESObjectExtraData*)pdata->DynamicCast(&TESObjectExtraData::ms_RTTI);
        if (pObjectExtra)
            pNode->RemoveExtraDataAt((UInt16)ui);
        else
            ui++;
    }
    Actor* pactor = (Actor*)psCollisionData->pCollidee;
    if (pactor)
    {
        if (pactor->GetCurrentAIProcess())
            pactor->GetCurrentAIProcess()->AddAttachedArrow(this);
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00609150 XB1.2.1 0x8239A600 PC1.2 0x00608F80 PC1.1 0x005FBB00 PC1.0 0x005FBBD0 XB1.0 ?.
bool ArrowProjectile::ProcessCollisionReference(bhkRigidBody* apArrowRB)
{
    DetachCharController();
    if (psCollisionData->pCollidee)
    {
        bhkCollisionObject* pcol = FindFirstCollisionObject(psCollisionData->pClosestObject);
        if (pcol)
        {
            bhkRigidBody* ptargetRB = (bhkRigidBody*)(bhkWorldObject*)pcol->spWorldObject;
            bhkWorld::SetMotion(Get3D(), hkMotion::MOTION_KEYFRAMED, true, false);
            UInt32 info;
            {
                hkWorldObject* body = ptargetRB && ptargetRB->phkObject ? static_cast<hkWorldObject*>(ptargetRB->phkObject) : 0;
                hkCollidable* collidable = body ? bhkGetCollidable(body) : 0;
                info = collidable ? collidable->getCollisionFilterInfo() : 0;
            }
            UInt32 filter = (info & 0xFFFF0006) | 6;
            {
                hkWorldObject* body = ptargetRB && ptargetRB->phkObject ? static_cast<hkWorldObject*>(ptargetRB->phkObject) : 0;
                hkCollidable* collidable = body ? bhkGetCollidable(body) : 0;
                if (CFilter(collidable ? collidable->getCollisionFilterInfo() : 0).GetLayer() != L_CLUTTER)
                    filter = (filter & 0xFFFFFFCF) | 0xF;
            }
            apArrowRB->SetCollisionFilter(CFilter(filter));
            apArrowRB->UpdateCFilter();
            g_processManager.ProjectilePostProcessList.AddHead(this);
            if (ptargetRB->GetDynamicMass() > 0.0f)
            {
                hkVector4 centerOfMass;
                apArrowRB->GetCenterOfMassInWorld(centerOfMass);
                TESArrowTargetListener::AddArrowTarget(centerOfMass, psCollisionData->pClosestObject);
            }
            return true;
        }
    }
    else
        Warning("An arrow thinks it is colliding with an Reference, but there is no Reference in the collision data!");
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00607880 XB1.2.1 ? PC1.2 0x006076D0 PC1.1 0x005F7690 PC1.0 0x005F7780 XB1.0 ?.
bool bhkEntity::IsFixed()
{
    return (this && phkObject) ? Gethk()->isFixed() : hkBool(false);
}

// Places the arrow's 3D at the reference's position and rotation.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00608CB0 XB1.2.1 0x823973D0 PC1.2 0x00608AE0 PC1.1 0x005F8770 PC1.0 0x005F8840 XB1.0 ?.
void ArrowProjectile::OnModelAttached()
{
    NiNode* pNode = (NiNode*)Get3D();
    if (!pNode)
        return;
    pNode->SetScale(1.0f);
    pNode->SetTranslate(GetLocationOnReference());
    NiPoint3 kAngles = data.Angle;
    NiMatrix3 kRotate;
    kRotate.FromEulerAnglesZXY(kAngles.z, kAngles.x, kAngles.y);
    pNode->SetRotate(kRotate);
    bhkCollisionObject* collision = FindFirstCollisionObject(pNode);
    if (collision)
    {
        bhkWorldObject* pObject = (bhkWorldObject*)collision->spWorldObject;
        UInt32 filter;
        {
            hkWorldObject* body = pObject && pObject->phkObject ? static_cast<hkWorldObject*>(pObject->phkObject) : 0;
            hkCollidable* collidable = body ? bhkGetCollidable(body) : 0;
            filter = (collidable ? collidable->getCollisionFilterInfo() : 0) | 0x4000;
        }
        {
            hkWorldObject* body = pObject && pObject->phkObject ? static_cast<hkWorldObject*>(pObject->phkObject) : 0;
            hkCollidable* collidable = body ? bhkGetCollidable(body) : 0;
            if (collidable)
                collidable->setCollisionFilterInfo(filter);
        }
        pObject->UpdateCFilter();
    }
    AddAlphaProperties(pNode);
}

// Converts a Havok transform to a Gamebryo transform.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006077C0 XB1.2.1 ? PC1.2 0x00607610 PC1.1 0x005F75D0 PC1.0 0x005F76C0 XB1.0 ?.
NiTransform* HK2NI(NiTransform* apOut, const hkTransform* apIn)
{
    HK2NI(&apOut->m_Rotate, apIn);
    HK2NI(&apOut->m_Translate, &apIn->getTranslation());
    return apOut;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006077F0 XB1.2.1 ? PC1.2 0x00607640 PC1.1 0x005F7600 PC1.0 0x005F76F0 XB1.0 ?.
bool bhkShape::CastRay(const hkShapeRayCastInput& arInput, hkShapeRayCastOutput& arOutput)
{
    hkShape* pShape;
    return (this && (pShape = (hkShape*)phkObject) != 0) ? pShape->castRay(arInput, arOutput) : hkBool(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006092A0 XB1.2.1 0x8239A788 PC1.2 0x006090D0 PC1.1 0x005F8BB0 PC1.0 0x005F8C80 XB1.0 ?.
bool ArrowProjectile::PostProcess()
{
    NiNode* pNode = (NiNode*)Get3D();
    if (!pNode || GetDelete() || !psCollisionData || psCollisionData->eCollisionType != STATE_STICK_REF)
        return true;
    bhkCollisionObject* pcol = FindFirstCollisionObject(psCollisionData->pClosestObject);
    if (!pcol)
    {
        SetDelete(true);
        return true;
    }
    bhkRigidBody* ptargetRB = (bhkRigidBody*)(bhkWorldObject*)pcol->GetWorldObject();
    if (ptargetRB->IsFixed())
        return true;
    NiTransform targetTransform;
    NiTransform arrowLocal;
    NiTransform newTransform;
    if (ptargetRB->GetMotionType() == hkMotion::MOTION_KEYFRAMED)
    {
        targetTransform = (psCollisionData->pClosestObject)->GetWorldTransform();
        if (NiRTTI::IsObjectOfRTTIType(&bhkRigidBodyT::ms_RTTI, ptargetRB))
        {
            bhkRigidBodyT* pBodyT = (bhkRigidBodyT*)ptargetRB;
            hkTransform hklocal;
            hklocal.getRotation().set(pBodyT->LocalRot);
            hklocal.getTranslation() = pBodyT->LocalPos;
            NiTransform localTransform;
            HK2NI(&localTransform, &hklocal);
            targetTransform = NiTransform(targetTransform) * localTransform;
        }
    }
    else
    {
        hkRigidBody* pHkBody = ptargetRB ? (hkRigidBody*)ptargetRB->GethkObject() : 0;
        HK2NI(&targetTransform, &pHkBody->getTransform());
    }
    targetTransform.m_fScale = 1.0f;
    arrowLocal.m_Rotate = psCollisionData->Rotation;
    arrowLocal.m_Translate = psCollisionData->Point;
    arrowLocal.m_fScale = 1.0f;
    newTransform = targetTransform * arrowLocal;
    SetLocationOnReference(newTransform.m_Translate);
    pNode->SetTranslate(newTransform.m_Translate);
    pNode->SetRotate(newTransform.m_Rotate);
    pNode->Update(0.0f, 0);
    return false;
}

// Number of live arrow projectiles.

// Deletes or retires up to aiCount arrows of an ammo shot by an actor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00607F90 XB1.2.1 0x8239B9B0 PC1.2 0x00607DC0 PC1.1 0x005F9650 PC1.0 0x005F9720 XB1.0 ?.
void ArrowProjectile::DeleteAttachedArrows(TESBoundObject* pAmmoType, SInt32 aiCount, TESObjectREFR* apTargetObject, bool abInstant, bool abAddedOnly)
{
    BSSimpleList<MobileObject*>* plast = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    BSSimpleList<MobileObject*>* pmobList = plast;
    SInt32 icount = 0;
    while (pmobList)
    {
        if (pmobList->IsEmpty() || icount >= aiCount)
            break;
        bool bremoved = false;
        ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>((MobileObject*)pmobList->GetItem());
        if (parrow && parrow->GetAttachedRef() == apTargetObject && parrow->GetObjectReference() == pAmmoType
            && (!abAddedOnly || parrow->bAddedToInventory))
        {
            if (abInstant)
            {
                delete parrow;
                bremoved = true;
            }
            else
                parrow->eState = ArrowProjectile::STATE_DELETING;
            icount++;
        }
        if (bremoved)
        {
            if (pmobList != plast)
                pmobList = plast->m_pkNext;
        }
        else
        {
            plast = pmobList;
            pmobList = pmobList->m_pkNext;
        }
    }
    plast = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
    pmobList = plast;
    while (pmobList)
    {
        if (pmobList->IsEmpty() || icount >= aiCount)
            break;
        ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>((MobileObject*)pmobList->GetItem());
        if (parrow && parrow->GetAttachedRef() == apTargetObject && parrow->GetObjectReference() == pAmmoType
            && (!abAddedOnly || parrow->bAddedToInventory))
        {
            delete parrow;
            if (pmobList != plast)
                pmobList = plast->m_pkNext;
            icount++;
        }
        else
        {
            plast = pmobList;
            pmobList = pmobList->m_pkNext;
        }
    }
}

// Removes or retires the stuck arrow with the largest age.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00608120 XB1.2.1 0x8239BBE0 PC1.2 0x00607F50 PC1.1 0x005F97E0 PC1.0 0x005F98B0 XB1.0 ?.
SInt32 ArrowProjectile::LimitArrows(SInt32 aiCount, bool abInstant)
{
    ArrowProjectile* pOldest = 0;
    float fage = 0.0f;
    ReferenceProcessList* preflist = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
    for (BSSimpleList<MobileObject*>* pmobList = preflist->GetHead(); pmobList; pmobList = pmobList->m_pkNext)
    {
        if (pmobList->IsEmpty())
            break;
        MobileObject* pmob = pmobList->m_item;
        if (pmob && pmob->IsProjectile())
        {
            ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pmob);
            if (parrow && parrow->fAge > fage && parrow->eState == 2)
            {
                pOldest = parrow;
                fage = parrow->fAge;
            }
        }
    }
    preflist = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    BSSimpleList<MobileObject*>* pmobList = preflist->GetHead();
    if (!pOldest)
    {
        for (; pmobList; pmobList = pmobList->m_pkNext)
        {
            if (pmobList->IsEmpty())
                break;
            MobileObject* pmob = pmobList->m_item;
            if (pmob && pmob->IsProjectile())
            {
                ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pmob);
                if (parrow && parrow->fAge > fage && parrow->eState == 2)
                {
                    pOldest = parrow;
                    fage = parrow->fAge;
                }
            }
        }
        if (!pOldest)
            return ArrowProjectile::iArrowCount - 1;
    }
    if (abInstant)
        pOldest->SetDelete(true);
    else
        pOldest->eState = ArrowProjectile::STATE_DELETING;
    return ArrowProjectile::iArrowCount - 1;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00608DA0 XB1.2.1 0x82399CF0 PC1.2 0x00608BD0 PC1.1 0x005F8840 PC1.0 0x005F8910 XB1.0 ?.
void ArrowProjectile::Bounce(const NiPoint3& aContactPoint, const NiPoint3& aContactNormal)
{
    if (psCollisionData)
    {
        if (aContactNormal != NiPoint3::ZERO)
            psCollisionData->Normal = aContactNormal;
        if (aContactPoint != NiPoint3::ZERO)
            psCollisionData->Point = aContactPoint;
        psCollisionData->eCollisionType = STATE_BOUNCE;
        psCollisionData->pCollidee = 0;
        return;
    }
    psCollisionData = new ArrowProjectile::CollisionInfo;
    psCollisionData->eCollisionType = STATE_BOUNCE;
    psCollisionData->pClosestObject = 0;
    psCollisionData->pCollidee = 0;
    psCollisionData->Normal = aContactNormal;
    psCollisionData->Point = aContactPoint;
    psCollisionData->Rotation = NiMatrix3::IDENTITY;
    psCollisionData->Velocity = NiPoint3::ZERO;
    if (GetCharController())
    {
        bhkCharacterController* pController = GetCharController();
        hkVector4 kVelocity = pController->GethkLinearVelocity();
        float fX;
        _mm_store_ss(&fX, kVelocity.getQuad());
        if (fX == -NI_INFINITY)
        {
            if (Get3D())
            {
                float fSpeed = this->fSpeed;
                psCollisionData->Velocity = Get3D()->GetWorldRotate() * (NiPoint3::UNIT_Y * fSpeed);
            }
        }
        else
        {
            HK2NI(&psCollisionData->Velocity, &kVelocity);
        }
    }
    eState = ArrowProjectile::STATE_COLLISION;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00609D50 XB1.2.1 0x8239D3B8 PC1.2 0x00609B80 PC1.1 0x005F9CC0 PC1.0 0x005F9D90 XB1.0 ?.
void ArrowProjectile::PlayArrowCollisionSound(float afVelocity, NiPoint3 aContactPoint, bhkRigidBody* pTargetBody, MATERIAL_TYPE aeTargetMaterial)
{
    NiAVObject* pav = Get3D();
    if (pav && psCollisionData && psCollisionData->eCollisionType == STATE_STICK_REF)
    {
        bhkCollisionObject* pcol = FindFirstCollisionObject(pav);
        if (pcol)
        {
            bhkWorldObject* pBody = ((bhkNiCollisionObject*)pcol)->GetWorldObject();
            if (pBody)
            {
                ImpactMixer::COLLISION_SOUND fakeCollisionData;
                fakeCollisionData.fFriction = 0.5f;
                bhkRigidBody* parrowRB = (bhkRigidBody*)pBody;
                fakeCollisionData.pBody1 = parrowRB;
                fakeCollisionData.pBody2 = pTargetBody;
                fakeCollisionData.cMaterialType1 = GetWorldObjectShape(pBody)->QMaterial();
                fakeCollisionData.cMaterialType2 = aeTargetMaterial;
                fakeCollisionData.Location = aContactPoint;
                fakeCollisionData.fVelocity = afVelocity;
                fakeCollisionData.iID = (UInt32)(uintptr_t)pTargetBody + (UInt32)(uintptr_t)this;
                ImpactMixer::PlayCollisionSound(fakeCollisionData);
            }
        }
    }
}

bhkCollisionObject* FindFirstCollisionObject(NiAVObject* object);
extern SettingT<GameSettingCollection> fDeathForceDamageMax;
extern SettingT<GameSettingCollection> iArrowInventoryChance;

// Sticks the arrow into an actor it hit: records the hit, lets the shooter react, pushes a freshly killed
// target's ragdoll, finds the body part (or the shield when blocked) to embed in, and may drop an arrow into
// the target's inventory.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060A640 XB1.2.1 0x82397EC8 PC1.2 0x0060A470 PC1.1 0x005FA510 PC1.0 0x005FA5E0 XB1.0 ?.
void ArrowProjectile::CollideActor(const NiPoint3& aContactPoint, const NiPoint3& aContactNormal, Actor* apCollidee)
{
    psCollisionData = new ArrowProjectile::CollisionInfo;
    psCollisionData->eCollisionType = STATE_STICK_ACTOR;
    psCollisionData->pClosestObject = 0;
    psCollisionData->pCollidee = 0;
    psCollisionData->Normal = aContactNormal;
    psCollisionData->Point = aContactPoint;
    psCollisionData->Rotation = NiMatrix3::IDENTITY;
    psCollisionData->Velocity = NiPoint3::ZERO;
    if (GetCharController())
    {
        bhkCharacterController* pController = GetCharController();
        hkVector4 kVelocity = pController->GethkLinearVelocity();
        float fX = kVelocity.getSimdAt(0);
        if (fX == -NI_INFINITY)
        {
            if (Get3D())
            {
                psCollisionData->Velocity = Get3D()->GetWorldRotate() * (NiPoint3::UNIT_Y * (this->fSpeed));
            }
        }
        else
        {
            HK2NI(&psCollisionData->Velocity, &kVelocity);
        }
    }
    eState = ArrowProjectile::STATE_COLLISION;
    if (!apCollidee)
        return;
    NiAVObject*p3d = (NiNode*)Get3D();
    if (pShooter && pShooter->GetCombatController())
        this->pShooter->GetCombatController()->ProjectileHitObstruction(apCollidee->GetLocationOnReference(), true);
    psCollisionData->pCollidee = apCollidee;
    Script::SetActionFlag(GetObjectReference(), psCollisionData->pCollidee->GetExtra(), 0x100);
    if (pShooter)
    {
        if (pShooter != pPlayer && !pShooter->IsInCombat(true))
            pShooter->NonCombatHit(false, this, apCollidee);
        else
        {
            bool bdead = apCollidee->IsDead(false);
            pShooter->AttackHandling(false, this, apCollidee);
            NiNode* pNode;
            if (!bdead && apCollidee->IsDead(false) && (!apCollidee->IsCreature() || apCollidee->HasRagDoll())
                && (pNode = (NiNode*)(NiAVObject*)apCollidee->m_spData3D) != 0)
            {
                float fmagnitude = CombatFormulas::GetDeathForce(*fDeathForceDamageMax.GetFloatPtr());
                bhkForceController::RemoveForce(pNode);
                bhkWorld::SetMotion(pNode, hkMotion::MOTION_DYNAMIC, true, false);
                pNode->Update(0.0f, false);
                NiPoint3 moveBack = p3d->GetWorldRotate() * NiPoint3::UNIT_Y;
                moveBack.Unitize();
                moveBack = moveBack * -1024.0f;
                NiPoint3 location = GetLocationOnReference() + moveBack;
                hkVector4 loc;
                NI2HK(&loc, &location);
                TESHavokUtilities::AddExplosionImpulse(pNode, loc, fmagnitude);
            }
        }
    }
    NiNode* proot = apCollidee == pPlayer ? (NiNode*)pPlayer->Get3D(false) : (NiNode*)(NiAVObject*)apCollidee->m_spData3D;
    bhkRigidBody* pbody = 0;
    float fpickLength = 512.0f;
    NiMatrix3 kHeading;
    kHeading.MakeZRotation(GetHeading());
    NiMatrix3 kPitch;
    kPitch.MakeXRotation(GetAngleX());
    NiMatrix3 rotation = kHeading * kPitch;
    NiPoint3 dir;
    dir.x = rotation.GetEntry(0, 1);
    dir.y = rotation.GetEntry(1, 1);
    dir.z = rotation.GetEntry(2, 1);
    NiPoint3::UnitizeVector(dir);
    NiPoint3 kRay = dir * fpickLength;
    NiPoint3 kHalf = kRay * 0.5f;
    NiPoint3 kStart = GetLocationOnReference() - kHalf;
    bool bsuccess = false;
    NiAVObject* ptargetObject = PickSceneGraph(apCollidee->Get3D(), kStart, dir, fpickLength, !apCollidee->IsDead(true));
    if (ptargetObject)
    {
        fpickLength = fpickLength + 18.0f;
        NiPoint3 kOffset = dir * fpickLength;
        NiTransform invertTrans;
        ptargetObject->GetWorldTransform().Invert(invertTrans);
        NiPoint3 kPoint = kStart + kOffset;
        psCollisionData->Point = invertTrans * kPoint;
        NiMatrix3 invertRot;
        ptargetObject->GetWorldTransform().m_Rotate.Inverse(invertRot);
        psCollisionData->Rotation = invertRot * p3d->GetWorldTransform().m_Rotate;
        psCollisionData->pClosestObject = ptargetObject;
        bhkCollisionObject* pcol = FindFirstCollisionObject(ptargetObject);
        if (pcol)
            pbody = (bhkRigidBody*)pcol->GetWorldObject();
        bsuccess = true;
    }
    bool btryHandleBlock = false;
    if (apCollidee->GetBlocked() && apCollidee->GetCurrentAIProcess() && apCollidee->GetCurrentAIProcess()->GetCurrentShield(true)
        && CombatController::IsTargetWithinStrikeAngle(apCollidee, this, 0))
    {
        NiPoint3 kActorPos = apCollidee->GetData()->Location;
        double dHitZ = aContactPoint.z;
        float fMid = apCollidee->GetHeight() * 0.5f + kActorPos.z;
        btryHandleBlock = fMid <= dHitZ;
    }
    if (!bsuccess || btryHandleBlock)
    {
        hkSphere hitSphere;
        NiPoint3 kScaled = aContactPoint * 0.1428767293691635f;
        hitSphere.getPositionAndRadius()(0) = kScaled.x;
        hitSphere.getPositionAndRadius()(1) = kScaled.y;
        hitSphere.getPositionAndRadius()(2) = kScaled.z;
        hitSphere.getPositionAndRadius()(3) = 200.0f;
        bhkWorldObject* ptmpBody = btryHandleBlock ? bhkUtilFunctions::FindBipedPart(proot, 7)
            : bhkUtilFunctions::GetClosestBody(proot, hitSphere, !apCollidee->IsDead(true));
        bhkCollisionObject* pObject;
        if (ptmpBody && (pObject = bhkCollisionObject::Getbhk((hkRigidBody*)ptmpBody->GethkObject())) != 0)
        {
            NiAVObject* parrow3D = pObject->GetSceneGraphObject();
            NiPoint3 kOffset = dir * 18.0f;
            NiTransform invertTrans;
            parrow3D->GetWorldTransform().Invert(invertTrans);
            psCollisionData->Point = invertTrans * (parrow3D->GetWorldTransform().m_Translate + kOffset);
            NiMatrix3 invertRot;
            parrow3D->GetWorldTransform().m_Rotate.Inverse(invertRot);
            psCollisionData->Rotation = invertRot * p3d->GetWorldTransform().m_Rotate;
            psCollisionData->pClosestObject = parrow3D;
        }
        if (!psCollisionData->pClosestObject)
        {
            Simulate(apCollidee);
            return;
        }
    }
    if (pbody)
        ApplyCollisionForce(aContactPoint, p3d->GetWorldTransform().m_Rotate * NiPoint3::UNIT_Y, pbody);
    if (psCollisionData->pClosestObject)
    {
        bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(psCollisionData->pClosestObject);
        bhkWorldObject* pWorldObject;
        if (pcol && (pWorldObject = pcol->GetWorldObject()) != 0)
        {
            hkWorldObject* pHavok = (hkWorldObject*)((bhkRefObject*)pWorldObject)->GethkObject();
            const hkCollidable* pCollidable = pHavok ? pHavok->getCollidable() : 0;
            bhkShape* pshape = (pCollidable && pCollidable->getShape()) ? (bhkShape*)const_cast<hkShape*>(pCollidable->getShape())->getUserData() : 0;
            if (pshape)
            {
                switch (pshape->QMaterial())
                {
                case MT_STONE:
                case MT_GLASS:
                case MT_METAL:
                case MT_HEAVYSTONE:
                case MT_HEAVYMETAL:
                case MT_CHAIN:
                case MT_STONESTAIRS:
                case MT_GLASSSTAIRS:
                case MT_METALSTAIRS:
                case MT_HEAVYSTONESTAIRS:
                case MT_HEAVYMETALSTAIRS:
                case MT_CHAINSTAIRS:
                case MT_ELEVATOR:
                    Bounce(aContactPoint, aContactNormal);
                    return;
                }
            }
        }
    }
    if (apCollidee->IsCreature() && !apCollidee->HasRagDoll())
    {
        Simulate(apCollidee);
        eState = ArrowProjectile::STATE_DELETING;
        return;
    }
    if (!pEnchantment && Random() % 100 < iArrowInventoryChance.uValue.i)
    {
        apCollidee->AddObjecttoContainer(GetObjectReference(), 0, 1);
        bAddedToInventory = 1;
    }
}

// Sticks the arrow into a non-actor reference it hit: records the hit, finds the hit body (or the reference's
// own collision), raycasts its shape for the material, sprays the material's impact effect, releases the arrow's
// enchantments and poison on the target, then either bounces off or embeds the arrow in the body.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060B120 XB1.2.1 0x82398B70 PC1.2 0x0060AF50 PC1.1 0x005FAE70 PC1.0 0x005FAF40 XB1.0 ?.
void ArrowProjectile::CollideReference(const NiPoint3& aContactPoint, const NiPoint3& aContactNormal, TESObjectREFR* apCollidee, bhkRigidBody* apTargetBody)
{
    psCollisionData = new ArrowProjectile::CollisionInfo;
    psCollisionData->eCollisionType = STATE_STICK_REF;
    psCollisionData->pClosestObject = 0;
    psCollisionData->pCollidee = 0;
    psCollisionData->Normal = aContactNormal;
    psCollisionData->Point = aContactPoint;
    psCollisionData->Rotation = NiMatrix3::IDENTITY;
    psCollisionData->Velocity = NiPoint3::ZERO;
    if (GetCharController())
    {
        bhkCharacterController* pController = GetCharController();
        hkVector4 kVelocity = pController->GethkLinearVelocity();
        float fmove = kVelocity.getSimdAt(0);
        if (fmove == -NI_INFINITY)
        {
            if (Get3D())
            {
                psCollisionData->Velocity = Get3D()->GetWorldRotate() * (NiPoint3::UNIT_Y * (this->fSpeed));
            }
        }
        else
        {
            HK2NI(&psCollisionData->Velocity, &kVelocity);
        }
    }
    eState = ArrowProjectile::STATE_COLLISION;
    bhkRigidBody* ptargetRB = 0;
    NiNode* p3D = (NiNode*)Get3D();
    if (!apCollidee || !p3D)
        return;
    if (pShooter && pShooter->GetCombatController())
        this->pShooter->GetCombatController()->ProjectileHitObstruction(apCollidee->GetLocationOnReference(), false);
    psCollisionData->pCollidee = apCollidee;
    Script::SetActionFlag(GetObjectReference(), psCollisionData->pCollidee->GetExtra(), 0x100);
    bhkCollisionObject* pcol;
    NiAVObject* pav;
    if (apTargetBody && (pcol = bhkCollisionObject::Getbhk(**apTargetBody)) != 0
        && (pav = pcol->GetSceneGraphObject()) != 0)
    {
        psCollisionData->pClosestObject = pav;
        ptargetRB = apTargetBody;
    }
    if (!psCollisionData->pClosestObject)
    {
        psCollisionData->pClosestObject = apCollidee->m_spData3D;
        bhkCollisionObject* pCollision = FindFirstCollisionObject(psCollisionData->pClosestObject);
        if (pCollision)
            ptargetRB = (bhkRigidBody*)pCollision->GetWorldObject();
        else
        {
            delete psCollisionData;
            psCollisionData = 0;
            eState = ArrowProjectile::STATE_FLYING;
            return;
        }
    }
    bhkShape* ptargetShape = ptargetRB->GetShape();
    hkTransform transTargetRB = (**ptargetRB)->getTransform();
    hkTransform transArrow;
    NI2HK(&transArrow, &p3D->GetWorldTransform());
    hkTransform arrowInTargetLocal;
    arrowInTargetLocal.setMulInverseMul(transTargetRB, transArrow);
    hkShapeRayCastOutput output;
    output.m_hitFraction = 1.0f;
    hkVector4 end;
    {
        hkVector4 start;
        start.set(0.0f, -18.288221f, 0.0f, 0.0f);
        end.set(0.0f, 73.152885f, 0.0f, 0.0f);
        hkShapeRayCastInput input;
        output.m_shapeKey = 0xFFFFFFFF;
        input.m_from.setTransformedPos(arrowInTargetLocal, start);
        input.m_to.setTransformedPos(arrowInTargetLocal, end);
        ptargetShape->CastRay(input, output);
    }
    if (!(output.m_hitFraction < 1.0f))
    {
        delete psCollisionData;
        psCollisionData = 0;
        eState = ArrowProjectile::STATE_FLYING;
        return;
    }
    MATERIAL_TYPE emat = ptargetShape->QMaterial();
    if (output.m_shapeKey != 0xFFFFFFFF)
    {
        bhkShapeCollection* pshapeCollection = ptargetShape->FindShapeCollection();
        if (pshapeCollection)
            emat = pshapeCollection->QSubMaterial(output.m_shapeKey);
        else
            Warning("The arrow raycast has returned a sub-shape key, but the shape was unable to find a shape collection");
    }
    PlayArrowCollisionSound(psCollisionData->Velocity.Length(), aContactPoint, ptargetRB, emat);
    NiPoint3 orientation = -DeltaS;
    orientation.Unitize();
    orientation += aContactNormal;
    orientation.Unitize();
    const char* pfilename = TESHavokUtilities::GetParticleFilenameForMaterial(emat);
    if (pfilename)
    {
        SInt32 quad = GetParentCell()->GetQuadForRef(this);
        NiNode* pparentnode = (NiNode*)GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
        g_processManager.AddTempEffect(new BSTempEffectParticle(GetParentCell(), 5.0f, pparentnode, pfilename,
            orientation, aContactPoint, 1.0f, false));
    }
    if (pShooter)
    {
        MagicItem* poldMagic = pShooter->GetCurrentSpell();
        MagicTarget* poldTarget = pShooter->GetDesiredTarget();
        if (pEnchantment)
        {
            pShooter->SetCurrentSpell(this->pEnchantment);
            pShooter->SetDesiredTarget(apCollidee->GetMagicTarget());
            pShooter->ReleaseCast(GetObjectReference());
        }
        if (pPoison)
        {
            pShooter->SetCurrentSpell(this->pPoison);
            pShooter->SetDesiredTarget(apCollidee->GetMagicTarget());
            pShooter->ReleaseCast(GetObjectReference());
        }
        if (pBowEnchantment)
        {
            pShooter->SetCurrentSpell(this->pBowEnchantment);
            pShooter->SetDesiredTarget(apCollidee->GetMagicTarget());
            pShooter->ReleaseCast(GetObjectReference());
        }
        pShooter->SetCurrentSpell(poldMagic);
        pShooter->SetDesiredTarget(poldTarget);
    }
    TESObjectCELL* pcell = apCollidee->GetParentCell();
    bhkWorld* pw;
    TESTrapListener* pl = (pcell && (pw = pcell->GetBHKWorld()) != 0)
        ? static_cast<TESTrapListener*>(pw->pTrapListener) : 0;
    if (pl && pl->IsCurrentTrigger(apCollidee) && apCollidee->GetExtra())
        Script::SetActionFlag(apCollidee, apCollidee->GetExtra(), 0x10000000);
    if (pEnchantment)
        eState = ArrowProjectile::STATE_DELETING;
    ApplyCollisionForce(aContactPoint, p3D->GetWorldTransform().m_Rotate * NiPoint3::UNIT_Y, ptargetRB);
    switch (emat)
    {
    case MT_STONE:
    case MT_GLASS:
    case MT_METAL:
    case MT_HEAVYSTONE:
    case MT_HEAVYMETAL:
    case MT_CHAIN:
    case MT_STONESTAIRS:
    case MT_GLASSSTAIRS:
    case MT_METALSTAIRS:
    case MT_HEAVYSTONESTAIRS:
    case MT_HEAVYMETALSTAIRS:
    case MT_CHAINSTAIRS:
    case MT_ELEVATOR:
        Bounce(aContactPoint, aContactNormal);
        return;
    }
    COL_LAYER uiLayer = ((bhkWorldObject*)ptargetRB)->GetCollisionFilter().GetLayer();
    if (!uiLayer || (uiLayer > 3 && uiLayer <= 6))
    {
        Bounce(aContactPoint, aContactNormal);
        return;
    }
    NiPoint3 kPoint;
    kPoint.x = 0.0f;
    kPoint.y = output.m_hitFraction * 640.0f - 128.0f;
    kPoint.z = 0.0f;
    kPoint.y = kPoint.y + 12.0f;
    NiPoint3 newPosTemp;
    newPosTemp = p3D->GetWorldTransform() * kPoint;
    SetLocationOnReference(newPosTemp);
    p3D->SetTranslate(newPosTemp);
    p3D->Update(0.0f, false);
    hkTransform fixPoint;
    NI2HK(&fixPoint, &p3D->GetWorldTransform());
    hkTransform transArrowToTargetRB;
    transArrowToTargetRB.setMulInverseMul(transTargetRB, fixPoint);
    HK2NI(&psCollisionData->Point, &transArrowToTargetRB.getTranslation());
    HK2NI(&psCollisionData->Rotation, &transArrowToTargetRB);
}

// Frees a block from an aligned allocation: the byte before the pointer is the alignment offset.
// Name src: inferred.
// FUNCTION PC1.2.1 0x006078C0 XB1.2.1 ? PC1.2 0x004CA300 PC1.1 0x00718F90 PC1.0 0x0076C340 XB1.0 ?.
void AlignedDelete(void* apBlock)
{
    if (apBlock)
        g_formHeap.FreeIfNotNull((UInt8*)apBlock - ((UInt8*)apBlock)[-1]);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00607840 XB1.2.1 0x8239DB40 PC1.2 0x00607690 PC1.1 0x005F7650 PC1.0 0x005F7740 XB1.0 ?.
bool bhkWorldObject::IsAddedToWorld()
{
    return (this && phkObject) ? hkBool(static_cast<hkWorldObject*>(phkObject)->getWorld() != 0) : hkBool(false);
}

// Places the arrow at its stuck position and moves the body it hit into the shared arrow collision group (first
// clearing the filter's layer bits and setting layer 15).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006094C0 XB1.2.1 0x8239AA20 PC1.2 0x006092F0 PC1.1 0x005F8DA0 PC1.0 0x005F8E70 XB1.0 ?.
bool ArrowProjectile::ProcessCollisionTerrain(bhkRigidBody* apArrowRB)
{
    DetachCharController();
    Get3D()->SetTranslate(*(NiPoint3*)&psCollisionData->Point);
    SetLocationOnReference(psCollisionData->Point);
    hkCollidable* pCollidable = apArrowRB->GetCollidable();
    UInt32 uiFilter = (pCollidable ? pCollidable->getCollisionFilterInfo() : 0) & 0xFFFFBFCF | 0xF;
    apArrowRB->SetCollisionFilter(CFilter(uiFilter));
    apArrowRB->UpdateCFilter();
    apArrowRB->SetCollisionFilter(CFilter((GetArrowGroup() << 16) | 0xF));
    apArrowRB->UpdateCFilter();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004B9F60 XB1.2.1 ? PC1.2 0x00607240 PC1.1 F0x004A20E0 PC1.0 F0x004A2220 XB1.0 ?.
float ArrowProjectile::GetArrowDamage()
{
    return fDamage;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<class MobileObject*>* ProcessLists::GetProjectilePostProcessList()
{
    return &ProjectilePostProcessList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkNiCollisionObject::SetNotify(bool abNotify)
{
    SetBit(abNotify, NOTIFY_POS);
}
