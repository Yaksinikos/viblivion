// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/ProcessLists.cpp).
#include "Oblivion/AI/BSDoorHavokController.h"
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
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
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
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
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
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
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
#include "TESShared/BSTaskManager.h"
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
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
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
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectDecal.h"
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
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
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

// GLOBAL PC1.2.1 0x00B36A50 XB1.2.1 0x82A71A1C PC1.2 0x00B36A50 PC1.1 0x00AF5F54 PC1.0 0x00ADCCB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeAlarmRecDistance;

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FE590 XB1.2.1 ? PC1.2 0x009FE2B0 PC1.1 0x009D18F0 PC1.0 0x009C15C0 XB1.0 ?.
// DEST PC1.2.1 0x00A25D70 XB1.2.1 ? PC1.2 0x00A25A90 PC1.1 0x009FA040 PC1.0 0x009E89C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15370 XB1.2.1 ? PC1.2 0x00B15370 PC1.1 0x00AFE4E4 PC1.0 0x00AE4D0C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bRunMiddleLowLevelProcess("bRunMiddleLowLevelProcess:General", true);

extern SettingT<GameSettingCollection> fHostileActorExteriorDistance;

// Current game time.
// GLOBAL PC1.2.1 0x00B3BCF0 XB1.2.1 0x82AF1658 PC1.2 0x00B3BCF0 PC1.1 0x00AFE400 PC1.0 0x00AE4C28 XB1.0 ?. Name src: OR PDB
float fSystemTimeClock;
#ifdef VIBLIVION
static double dSystemTimeClock = 0.0;
static float fLastSystemTimeClock = 0.0f;
static bool bHasSystemTimeClock = false;
#endif

// Step of the process lists update, for crash reports.
// GLOBAL PC1.2.1 0x00B3BCF4 XB1.2.1 ? PC1.2 0x00B3BCF4 PC1.1 0x00AFE404 PC1.0 0x00AE4C2C XB1.0 ?. Name src: OR PDB
SInt32 iAiStage;


// Updates the middle low actors and moves the ones that left the level out of the list.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00673C10 XB1.2.1 0x82425AF0 PC1.2 0x006736D0 PC1.1 0x0065E0C0 PC1.0 0x0065E310 XB1.0 ?.
void ProcessLists::UpdateLowList(float afDelta, bool abSleeping)
{
    ReferenceProcessList* pLowList = GetReferenceProcessList(PROCESS_TYPE_LOW);
    BSSimpleList<MobileObject*>* pNode = pLowList->GetHead();
    Actor* pActor = (Actor*)pNode->m_item;
    BSSimpleList<Actor*>* pRemove = new BSSimpleList<Actor*>;
    if (pActor)
    {
        bool bContinue = true;
        do
        {
            if (pNode->IsEmpty())
                break;
            pActor = (Actor*)pNode->m_item;
            pNode = pNode->m_pkNext;
#ifdef VIBLIVION
            // look-ahead: the node and actor two on, the next actor's process
            if (pNode)
            {
                if (BSSimpleList<MobileObject*>* p2 = pNode->m_pkNext)
                {
                    VIBLIVION_PREFETCH(p2->m_pkNext);
                    VIBLIVION_PREFETCH(p2->m_item);
                }
                if (pNode->m_item)
                {
                    VIBLIVION_PREFETCH(pNode->m_item->GetCurrentAIProcess());
                    // GetRunsInLow reads the base form's flags: a miss per actor otherwise
                    if (TESForm* pBase = pNode->m_item->GetObjectReference())
                        VIBLIVION_PREFETCH(static_cast<TESActorBaseData*>((TESActorBase*)pBase));
                }
            }
#endif
            if (!pActor)
                continue;
            UInt32 uiFlags = pActor->GetFormFlags();
            bool bFlag21 = (uiFlags >> 21) & 1;
            if (bFlag21)
                continue;
            bool bFlag11 = (uiFlags >> 11) & 1;
            bool bFlag5 = (uiFlags >> 5) & 1;
            if (bFlag11 || bFlag5 || pActor->GetCurrentProccesType() != PROCESS_TYPE_LOW)
                pRemove->AddHead(pActor);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1 skip low actors in combat only by the runs-in-low flag.
            else if (!pActor->GetRunsInLow())
#else
            else if (!pActor->GetRunsInLow() && !(pActor->IsActor() && pActor->IsInCombat(true)))
#endif
                pActor->GetCurrentAIProcess()->ComputeLastTimeProcessed();
            else
            {
                float flastprocesstime = pActor->GetLastTimeProcessed();
                float fhour = appCalendar.GetHour();
                if (flastprocesstime == -1.0f)
                    pActor->InitLastTimeProcessed();
                else if (fhour - flastprocesstime >= 1.0f || flastprocesstime > fhour || afDelta != 0.0f)
                {
                    pActor->Process(afDelta);
                    if (Script::GetProcessScripts())
                        pActor->RunScript();
                    if (pActor->IsActor() && pActor->GetLifeState() == ACTOR_LIFE_STATE_DYING)
                    {
                        pLowList->RemoveReference(pActor, 0);
                        pLowList->AddReference(pActor, true, false, 0);
                        pNode = 0;
                        bContinue = false;
                    }
                    if (pActor->GetCurrentProccesType() != PROCESS_TYPE_LOW)
                        pNode = 0;
                }
            }
            if (bContinue)
            {
                if (pLowList->GetHead() && (pLowList->GetHead()->IsEmpty() || pLowList->GetHead()->m_item != pActor || pLowList->GetHead()->m_pkNext != pNode))
                    pNode = pLowList->GetHead();
                else
                    bContinue = false;
            }
        } while (pNode);
        pLowList->GetHead();
        BSSimpleList<Actor*>* pIter = pRemove;
        while (pIter && pIter->GetItem())
        {
            pLowList->RemoveReference(pIter->m_item, 0);
            pIter = pIter->m_pkNext;
        }
        pRemove->RemoveAll();
        delete pRemove;
    }
}

// Updates the middle low actors and moves the ones that left the level out of the list.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00673E90 XB1.2.1 0x82425E80 PC1.2 0x00673950 PC1.1 0x0065E320 PC1.0 0x0065E570 XB1.0 ?.
void ProcessLists::UpdateMiddleLowList(float afDelta, bool abSleeping)
{
    ReferenceProcessList* pList = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW);
    BSSimpleList<MobileObject*>* plowListOfMobileObjects = pList->GetHead();
    Actor* pActor = (Actor*)plowListOfMobileObjects->m_item;
    BSSimpleList<Actor*>* TempList = new BSSimpleList<Actor*>;
    if (!pActor)
    {
        delete TempList;
        return;
    }
    iAiStage = 0x83;
    bool bContinue = true;
    do
    {
        if (plowListOfMobileObjects->IsEmpty())
            break;
        pActor = (Actor*)plowListOfMobileObjects->m_item;
        Actor* pact = 0;
        plowListOfMobileObjects = plowListOfMobileObjects->m_pkNext;
        if (!pActor)
            continue;
        UInt32 uiFlags = pActor->GetFormFlags();
        bool bFlag21 = (uiFlags >> 21) & 1;
        if (bFlag21)
            continue;
        if (pActor->IsActor())
            pact = pActor;
        uiFlags = pActor->GetFormFlags();
        bool bFlag11 = (uiFlags >> 11) & 1;
        bool bFlag5 = (uiFlags >> 5) & 1;
        if (bFlag11 || bFlag5 || pActor->GetCurrentProccesType() != PROCESS_TYPE_MIDDLE_LOW)
        {
            iAiStage = 0x84;
            TempList->AddHead(pActor);
        }
        else if (!pActor->GetRunsInLow() && pact && !pact->IsInCombat(true))
        {
            iAiStage = 0x85;
            pActor->GetCurrentAIProcess()->ComputeLastTimeProcessed();
        }
        else
        {
            iAiStage = 0x86;
            float flastprocesstime = pActor->GetLastTimeProcessed();
            float fhour = appCalendar.GetHour();
            if (flastprocesstime == -1.0f)
                pActor->InitLastTimeProcessed();
            else
            {
                if (fhour - flastprocesstime >= 0.3f || flastprocesstime > fhour || afDelta != 0.0f)
                {
                    iAiStage = 0x87;
                    float fFadeCombatTimer = pActor->GetCurrentAIProcess()->GetCombatDelayFadeTimer();
                    if (fFadeCombatTimer > 0.0f)
                    {
                        pActor->GetCurrentAIProcess()->SetCombatDelayFadeTimer(fFadeCombatTimer - appTimer.GetSeconds());
                    }
                    else
                    {
                        pActor->Process(afDelta);
                        iAiStage = 0x88;
                        if (Script::GetProcessScripts())
                            pActor->RunScript();
                        iAiStage = 0x89;
                        if (pActor->IsActor() && pActor->GetLifeState() == ACTOR_LIFE_STATE_DYING)
                        {
                            iAiStage = 0x8A;
                            pList->RemoveReference(pActor, 0);
                            pList->AddReference(pActor, true, false, 0);
                            plowListOfMobileObjects = 0;
                            bContinue = false;
                        }
                        if (pActor->GetCurrentProccesType() != PROCESS_TYPE_MIDDLE_LOW)
                            plowListOfMobileObjects = 0;
                    }
                }
                iAiStage = 0x1F9;
            }
        }
        if (bContinue)
        {
            if (pList->GetHead() && (pList->GetHead()->IsEmpty() || pList->GetHead()->m_item != pActor || pList->GetHead()->m_pkNext != plowListOfMobileObjects))
                plowListOfMobileObjects = pList->GetHead();
            else
                bContinue = false;
        }
    } while (plowListOfMobileObjects);
    ReferenceProcessList* pLowList = GetReferenceProcessList(PROCESS_TYPE_LOW);
    pLowList->GetHead();
    BSSimpleList<Actor*>* plisttemp = TempList;
    while (plisttemp && plisttemp->GetItem())
    {
        pLowList->RemoveReference(plisttemp->m_item, 0);
        plisttemp = plisttemp->m_pkNext;
    }
    TempList->RemoveAll();
    delete TempList;
}

// Updates the middle high actors and moves the ones that left the level out of the list.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00674200 XB1.2.1 0x824262C8 PC1.2 0x00673CC0 PC1.1 0x0065E670 PC1.0 0x0065E8C0 XB1.0 ?.
void ProcessLists::UpdateMiddleHighList(float afDelta, bool abSleeping)
{
    ReferenceProcessList* pList = &MiddleHighReferenceProcessList;
    BSSimpleList<MobileObject*>* pNode = pList->GetHead();
    bool bContinue = true;
    if (pNode->GetItem())
    {
        BSSimpleList<Actor*>* pRemove = new BSSimpleList<Actor*>;
        Actor* pActor;
        do
        {
            if (pNode->IsEmpty())
                break;
            Actor* pact = (Actor*)pNode->m_item;
            pActor = pact;
            pNode = pNode->m_pkNext;
            if (!pActor)
                continue;
            UInt32 uiFlags = pActor->GetFormFlags();
            bool bFlag21 = (uiFlags >> 21) & 1;
            if (bFlag21)
                continue;
            bool bFlag11 = (uiFlags >> 11) & 1;
            bool bFlag5 = (uiFlags >> 5) & 1;
            if (bFlag11 || bFlag5 || pActor->GetCurrentProccesType() != PROCESS_TYPE_MIDDLE_HIGH)
                pRemove->AddHead(pActor);
            else
            {
                float flastprocesstime = pActor->GetLastTimeProcessed();
                float fhour = appCalendar.GetHour();
                if (flastprocesstime == -1.0f)
                    pActor->InitLastTimeProcessed();
                else
                {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
                    Actor* pRealActor = 0;
                    if (pActor->IsActor())
                        pRealActor = pActor;
#endif
                    if (fhour - flastprocesstime >= 0.15f || flastprocesstime > fhour || afDelta != 0.0f)
                    {
                        float fFadeCombatTimer = pActor->GetCurrentAIProcess()->GetCombatDelayFadeTimer();
                        if (fFadeCombatTimer > 0.0f)
                            pActor->GetCurrentAIProcess()->SetCombatDelayFadeTimer(fFadeCombatTimer - appTimer.GetSeconds());
                        else
                        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: no Havok init, actor test after the script
                            pActor->Process(afDelta);
                            if (Script::GetProcessScripts())
                                pActor->RunScript();
                            if (pActor->IsActor() && pActor->GetLifeState() == ACTOR_LIFE_STATE_DYING)
#else
                            if (pRealActor && !pRealActor->GetCharController() && pRealActor->Get3D())
                                pRealActor->InitHavok();
                            pActor->Process(afDelta);
                            if (Script::GetProcessScripts())
                                pActor->RunScript();
                            if (pRealActor && pRealActor->GetLifeState() == ACTOR_LIFE_STATE_DYING)
#endif
                            {
                                pList->RemoveReference(pActor, 0);
                                pList->AddReference(pActor, true, false, 0);
                                pNode = 0;
                                bContinue = false;
                            }
                            if (pActor->GetCurrentProccesType() != PROCESS_TYPE_MIDDLE_HIGH)
                                pNode = 0;
                        }
                    }
                }
            }
            if (bContinue)
            {
                if (pList->GetHead() && (pList->GetHead()->IsEmpty() || pList->GetHead()->m_item != pActor || pList->GetHead()->m_pkNext != pNode))
                    pNode = pList->GetHead();
                else
                    bContinue = false;
            }
        } while (pNode);
        pList->GetHead();
        BSSimpleList<Actor*>* pIter = pRemove;
        while (pIter && pIter->GetItem())
        {
            Actor* pItem = pIter->m_item;
            pList->RemoveReference(pItem, 0);
            if (pItem->IsTransient())
                delete pItem;
                    pIter = pIter->m_pkNext;
        }
        pRemove->RemoveAll();
        delete pRemove;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00673B00 XB1.2.1 ? PC1.2 0x006735C0 PC1.1 0x0065DFA0 PC1.0 0x0065E1F0 XB1.0 ?.
float ProcessLists::GetSystemTimeClock()
{
    return fSystemTimeClock;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00673B10 XB1.2.1 0x82427348 PC1.2 0x006735D0 PC1.1 0x0065DFB0 PC1.0 0x0065E200 XB1.0 ?.
void ProcessLists::SetSystemTimeClock(float afvalue)
{
    fSystemTimeClock = afvalue;
    if (fSystemTimeClock > 100000.0f)
        fSystemTimeClock = 0.0f;
    if (_isnan(fSystemTimeClock) || !_finite(fSystemTimeClock))
        fSystemTimeClock = 0.0f;
#ifdef VIBLIVION
    dSystemTimeClock = (double)fSystemTimeClock;
    fLastSystemTimeClock = fSystemTimeClock;
    bHasSystemTimeClock = true;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00678510 XB1.2.1 0x824273C0 PC1.2 0x006780B0 PC1.1 0x00663420 PC1.0 0x00663590 XB1.0 ?.
void ProcessLists::UpdateProcessLists()
{
    iAiStage = 0x6E;
    if (pPathBuilder)
        pPathBuilder->UpdateBackgroundPathing();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    LipBackgroundManager.DeleteFinishedTasks();
#endif
    BSDoorHavokController::ReenableDoors();
    float fSecondspassed = appTimer.GetSeconds();
#ifdef VIBLIVION
    if (!bHasSystemTimeClock || fSystemTimeClock != fLastSystemTimeClock)
        dSystemTimeClock = (double)fSystemTimeClock;
    dSystemTimeClock += (double)fSecondspassed;
    if (dSystemTimeClock > 100000.0 || _isnan(dSystemTimeClock) || !_finite(dSystemTimeClock))
        dSystemTimeClock = 0.0;
    fSystemTimeClock = (float)dSystemTimeClock;
    fLastSystemTimeClock = fSystemTimeClock;
    bHasSystemTimeClock = true;
#else
    SetSystemTimeClock(fSystemTimeClock + fSecondspassed);
#endif
    SInt32 iFrameRate = (SInt32)(1.0f / fSecondspassed);
    float& fTimer = fSecondsPassedNoProcess;
    bool bRun = true;
    fTimer += fSecondspassed;
    if (iFrameRate < 50)
    {
        if (iFrameRate < 10)
        {
            if (fTimer < 1.0f)
            {
                fTimer += fSecondspassed;
                bRun = false;
            }
            else
                fTimer = 0.0f;
        }
        else
        {
            if (fTimer < 1.0f)
            {
                fTimer += (1.0f - fSecondspassed) * 0.5f;
                bRun = false;
            }
            else
                fTimer = 0.0f;
        }
    }
    iAiStage = 0x78;
    if (bRun)
    {
        if (bProcessLow && !Main::GetSceneIsComplex())
            UpdateLowList(0.0f, 0);
        iAiStage = 0x82;
        if (bProcessMLow && !Main::GetSceneIsComplex())
            ProcessLists::UpdateMiddleLowList(0.0f, 0);
        iAiStage = 0x8C;
        if (bProcessMHigh)
            ProcessLists::UpdateMiddleHighList(0.0f, 0);
    }
    iAiStage = 0xB4;
    if (bProcessHigh)
        UpdateHighList(0.0f, 0);
    iAiStage = 0xBE;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675CC0 XB1.2.1 ? PC1.2 0x00675780 PC1.1 0x006600F0 PC1.0 0x00660340 XB1.0 ?.
UInt16 ProcessLists::GetCrimeIndex(TESPackage::CRIME_TYPE aeType, Crime* apCrime)
{
    UInt16 iindex = 0;
    BSSimpleList<Crime*>* plist = GlobalCrimeListArray[aeType];
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        if (apCrime == plist->m_item)
            return iindex;
        plist = plist->m_pkNext;
        iindex++;
    }
    Warning("When trying to get a crime index, the crime was not found in the crime lists.");
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675D00 XB1.2.1 ? PC1.2 0x006757C0 PC1.1 0x00660130 PC1.0 0x00660380 XB1.0 ?.
Crime* ProcessLists::GetCrimeByIndex(TESPackage::CRIME_TYPE aeType, UInt16 aiCrimeIndex)
{
    UInt16 iindex = 0;
    BSSimpleList<Crime*>* plist = GlobalCrimeListArray[aeType];
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        if (iindex == aiCrimeIndex)
            return plist->m_item;
        plist = plist->m_pkNext;
        iindex++;
    }
    Warning("When trying to get a crime by its index, the index was larger than the size of the crime list.");
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006760D0 XB1.2.1 0x8242AD00 PC1.2 0x00675B90 PC1.1 0x00660AC0 PC1.0 0x00660D10 XB1.0 ?.
bool ProcessLists::IsActorDetected(Actor* apActor)
{
    bool abflag = false;
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
         plist && plist->GetItem() && !abflag; plist = plist->m_pkNext)
    {
        if (!plist->m_item->IsActor())
            continue;
        Actor* pactor = (Actor*)plist->m_item;
        if (pactor && pactor->IsNPC() && pactor->GetDetectionLevelValue(apActor) == DETECTION_SEEN)
        {
            if (!pactor->IsInCombat(true) || !pactor->GetCombatController()
                || pactor->GetCombatController()->GetTarget() != apActor
                || !pactor->GetCombatController()->IsTargetUndetectable())
                abflag = true;
        }
    }
    return abflag;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006768C0 XB1.2.1 0x8242B9D0 PC1.2 0x00676380 PC1.1 0x00661240 PC1.0 0x00661490 XB1.0 ?.
void ProcessLists::MoveFollowersOnToPlayer()
{
    BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    while (plist && plist->GetItem())
    {
        Actor* pactor = 0;
        if (plist->m_item->IsActor())
            pactor = (Actor*)plist->m_item;
        plist = plist->m_pkNext;
        if (pactor && !pactor->IsDead(false) && pPlayer->IsActorFollowingPlayer(pactor)
            && pPlayer->GetDistanceFromReference(pactor) > 350.0f)
            pactor->MoveActorAndFollowers(pPlayer);
    }
}

extern SettingT<GameSettingCollection> fHostileActorInteriorDistance;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00676D30 XB1.2.1 0x8242CC78 PC1.2 0x006767F0 PC1.1 0x00661670 PC1.0 0x006618C0 XB1.0 ?.
void ProcessLists::StopAllActorsInDialog()
{
    BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    while (plist && plist->GetItem())
    {
        Actor* pactor = 0;
        if (plist->m_item->IsActor())
            pactor = (Actor*)plist->m_item;
        plist = plist->m_pkNext;
        if (pactor && pactor->IsinDialogue() && pactor->GetCurrentTarget() != pPlayer)
            pactor->EndDialogue();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006773B0 XB1.2.1 0x8242DED8 PC1.2 0x00676E70 PC1.1 0x006620F0 PC1.0 0x00662340 XB1.0 ?.
bool ProcessLists::AreHostilActorsNear(bool abInterior)
{
    bool bflag = false;
    float fDistance = fHostileActorExteriorDistance.uValue.f;
    if (abInterior)
        fDistance = fHostileActorInteriorDistance.uValue.f;
    BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        if (bflag)
            break;
        if (plist->m_item->IsActor())
        {
            Actor* pactor = (Actor*)plist->m_item;
            if (pactor && pactor != pPlayer && !pactor->IsDead(false) && !pactor->GetDisabled())
            {
                if (pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetCommandingActor())
                    pactor = pactor->GetCurrentAIProcess()->GetCommandingActor();
                float fdist = pPlayer->GetDistanceFromReference(pactor, false);
                if (fdist <= fDistance)
                {
                    SInt32 aidisp = pactor->GetDisposition(pPlayer);
                    if (AiFormulas::WantsEngageCombat(aidisp, 0, pactor->GetActorValue(ActorValue::AGGRESSION), fdist, false,
                            pactor->IsCreature(), false, 100) > 0)
                        bflag = true;
                }
            }
        }
        plist = plist->m_pkNext;
    }
    return bflag;
}

// Engage-distance settings for a shot that hit or missed an actor.
// GLOBAL PC1.2.1 0x00B36948 XB1.2.1 ? PC1.2 0x00B36948 PC1.1 0x00AF5CA0 PC1.0 0x00ADCE90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection;
// GLOBAL PC1.2.1 0x00B36CA0 XB1.2.1 ? PC1.2 0x00B36CA0 PC1.1 0x00AF5B28 PC1.0 0x00ADCCF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSpellCastingDetectionMod;

namespace AiFormulas { SInt32 WantsEngageCombat(SInt32 disposition, SInt32 aiDispTowardTargetCombatant, SInt32 value, float distance, bool abTargetInCombat, bool abCreature, bool abIsACrime, SInt32 aiResponsibility); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00675090 XB1.2.1 0x82428528 PC1.2 0x00674B50 PC1.1 0x0065F520 PC1.0 0x0065F770 XB1.0 ?.
void ProcessLists::NullOutActorsPackage(TESPackage* apPackage)
{
    for (SInt32 i = 0; i < 4; i++)
    {
        BSSimpleList<MobileObject*>* plist;
        if (i == 0)
            plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
        else
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        while (plist)
        {
            if (plist->IsEmpty())
                break;
            Actor* pactor = 0;
            if (plist->m_item->IsActor())
                pactor = (Actor*)plist->m_item;
            BSSimpleList<Actor*>* ptemp = 0;
            while (pactor)
            {
                TESPackage* pPackageRunning = 0;
                if (pactor->GetCurrentAIProcess())
                    pPackageRunning = pactor->GetCurrentAIProcess()->GetPackageThatIsRunning();
                if (pactor->GetCurrentAIProcess() && pPackageRunning != pactor->GetCurrentAIProcess()->pCurrentPackage)
                {
                    MiddleHighProcess* pProcess = 0;
                    PROCESS_TYPE eLevel = pactor->GetCurrentAIProcess()->GetProcessLevel();
                    if (eLevel >= PROCESS_TYPE_HIGH && eLevel <= PROCESS_TYPE_MIDDLE_HIGH)
                        pProcess = (MiddleHighProcess*)pactor->GetCurrentAIProcess();
                    if (pPackageRunning == apPackage && pProcess)
                        pProcess->pRunOncePackage = 0;
                }
                if (pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->pCurrentPackage == apPackage)
                {
                    pactor->GetCurrentAIProcess()->pCurrentPackage = 0;
                    if (apPackage->IsInterruptPackage())
                        pactor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                    if (!pSaveLoadGame->GetLoading())
                        pactor->GetCurrentAIProcess()->CheckforNewPackage(pactor, 1);
                }
                if (pactor->GetExtra()->GetPackageExtra() == apPackage)
                    pactor->GetExtra()->SetPackageExtra(0, 0, 0, 0, 0);
                if (!ptemp || !ptemp->GetItem())
                    break;
                pactor = 0;
                if (ptemp->m_item->IsActor())
                    pactor = ptemp->m_item;
                ptemp = ptemp->m_pkNext;
            }
            plist = plist->m_pkNext;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00676940 XB1.2.1 0x8242BAD0 PC1.2 0x00676400 PC1.1 0x006612C0 PC1.0 0x00661510 XB1.0 ?.
void ProcessLists::MoveActorsToReference(TESObjectREFR* apMarker)
{
    if (!apMarker
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2)
        || pPlayer->bInSEWorld
#endif
        )
        return;
    for (SInt32 i = 0; i < 4; i++)
    {
        ReferenceProcessList* pList;
        if (i == 0)
            pList = GetReferenceProcessList(PROCESS_TYPE_HIGH);
        else if (i == 1)
            pList = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
        else if (i == 2)
            pList = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW);
        else
            pList = GetReferenceProcessList(PROCESS_TYPE_LOW);
        BSSimpleList<MobileObject*>* plist = pList->GetHead();
        while (plist && plist->GetItem())
        {
            Actor* pactor = 0;
            if (plist->m_item->IsActor())
                pactor = (Actor*)plist->m_item;
            plist = plist->m_pkNext;
            if (!pactor)
                continue;
            if (pactor->GetCurrentAIProcess())
            {
                TESPackage* ppack = pactor->GetCurrentAIProcess()->GetPackageThatIsRunning();
                if (ppack && ppack->GetPackType() == 0x16)
                    pactor->PlaceActorOnHorse(pactor->GetHorse());
            }
            if (!pactor->IsDead(false) && pPlayer->IsActorFollowingEscortingPlayer(pactor, 0))
            {
                pactor->EndInterruptPackage();
                pactor->MoveActorAndFollowers(apMarker);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00676B40 XB1.2.1 ? PC1.2 0x00676600 PC1.1 - PC1.0 - XB1.0 ?.
void ProcessLists::PrintLists(bool bdetection)
{
    char acBuffer[300];
    for (SInt32 i = 0; i < 4; i++)
    {
        ReferenceProcessList* pList;
        if (i == 0)
            pList = GetReferenceProcessList(PROCESS_TYPE_HIGH);
        else if (i == 1)
            pList = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
        else if (i == 2)
            pList = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW);
        else
            pList = GetReferenceProcessList(PROCESS_TYPE_LOW);
        BSSimpleList<MobileObject*>* pNode = pList->GetHead();
        while (pNode && pNode->m_item)
        {
            Actor* pActor = 0;
            if (pNode->m_item->IsActor())
                pActor = (Actor*)pNode->m_item;
            pNode = pNode->m_pkNext;
            if (!pActor)
                continue;
            if (bdetection)
            {
                if (pActor->GetCurrentAIProcess())
                {
                    TESPackage* pPackage = pActor->GetCurrentAIProcess()->pCurrentPackage;
                    bool bInCombat = pActor->IsInCombat(true);
                    if ((bInCombat && pActor->GetCombatController()
                        && pActor->GetCombatController()->IsActoraCombatTarget(pPlayer))
                        || (((bInCombat && pPackage && pPackage->GetPackType() == 0xD) || (!bInCombat && pActor->IsAlarmed()))
                        && (Actor*)pActor->GetCurrentAIProcess()->GetTarget() == pPlayer))
                    {
                        sprintf(acBuffer, "%s detects the player ", pActor->GetFullName());
                        Interface::PrintLine(acBuffer);
                        continue;
                    }
                }
                if (pActor->GetDetectionLevelValue(pPlayer) >= 3 && !pActor->IsDead(false)
                    && !pActor->GetDisabled() && !pActor->GetDelete())
                {
                    sprintf(acBuffer, "%s detects the player ", pActor->GetFullName());
                    Interface::PrintLine(acBuffer);
                }
            }
            else
                SendInitFlowMessage("%s %s% i", pActor->GetFormEditorID(), "is in List", i);
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00676A40 XB1.2.1 0x8242BC70 PC1.2 0x00676500 PC1.1 0x006613A0 PC1.0 0x006615F0 XB1.0 ?.
void ProcessLists::HandleInvalidPostionAfterFastTravel()
{
    for (SInt32 i = 0; i < 4; i++)
    {
        if (i != 0)
            continue;
        BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        while (plist && plist->GetItem())
        {
            Actor* pactor = 0;
            if (plist->m_item->IsActor())
                pactor = (Actor*)plist->m_item;
            plist = plist->m_pkNext;
            if (!pactor || pactor->GetHorse())
                continue;
            if (!(pactor->GetDistanceFromReference(pPlayer) < 65.0f))
                continue;
            TESObjectCELL* pcell = pactor->GetParentCell();
            if (!pcell)
                continue;
            NiPoint3 loc = pactor->GetaPointOnThePathGrid(pactor->GetLocationOnReference(), pcell, 0, 0, 0);
            pactor->SetPosition(loc);
        }
    }
}

// Makes high actors near a shot react to the shooter.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00677760 XB1.2.1 0x8242EEA8 PC1.2 0x00677220 PC1.1 0x00662870 PC1.0 0x00662AC0 XB1.0 ?.
void ProcessLists::GiveDetectionBoostFromMagicArrowHit(Actor* apActor, NiPoint3 aLocation, bool abPersonal, Actor* apTarget)
{
    Actor* pcombattarget = 0;
    bool bcombat = false;
    if (apActor->GetCombatController())
        bcombat = true;
    if (bcombat)
        pcombattarget = apActor->GetCombatController()->GetTarget();
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        if (!plist->m_item->IsActor())
            continue;
        Actor* pactor = (Actor*)plist->m_item;
        if (!pactor || pactor == apTarget || pactor == apActor || pactor->IsInCombat(true) || pactor->IsDead(false) || pactor->GetDisabled())
            continue;
        if (!(pactor->GetDistanceFromPoint(aLocation) <= fDistanceProjectileExplosionDetection.uValue.f))
            continue;
        bool ablineofsight = 0;
        SInt32 idetection = pactor->GetDetectionLevelAgainstActor(0, apActor, ablineofsight, 0, 0, 0);
        SInt32 idispcombat = 0;
        if (pcombattarget)
            idispcombat = pactor->GetDisposition(pcombattarget);
        SInt32 icurrentdetection = pactor->GetCurrentAIProcess()->GetDetectionActor(apActor);
        if (abPersonal)
            icurrentdetection = (SInt32)(icurrentdetection + fDistanceProjectileExplosionDetection.uValue.f);
        else
            icurrentdetection = (SInt32)(icurrentdetection + fSpellCastingDetectionMod.uValue.f);
        bool bcrime = false;
        if (pcombattarget)
        {
            BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pcombattarget);
            BSSimpleList<SpectatorEvent*>* ptemp = peventlist;
            if (peventlist)
            {
                for (; peventlist; peventlist = peventlist->m_pkNext)
                {
                    if (!peventlist->GetItem())
                        break;
                    SpectatorEventActor* pact = peventlist->m_item->IsActorInEvent(pcombattarget, 0);
                    if (pact && pact->bBadGuy)
                    {
                        bcrime = true;
                        break;
                    }
                }
                ptemp->RemoveAll();
            }
            delete ptemp;
        }
        SInt32 iCombatLevel = AiFormulas::WantsEngageCombat(pactor->GetDisposition(apActor), idispcombat, pactor->GetActorValue(ActorValue::AGGRESSION),
            pactor->GetDistanceFromReference(apActor), bcombat, pactor->IsCreature(), bcrime, pactor->GetActorValue(ActorValue::RESPONSIBILITY));
        if (icurrentdetection > 0 && iCombatLevel > 0 && idetection <= 0)
            pactor->GetCurrentAIProcess()->EnterCombat(pactor, apActor, 0, 0, 0, 1, 0, 0, 0, 0);
        else if (pactor->IsSleeping() && icurrentdetection > 0)
            pactor->InitiateGetUpPackage();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00677A00 XB1.2.1 0x8242F300 PC1.2 0x006774C0 PC1.1 0x00662AF0 PC1.0 0x00662D40 XB1.0 ?.
void ProcessLists::UnloadAllActorPermanentMagic()
{
    BSSimpleList<MobileObject*>* plist;
    for (plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        if (plist->m_item->IsActor() && plist->m_item)
        {
            Actor* pactor = (Actor*)plist->m_item;
            pactor->UnloadPermanentMagic();
        }
    }
    for (plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead(); plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        if (plist->m_item->IsActor() && plist->m_item)
        {
            Actor* pactor = (Actor*)plist->m_item;
            pactor->UnloadPermanentMagic();
        }
    }
    if (pPlayer)
        pPlayer->UnloadPermanentMagic();
}

// GLOBAL PC1.2.1 0x00B37D40 XB1.2.1 ? PC1.2 0x00B37D40 PC1.1 0x00AF70F4 PC1.0 0x00ADDD70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fRemoveExcessDeadTime;
// GLOBAL PC1.2.1 0x00B37D48 XB1.2.1 ? PC1.2 0x00B37D48 PC1.1 0x00AF6F90 PC1.0 0x00ADDE60 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iRemoveExcessDeadCount;
// GLOBAL PC1.2.1 0x00B37D50 XB1.2.1 ? PC1.2 0x00B37D50 PC1.1 0x00AF6C58 PC1.0 0x00ADDD58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount;
// GLOBAL PC1.2.1 0x00B37D58 XB1.2.1 ? PC1.2 0x00B37D58 PC1.1 0x00AF7124 PC1.0 0x00ADE258 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime;
// GLOBAL PC1.2.1 0x00B37D60 XB1.2.1 ? PC1.2 0x00B37D60 PC1.1 0x00AF6CD8 PC1.0 0x00ADDD10 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount;
// GLOBAL PC1.2.1 0x00B37D68 XB1.2.1 ? PC1.2 0x00B37D68 PC1.1 0x00AF6B50 PC1.0 0x00ADDCD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00677500 XB1.2.1 0x8242EB18 PC1.2 0x00676FC0 PC1.1 0x00662630 PC1.0 0x00662880 XB1.0 ?.
void ProcessLists::DisableExcessDeadActors(float afDeltaTime)
{
    float fTimer = fRemoveExcessDeadTimer - afDeltaTime;
    fRemoveExcessDeadTimer = fTimer;
    if (!(fTimer <= 0.0f))
        return;
    BSSimpleList<Actor*> deadActors;
    UInt32 ideadCount = 0;
    UInt32 iactorCount = 0;
    for (BSSimpleList<MobileObject*>* pmobileObjectsList = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); pmobileObjectsList; pmobileObjectsList = pmobileObjectsList->m_pkNext)
    {
        if (pmobileObjectsList->IsEmpty())
            break;
        Actor* pmob = (Actor*)pmobileObjectsList->m_item;
        if (!pmob || !pmob->IsActor())
            continue;
        iactorCount++;
        if (pmob->GetLifeState() != ACTOR_LIFE_STATE_DEAD)
            continue;
        BaseProcess* pprocess = pmob->GetCurrentAIProcess();
        if (!pprocess || pprocess->GetProcessLevel() || pprocess->GetFadeState())
            continue;
        if (pmob->GetQuestObject() || pmob->HasQuestObject() || pmob->TESObjectREFR::IsDead(false))
            continue;
        if (!(pprocess->GetGreetingTimer() < 0.0f))
            continue;
        if (pmob->GetEnableStateChildList() && !pmob->GetEnableStateChildList()->IsEmpty())
            continue;
        ideadCount++;
        deadActors.Append(pmob);
    }
    bool bAlt = Main::GetSceneIsComplex();
    if (iactorCount < 25)
        bAlt = false;
    float fNewTimer = bAlt ? fRemoveExcessDeadComplexTime.uValue.f : fRemoveExcessDeadTime.uValue.f;
    fRemoveExcessDeadTimer = fNewTimer;
    SInt32 iactorsDead = bAlt ? iRemoveExcessDeadComplexCount.uValue.u : iRemoveExcessDeadCount.uValue.u;
    SInt32 iactorsTotal = bAlt ? iRemoveExcessDeadComplexTotalActorCount.uValue.u : iRemoveExcessDeadTotalActorCount.uValue.u;
    if (ideadCount >= iactorsDead && iactorCount >= iactorsTotal)
    {
        if (bAlt)
        {
            for (BSSimpleList<Actor*>* plist = &deadActors; plist; plist = plist->m_pkNext)
            {
                if (plist->IsEmpty())
                    break;
                if (ideadCount < iactorsDead)
                    break;
                Actor* pactor = plist->m_item;
                if (pactor)
                {
                    ((HighProcess*)pactor->GetCurrentAIProcess())->FadeAndDisable(pactor);
                    ideadCount--;
                }
            }
        }
        else
        {
            float foldestDeadTime = FLT_MAX;
            Actor* poldestDeadActor = 0;
            for (BSSimpleList<Actor*>* plist = &deadActors; plist; plist = plist->m_pkNext)
            {
                if (plist->IsEmpty())
                    break;
                Actor* pactor = plist->m_item;
                if (pactor && (!poldestDeadActor || pactor->GetCurrentAIProcess()->GetGreetingTimer() < foldestDeadTime))
                {
                    poldestDeadActor = pactor;
                    foldestDeadTime = pactor->GetCurrentAIProcess()->GetGreetingTimer();
                }
            }
            if (poldestDeadActor)
                ((HighProcess*)poldestDeadActor->GetCurrentAIProcess())->FadeAndDisable(poldestDeadActor);
        }
    }
    deadActors.RemoveAll();
}

// Distance within which an actor counts as near the player.
// GLOBAL PC1.2.1 0x00B36790 XB1.2.1 0x82A7175C PC1.2 0x00B36790 PC1.1 0x00AF5A3C PC1.0 0x00ADCE18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iSneakSkillUseDistance;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006762B0 XB1.2.1 0x8242B080 PC1.2 0x00675D70 PC1.1 0x00660C70 PC1.0 0x00660EC0 XB1.0 ?.
DETECTION_LEVEL ProcessLists::GetHighestDetectionLevelForActor(Actor* apActor, bool abIncludeFollowers)
{
    SInt32 elevel = 0;
    pPlayer->SetActorInSneakRange(false);
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        Actor* pactor = 0;
        if (plist->m_item->IsActor())
            pactor = (Actor*)plist->m_item;
        if (!abIncludeFollowers)
        {
            if (!pactor)
                continue;
            BSSimpleList<Actor*> followerList;
            BuildFollowerListRecursive(apActor, followerList);
            if (followerList.IsInList(pactor))
                continue;
        }
        if (!pactor || pactor->IsDead(false) || pactor->GetDisabled())
            continue;
        if (apActor == pPlayer && !pPlayer->GetActorInSneakRange())
        {
            float fdistance = apActor->GetDistanceFromReference(pactor, false);
            if (fdistance <= iSneakSkillUseDistance.uValue.i)
                pPlayer->SetActorInSneakRange(true);
        }
        if (pactor->IsInCombat(true) || pactor->IsAlarmed())
        {
            if (pactor->IsInCombat(true) && pactor->GetCombatController()
                && pactor->GetCombatController()->GetTarget() == apActor
                && !pactor->GetCombatController()->IsTargetUndetectable())
                return DETECTION_SEEN;
            if (pactor->IsAlarmed() && pactor->GetCurrentPackageTarget() == pPlayer)
                return DETECTION_SEEN;
        }
        SInt32 etemp = pactor->GetDetectionLevelValue(apActor);
        if (etemp > elevel)
            elevel = etemp;
    }
    return (DETECTION_LEVEL)elevel;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00676F90 XB1.2.1 0x8242CF60 PC1.2 0x00676A50 PC1.1 0x006618D0 PC1.0 0x00661B20 XB1.0 ?.
void ProcessLists::NullOutActorInCrimeList(Actor* apActor)
{
    for (SInt32 i = 0; i < 6; i++)
    {
        BSSimpleList<Crime*>* plist = GlobalCrimeListArray[i];
        BSSimpleList<Crime*>* pHead = this->GlobalCrimeListArray[i];
        if (!pHead)
            continue;
        while (pHead->m_pkNext || pHead->m_item)
        {
            Crime* pcrime = pHead->m_item;
            if (pcrime)
            {
                if ((TESObjectREFR*)pcrime->GetCriminal() == apActor || pcrime->GetCrimeTarget() == apActor)
                {
                    plist->Remove(pcrime);
                    delete pcrime;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: rescan the same list
                    plist = this->GlobalCrimeListArray[i];
                    pHead = plist;
#else
                    i = 0;
                    break;
#endif
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                else
#endif
                pcrime->RemoveActorKnowList(apActor);
            }
            pHead = pHead->m_pkNext;
            if (!pHead)
                break;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00677010 XB1.2.1 ? PC1.2 0x00676AD0 PC1.1 0x00661960 PC1.0 0x00661BB0 XB1.0 ?.
UInt16 ProcessLists::GetSaveSize()
{
    UInt16 isize = 4;
    for (UInt32 i = 0; i < 6; i++)
    {
        isize += 2;
        for (BSSimpleList<Crime*>* plist = GlobalCrimeListArray[i]; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            isize += plist->m_item->GetSaveSize();
        }
    }
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00677240 XB1.2.1 0x823964E8 PC1.2 0x00676D00 PC1.1 0x00661B80 PC1.0 0x00661DD0 XB1.0 ?.
void ProcessLists::InitLoadGame()
{
    for (UInt32 i = 0; i < 6; i++)
    {
        for (BSSimpleList<Crime*>* plist = GlobalCrimeListArray[i]; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            plist->m_item->InitLoadGame();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00677280 XB1.2.1 0x8242D2F0 PC1.2 0x00676D40 PC1.1 0x00661BC0 PC1.0 0x00661E10 XB1.0 ?.
void ProcessLists::Revert()
{
    for (UInt32 i = 0; i < 6; i++)
    {
        BSSimpleList<Crime*>* pGlobalCrimeList = GlobalCrimeListArray[i];
        Crime* pCrime;
        while (pGlobalCrimeList && (pCrime = pGlobalCrimeList->m_item) != 0)
        {
            delete pCrime;
            pGlobalCrimeList->RemoveHead();
        }
    }
}

// Out-of-line RemoveHead of the smart pointer lists.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067A850 XB1.2.1 0x8242F998 PC1.2 0x006FD120 PC1.1 0x00736C60 PC1.0 0x00736E10 XB1.0 ?.
template void BSSimpleList<NiPointer<BSTempEffect> >::RemoveHead();

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067A760 XB1.2.1 0x8242F890 PC1.2 0x005387B0 PC1.1 0x00664310 PC1.0 0x00664480 XB1.0 ?.
template <> void BSSimpleList<NiPointer<BSTempEffect> >::Remove(NiPointer<BSTempEffect> aspItem)
{
    if (aspItem && !IsEmpty())
    {
        BSSimpleList<NiPointer<BSTempEffect> >* pkFirst = this;
        BSSimpleList<NiPointer<BSTempEffect> >* pkSecond = this;
        while (pkSecond && pkSecond->m_item != aspItem)
        {
            pkFirst = pkSecond;
            pkSecond = pkSecond->m_pkNext;
        }
        if (pkSecond)
        {
        if (pkSecond == this)
        {
            BSSimpleList<NiPointer<BSTempEffect> >* pkNext = m_pkNext;
            if (pkNext)
            {
                m_pkNext = pkNext->m_pkNext;
                m_item = pkNext->m_item;
                delete pkNext;
            }
            else
                m_item = 0;
        }
        else
        {
            pkFirst->m_pkNext = pkSecond->m_pkNext;
            delete pkSecond;
        }
        }
    }
}

template <> void BSSimpleList<NiPointer<BSTempEffect> >::AddTail(NiPointer<BSTempEffect> aspItem);
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00532DF0 XB1.2.1 ? PC1.2 F0x00677730 PC1.1 0x00662D20 PC1.0 0x00662E60 XB1.0 ?.
template <> BSSimpleList<NiPointer<BSTempEffect> >::BSSimpleList(NiPointer<BSTempEffect> aspItem)
{
    m_item = aspItem;
    m_pkNext = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0067AB40 XB1.2.1 0x8242C088 PC1.2 0x0067A580 PC1.1 0x00664BE0 PC1.0 0x00664D50 XB1.0 ?.
void ProcessLists::RemoveTempEffectsForShaderLightingProperty(BSShaderLightingProperty* apShaderLightingProperty)
{
    if (!apShaderLightingProperty)
        return;
    BSSimpleList<NiPointer<BSTempEffect> >* pNode = &GlobalTempEffectList;
    if (pNode->IsEmpty())
        return;
    BSSimpleList<NiPointer<BSTempEffect> >* pPrev = 0;
    while (pNode)
    {
        if (pNode->IsEmpty())
            return;
        BSTempEffect* pEffect = pNode->GetItem();
        DECAL_DATA* pData = 0;
        if (pEffect->GetType() == TEMP_EFFECT_DECAL)
        {
            BSTempEffectDecal* pDecal = dynamic_cast<BSTempEffectDecal*>(pEffect);
            if (pDecal)
                pData = pDecal->GetDecalData();
        }
        else if (pEffect->GetType() == TEMP_EFFECT_GEOMETRY_DECAL)
        {
            BSTempEffectGeometryDecal* pDecal = dynamic_cast<BSTempEffectGeometryDecal*>(pEffect);
            if (pDecal)
                pData = pDecal->GetDecalData();
        }
        if (pData && pData->spShaderProp == apShaderLightingProperty)
        {
            if (pPrev)
            {
                pPrev->Remove(pEffect);
                pNode = pPrev->m_pkNext;
            }
            else
                pNode->RemoveHead();
        }
        else
        {
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00674500 XB1.2.1 0x82426E08 PC1.2 0x00673FC0 PC1.1 0x0065E8F0 PC1.0 0x0065EB40 XB1.0 ?.
void ProcessLists::SkipHighListFadeIn()
{
    pmoblist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    while (pmoblist && (!pmoblist->IsEmpty()))
    {
        Actor* pmob = (Actor*)pmoblist->m_item;
        if (pmob->IsActor())
            ((HighProcess*)pmob->GetCurrentAIProcess())->SkipFadeIn(pmob);
        pmoblist = pmoblist->m_pkNext;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00674860 XB1.2.1 ? PC1.2 0x00674320 PC1.1 0x0065EDA0 PC1.0 0x0065EFF0 XB1.0 ?.
bool ProcessLists::IsActorNCloseToPlayer(Actor* apActor, SInt32 aiNumber)
{
    if (!apActor || apActor == (Actor*)pPlayer)
        return true;
    BSSimpleList<TESObjectREFR*>* plist = &ActorsCloseToPlayer;
    while (plist && plist->m_item && aiNumber > 0)
    {
        if (plist->m_item == apActor)
            return true;
        plist = plist->m_pkNext;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675BB0 XB1.2.1 ? PC1.2 0x00675670 PC1.1 0x0065FFD0 PC1.0 0x00660220 XB1.0 ?.
Crime* ProcessLists::GetCrimeinGlobalCrimeList(TESPackage::CRIME_TYPE aeType, SInt32 aiCrime)
{
    if ((SInt32)aeType > TESPackage::CRIME_TYPE_NONE && (SInt32)aeType <= TESPackage::CRIME_TYPE_COUNT)
    {
        BSSimpleList<Crime*>* pGlobalCrimeList = GlobalCrimeListArray[aeType];
        Crime* preturncrime = 0;
        while (pGlobalCrimeList)
        {
            Crime* pcrime = pGlobalCrimeList->m_item;
            if (!pcrime || preturncrime)
                break;
            pGlobalCrimeList = pGlobalCrimeList->m_pkNext;
            if (pcrime->GetCrimeNumber() == aiCrime)
                preturncrime = pcrime;
        }
        return preturncrime;
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675BF0 XB1.2.1 ? PC1.2 0x006756B0 PC1.1 0x00660020 PC1.0 0x00660270 XB1.0 ?.
Crime* ProcessLists::GetCrimeinGlobalCrimeList(Actor* apCriminal, TESObjectREFR* apVictim, TESPackage::CRIME_TYPE aeType)
{
    if (aeType > TESPackage::CRIME_TYPE_NONE && aeType <= TESPackage::CRIME_TYPE_COUNT)
    {
        BSSimpleList<Crime*>* pGlobalCrimeList = GlobalCrimeListArray[aeType];
        Crime* preturncrime = 0;
        while (pGlobalCrimeList)
        {
            Crime* pcrime = pGlobalCrimeList->m_item;
            if (!pcrime || preturncrime)
                break;
            pGlobalCrimeList = pGlobalCrimeList->m_pkNext;
            if (pcrime->GetCriminal() == apCriminal && pcrime->GetCrimeTarget() == apVictim)
                preturncrime = pcrime;
        }
        return preturncrime;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00674FD0 XB1.2.1 0x82428408 PC1.2 0x00674A90 PC1.1 0x0065F460 PC1.0 0x0065F6B0 XB1.0 ?.
void ProcessLists::NullOutSpectatorPackage(SpectatorEvent* apEvent)
{
    if (apEvent && pDataHandler && !pDataHandler->GetClearingData())
    {
        TESPackage* pspecpackage = apEvent->pSpecPackage;
        for (SInt32 i = 0; i < 2; i++)
        {
            ReferenceProcessList* pList;
            if (i == 0)
                pList = GetReferenceProcessList(PROCESS_TYPE_HIGH);
            else if (i == 1)
                pList = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
            else
                continue;
            BSSimpleList<MobileObject*>* plist = pList->GetHead();
            while (plist)
            {
                if (plist->IsEmpty())
                    break;
                if (plist->m_item->IsActor())
                {
                    Actor* pactor = (Actor*)plist->m_item;
                    if (pactor && pspecpackage == pactor->GetCurrentAIProcess()->GetPackageThatIsRunning())
                    {
                        pactor->EndInterruptPackage();
                        pactor->GetCurrentAIProcess()->ClearActionHeadTrackTarget();
                    }
                }
                plist = plist->m_pkNext;
            }
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067AE90 XB1.2.1 0x8242DA00 PC1.2 0x0067A8D0 PC1.1 0x00664F40 PC1.0 0x006650B0 XB1.0 ?.
void ProcessLists::RevertTempEffects()
{
    BSSimpleList<NiPointer<BSTempEffect> >* plist = &GlobalTempEffectList;
    if (plist)
    {
        do
        {
            if (plist->IsEmpty())
                break;
            plist->RemoveHead();
        } while (plist);
    }
    plist = &MagicEffectList;
    if (plist)
    {
        do
        {
            if (plist->IsEmpty())
                break;
            plist->RemoveHead();
        } while (plist);
    }
}

// Maximum number of actors kept close to the player.
// GLOBAL PC1.2.1 0x00B36CD0 XB1.2.1 ? PC1.2 0x00B36CD0 PC1.1 0x00AF5F4C PC1.0 0x00ADD0D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAINumberActorsComplexScene;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006786A0 XB1.2.1 0x824278E0 PC1.2 0x00678240 PC1.1 0x00663580 PC1.0 0x006636F0 XB1.0 ?.
void ProcessLists::ChangeProcessLevel(BSSimpleList<TESObjectREFR*>* apList, bool abChangeLevel)
{
    BSSimpleList<TESObjectREFR*>* pHead = apList;
    if (!apList)
        return;
    do
    {
        if (!apList->GetItem())
            break;
        MobileObject* pRef = 0;
        if (apList->m_item->IsMobileObject())
            pRef = (MobileObject*)apList->m_item;
        apList = apList->m_pkNext;
        if (pRef)
        {
            if (abChangeLevel)
            {
                if (pRef->GetDelete() || pRef->GetDisabled())
                {
                    if (pRef->GetCurrentAIProcess())
                    {
                        g_processManager.RemoveReference(pRef, pRef->GetCurrentProccesType());
                        pRef->DeleteCurrentProcess();
                    }
                }
                else if (pRef != pPlayer && pRef->GetCurrentAIProcess() && !pRef->ChangeProcessLevel())
                    apList = pHead;
            }
            else
                AddActorToTempChangeList(pRef);
        }
    } while (apList);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067A230 XB1.2.1 ? PC1.2 0x00679DD0 PC1.1 0x00664440 PC1.0 0x006645B0 XB1.0 ?.
void ProcessLists::SortActorsCloseToPlayer()
{
    ActorsCloseToPlayer.Sort(ProcessLists::DistanceListCompareFn);
    for (;;)
    {
        UInt32 uiCount = ActorsCloseToPlayer.ItemsInList();
        if (uiCount <= iAINumberActorsComplexScene.uValue.u)
            break;
        BSSimpleList<TESObjectREFR*>* plist = &this->ActorsCloseToPlayer;
        while (plist && plist->m_item)
        {
            if (!plist->m_pkNext)
            {
                this->ActorsCloseToPlayer.Remove(plist->m_item);
                break;
            }
            plist = plist->m_pkNext;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006747C0 XB1.2.1 ? PC1.2 0x00674280 PC1.1 0x0065ED00 PC1.0 0x0065EF50 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* ProcessLists::GetActorsCloseToPlayer()
{
    while (ActorsCloseToPlayer.ItemsInList() > iAINumberActorsComplexScene.uValue.u)
    {
        BSSimpleList<TESObjectREFR*>* pNode = &ActorsCloseToPlayer;
        while (pNode && pNode->m_item)
        {
            if (!pNode->m_pkNext)
            {
                ActorsCloseToPlayer.Remove(pNode->m_item);
                break;
            }
            pNode = pNode->m_pkNext;
        }
    }
    return &ActorsCloseToPlayer;
}

// Orders actors by their distance to the player.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00673B70 XB1.2.1 0x82428AE8 PC1.2 0x00673630 PC1.1 0x0065E020 PC1.0 0x0065E270 XB1.0 ?.
int ProcessLists::DistanceListCompareFn(TESObjectREFR* apCompare1, TESObjectREFR* apCompare2)
{
    float fdist1 = apCompare1->GetDistanceFromReference(pPlayer, false);
    float fdist2 = apCompare2->GetDistanceFromReference(pPlayer, false);
    if (fdist1 < fdist2)
        return -1;
    if (fdist1 > fdist2)
        return 1;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00677060 XB1.2.1 0x8242D030 PC1.2 0x00676B20 PC1.1 0x006619B0 PC1.0 0x00661C00 XB1.0 ?.
void ProcessLists::SaveGame()
{
    pSaveLoadGame->SaveGameData(&fSystemTimeClock, 4);
    BSSimpleList<Crime*>** ppList = GlobalCrimeListArray;
    for (SInt32 i = 6; i != 0; i--)
    {
        UInt16 icount = 0;
        UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
        pSaveLoadGame->SaveGameData(&icount, 2);
        for (BSSimpleList<Crime*>* plist = *ppList; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            (plist->m_item)->SaveGame();
            icount++;
        }
        ppList++;
#ifdef XENON  // saves are little-endian
        *pcount = SwapSaveUInt16((UInt16)icount);
#else
        *pcount = (UInt16)icount;
#endif
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006770F0 XB1.2.1 0x8242D108 PC1.2 0x00676BB0 PC1.1 0x00661A40 PC1.0 0x00661C90 XB1.0 ?.
void ProcessLists::LoadGame()
{
    pSaveLoadGame->LoadGameData(&fSystemTimeClock, 4);
    SetSystemTimeClock(0.0f);
    BSSimpleList<Crime*>** ppList = GlobalCrimeListArray;
    for (SInt32 i = 6; i != 0; i--)
    {
        UInt16 icount;
        pSaveLoadGame->LoadGameData(&icount, 2);
        if (icount != 0)
        {
            if (!*ppList)
                *ppList = new BSSimpleList<Crime*>;
            for (UInt32 j = 0; j < icount; j++)
            {
                Crime* pcrime = new Crime();
                pcrime->LoadGame();
                if (pcrime)
                    (*ppList)->AddTail(pcrime);
            }
        }
        ppList++;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006772E0 XB1.2.1 0x8242DD68 PC1.2 0x00676DA0 PC1.1 0x00661DB0 PC1.0 0x00662000 XB1.0 ?.
void ProcessLists::InitActorLeveledItems()
{
    for (SInt32 i = 0; i < 2; i++)
    {
        ReferenceProcessList* pproclist;
        switch (i)
        {
        case 0:
            pproclist = GetReferenceProcessList(PROCESS_TYPE_LOW);
            break;
        case 1:
            pproclist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW);
            break;
        default:
            continue;
        }
        if (!pproclist)
            continue;
        for (BSSimpleList<MobileObject*>* plist = pproclist->GetHead(); plist; plist = plist->m_pkNext)
        {
            Actor* pmob = (Actor*)plist->m_item;
            if (pmob && pmob->IsActor() && !pmob->IsDead(0))
                pmob->ResetInventory(1);
        }
    }
}

// Object being checked by ChangeProcessLevelTempList.
// GLOBAL PC1.2.1 0x00B3BCF8 XB1.2.1 ? PC1.2 0x00B3BCF8 PC1.1 0x00AFE408 PC1.0 0x00AE4C30 XB1.0 ?. Name src: OR PDB
static MobileObject* pCPLRef;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00673A50 XB1.2.1 0x82425AA0 PC1.2 0x00673510 PC1.1 0x0065DEF0 PC1.0 0x0065E140 XB1.0 ?.
ReferenceProcessList* ProcessLists::GetReferenceProcessList(PROCESS_TYPE aeWhichList)
{
    switch (aeWhichList)
    {
    case PROCESS_TYPE_HIGH:
        return &HighReferenceProcessList;
    case PROCESS_TYPE_MIDDLE_HIGH:
        return &MiddleHighReferenceProcessList;
    case PROCESS_TYPE_MIDDLE_LOW:
        return &MiddleLowReferenceProcessList;
    case PROCESS_TYPE_LOW:
        return &LowReferenceProcessList;
    }
    return 0;
}

// Adds an object to the actor list of its process level.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00673A90 XB1.2.1 0x82427180 PC1.2 0x00673550 PC1.1 0x0065DF30 PC1.0 0x0065E180 XB1.0 ?.
void ProcessLists::AddReference(MobileObject* apActor, PROCESS_TYPE aWhichList, bool aiWhere, bool abinsert, MobileObject* apInsertActor)
{
    ReferenceProcessList* pList = GetReferenceProcessList((PROCESS_TYPE)aWhichList);
    if (apActor->GetCurrentProccesType() == aWhichList && pList)
        pList->AddReference((Actor*)apActor, aiWhere, abinsert, apInsertActor);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675220 XB1.2.1 0x824287C8 PC1.2 0x00674CE0 PC1.1 0x0065F6A0 PC1.0 0x0065F8F0 XB1.0 ?.
Actor* ProcessLists::GetActorRefInHigh(TESNPC* apNpc)
{
    Actor* pretactor = 0;
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist && !plist->IsEmpty() && !pretactor; plist = plist->m_pkNext)
    {
        if (plist->m_item->IsActor())
        {
            Actor* pactor = (Actor*)plist->m_item;
            if (pactor && pactor->IsNPC())
            {
                TESForm* pnpc = pactor->GetObjectReference();
                if (pnpc && apNpc == pnpc)
                    pretactor = pactor;
            }
        }
    }
    return pretactor;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006745D0 XB1.2.1 0x82427670 PC1.2 0x00674090 PC1.1 0x0065EB50 PC1.0 0x0065EDA0 XB1.0 ?.
void ProcessLists::ProcessActors(BSSimpleList<TESObjectREFR*>* apList)
{
    Actor* pRef;
    BSSimpleList<TESObjectREFR*>* pActList = new BSSimpleList<TESObjectREFR*>;
    while (apList && apList->GetItem())
    {
        if (apList->m_item->IsActor())
        {
            pRef = (Actor*)apList->m_item;
            pActList->AddHead(pRef);
        }
        apList = apList->m_pkNext;
    }
    while (pActList && pActList->GetItem())
    {
        pRef = (Actor*)pActList->m_item;
        bool bDeleted;
        bool bDisabled;
        if (pRef != pPlayer && pRef->GetCurrentAIProcess() && !(bDeleted = (pRef->GetFormFlags() >> 5) & 1)
            && !(bDisabled = (pRef->GetFormFlags() >> 11) & 1) && !pRef->IsInCombat(true))
        {
            float flastprocesstime = pRef->GetLastTimeProcessed();
            float fhour = appCalendar.GetHour();
            float fdelta = fhour - flastprocesstime;
            if (fhour < flastprocesstime)
                fdelta = fhour + 24.0f - flastprocesstime;
            if (fdelta < 0.05)
                fdelta = 0.0f;
            TESPackage* pPackage = pRef->GetCurrentAIProcess()->pCurrentPackage;
            if (!((pPackage && pPackage->GetPackType() == 2) || pRef->IsFollowing()) || pRef->GetCurrentAIProcess()->GetTarget() != pPlayer)
                pRef->Process(fdelta);
        }
        pActList->RemoveHead();
    }
    pActList->RemoveAll();
    delete pActList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00674850 XB1.2.1 ? PC1.2 0x00674310 PC1.1 0x0065ED90 PC1.0 0x0065EFE0 XB1.0 ?.
void ProcessLists::RemoveActorCloseToPlayer(Actor* pactor)
{
    ActorsCloseToPlayer.Remove(pactor);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00674950 XB1.2.1 0x82427B50 PC1.2 0x00674410 PC1.1 0x0065EE80 PC1.0 0x0065F0D0 XB1.0 ?.
void ProcessLists::UpdateFollowerTempList()
{
    for (BSSimpleList<TESObjectREFR*>* pHead = &TempShouldMoveList; pHead; pHead = pHead->m_pkNext)
    {
        if (!pHead->GetItem())
            break;
        if (!pHead->m_item->IsActor())
            continue;
        if (!pHead->m_item)
            continue;
        Actor* pLeader = (Actor*)pHead->m_item;
        if (!pLeader->GetCurrentAIProcess() || !pLeader->GetCurrentAIProcess()->GetPackageThatIsRunning())
            continue;
        TESObjectREFR* pref = pLeader->GetCurrentPackageTarget();
        TESPackage* ppack = pLeader->GetCurrentAIProcess()->GetPackageThatIsRunning();
        if (ppack && ppack->GetPackType() == 2)
        {
            TESObjectREFR* escortTarget = pLeader->GetCurrentPackageTarget();
            if (escortTarget && escortTarget->IsActor())
                pLeader->GetCurrentAIProcess()->CreateFollowforEscort(pLeader, ppack, 0);
        }
        else if (pref && pref->IsActor())
            pLeader->GetExtra()->AddFollower((Actor*)pref);
    }
}

// Moves, respawns or drops the objects of the temp change list.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00674A20 XB1.2.1 0x82427CF0 PC1.2 0x006744E0 PC1.1 0x0065EF40 PC1.0 0x0065F190 XB1.0 ?.
void ProcessLists::ChangeProcessLevelTempList()
{
    if (pPlayer->IsSleepingorResting())
        return;
    BSSimpleList<TESObjectREFR*>* pHead = &TempShouldMoveList;
    BSSimpleList<TESObjectREFR*>* node = pHead;
    while (node && node->GetItem())
    {
        pCPLRef = 0;
        if (node->GetItem()->IsMobileObject())
            pCPLRef = (MobileObject*)node->m_item;
        if (!pCPLRef)
            continue;
        Actor* pactor = 0;
        if (pCPLRef->IsActor())
            pactor = (Actor*)pCPLRef;
        node = node->m_pkNext;
        if (!pCPLRef->GetCurrentAIProcess())
        {
            if (pCPLRef->GetDelete() && !pCPLRef->GetFile(-1))
            {
                if (pCPLRef)
                    delete pCPLRef;
            }
            else if ((pCPLRef->GetDelete() || pCPLRef->GetDisabled()) && pCPLRef->GetCurrentAIProcess())
            {
                g_processManager.RemoveReference(pCPLRef, pCPLRef->GetCurrentProccesType());
                pCPLRef->DeleteCurrentProcess();
            }
            this->TempShouldMoveList.Remove(pCPLRef);
            node = pHead;
            continue;
        }
        if (pactor && pactor->IsDead(false) && !pactor->GetEssential() && pactor->GetRespawn()
            && !tes->IsCellLoaded(pactor->GetParentCell(), false) && pactor->GetCurrentAIProcess()->GetDeathTime() != 0.0f)
        {
            UInt32 lifetime = TESObjectCELL::GetHoursToRespawnCell();
            if (pactor->GetCurrentAIProcess()->GetDeathTime() + (float)lifetime < (float)appCalendar.GetDaysPassed() * 24.0f + appCalendar.GetHour())
            {
                pactor->Resurrect(true, false, false);
                ExtraDataList* pExtra = pactor->GetExtra();
                BSSimpleList<TESObjectREFR*>* pdroplist = pExtra->GetDroppedItemList();
                if (pdroplist)
                {
                    while (pdroplist && !pdroplist->IsEmpty())
                    {
                        TESObjectREFR* pdropref = pdroplist->m_item;
                        pdropref->GetExtra()->SetItemDropper(0);
                        if (!pdropref->GetQuestObject())
                            pdropref->MarkAsDeleted();
                        pdroplist->RemoveHead();
                    }
                    pExtra->RemoveDroppedItemList();
                }
                this->TempShouldMoveList.Remove(pCPLRef);
                node = pHead;
                continue;
            }
        }
        if (!(pCPLRef->GetFormFlags() & 0x20000))
            continue;
        pCPLRef->SetNeedToChangeProcess(false);
        this->TempShouldMoveList.Remove(pCPLRef);
        if (pCPLRef->GetDelete() && !pCPLRef->GetFile(-1))
        {
            if (pCPLRef)
                delete pCPLRef;
        }
        else if (!pCPLRef->GetDelete() && !pCPLRef->GetDisabled())
        {
            if (pCPLRef->GetCurrentAIProcess() && pCPLRef->GetCurrentAIProcess()->IsAFollower())
            {
                TESPackage* ppack = pCPLRef->GetCurrentAIProcess()->pCurrentPackage;
                if (ppack && (ppack->GetPackType() == 1 || ppack->GetPackType() == 2))
                {
                    node = pHead;
                    continue;
                }
                pCPLRef->GetCurrentAIProcess()->SetFollower(0);
                g_processManager.AddReference(pCPLRef, (PROCESS_TYPE)pCPLRef->GetCurrentAIProcess()->GetProcessLevel(), 0, 0, 0);
            }
            else
            {
                pCPLRef->ChangeProcessLevel();
                if (pCPLRef && (pCPLRef->GetFormFlags() & 0x20000))
                    pCPLRef->SetNeedToChangeProcess(false);
            }
        }
        else if (pCPLRef->GetCurrentAIProcess())
        {
            g_processManager.RemoveReference(pCPLRef, pCPLRef->GetCurrentProccesType());
            pCPLRef->DeleteCurrentProcess();
        }
        node = pHead;
    }
    for (BSSimpleList<TESObjectREFR*>* pNode = pHead; pNode && pNode->GetItem(); pNode = pNode->m_pkNext)
    {
        TESObjectREFR* pref = pNode->GetItem();
        pref->SetNeedToChangeProcess(true);
    }
}

// Deletes the crimes against a reference.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00674F70 XB1.2.1 ? PC1.2 0x00674A30 PC1.1 - PC1.0 - XB1.0 ?.
void ProcessLists::NullOutReferenceInCrimeList(TESObjectREFR* apRef)
{
    for (SInt32 i = 0; i < 6; i++)
    {
        BSSimpleList<Crime*>* plist = GlobalCrimeListArray[i];
        for (BSSimpleList<Crime*>* pHead = this->GlobalCrimeListArray[i]; pHead && !pHead->IsEmpty(); pHead = pHead->m_pkNext)
        {
            Crime* pcrime = pHead->m_item;
            if (pcrime && pcrime->GetCrimeTarget() == apRef)
            {
                plist->Remove(pcrime);
                delete pcrime;
                plist = GlobalCrimeListArray[i];
                pHead = plist;
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006753F0 XB1.2.1 0x82429138 PC1.2 0x00674EB0 PC1.1 0x0065F880 PC1.0 0x0065FAD0 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* ProcessLists::SendResistArresttoGuards(Actor* apActor, BSSimpleList<TESObjectREFR*>* apDoorList)
{
    TESObjectREFR* pref = (TESObjectREFR*)apActor;
    BSSimpleList<TESObjectREFR*>* preflist = new BSSimpleList<TESObjectREFR*>;
    TESObjectCELL* pcrimcell = pref->GetParentCell();
    TESWorldSpace* pcrimworld = pref->GetWorldSpace();
    if (!pref)
        return preflist;
    SInt32 iamount = pPlayer->GetCurrentAIProcess()->GetNumberGuardsArresting();
    pPlayer->GetCurrentAIProcess()->ModNumberGuardsArresting(1 - iamount);
    for (SInt32 i = 0; i < 4; i++)
    {
        float fdistance;
        BSSimpleList<MobileObject*>* plist;
        if (i == 0)
            plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
        else
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        while (plist && plist->m_item)
        {
            Actor* pactor = 0;
            if (plist->m_item->IsActor())
                pactor = (Actor*)plist->m_item;
            plist = plist->m_pkNext;
            BSSimpleList<Actor*>* ptemp = 0;
            while (pactor)
            {
                TESObjectCELL* pactorcell = pactor->GetParentCell();
                TESWorldSpace* pactorworld = pactor->GetWorldSpace();
                if (!pactor->IsInCombat(true) && pactor->IsActoraGuard())
                {
                    // Name src: inferred.
                    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
                    if ((pactorcell && pactorcell->GetInterior() && pactorcell == pcrimcell)
                        || (pcrimworld == pactorworld && ((pactorcell && !pactorcell->GetInterior()) || (pcrimcell && !pcrimcell->GetInterior()))))
                    {
                        fdistance = pactor->GetDistanceFromReference(pref, 0);
                        if (fdistance <= (float)iCrimeAlarmRecDistance.uValue.i)
                        {
                            pactor->GetCurrentAIProcess()->EnterCombat(pactor, (Actor*)pref, 0, 0, 0, 0, 0, 0, 0, 1);
                            preflist->AddHead(pactor);
                        }
                    }
                    else
                    {
                        for (BSSimpleList<TESObjectREFR*>* pitem = apDoorList; pitem && pitem->m_item; pitem = pitem->m_pkNext)
                        {
                            DoorTeleportData* pTel = pitem->m_item->GetTeleport();
                            if (!pTel)
                                continue;
                            TESObjectREFR* pDoorRef = pTel->GetLinkedDoor();
                            if (pDoorRef->GetParentCell() != pactorcell)
                            {
                                if (pDoorRef->GetParentCell() || pDoorRef->GetWorldSpace() != pactor->GetWorldSpace())
                                    continue;
                            }
                            fdistance = pactor->GetDistanceFromReference(pDoorRef, 0);
                            if (fdistance <= (float)iCrimeAlarmRecDistance.uValue.i)
                            {
                                pactor->GetCurrentAIProcess()->EnterCombat(pactor, (Actor*)pref, 0, 0, 0, 0, 0, 0, 0, 1);
                                preflist->AddHead(pactor);
                                break;
                            }
                        }
                    }
                }
                if (!ptemp || !ptemp->m_item)
                    break;
                pactor = 0;
                if (ptemp->m_item->IsActor())
                    pactor = ptemp->m_item;
                ptemp = ptemp->m_pkNext;
            }
        }
    }
    return preflist;
    pPlayer->GetCurrentAIProcess()->ModNumberGuardsArresting(1 - pPlayer->GetCurrentAIProcess()->GetNumberGuardsArresting());
    for (SInt32 i = 0; i < 4; i++)
    {
        BSSimpleList<MobileObject*>* plist;
        if (i == 0)
            plist = GetReferenceProcessList((PROCESS_TYPE)i)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList((PROCESS_TYPE)i)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList((PROCESS_TYPE)i)->GetHead();
        else
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        while (plist && plist->m_item)
        {
            Actor* pactor = 0;
            if (plist->m_item->IsActor())
                pactor = (Actor*)plist->m_item;
            plist = plist->m_pkNext;
            if (!pactor)
                continue;
            TESObjectCELL* pactorcell = pactor->GetParentCell();
            TESWorldSpace* pactorworld = pactor->GetWorldSpace();
            if (pactor->IsInCombat(true) || !pactor->IsActoraGuard())
                continue;
            bool bNear = false;
            if (pactorcell && pactorcell->GetInterior() && pactorcell == pcrimcell)
                bNear = true;
            else if (pcrimworld == pactorworld && (pactorcell ? !pactorcell->GetInterior() : (pcrimcell && !pcrimcell->GetInterior())))
                bNear = true;
            if (bNear)
            {
                if (pactor->GetDistanceFromReference(pref, 0) < (float)iCrimeAlarmRecDistance.uValue.i)
                {
                    pactor->GetCurrentAIProcess()->EnterCombat(pactor, (Actor*)pref, 0, 0, 0, 0, 0, 0, 0, 1);
                    preflist->AddHead(pactor);
                }
                continue;
            }
            for (BSSimpleList<TESObjectREFR*>* pitem = apDoorList; pitem && pitem->m_item; pitem = pitem->m_pkNext)
            {
                DoorTeleportData* pTel = pitem->m_item->GetTeleport();
                if (!pTel)
                    continue;
                TESObjectREFR* pDoorRef = pTel->GetLinkedDoor();
                if (pDoorRef->GetParentCell() != pactorcell)
                {
                    if (pDoorRef->GetParentCell() || pDoorRef->GetWorldSpace() != pactor->GetWorldSpace())
                        continue;
                }
                if (pactor->GetDistanceFromReference(pDoorRef, 0) < (float)iCrimeAlarmRecDistance.uValue.i)
                {
                    pactor->GetCurrentAIProcess()->EnterCombat(pactor, (Actor*)pref, 0, 0, 0, 0, 0, 0, 0, 1);
                    preflist->AddHead(pactor);
                    break;
                }
            }
        }
    }
    return preflist;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675740 XB1.2.1 0x82429570 PC1.2 0x00675200 PC1.1 0x0065FBA0 PC1.0 0x0065FDF0 XB1.0 ?.
BSSimpleList<Actor*>* ProcessLists::GetActorsProcessCrimeAlarm(Crime* apCrime, bool bdelete)
{
    BSSimpleList<Actor*>* preflist = 0;
    BSSimpleList<MobileObject*>* plist;
    for (SInt32 i = 0; i < 4; i++)
    {
        if (i == 0)
            plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
        else
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        while (plist && plist->GetItem())
        {
            Actor* pactor = 0;
            if (plist->m_item->IsActor())
                pactor = (Actor*)plist->m_item;
            if (pactor)
            {
                AlarmPackage* pbasepack = (AlarmPackage*)pactor->GetCurrentPackage();
                if (pbasepack && pbasepack->GetPackType() == 0xF && pbasepack->IsCrimeInList(apCrime))
                {
                    if (!preflist)
                        preflist = new BSSimpleList<Actor*>;
                    if (bdelete)
                        pbasepack->RemoveCrime(apCrime, pactor);
                    else
                        preflist->AddHead(pactor);
                }
            }
            plist = plist->m_pkNext;
        }
    }
    if (bdelete)
    {
        delete preflist;
        return 0;
    }
    return preflist;
}

// Re-picks the animations of the high actors.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675880 XB1.2.1 0x82429770 PC1.2 0x00675340 PC1.1 0x0065FCE0 PC1.0 0x0065FF30 XB1.0 ?.
void ProcessLists::TurnOffMovementinHigh()
{
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        if (plist->m_item->IsActor())
        {
            Actor* pactor = (Actor*)plist->m_item;
            if (pactor)
            {
                pactor->SetMovementComplete(1);
                pactor->PickAnimations(1.0f, 1.0f);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00675E90 XB1.2.1 0x8242A028 PC1.2 0x00675950 PC1.1 0x006602B0 PC1.0 0x00660500 XB1.0 ?.
void ProcessLists::RemoveAllCrimesforAnActor(Actor* apActor)
{
    for (SInt32 i = 0; i < 6; i++)
    {
        BSSimpleList<Crime*>* pGlobalCrimeList = GlobalCrimeListArray[i];
        BSSimpleList<Crime*>* pitem = pGlobalCrimeList;
        while (pitem && pitem->GetItem())
        {
            Crime* pcrime = pitem->m_item;
            if (pcrime->GetCriminal() == apActor)
            {
                pcrime->ModActorKnowListDispositionBack();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
                // 1.0/1.1 leak the crime.
                delete pcrime;
#endif
                pGlobalCrimeList->Remove(pcrime);
                pitem = pGlobalCrimeList;
            }
            else
                pitem = pitem->m_pkNext;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675EF0 XB1.2.1 ? PC1.2 0x006759B0 PC1.1 0x00660310 PC1.0 0x00660560 XB1.0 ?.
SInt32 ProcessLists::GetNumberofCrimes(TESPackage::CRIME_TYPE aeType, Actor* apActor)
{
    if (aeType > TESPackage::CRIME_TYPE_NONE && aeType <= TESPackage::CRIME_TYPE_COUNT)
    {
        BSSimpleList<Crime*>* pGlobalCrimeList = GlobalCrimeListArray[aeType];
        SInt32 inumber = 0;
        if (pGlobalCrimeList)
        {
            if (!apActor)
                inumber = pGlobalCrimeList->CountItems();
            else
            {
                for (BSSimpleList<Crime*>* pitem = pGlobalCrimeList; pitem && pitem->m_item; pitem = pitem->m_pkNext)
                {
                    if (pitem->m_item->GetCriminal() == apActor)
                        inumber++;
                }
            }
        }
        return inumber;
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006765A0 XB1.2.1 0x8242B520 PC1.2 0x00676060 PC1.1 0x00660F60 PC1.0 0x006611B0 XB1.0 ?.
void ProcessLists::RemoveActorInDetectionLists(Actor* apActor)
{
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        Actor* pactor = (Actor*)plist->m_item;
        if (pactor->IsActor() && plist->m_item)
            plist->m_item->GetCurrentAIProcess()->RemoveDetectionActor(apActor);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00678D30 XB1.2.1 0x8242BDA8 PC1.2 0x006788D0 PC1.1 0x00663630 PC1.0 0x006637A0 XB1.0 ?.
void ProcessLists::AddTempEffect(BSTempEffect* apTempEffect)
{
    if (!apTempEffect)
        return;
    SInt32 iType = apTempEffect->GetType();
    if (iType >= 4 && iType <= 6)
        MagicEffectList.AddTail(apTempEffect);
    else
        GlobalTempEffectList.AddTail(apTempEffect);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067ACA0 XB1.2.1 0x8242C258 PC1.2 0x0067A6E0 PC1.1 0x00664D50 PC1.0 0x00664EC0 XB1.0 ?.
void ProcessLists::UpdateTempEffects(float afDeltaTime)
{
    BSSimpleList<NiPointer<BSTempEffect> >* pList;
    bool bEmpty;
    pList = &GlobalTempEffectList;
    bEmpty = pList->IsEmpty();
    if (!bEmpty)
    {
        BSSimpleList<NiPointer<BSTempEffect> >* pelist = (BSSimpleList<NiPointer<BSTempEffect> >*)&GlobalTempEffectList;
        bool bfirst = true;
        while (pelist)
        {
            BSTempEffect* pEffect = pelist->GetItem();
            if (!bfirst)
                pelist = pelist->m_pkNext;
            if (pEffect && !pEffect->Update(afDeltaTime))
                GlobalTempEffectList.Remove(pEffect);
            else if (bfirst)
            {
                pelist = pelist->m_pkNext;
                bfirst = false;
            }
        }
    }
    pList = &MagicEffectList;
    bEmpty = pList->IsEmpty();
    if (!bEmpty)
    {
        BSSimpleList<NiPointer<BSTempEffect> >* pelist = (BSSimpleList<NiPointer<BSTempEffect> >*)&MagicEffectList;
        bool bfirst = true;
        while (pelist)
        {
            BSTempEffect* pEffect = pelist->GetItem();
            if (!bfirst)
                pelist = pelist->m_pkNext;
            if (pEffect && !pEffect->Update(afDeltaTime))
                pList->Remove(pEffect);
            else if (bfirst)
            {
                pelist = pelist->m_pkNext;
                bfirst = false;
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00678D90 XB1.2.1 0x8242C4A0 PC1.2 0x00678930 PC1.1 0x00663690 PC1.0 0x00663800 XB1.0 ?.
void ProcessLists::FinishMagicHitEffect(TESObjectREFR* apEffectTarget)
{
    BSSimpleList<NiPointer<BSTempEffect> >* pelist = &MagicEffectList;
    bool bEmpty = pelist->IsEmpty();
    if (bEmpty)
        return;
    for (BSSimpleList<NiPointer<BSTempEffect> >* pNode = (BSSimpleList<NiPointer<BSTempEffect> >*)&MagicEffectList; pNode; pNode = pNode->m_pkNext)
    {
        MagicHitEffect* pEffect = (MagicHitEffect*)(BSTempEffect*)pNode->GetItem();
        const NiRTTI* pRTTI = pEffect ? pEffect->GetRTTI() : 0;
        while (pRTTI)
        {
            if (pRTTI == &MagicHitEffect::ms_RTTI)
            {
                if (pEffect->GetTarget() == (TESObjectREFR*)apEffectTarget)
                {
                    pEffect->ClearTarget();
                    pEffect->SetFinished(1);
                }
                break;
            }
            pRTTI = pRTTI->GetBaseRTTI();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00678E70 XB1.2.1 0x8242C598 PC1.2 0x00678A10 PC1.1 0x00663760 PC1.0 0x006638D0 XB1.0 ?.
void ProcessLists::FinishMagicShaderHitEffect(TESObjectREFR* apEffectTarget, TESEffectShader* apShader)
{
    BSSimpleList<NiPointer<BSTempEffect> >* pelist = &MagicEffectList;
    bool bEmpty = pelist->IsEmpty();
    if (bEmpty)
        return;
    for (BSSimpleList<NiPointer<BSTempEffect> >* pNode = (BSSimpleList<NiPointer<BSTempEffect> >*)&MagicEffectList; pNode; pNode = pNode->m_pkNext)
    {
        MagicShaderHitEffect* pEffect = (MagicShaderHitEffect*)(BSTempEffect*)pNode->GetItem();
        const NiRTTI* pRTTI = pEffect ? pEffect->GetRTTI() : 0;
        while (pRTTI)
        {
            if (pRTTI == &MagicShaderHitEffect::ms_RTTI)
            {
                if (pEffect->GetTarget() == apEffectTarget && pEffect->GetEffectShader() == apShader)
                    pEffect->SetFinished(1);
                break;
            }
            pRTTI = pRTTI->GetBaseRTTI();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00678F50 XB1.2.1 0x8242C690 PC1.2 0x00678AF0 PC1.1 0x00663840 PC1.0 0x006639B0 XB1.0 ?.
void ProcessLists::FinishMagicModelHitEffect(TESObjectREFR* apEffectTarget, char* apFilename)
{
    BSSimpleList<NiPointer<BSTempEffect> >* pelist = &MagicEffectList;
    bool bEmpty = pelist->IsEmpty();
    if (bEmpty)
        return;
    for (BSSimpleList<NiPointer<BSTempEffect> >* pNode = (BSSimpleList<NiPointer<BSTempEffect> >*)&MagicEffectList; pNode; pNode = pNode->m_pkNext)
    {
        MagicModelHitEffect* pEffect = (MagicModelHitEffect*)(BSTempEffect*)pNode->GetItem();
        const NiRTTI* pRTTI = pEffect ? pEffect->GetRTTI() : 0;
        while (pRTTI)
        {
            if (pRTTI == &MagicModelHitEffect::ms_RTTI)
            {
                if (pEffect->GetTarget() == apEffectTarget && !strcmp(pEffect->GetFilename(), apFilename))
                    pEffect->SetFinished(1);
                break;
            }
            pRTTI = pRTTI->GetBaseRTTI();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00679240 XB1.2.1 0x8242C9D0 PC1.2 0x00678DE0 PC1.1 0x00663B20 PC1.0 0x00663C90 XB1.0 ?.
MagicShaderHitEffect* ProcessLists::FindAndCleanupWeaponShaderHitEffect(TESObjectREFR* apEffectTarget, TESEffectShader* apShader)
{
    MagicShaderHitEffect* pFound = 0;
    
    if (!MagicEffectList.IsEmpty())
    {
        for (BSSimpleList<NiPointer<BSTempEffect> >* pelist = &MagicEffectList; pelist; pelist = pelist->m_pkNext)
        {
            MagicShaderHitEffect* pactiveEffect = (MagicShaderHitEffect*)(BSTempEffect*)pelist->GetItem();
            const NiRTTI* pRTTI = pactiveEffect ? pactiveEffect->GetRTTI() : 0;
            while (pRTTI)
            {
                if (pRTTI == &MagicShaderHitEffect::ms_RTTI)
                {
                    if (pactiveEffect->GetTarget() == apEffectTarget && pactiveEffect->GetWeaponEnchantment() && !pactiveEffect->GetFinished())
                    {
                        if (pactiveEffect->GetEffectShader() == apShader && !pFound)
                            pFound = pactiveEffect;
                        else
                            pactiveEffect->SetFinished(1);
                    }
                    break;
                }
                pRTTI = pRTTI->GetBaseRTTI();
            }
        }
    }
    return pFound;
}

// Restarts the youngest shield shader of a shield type on an actor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00679340 XB1.2.1 0x8242CAF8 PC1.2 0x00678EE0 PC1.1 0x00663C20 PC1.0 0x00663D90 XB1.0 ?.
bool ProcessLists::FlareHitEffect(TESObjectREFR* apEffectTarget, MagicSystem::FlareType aeFlareType)
{
    if (!MagicEffectList.IsEmpty())
    {
        float effectAge = 3.402823466e+38F;
        MagicShaderHitEffect* pYoungest = 0;
        BSSimpleList<NiPointer<BSTempEffect> >* pelist = (BSSimpleList<NiPointer<BSTempEffect> >*)&this->MagicEffectList;
        while (pelist)
        {
            BSTempEffect* pEffect = pelist->GetItem();
            if (pEffect && pEffect->GetType() == MAGIC_HIT_EFFECT_SHADER)
            {
                MagicShaderHitEffect* pflareEffect = (MagicShaderHitEffect*)pEffect;
                MagicShaderHitEffect* pHit = pflareEffect;
                ActiveEffect* pae = pHit->pEffect;
                if (pae && pHit->BSTempEffect::GetAge() < effectAge)
                {
                    if (pae->GetTarget() && pae->GetTarget()->GetTargetStatsObject() == (TESObjectREFR*)apEffectTarget)
                    {
                        UInt32 uiCode = pae->GetEffectSetting()->GetEffectID();
                        if (MagicSystem::ShouldEffectFlare(aeFlareType, (MagicSystem::EffectID)uiCode))
                        {
                            pYoungest = pHit;
                            effectAge = pHit->BSTempEffect::GetAge();
                        }
                    }
                }
            }
            pelist = pelist->m_pkNext;
        }
        if (pYoungest)
        {
            pYoungest->Init();
            pYoungest->ResetAlphaTimer();
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00679480 XB1.2.1 0x8242D380 PC1.2 0x00679020 PC1.1 0x00663D50 PC1.0 0x00663EC0 XB1.0 ?.
UInt32 ProcessLists::GetTempEffectsListSaveSize()
{
    UInt32 isize = 2;
    for (BSSimpleList<NiPointer<BSTempEffect> >* plist = &GlobalTempEffectList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        BSTempEffect* pEffect = plist->GetItem();
        if (pEffect->CheckShouldSave())
            isize += pEffect->GetSaveSize() + 1;
    }
    for (BSSimpleList<NiPointer<BSTempEffect> >* plist = &MagicEffectList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        BSTempEffect* pEffect = plist->GetItem();
        if (pEffect->CheckShouldSave())
            isize += pEffect->GetSaveSize() + 1;
    }
    return isize;
}

// Writes the savable temp effects of both lists, each prefixed by its type.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00679630 XB1.2.1 0x8242D540 PC1.2 0x006791D0 PC1.1 0x00663F20 PC1.0 0x00664090 XB1.0 ?.
void ProcessLists::SaveTempEffectsList()
{
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<NiPointer<BSTempEffect> >* plist = &GlobalTempEffectList; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
    {
        BSTempEffect* pEffect = plist->GetItem();
        if (pEffect->CheckShouldSave())
        {
            UInt8 ctempEffectType = pEffect->GetType();
            pSaveLoadGame->SaveGameData(&ctempEffectType, 1);
            pEffect->SaveGame();
            icount++;
        }
    }
    for (BSSimpleList<NiPointer<BSTempEffect> >* plist = &MagicEffectList; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
    {
        BSTempEffect* pEffect = plist->GetItem();
        if (pEffect->CheckShouldSave())
        {
            UInt8 ctempEffectType = pEffect->GetType();
            pSaveLoadGame->SaveGameData(&ctempEffectType, 1);
            pEffect->SaveGame();
            icount++;
        }
    }
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16((UInt16)icount);
#else
    *pcount = (UInt16)icount;
#endif
}

// Reads the temp effects written by SaveTempEffectsList and files them in the two lists.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00679850 XB1.2.1 0x8242D790 PC1.2 0x006793F0 PC1.1 0x00664150 PC1.0 0x006642C0 XB1.0 ?.
void ProcessLists::LoadTempEffectsList()
{
    UInt8 ucVersion = pSaveLoadGame->GetCurrentVersion();
    if (ucVersion < 0x26)
        pSaveLoadGame->AdvanceBuffer(6);
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (UInt32 i = 0; i < icount; i++)
    {
        UInt8 ctempEffectType;
        pSaveLoadGame->LoadGameData(&ctempEffectType, 1);
        BSTempEffect* ptempeffect = 0;
        switch (ctempEffectType)
        {
        case 0:
            ptempeffect = new BSTempEffectDecal;
            break;
        case 1:
            ptempeffect = new BSTempEffectGeometryDecal;
            break;
        case 2:
            ptempeffect = new BSTempEffectParticle;
            break;
        case 5:
            ptempeffect = new MagicModelHitEffect;
            break;
        case 6:
            ptempeffect = new MagicShaderHitEffect;
            break;
        default:
            Warning("Unknown temp effect type: %i", ctempEffectType);
            break;
        }
        if (!ptempeffect)
            continue;
        if (ptempeffect->LoadGame())
        {
            AddTempEffect(ptempeffect);
        }
        else
            delete ptempeffect;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00677360 XB1.2.1 0x8242DE38 PC1.2 0x00676E20 PC1.1 0x00661E30 PC1.0 0x00662080 XB1.0 ?.
void ProcessLists::HandleInvalidPositions()
{
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist; plist = plist->m_pkNext)
    {
        Actor* pmob = (Actor*)plist->m_item;
        if (pmob && pmob->IsActor() && !pmob->IsDead(0))
            pmob->HandleInvalidPosition();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00673BD0 XB1.2.1 ? PC1.2 0x00673690 PC1.1 0x0065E080 PC1.0 0x0065E2D0 XB1.0 ?.
void ProcessLists::SortProcessList(PROCESS_TYPE aWhichList)
{
    ReferenceProcessList* plist = GetReferenceProcessList((PROCESS_TYPE)aWhichList);
    if (plist)
        plist->SortProcessList();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00677B50 XB1.2.1 0x8242F510 PC1.2 0x00677610 PC1.1 0x00662C10 PC1.0 - XB1.0 ?.
void ProcessLists::CleanupMobileObjectsInTempChangeList(MobileObject* apMob, bool abMagicCaster)
{
    if (!apMob)
        return;
    for (BSSimpleList<TESObjectREFR*>* plist = &TempShouldMoveList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        TESObjectREFR* pcurrent = plist->m_item;
        if (pcurrent->IsMobileObject() && pcurrent != apMob)
        {
            Actor* pactor = dynamic_cast<Actor*>((MobileObject*)pcurrent);
            if (pactor)
            {
                if (abMagicCaster)
                    pactor->CheckDeletedCaster(apMob->GetMagicCaster());
                if (pactor->GetCurrentAIProcess())
                {
                    if (pactor->GetCurrentAIProcess()->GetDesiredTarget() == apMob->GetMagicTarget())
                        pactor->GetCurrentAIProcess()->SetDesiredTarget(0);
                }
            }
            else if (abMagicCaster)
            {
                MagicProjectile* pprojectile = dynamic_cast<MagicProjectile*>((MobileObject*)pcurrent);
                if (pprojectile)
                    pprojectile->CheckDeletedCaster(apMob->GetMagicCaster());
            }
        }
    }
}

// Shared BSSimpleList code.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00446C30 XB1.2.1 ? PC1.2 F0x00484130 PC1.1 F0x0069F190 PC1.0 F0x00468910 XB1.0 ?.
extern template bool BSSimpleList<Crime*>::IsInList(Crime* item) const;
extern template void BSSimpleList<Crime*>::AddHead(Crime* item);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675B30 XB1.2.1 0x82429BE0 PC1.2 0x006755F0 PC1.1 0x0065FF70 PC1.0 0x006601C0 XB1.0 ?.
void ProcessLists::AddtoGlobalCrimeList(Crime* apCrime)
{
    if (!apCrime || (SInt32)apCrime->GetCrimeType() <= TESPackage::CRIME_TYPE_NONE || (SInt32)apCrime->GetCrimeType() >= TESPackage::CRIME_TYPE_COUNT)
        return;
    BSSimpleList<Crime*>* pGlobalCrimeList = GlobalCrimeListArray[apCrime->GetCrimeType()];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 store the list after the add and leak a duplicate crime.
    if (!pGlobalCrimeList)
        pGlobalCrimeList = new BSSimpleList<Crime*>();
    if (!pGlobalCrimeList->IsInList(apCrime))
        pGlobalCrimeList->AddHead(apCrime);
    this->GlobalCrimeListArray[apCrime->ecrime] = pGlobalCrimeList;
#else
    if (!pGlobalCrimeList)
    {
        pGlobalCrimeList = new BSSimpleList<Crime*>();
        this->GlobalCrimeListArray[apCrime->GetCrimeType()] = pGlobalCrimeList;
    }
    if (!pGlobalCrimeList->IsInList(apCrime))
        pGlobalCrimeList->AddHead(apCrime);
    else
        delete apCrime;
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675290 XB1.2.1 0x824288A0 PC1.2 0x00674D50 PC1.1 0x0065F720 PC1.0 0x0065F970 XB1.0 ?.
Actor* ProcessLists::GetActorRefInHigh(TESFaction* apFaction)
{
    Actor* pretactor = 0;
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist && !plist->IsEmpty() && !pretactor; plist = plist->m_pkNext)
    {
        if (plist->m_item->IsActor())
        {
            Actor* pactor = (Actor*)plist->m_item;
            if (pactor && pactor->GetActorBase(false)->GetFactionRank(apFaction, pactor == pPlayer) > -1)
                pretactor = pactor;
        }
    }
    return pretactor;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675C40 XB1.2.1 0x82429D40 PC1.2 0x00675700 PC1.1 0x00660070 PC1.0 0x006602C0 XB1.0 ?.
bool ProcessLists::IsCrimeinGlobalCrimeList(Actor* apTarget, Actor* apCriminal, Actor* apAwareCrime, TESPackage::CRIME_TYPE aeType, TESForm* apform, SInt32 aiCrimeNumber)
{
    if ((SInt32)aeType > -1 && (SInt32)aeType <= 6)
    {
        BSSimpleList<Crime*>* pGlobalCrimeList = GlobalCrimeListArray[aeType];
        while (pGlobalCrimeList)
        {
            if (!pGlobalCrimeList->GetItem())
                break;
            Crime* pcrime = pGlobalCrimeList->m_item;
            pGlobalCrimeList = pGlobalCrimeList->m_pkNext;
            if (pcrime->GetCrimeType() == aeType && pcrime->GetCriminal() == apCriminal
                && (pcrime->GetCrimeTarget() == (TESObjectREFR*)apTarget || !apTarget)
                && (aiCrimeNumber == -1 || aiCrimeNumber == pcrime->GetCrimeNumber())
                && (!apAwareCrime || pcrime->DoesActorKnowaboutCrime(apAwareCrime)))
                return true;
        }
        return false;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675F40 XB1.2.1 0x8242A0B8 PC1.2 0x00675A00 PC1.1 0x00660360 PC1.0 0x006605B0 XB1.0 ?.
void ProcessLists::AnimateDeadActors()
{
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        if (plist->m_item->IsActor())
        {
            Actor* pactor = (Actor*)plist->m_item;
            if (pactor && pactor->IsDead(false) && (SInt32)pactor->GetActorBase(false)->GetHealth() > 0 && !pactor->GetHavokDeath())
                pactor->GetCurrentAIProcess()->LoadDynamicIdle(pactor);
        }
    }
}

// Reference selected in the console.

// Removes a mobile object from the actor list of its process level.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00674550 XB1.2.1 0x82427260 PC1.2 0x00674010 PC1.1 0x0065EAD0 PC1.0 0x0065ED20 XB1.0 ?.
void ProcessLists::RemoveReference(MobileObject* apActor, PROCESS_TYPE aWhichList)
{
    Interface::GetTargetREFR();
    ReferenceProcessList* pList = GetReferenceProcessList((PROCESS_TYPE)aWhichList);
    ReferenceProcessList* pHigh = &HighReferenceProcessList;
    if (pprevmoblist && (Actor*)apActor == pprevmoblist->m_item)
        pprevmoblist = 0;
    if (pmoblist && (Actor*)apActor == pmoblist->m_item)
        pmoblist = 0;
    if (pList)
        pList->RemoveReference((Actor*)apActor, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006748B0 XB1.2.1 0x82427A28 PC1.2 0x00674370 PC1.1 0x0065EDF0 PC1.0 0x0065F040 XB1.0 ?.
void ProcessLists::AddActorToTempChangeList(MobileObject* apActor)
{
    if (TempShouldMoveList.IsInList((Actor*)apActor))
        return;
    if (!apActor->GetCurrentAIProcess())
        return;
    SInt32 eoldLevel = apActor->GetCurrentAIProcess()->GetProcessLevel();
    SInt32 enewLevel = apActor->GetDesiredProcessLevel();
    bool bDeleted;
    if (((TESObjectREFR*)apActor)->IsDead(false) || eoldLevel != enewLevel || apActor->GetCurrentAIProcess()->IsAFollower()
        || (bDeleted = apActor->GetDelete()) != false || pPlayer->IsSleepingorResting())
    {
        apActor->SetNeedToChangeProcess(true);
        this->TempShouldMoveList.AddHead((Actor*)apActor);
    }
}

// Prints who the high actors are talking to.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00676D90 XB1.2.1 ? PC1.2 0x00676850 PC1.1 0x006616D0 PC1.0 0x00661920 XB1.0 ?.
void ProcessLists::PrintActorsInDialog()
{
    BSSimpleList<MobileObject*>* pNode = (&HighReferenceProcessList)->GetHead();
    if (!pNode)
        return;
    do
    {
        if (!pNode->m_item)
            break;
        Actor* pActor = 0;
        if (pNode->m_item->IsActor())
            pActor = (Actor*)pNode->m_item;
        pNode = pNode->m_pkNext;
        if (pActor && pActor->IsinDialogue() && pActor->GetCurrentAIProcess()->GetTarget()
            && (pActor->GetCurrentAIProcess()->GetTarget())->IsActor())
        {
            TESObjectREFR* pTarget = pActor->GetCurrentAIProcess()->GetTarget();
            if (pTarget)
                Interface::PrintLine("%s %s%", pActor->GetFullName(), "is talking to ", pTarget->GetFullName());
        }
    } while (pNode);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00674E10 XB1.2.1 ? PC1.2 0x006748D0 PC1.1 0x0065F310 PC1.0 0x0065F560 XB1.0 ?.
void ProcessLists::RemoveActorFromTempChangeList(MobileObject* apActor)
{
    if (apActor == pCPLRef)
        pCPLRef = 0;
    TempShouldMoveList.Remove(apActor);
}

// Deletes the projectiles of the high and middle high lists.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00676EE0 XB1.2.1 0x8242CE80 PC1.2 0x006769A0 PC1.1 0x00661820 PC1.0 0x00661A70 XB1.0 ?.
void ProcessLists::KillAllProjectiles()
{
    for (BSSimpleList<MobileObject*>* pmobList = (&HighReferenceProcessList)->GetHead(); pmobList; pmobList = pmobList->m_pkNext)
    {
        MobileObject* pmob = (MobileObject*)pmobList->m_item;
        MagicProjectile* pprojectile = dynamic_cast<MagicProjectile*>(pmob);
        if (pprojectile)
            pprojectile->SetDelete(true);
        else
        {
            ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pmob);
            if (parrow)
                parrow->SetDelete(true);
        }
    }
    for (BSSimpleList<MobileObject*>* pmobList = (&MiddleHighReferenceProcessList)->GetHead(); pmobList; pmobList = pmobList->m_pkNext)
    {
        MobileObject* pmob = (MobileObject*)pmobList->m_item;
        ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pmob);
        if (parrow)
            parrow->SetDelete(true);
    }
}

// GLOBAL PC1.2.1 0x00B36CD8 XB1.2.1 ? PC1.2 0x00B36CD8 PC1.1 0x00AF5A2C PC1.0 0x00ADCB60 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShaderShadowUpdateDistance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00674E40 XB1.2.1 0x82428288 PC1.2 0x00674900 PC1.1 0x0065F340 PC1.0 0x0065F590 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* ProcessLists::GetActorTargetinganObject(UInt32 aId, Actor* apActorPickup)
{
    BSSimpleList<TESObjectREFR*>* preflist = 0;
    for (SInt32 i = 0; i < 4; i++)
    {
        BSSimpleList<MobileObject*>* plist;
        if (i == 0)
            plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
        else
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        for (; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            if (!plist->m_item->IsActor())
                continue;
            if (!plist->GetItem())
                continue;
            Actor* pactor = (Actor*)plist->m_item;
            if (pactor->GetCurrentAIProcess())
                pactor->GetCurrentAIProcess()->ClearObjectFromAquireList(aId);
            if (!pactor->GetCurrentTarget() || pactor->GetCurrentTarget()->GetFormID() != aId || apActorPickup == pactor)
                continue;
            if (!preflist)
                preflist = new BSSimpleList<TESObjectREFR*>;
            if (preflist->m_item)
            {
                BSSimpleList<TESObjectREFR*>* pkTmp = new BSSimpleList<TESObjectREFR*>(preflist->m_item);
                pkTmp->m_pkNext = preflist->m_pkNext;
                preflist->m_pkNext = pkTmp;
            }
            preflist->m_item = pactor;
        }
    }
    return preflist;
}

// Clears run-once packages flagged for reset and remounts riders.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00675FC0 XB1.2.1 0x8242AB60 PC1.2 0x00675A80 PC1.1 0x006609C0 PC1.0 0x00660C10 XB1.0 ?.
void ProcessLists::PutActorsonHorsesIfRiding()
{
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            return;
        Actor* pactor = 0;
        if (plist->m_item->IsNPC())
            pactor = (Actor*)plist->m_item;
        Creature* phorse = 0;
        BSSimpleList<Actor*>* ptemp = 0;
        while (pactor)
        {
            if (!phorse && pactor->GetCurrentAIProcess())
            {
                TESPackage* ppackage = pactor->GetCurrentAIProcess()->GetPackageThatIsRunning();
                if (ppackage)
                {
                    if (ppackage->GetHorseFlag())
                    {
                        pactor->GetCurrentAIProcess()->ShouldActorRideHorse(pactor, 0);
                        pactor->GetCurrentAIProcess()->SetRunOncePackage(0);
                    }
                }
            }
            phorse = pactor->GetHorse();
            if (phorse)
                pactor->PlaceActorOnHorse(phorse);
            if (!ptemp || !ptemp->GetItem())
                break;
            pactor = 0;
            if (ptemp->m_item->IsNPC())
                pactor = ptemp->m_item;
            ptemp = ptemp->m_pkNext;
            while (pactor && (!pactor->GetCurrentAIProcess() || pactor->GetCurrentAIProcess()->GetProcessLevel()))
            {
                pactor = (ptemp && ptemp->GetItem() && ptemp->m_item->IsNPC()) ? ptemp->m_item : 0;
                if (ptemp)
                    ptemp = ptemp->m_pkNext;
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006761A0 XB1.2.1 0x8242AE40 PC1.2 0x00675C60 PC1.1 0x00660B80 PC1.0 0x00660DD0 XB1.0 ?.
void ProcessLists::BuildFollowerListRecursive(Actor* apActor, BSSimpleList<Actor*>& aReturnList)
{
    ExtraFollower* pfollow = apActor->GetExtra()->GetFollowerExtra();
    if (pfollow)
    {
        BSSimpleList<Actor*>* pfollowList = pfollow->pActorlist;
        while (pfollowList && !pfollowList->IsEmpty())
        {
            Actor* pactor = (Actor*)pfollowList->m_item;
            if (!aReturnList.IsInList(pactor))
            {
                aReturnList.AddHead(pactor);
                BuildFollowerListRecursive(pactor, aReturnList);
            }
            pfollowList = pfollowList->m_pkNext;
        }
    }
    for (BSSimpleList<MobileObject*>* plist = (&HighReferenceProcessList)->GetHead(); plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        if (!plist->GetItem()->IsActor())
            continue;
        Actor* pactor = (Actor*)plist->GetItem();
        if (!pactor->GetCurrentPackage())
            continue;
        if (pactor->GetCurrentPackage()->GetPackType() != 2 && pactor->GetCurrentPackage()->GetPackType() != 7)
            continue;
        if (pactor->GetCurrentPackageTarget() != apActor)
            continue;
        if (aReturnList.IsInList(pactor))
            continue;
        aReturnList.AddHead(pactor);
        BuildFollowerListRecursive(pactor, aReturnList);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00676480 XB1.2.1 0x8242B380 PC1.2 0x00675F40 PC1.1 0x00660E30 PC1.0 0x00661080 XB1.0 ?.
Actor* ProcessLists::FindOwnerSellsObject(TESObjectREFR* pRef)
{
    Actor* pSeller = 0;
    for (BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); plist && plist->GetItem() && !pSeller; plist = plist->m_pkNext)
    {
        Actor* pactor = 0;
        if (plist->m_item->IsActor())
            pactor = (Actor*)plist->m_item;
        BSSimpleList<Actor*>* ptemp = 0;
        while (pactor)
        {
            if (pRef->IsAnOwner(pactor, true)
                && pactor->GetActorBase(false)->SellBuysItem(pRef->GetObjectReference()))
                pSeller = pactor;
            if (!ptemp || !ptemp->GetItem())
                break;
            pactor = 0;
            if (ptemp->m_item->IsActor())
                pactor = ptemp->m_item;
            ptemp = ptemp->m_pkNext;
            while (ptemp)
            {
                if (!pactor)
                    break;
                if (pactor->GetCurrentAIProcess() && !pactor->GetCurrentAIProcess()->GetProcessLevel())
                    break;
                pactor = (ptemp && ptemp->GetItem() && ptemp->m_item->IsActor()) ? ptemp->m_item : 0;
                if (!ptemp)
                    break;
                ptemp = ptemp->m_pkNext;
            }
        }
    }
    return pSeller;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00677A90 XB1.2.1 0x8242F420 PC1.2 0x00677550 PC1.1 0x00662B80 PC1.0 0x00662DD0 XB1.0 ?.
void ProcessLists::RebuildActorsCloseToPlayer()
{
    ActorsCloseToPlayer.RemoveAll();
    BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    Actor* pactor = 0;
    for (; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        if (plist->m_item->IsActor())
            pactor = (Actor*)plist->m_item;
        if (!pactor)
            continue;
        float fdistancefromplayer = pactor->GetDistanceFromReference(pPlayer, false);
        if (fdistancefromplayer < fShaderShadowUpdateDistance.uValue.f && !g_processManager.ActorsCloseToPlayer.IsInList(pactor))
            g_processManager.ActorsCloseToPlayer.AddHead(pactor);
    }
}

// Youngest unfinished shader hit effect playing on a reference.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00677C70 XB1.2.1 0x8242F808 PC1.2 0x00537D60 PC1.1 0x0048E340 PC1.0 0x00662EE0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00679120 XB1.2.1 0x8242C888 PC1.2 0x00678CC0 PC1.1 0x00663A10 PC1.0 0x00663B80 XB1.0 ?.
MagicShaderHitEffect* ProcessLists::FindActiveShaderHitEffect(TESObjectREFR* apEffectTarget)
{
    MagicShaderHitEffect* pBest = 0;
    float effectAge = 3.402823466e+38F;
    BSSimpleList<NiPointer<BSTempEffect> >* pelist = &MagicEffectList;
    bool bEmpty = !pelist->m_pkNext && pelist->m_item == NiPointer<BSTempEffect>(0);
    if (!bEmpty)
    {
        for (BSSimpleList<NiPointer<BSTempEffect> >* pNode = (BSSimpleList<NiPointer<BSTempEffect> >*)&MagicEffectList; pNode; pNode = pNode->m_pkNext)
        {
            NiRefObject* pObject = pNode->GetItem();
            if (!NiObject::IsKindOf(&MagicShaderHitEffect::ms_RTTI, (NiObject*)pObject))
                continue;
            MagicShaderHitEffect* pactiveEffect = (MagicShaderHitEffect*)pObject;
            MagicShaderHitEffect* pEffect = pactiveEffect;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: an effect with its texture shader beats a newer one without.
            if (pEffect->GetTarget() != (TESObjectREFR*)apEffectTarget || pEffect->GetWeaponEnchantment())
                continue;
            if (pEffect->BSTempEffect::GetAge() < effectAge
                || (pBest && pBest->GetEffectShader()->IsFlagSet(TESEffectShader::DISABLE_TEXTURE_SHADER) && !pEffect->GetEffectShader()->IsFlagSet(TESEffectShader::DISABLE_TEXTURE_SHADER)))
#else
            if (pEffect->GetTarget() != (TESObjectREFR*)apEffectTarget)
                continue;
            if (pEffect->BSTempEffect::GetAge() < effectAge && !pEffect->GetWeaponEnchantment())
#endif
            {
                pBest = pEffect;
                effectAge = pEffect->BSTempEffect::GetAge();
            }
        }
    }
    return pBest;
}

// Returns a new list of the actors who can witness a crime, which the caller deletes.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067A290 XB1.2.1 0x82428B68 PC1.2 0x00679E30 PC1.1 0x006644A0 PC1.0 0x00664610 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* ProcessLists::SendCrimetoHighList(Crime* apCrime)
{
    BSSimpleList<TESObjectREFR*>* preflist = 0;
    BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    Actor* pcriminal = apCrime->GetCriminal();
    if (pcriminal)
    {
        bool bGone = pcriminal->GetDisabled() || pcriminal->GetDelete() || pcriminal->IsDead(true);
        if (bGone)
            return 0;
        if ((SInt32)pcriminal->GetCurrentAIProcess()->GetNumberGuardsArresting() > 0)
        {
            SInt32 iguards = IsActorTargetingREFinPackage(pcriminal, PTYPE_ALARM, 0)->ItemsInList();
            pcriminal->GetCurrentAIProcess()->SetNumberGuardsArresting(iguards);
        }
    }
    while (plist && !plist->IsEmpty())
    {
        if (!plist->m_item->IsActor())
        {
            plist = plist->m_pkNext;
            continue;
        }
        Actor* pactor = (Actor*)plist->m_item;
        if (!pactor || pactor->IsUnConscious() || pactor->IsParalyzed() || pactor == pcriminal
            || pactor->IsDead(false) || pactor->GetDisabled())
        {
            plist = plist->m_pkNext;
            continue;
        }
        bool blinesight;
        if (pactor->GetDetectionLevelAgainstActor(0, pcriminal, blinesight, 0, 0, 0) <= 0)
        {
            plist = plist->m_pkNext;
            continue;
        }
        if (!preflist)
            preflist = new BSSimpleList<TESObjectREFR*>;
        preflist->AddHead(pactor);
        plist = plist->m_pkNext;
    }
    if (preflist)
        preflist->Sort(ProcessLists::DistanceListCompareFn);
    return preflist;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00675D50 XB1.2.1 0x82429DF8 PC1.2 0x00675810 PC1.1 0x00660180 PC1.0 0x006603D0 XB1.0 ?.
void ProcessLists::StopCombatandAlarmonActor(Actor* apActor, bool bNotAlarm)
{
    if (apActor && apActor->GetCurrentAIProcess())
    {
        apActor->GetCurrentAIProcess()->ModNumberGuardsArresting(-(SInt32)apActor->GetCurrentAIProcess()->GetNumberGuardsArresting());
        if (apActor == pPlayer)
            pPlayer->bBeingChased = false;
    }
    for (SInt32 i = 0; i < 4; i++)
    {
        ReferenceProcessList* pList;
        if (i == 0)
            pList = GetReferenceProcessList(PROCESS_TYPE_HIGH);
        else if (i == 1)
            pList = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
        else if (i == 2)
            pList = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW);
        else
            pList = GetReferenceProcessList(PROCESS_TYPE_LOW);
        for (BSSimpleList<MobileObject*>* plist = pList->GetHead(); plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            if (!plist->m_item->IsActor())
                continue;
            Actor* pactor = (Actor*)plist->m_item;
            if (!pactor)
                continue;
            if (pactor->IsInCombat(true))
            {
                if (i <= 1)
                    pactor->StopCombat(apActor);
                else
                    pactor->EndInterruptPackage();
            }
            else if (!bNotAlarm && pactor->IsAlarmed() && pactor->GetCurrentPackage()->GetPackageTarget())
            {
                TESPackage* pPackage = pactor->GetCurrentPackage();
                TESObjectREFR* pTarget = pPackage->GetPackageTarget()->GetTargReference();
                if (pTarget == apActor || !apActor)
                {
                    pactor->EndInterruptPackage();
                    pactor->GetCurrentAIProcess()->ClearActionHeadTrackTarget();
                }
            }
        }
    }
}

extern bool bClosingAllSupportMenus;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067A420 XB1.2.1 0x82428DB8 PC1.2 0x00679FC0 PC1.1 0x00664620 PC1.0 0x00664790 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* ProcessLists::SendActorsYellAlarm(Crime* apCrime, BSSimpleList<TESObjectREFR*>* apDoorList)
{
    BSSimpleList<TESObjectREFR*>* preflist = new BSSimpleList<TESObjectREFR*>;
    Actor* apCriminal = apCrime->GetCriminal();
    TESObjectCELL* pcrimcell = apCriminal->GetParentCell();
    TESWorldSpace* pcrimworld = apCriminal->GetWorldSpace();
    apCrime->breported = true;
    float fdistance;
    if (apCriminal)
    {
        for (SInt32 i = 0; i < 4; i++)
        {
            BSSimpleList<MobileObject*>* plist;
            if (i == 0)
                plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
            else if (i == 1)
                plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
            else if (i == 2)
                plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
            else
                plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
            while (plist && plist->GetItem())
            {
                Actor* pactor = 0;
                if (plist->m_item->IsActor())
                    pactor = (Actor*)plist->m_item;
                plist = plist->m_pkNext;
                BSSimpleList<Actor*>* ptemp = 0;
                while (pactor)
                {
                    if ((pactor->IsDead(false) || pactor->GetDisabled() || pactor->GetDelete() || pactor->IsDead(false)) == false)
                    {
                        TESObjectCELL* pactorcell = pactor->GetParentCell();
                        TESWorldSpace* pactorworld = pactor->GetWorldSpace();
                        AlarmPackage* pbasepack = (AlarmPackage*)pactor->GetCurrentPackage();
                        if (!(pbasepack && pbasepack->GetPackType() == 0xF && pbasepack->IsCrimeInList(apCrime)))
                        {
                            if ((pactorcell && pactorcell == pcrimcell)
                                || (pcrimworld == pactorworld && ((pactorcell && !pactorcell->GetInterior()) || (pcrimcell && !pcrimcell->GetInterior()))))
                            {
                                fdistance = pactor->GetDistanceFromReference(apCriminal, 0);
                                if (fdistance <= (float)iCrimeAlarmRecDistance.uValue.i)
                                    preflist->AddHead(pactor);
                            }
                            else for (BSSimpleList<TESObjectREFR*>* pitem = apDoorList; pitem && pitem->GetItem(); pitem = pitem->m_pkNext)
                            {
                                DoorTeleportData* pTel = pitem->m_item->GetTeleport();
                                if (!pTel)
                                    continue;
                                TESObjectREFR* pDoorRef = pTel->GetLinkedDoor();
                                if (pDoorRef->GetParentCell() != pactorcell)
                                {
                                    if (pDoorRef->GetParentCell() || pDoorRef->GetWorldSpace() != pactor->GetWorldSpace())
                                        continue;
                                }
                                fdistance = pactor->GetDistanceFromReference(pDoorRef, 0);
                                if (fdistance <= (float)iCrimeAlarmRecDistance.uValue.i)
                                {
                                    preflist->AddHead(pactor);
                                    break;
                                }
                            }
                        }
                    }
                    if (!ptemp || !ptemp->GetItem())
                        break;
                    pactor = 0;
                    if (ptemp->m_item->IsActor())
                        pactor = ptemp->m_item;
                    ptemp = ptemp->m_pkNext;
                }
            }
        }
        if (preflist)
            preflist->Sort(ProcessLists::DistanceListCompareFn);
    }
    return preflist;
}

// Clears the target and location of a created package that point to a reference. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void ClearPackageReference(TESPackage* apPackage, TESObjectREFR* apRef, Actor* apActor)
{
    if (apPackage && apPackage->GetIsCreated() && apPackage->GetPackType() != PTYPE_COMBAT)
    {
        if (apPackage->GetPackageTarget() && apPackage->GetPackageTarget()->GetTargReference() == apRef)
            apPackage->SetPackageTarget(0);
        if (apPackage->GetLocationReference(apActor) == apRef)
            apPackage->SetPackageLocation(0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006758E0 XB1.2.1 0x82429820 PC1.2 0x006753A0 PC1.1 0x0065FD30 PC1.0 0x0065FF80 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* ProcessLists::IsActorTargetingREFinPackage(TESObjectREFR* apActor, PTYPE apType, bool bOnlyHigh)
{
    BSSimpleList<TESObjectREFR*>* preflist = 0;
    for (SInt32 i = 0; i < 4; i++)
    {
        BSSimpleList<MobileObject*>* plist;
        if (i == 0)
            plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
        else if (i == 3)
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        else
            continue;
        while (plist && plist->m_item && !(bOnlyHigh && i))
        {
            Actor* pmob = (Actor*)plist->m_item;
            if (pmob->IsActor())
            {
                if (pmob->IsInCombat(true) && apType == PTYPE_COMBAT)
                {
                    TESPackage* pbasepack = pmob->GetPackageSetAsPcurrent();
                    CombatController* ppack = 0;
                    if (pbasepack->GetPackType() == PTYPE_COMBAT)
                        ppack = (CombatController*)pbasepack;
                    if (bOnlyHigh)
                    {
                        if (ppack && ppack->GetTarget() == apActor)
                        {
                            if (!preflist)
                                preflist = new BSSimpleList<TESObjectREFR*>;
                            if (i == 2 && (pmob->IsCreature() || !pmob->GetRefPersists()))
                                pmob->StopCombat(0);
                            else
                                preflist->AddHead(pmob);
                        }
                    }
                    else if (ppack && ppack->IsActoraCombatTarget((Actor*)apActor))
                    {
                        if (!preflist)
                            preflist = new BSSimpleList<TESObjectREFR*>;
                        if (i == 2 && (pmob->IsCreature() || !pmob->GetRefPersists()))
                            pmob->StopCombat(0);
                        else
                            preflist->AddHead(pmob);
                    }
                }
                else
                {
                    TESPackage* pbasepack = pmob->GetCurrentPackage();
                    if (pbasepack && (pmob->IsActoraGuard() || apType != PTYPE_ALARM)
                        && (Actor*)pmob->GetCurrentAIProcess()->GetTarget() == apActor && (SInt8)pbasepack->GetPackType() == (SInt32)apType)
                    {
                        if (!preflist)
                            preflist = new BSSimpleList<TESObjectREFR*>;
                        preflist->AddHead(pmob);
                    }
                }
            }
            plist = plist->m_pkNext;
        }
    }
    return preflist;
}

// Sends the player's horse and the waiting followers to a jail marker or door.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006765F0 XB1.2.1 0x8242B5B8 PC1.2 0x006760B0 PC1.1 0x00660FB0 PC1.0 0x00661200 XB1.0 ?.
void ProcessLists::MoveActorsToJailMarker(TESObjectREFR* apDoor, TESObjectREFR* apMarkercheck, bool abSetWaiting)
{
    TESObjectREFR* pInsideprison = apDoor;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2)
    bool bInSEWorld = pPlayer->bInSEWorld;
    if (bInSEWorld)
        return;
#endif
    if (pPlayer->GetHorse() || pPlayer->pLastRiddenHorse)
    {
        if (pInsideprison)
        {
            float fdist = 0.0f;
            NiPoint3 point;
            pPlayer->PlaceHorseAtMarker(pInsideprison, fdist, point);
            if (pPlayer->pLastRiddenHorse)
            {
                TESPackage* ppack = new TESPackage();
                ppack->SetPackType(PTYPE_WANDER);
                ppack->PackData.iPackFlags |= 6;
                PackageLocation* ploc = new PackageLocation();
                ploc->SetLocType(PLT_REFERENCE);
                ploc->SetLocReference(pPlayer->pLastRiddenHorse);
                ppack->SetPackageLocation(ploc);
                if (ploc)
                    delete ploc;
                ppack->CalculateProcedureType();
                pPlayer->pLastRiddenHorse->PutCreatedPackage(ppack, true, true);
            }
        }
        else if (pPlayer->pLastRiddenHorse)
        {
            pPlayer->pLastRiddenHorse->EndInterruptPackage();
            pPlayer->pLastRiddenHorse->GetCurrentAIProcess()->SetProcedureIndexRunning(0);
        }
    }
    for (SInt32 i = 0; i < 4; i++)
    {
        BSSimpleList<MobileObject*>* plist;
        if (i == 0)
            plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
        else
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        BSSimpleList<MobileObject*>* phead = plist;
        while (plist && plist->GetItem())
        {
            Actor* pactor = 0;
            if (plist->GetItem()->IsActor())
                pactor = (Actor*)plist->GetItem();
            plist = plist->m_pkNext;
            if (!pactor)
                continue;
            if (pPlayer->IsActorFollowingEscortingPlayer(pactor, 1) && pInsideprison)
            {
                pactor->WaitforPlayerAtJailMarker(pInsideprison, abSetWaiting);
                if (pactor->GetCurrentProccesType() != i)
                    plist = phead;
                continue;
            }
            if (!pactor->IsWaiting())
                continue;
            TESPackage* ppack = pactor->GetCurrentAIProcess()->GetPackageThatIsRunning();
            if (!((ppack->PackData.iPackFlags >> 16) & 1) || !apMarkercheck)
                continue;
            DoorTeleportData* ptel = apMarkercheck->GetTeleport()->GetLinkedDoor()->GetTeleport();
            if (ptel && pactor->GetDistanceFromPoint(ptel->GetTeleportPosition()) < 200.0f)
                ppack->SetWaiting(false);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067A8C0 XB1.2.1 0x8242BE60 PC1.2 0x0067A300 PC1.1 0x00664930 PC1.0 0x00664AA0 XB1.0 ?.
void ProcessLists::RemoveTempEffectsForCell(TESObjectCELL* apCell)
{
    BSSimpleList<NiPointer<BSTempEffect> >* pelist;
    if (!GlobalTempEffectList.IsEmpty())
    {
        pelist = &GlobalTempEffectList;
        BSSimpleList<NiPointer<BSTempEffect> >* plastlist = 0;
        while (pelist)
        {
            if (pelist->IsEmpty())
                break;
            BSTempEffect* pEffect = pelist->GetItem();
            if (pEffect->GetCell() == apCell)
            {
                if (plastlist)
                {
                    plastlist->Remove(pEffect);
                    pelist = plastlist->m_pkNext;
                }
                else
                    pelist->RemoveHead();
            }
            else
            {
                plastlist = pelist;
                pelist = pelist->m_pkNext;
            }
        }
    }
    if (!MagicEffectList.IsEmpty())
    {
        pelist = &MagicEffectList;
        BSSimpleList<NiPointer<BSTempEffect> >* plastlist = 0;
        while (pelist)
        {
            if (pelist->IsEmpty())
                break;
            BSTempEffect* pEffect = pelist->GetItem();
            if (pEffect->GetCell() == apCell)
            {
                if (plastlist)
                {
                    plastlist->Remove(pEffect);
                    pelist = plastlist->m_pkNext;
                }
                else
                    pelist->RemoveHead();
            }
            else
            {
                plastlist = pelist;
                pelist = pelist->m_pkNext;
            }
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00679A70 XB1.2.1 0x8242DA70 PC1.2 0x00679610 PC1.1 0x00661C20 PC1.0 0x00661E70 XB1.0 ?.
void ProcessLists::Update3DAfterResting()
{
    if (bClosingAllSupportMenus)
        return;
    for (SInt32 i = 0; i < 4; i++)
    {
        BSSimpleList<MobileObject*>* plist;
        if (i == 0)
            plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
        else
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        BSSimpleList<MobileObject*>* pheadlist = plist;
        while (plist && plist->GetItem())
        {
            Actor* pactor = 0;
            if (plist->m_item->IsActor())
                pactor = (Actor*)plist->m_item;
            plist = plist->m_pkNext;
            BSSimpleList<Actor*>* ptemp = 0;
            while (pactor)
            {
                if (pactor->Get3D() && (!pactor->GetParentCell() || !tes->IsCellLoaded(pactor->GetParentCell(), false)))
                    pactor->Set3D(0);
                else if (!pactor->Get3D() && !pModelLoader->IsReferenceQueued(pactor) && !pactor->GetDisabled()
                    && !pactor->GetDelete() && pactor->GetParentCell() && tes->IsCellLoaded(pactor->GetParentCell(), true))
                {
                    pactor->GetParentCell()->AddReference(pactor);
                    // Adding the reference can change the list, so start over.
                    plist = pheadlist;
                }
                if (!ptemp || !ptemp->GetItem())
                    break;
                pactor = 0;
                if (ptemp->m_item->IsActor())
                    pactor = ptemp->m_item;
                ptemp = ptemp->m_pkNext;
            }
        }
    }
    tes->CreateFurnitureList();
    PlaceActorsinBedsOrChairs();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00679C10 XB1.2.1 0x8242E0B8 PC1.2 0x006797B0 PC1.1 0x00662230 PC1.0 0x00662480 XB1.0 ?.
void ProcessLists::ReferDestructorNullOut(TESObjectREFR* apActor)
{
    if (apActor->IsActor())
    {
        if (pPlayer->GetExtra()->GetFollowerExtra() && pPlayer->GetExtra()->GetFollowerExtra()->pActorlist)
            pPlayer->GetExtra()->GetFollowerExtra()->pActorlist->Remove((Actor*)apActor);
        if (pPlayer->GetCurrentAIProcess())
        {
            pPlayer->GetCurrentAIProcess()->RemoveDetectionActor((Actor*)apActor);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.2 also forgets the actor in dead-detection lists
            pPlayer->GetCurrentAIProcess()->RemoveActorFromDeadList((Actor*)apActor);
#endif
        }
        if (pPlayer->GetDialogueItemTarget() == apActor)
            pPlayer->SetDialogueItemTarget(0);
    }
    for (SInt32 i = 0; i < 5; i++)
    {
        BSSimpleList<MobileObject*>* plist;
        if (i == 0)
            plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
        else if (i == 1)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
        else if (i == 2)
            plist = GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
        else if (i == 3)
            plist = GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
        else
            plist = (BSSimpleList<MobileObject*>*)&TempShouldMoveList;
        for (; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
        {
            if (!plist->m_item->IsActor())
                continue;
            Actor* pactor = (Actor*)plist->m_item;
            if (!pactor)
                continue;
            BaseProcess* pproc = pactor->GetCurrentAIProcess();
            if (pactor->GetDialogueItemTarget() == apActor)
            {
                pactor->SetDialogueItemTarget(0);
                if (pproc)
                {
                    pproc->SetGreetingFlag(0);
                    pproc->ClearMovementStoped();
                }
            }
            if (apActor->IsActor())
            {
                pactor->RemoveDispostionModifierForActor((Actor*)apActor);
                if (!pproc)
                    continue;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                pproc->RemoveActorFromDeadList((Actor*)apActor);
#endif
            }
            if (!pproc)
                continue;
            TESPackage* pCurrentrunning = pactor->GetCurrentAIProcess()->GetPackageThatIsRunning();
            TESPackage* pbasepack = pactor->GetPackageSetAsPcurrent();
            ClearPackageReference(pCurrentrunning, apActor, pactor);
            ClearPackageReference(pbasepack, apActor, pactor);
            if (i < 2)
            {
                pproc->RemoveDetectionActor((Actor*)apActor);
                SpectatorPackage* pspecpack = dynamic_cast<SpectatorPackage*>(pactor->GetCurrentAIProcess()->GetPackageThatIsRunning());
                if (pspecpack && pspecpack->pSpecEvent && pspecpack->pSpecEvent->GetLookAtActor() == (TESForm*)apActor)
                    pspecpack->pSpecEvent->SetLookAtActor(0);
                if (pactor->GetCurrentPackageTarget() == apActor
                    || (pproc->GetRunOncePackage() && ((TESPackage*)pproc->GetRunOncePackage())->pPackTarg
                        && ((TESPackage*)pproc->GetRunOncePackage())->GetPackageTarget()->GetTargReference() == apActor))
                {
                    if (pactor->IsinDialogue())
                        pactor->EndDialogue();
                    else if (pactor->GetCurrentPackage()->GetIsCreated())
                        pactor->EndInterruptPackage();
                    else
                    {
                        pproc->pCurrentPackage = 0;
                        pproc->SetRunOncePackage(0);
                    }
                }
                pactor->CheckDeletedCaster(apActor->GetMagicCaster());
                if (i < 1)
                    pproc->RemoveHeadTrackTarget(apActor);
            }
            pproc->ClearObjectFromAquireList(apActor);
            ExtraPackage* pextrapack = (ExtraPackage*)pactor->GetExtra()->GetExtraData(EXTRA_PACKAGE);
            if (pextrapack && pextrapack->pTarg == apActor)
                pextrapack->pTarg = 0;
            if (pactor->pMyKiller == apActor)
                pactor->pMyKiller = 0;
            if (pactor->IsFleeing(false))
            {
                TESPackage* pcurrentpack = pactor->GetCurrentPackage();
                if (pcurrentpack && pcurrentpack->GetPackType() == PTYPE_FLEE && ((FleePackage*)pcurrentpack)->pActorRunTo == apActor)
                    ((FleePackage*)pcurrentpack)->pActorRunTo = 0;
                pactor->RemoveFleeTarget((Actor*)apActor);
            }
            if (pactor->IsInCombat(true))
            {
                CombatController* pcombat = pactor->GetCombatController();
                if (pcombat)
                {
                    pcombat->RemoveTarget((Actor*)apActor);
                    pcombat->CheckRemoveAlly((Actor*)apActor);
                }
            }
            pactor->GetExtra()->RemoveFollower((Actor*)apActor);
            if (pproc->GetTarget() == apActor)
                pproc->SetTarget(0);
            if (pactor->GetCurrentTarget() == apActor)
                pactor->SetCurrentTarget(0);
            if (pactor->GetHorse() == apActor)
                pactor->SetHorse(0);
            if (pactor->GetCurrentAIProcess() && apActor->IsActor())
            {
                if (pactor->GetCurrentAIProcess()->GetDesiredTarget() == static_cast<MagicTarget*>((Actor*)apActor))
                    pactor->GetCurrentAIProcess()->SetDesiredTarget(0);
                if (!pactor->GetCurrentAIProcess()->GetProcessLevel() && ((HighProcess*)pactor->GetCurrentAIProcess())->GetDialogTarget() == (Actor*)apActor)
                    ((HighProcess*)pactor->GetCurrentAIProcess())->pDialogTarget = 0;
            }
            if (pactor->pCurrentProcess->GetPackageThatIsRunning() && pactor->pCurrentProcess->GetPackageThatIsRunning()->pPackLoc
                && pactor->pCurrentProcess->GetPackageThatIsRunning()->pPackLoc->GetLocReference() == apActor)
                pactor->GetCurrentPackage()->GetPackageLocation()->SetLocReference(0);
            if (pactor->pCurrentProcess && pactor->pCurrentProcess->pCurrentPackage && pactor->pCurrentProcess->pCurrentPackage->pPackLoc
                && pactor->pCurrentProcess->pCurrentPackage->pPackLoc->GetLocReference() == apActor)
                pactor->GetCurrentAIProcess()->pCurrentPackage->GetPackageLocation()->SetLocReference(0);
            if (pproc->GetCurrentFurniture() == apActor)
            {
                pproc->GetFurnitureMarker()->SetHeading(0.0f);
                pproc->GetFurnitureMarker()->SetNumber(0);
                pproc->GetFurnitureMarker()->SetPosition(NiPoint3::ZERO);
                pproc->SetFurniture(0, 0x7F, pactor->GetCurrentAIProcess()->GetFurnitureMarker());
            }
        }
    }
    RemoveActorCloseToPlayer((Actor*)apActor);
}


// Updates the actors of the list: refreshes each one's extra data, updates the living ones and kills (life state 2)
// the ones whose health is gone, removing those that still have a process.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00675310 XB1.2.1 0x82428978 PC1.2 0x00674DD0 PC1.1 0x0065F7A0 PC1.0 0x0065F9F0 XB1.0 ?.
void ProcessLists::InitPackageLocations()
{
    ReferenceProcessList& kActors = *GetReferenceProcessList(PROCESS_TYPE_LOW);
    BSSimpleList<MobileObject*>* plist = kActors.GetHead();
    BSSimpleList<MobileObject*>* pprevlist = 0;
    while (plist && !plist->IsEmpty())
    {
        // A non-actor entry is never skipped.
        if (!plist->m_item->IsActor())
            continue;
        Actor* pactor = (Actor*)plist->m_item;
        if (!pactor)
            continue;
        Script::InitActionList(pactor, pactor->GetExtra());
        if (!pactor->GetDelete() && pactor->GetObjectReference() && pactor->GetActorValue(ActorValue::HEALTH) > 0)
            pactor->InitPackageLocations();
        else
        {
            if (!pactor->GetDelete() && pactor->GetObjectReference() && pactor->GetActorValue(ActorValue::HEALTH) <= 0)
                pactor->SetLifeState(ACTOR_LIFE_STATE_DEAD);
            if (pactor->GetCurrentAIProcess())
            {
                kActors.RemoveReference(pactor, pprevlist);
                plist = pprevlist ? pprevlist->m_pkNext : kActors.GetHead();
                continue;
            }
        }
        pprevlist = plist;
        plist = plist->m_pkNext;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00678750 XB1.2.1 0x8242A1B8 PC1.2 0x006782F0 PC1.1 0x006603D0 PC1.0 0x00660620 XB1.0 ?.
void ProcessLists::PlaceActorsinBedsOrChairs()
{
    BSSimpleList<MobileObject*>* plist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    BSSimpleList<TESObjectREFR*>* pTesList = tes->GetBedChairList();
    bool bplacedActor = false;
    if (plist)
    {
        for (; plist && plist->m_item; plist = plist->m_pkNext)
        {
            Actor* pactor = plist->m_item->IsActor() ? (Actor*)plist->m_item : 0;
            if (pactor && pactor->IsNpc() && !pactor->GetSitSleepState() && !pactor->GetCurrentAIProcess()->GetProcessLevel())
            {
            pactor->UpdateTimedSystems(fSystemTimeClock);
            TESForm* pactorspace = pactor->GetSpace();
            bool bSleep = false;
            PackageLocation* ploc = pactor->GetCurrentPackageLocation();
            TESObjectREFR* ptargetref = pactor->GetCurrentPackageTarget();
            TESPackage* pcurrentpack = pactor->GetCurrentPackage();
            TESObjectREFR* plocref = 0;
            if (ploc)
                plocref = ploc->GetLocReference();
            FurnitureMark* pmarker = pactor->GetCurrentAIProcess()->GetFurnitureMarker();
            SInt32 index = -1;
            TESObjectREFR* pObject = 0;
            if (ptargetref && ptargetref->IsFurniture() && ptargetref->GetSpace() == pactorspace)
                pObject = ptargetref;
            else if (plocref && plocref->IsFurniture() && plocref->GetSpace() == pactorspace)
                pObject = plocref;
            if (pObject)
            {
                TESObjectREFR* pFurObject = pObject;
                if (((TESFurniture*)pFurObject->GetObjectReference())->CanSleepOn())
                    bSleep = true;
                index = pFurObject->GetFirstFreeMarkerIndex();
                if (index == -1 || !pFurObject->GetMarkerAtIndex(index, *pmarker))
                    continue;
            }
            else
            {
                if (!pcurrentpack)
                    continue;
                if (pcurrentpack->GetPackType() == 4 && pcurrentpack->IsActorAtLocation(pactor, false, -1.0f))
                {
                    if (!pactor->IsSleeping())
                        pactor->GetCurrentAIProcess()->SetProcedureIndexRunning(1);
                    while (pTesList && !pTesList->IsEmpty() && !pObject)
                    {
                        TESObjectREFR* pFurniture = pTesList->m_item;
                        if (pFurniture->GetSpace() == pactorspace
                            && (!pFurniture->GetOwner() || pFurniture->IsAnOwner(pactor, true))
                            && ((TESFurniture*)pFurniture->GetObjectReference())->CanSleepOn())
                        {
                            index = pFurniture->GetFirstFreeMarkerIndex();
                            if (index == -1 || !pFurniture->GetMarkerAtIndex(index, *pmarker))
                            {
                                pTesList->Remove(pFurniture);
                                pTesList = tes->GetBedChairList();
                                continue;
                            }
                            pObject = pFurniture;
                            bSleep = true;
                        }
                        pTesList = pTesList->m_pkNext;
                    }
                }
                else if (pcurrentpack->GetPackType() == 3 && pcurrentpack->IsActorAtLocation(pactor, false, -1.0f))
                {
                    if (!pactor->IsEating())
                    {
                        pactor->GetCurrentAIProcess()->AddToProcedureIndexRunning(pactor, 1);
                        pactor->SetActionComplete(1);
                    }
                    while (pTesList && !pTesList->IsEmpty() && !pObject)
                    {
                        TESObjectREFR* pFurniture = pTesList->m_item;
                        if (pFurniture->GetSpace() == pactorspace && pFurniture
                            && (!pFurniture->GetOwner() || pFurniture->IsAnOwner(pactor, true))
                            && ((TESFurniture*)pFurniture->GetObjectReference())->CanSitOn())
                        {
                            index = pFurniture->GetFirstFreeMarkerIndex();
                            if (index == -1 || !pFurniture->GetMarkerAtIndex(index, *pmarker))
                            {
                                pTesList->Remove(pFurniture);
                                pTesList = tes->GetBedChairList();
                                continue;
                            }
                            pObject = pFurniture;
                            bSleep = false;
                        }
                        pTesList = pTesList->m_pkNext;
                    }
                }
                else
                    continue;
            }
            if (pObject && pactor->Get3D())
            {
            TESFurniture* pFurnitureForm = (TESFurniture*)pObject->GetObjectReference();
            pactor->SetChaseBip(true);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pactor->SetHeading((float)(pmarker->sHeading / 1000.0f));
#else
            pactor->SetHeading((float)(pmarker->sHeading / 1000.0));
#endif
            NiPoint3 markerOffset = pFurnitureForm->GetMarkerTargetOffset(pmarker->cNumber, pactor->GetScale());
            NiMatrix3 rot;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            rot.MakeZRotation((float)(pmarker->sHeading / 1000.0f));
#else
            rot.MakeZRotation((float)(pmarker->sHeading / 1000.0));
#endif
            NiPoint3 kRotated = rot * markerOffset;
            pactor->GetCurrentAIProcess()->iCurrentProcedureIndex = 2;
            pObject->SetMarkerUsed(index, true);
            NiPoint3 MarkerPosition = pmarker->Position + kRotated;
            pactor->SetPosition(MarkerPosition);
            pactor->GetCharController()->SetPosition(pmarker->Position);
            pactor->ModHeading(pFurnitureForm->GetMarkerHeadingOffset(pmarker->cNumber));
            if (bSleep)
            {
                pactor->GetCurrentAIProcess()->SetSitSleepState(pactor, SIT_SLEEP_LOAD_SLEEP_IDLE, pObject, index);
                pactor->GetCurrentAIProcess()->SetProcedureIndexRunning(1);
                pactor->GetCurrentAIProcess()->ProcessRemoveWorn(pactor, 0);
            }
            else
                pactor->GetCurrentAIProcess()->SetSitSleepState(pactor, SIT_SLEEP_LOAD_SIT_IDLE, pObject, index);
            if (pactor->GetCurrentAIProcess()->LoadDynamicIdle(pactor))
            {
                bplacedActor = true;
                if (bSleep)
                {
                    BSFaceGenAnimationData* panimData = pactor->GetFaceAnimationData();
                    if (panimData)
                        panimData->SetDead(true, 0);
                    pactor->GetCurrentAIProcess()->SetSitSleepState(pactor, SIT_SLEEP_IS_SLEEPING, pObject, index);
                }
                else
                    pactor->GetCurrentAIProcess()->SetSitSleepState(pactor, SIT_SLEEP_IS_SITTING, pObject, index);
            }
            else
                pactor->GetCurrentAIProcess()->SetSitSleepState(pactor, SIT_SLEEP_NORMAL, 0, 0x7F);
            }
            }
        }
        if (bplacedActor)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pModelLoader->LoadQueuedPriority(1, false);
#else
            pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_CRITICAL);
#endif
    }
    tes->ClearBedChairList();
}

extern SettingT<GameSettingCollection> fShaderShadowUpdateDistance;
#include "TESShared/BSTimer.h"

// Updates the high process actors over a time skip (loading, waiting, sleeping): processes each actor for the
// elapsed time, heals the living ones while the player rests, counts down detection, and moves the followers that
// still follow the actor along; then disables the excess dead actors.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00677EC0 XB1.2.1 0x824266B8 PC1.2 0x00677A60 PC1.1 0x00662EC0 PC1.0 0x00663030 XB1.0 ?.
void ProcessLists::UpdateHighList(float afDelta, bool abSleeping)
{
    HighProcess::bWanderStarted = 0;
    pmoblist = GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    float fnumber = 0.0f;
    SInt32 iCount = pmoblist->ItemsInList();
    iNumberHighActors = iCount;
    while (pmoblist)
    {
        if (pmoblist->IsEmpty())
            break;
        Actor* pActor = (Actor*)pmoblist->m_item;
        if (!pActor || ((UInt8)(pActor->GetFormFlags() >> 21) & 1))
            continue;
        if (!((UInt8)(pActor->GetFormFlags() >> 5) & 1) && !((UInt8)(pActor->GetFormFlags() >> 11) & 1) && pActor->GetCurrentAIProcess()
            && !pActor->GetCurrentProccesType())
        {
            float fdistancefromplayer = pActor->GetDistanceFromReference(pPlayer, false);
            Actor* pLiving = 0;
            bool bFollowers = true;
            if (pActor->IsActor())
            {
                pLiving = pActor;
                if (pActor->CanSkipActorUpdate())
                {
                    pActor->GetCurrentAIProcess()->CheckforNewPackage(pActor, false);
                    bFollowers = false;
                    ((HighProcess*)pActor->GetCurrentAIProcess())->bSkippedUpdate = 1;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: a skipped update still advances the process time.
                    pActor->GetCurrentAIProcess()->ComputeLastTimeProcessed();
#endif
                }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: an updated actor with 3D and no character controller sets up Havok.
                else if (!pActor->GetCharController() && pActor->Get3D())
                    pActor->InitHavok();
#endif
            }
            if (bFollowers)
                pActor->Process(afDelta);
            if (pLiving && pPlayer->IsSleepingorResting())
            {
                pLiving->RestoreHealth(2.0f);
                pLiving->RestoreMagicka(2.0f, true);
                pLiving->RestoreFatigue(2.0f);
            }
            if (pActor->GetCurrentProccesType())
                pmoblist = 0;
            if (pActor->GetObjectReference() && !pActor->GetCurrentProccesType() && pActor->IsActor() && pActor != pPlayer
                && !pSaveLoadGame->GetLoading())
            {
                if (pActor->GetDetectionTimer() < 0.0f && pActor->GetLifeState() != ACTOR_LIFE_STATE_UNCONSCIOUS && !pActor->IsDead(false))
                {
                    pActor->EvaluateDetection(fnumber);
                    if (pLiving && fdistancefromplayer < *fShaderShadowUpdateDistance.GetFloatPtr())
                        g_processManager.InsertActorCloseToPlayer((Actor*)pLiving, fdistancefromplayer);
                    fnumber = (float)(UInt32)iCount * 0.25f * appTimer.GetSeconds() + fnumber;
                }
                else
                    pActor->ReduceDetectionTimer();
            }
            ExtraDataList* pExtra;
            ExtraFollower* pfollow;
            if (bFollowers && (pExtra = pActor->GetExtra()) != 0 && (pfollow = pExtra->GetFollowerExtra()) != 0)
            {
                BSSimpleList<Actor*>* ptemp = new BSSimpleList<Actor*>;
                BSSimpleList<Actor*>* pTempList = new BSSimpleList<Actor*>;
                BSSimpleList<Actor*>* plist = pTempList;
                BSSimpleList<Actor*>* pAdd = pfollow->pActorlist;
                for (; pAdd && pAdd->m_item; pAdd = pAdd->m_pkNext)
                    ((BSSimpleList<void*>*)pTempList)->Append(pAdd->m_item);
                while (plist && plist->m_item)
                {
                    Actor* pact = plist->m_item;
                    if (pact != pPlayer && pact->GetCurrentAIProcess())
                    {
                        TESPackage* ptargpack = pact->GetPackageSetAsPcurrent();
                        TESPackage* pEditorpack = pact->GetExtra()->GetPackageExtra();
                        if (pEditorpack)
                            ptargpack = pEditorpack;
                        if (ptargpack && (ptargpack->GetPackType() == 1 || ptargpack->GetPackType() == 7))
                        {
                            UInt32 etype = pact->GetCurrentProccesType();
                            if (etype)
                            {
                                float time = afDelta;
                                if (afDelta <= 0.0f)
                                    time = 3600.0f;
                                if (etype == 3)
                                {
                                    BaseProcess* pProcess = pact->GetCurrentAIProcess();
                                    pProcess->SetLastTimeProcessed(appCalendar.GetHour() - 1.0f);
                                }
                                pact->Process(time);
                            }
                        }
                        else
                            ptemp->AddHead(pact);
                    }
                    plist = plist->m_pkNext;
                }
                BSSimpleList<Actor*>* pDrop = ptemp;
                while (pDrop && pDrop->m_item)
                {
                    pExtra->RemoveFollower(pDrop->m_item);
                    pDrop = pDrop->m_pkNext;
                }
                ptemp->RemoveAll();
                delete ptemp;
                pTempList->RemoveAll();
                delete pTempList;
                if (pfollow->pActorlist->IsEmpty())
                    pExtra->RemoveFollowerExtra();
            }
        }
        if (!pmoblist)
        {
            pmoblist = pprevmoblist;
            if (!pmoblist)
                pmoblist = HighReferenceProcessList.GetHead();
        }
        else
            pprevmoblist = pmoblist;
        if (pmoblist)
        {
            pprevmoblist = pmoblist;
            pmoblist = pmoblist->m_pkNext;
        }
    }
    DisableExcessDeadActors(appTimer.GetSeconds());
}


// GLOBAL PC1.2.1 0x00B37D58 XB1.2.1 ? PC1.2 0x00B37D58 PC1.1 0x00AF7124 PC1.0 0x00ADE258 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime;

// FUNCTION PC1.2.1 0x0067AF60 XB1.2.1 0x82426ED0 PC1.2 0x0067A9A0 PC1.1 0x00663310 PC1.0 0x00663480 XB1.0 ?.
ProcessLists::ProcessLists()
    : GlobalTempEffectList(NiPointer<BSTempEffect>(0)), MagicEffectList(NiPointer<BSTempEffect>(0))
{
    bRunDetection = true;
    bRunScheduals = 1;
    bProcessHigh = true;
    bProcessLow = true;
    bProcessMHigh = true;
    bProcessMLow = true;
    bProcessSche = 1;
    bShowDetectionStats = 0;
    pStatdetect = 0;
    pprevmoblist = 0;
    GlobalCrimeListArray[0] = 0;
    bShowSubtitle = false;
    bUpdatingLowList = 0;
    fRemoveExcessDeadTimer = fRemoveExcessDeadComplexTime.uValue.f;
    iNumberHighActors = 0;
}

// FUNCTION PC1.2.1 0x00678390 XB1.2.1 0x82427008 PC1.2 0x00677F30 PC1.1 0x0065E940 PC1.0 0x0065EB90 XB1.0 ?.
ProcessLists::~ProcessLists()
{
    for (int i = 0; i < 6; i++)
    {
        BSSimpleList<Crime*>* pGlobalCrimeList = GlobalCrimeListArray[i];
        while (pGlobalCrimeList && pGlobalCrimeList->m_item)
        {
            delete pGlobalCrimeList->m_item;
            pGlobalCrimeList->RemoveHead();
        }
        delete pGlobalCrimeList;
    }
    ProjectilePostProcessList.RemoveAll();
    ActorsCloseToPlayer.RemoveAll();
}

// Adds an item to the list at +0x60 unless it is already in it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00674820 XB1.2.1 ? PC1.2 0x006742E0 PC1.1 0x0065ED60 PC1.0 0x0065EFB0 XB1.0 ?.
void ProcessLists::InsertActorCloseToPlayer(Actor* apActor, float afDistance)
{
    if (apActor)
    {
        if (!ActorsCloseToPlayer.IsInList(apActor))
            this->ActorsCloseToPlayer.AddHead(apActor);
    }
}

// FUNCTION PC1.2.1 0x0067A1F0 XB1.2.1 ? PC1.2 0x00679D90 PC1.1 0x00859BF0 PC1.0 ? XB1.0 ?.
void EmitSerializableListNodeDelete(NiTSimpleList<NiPointer<bhkSerializable> >* apNode)
{
    delete apNode;
}

// Marks every geometry decal of the temporary effect list at this+0x40 as destroyed.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00679060 XB1.2.1 0x8242C7B0 PC1.2 0x00678C00 PC1.1 0x00663950 PC1.0 0x00663AC0 XB1.0 ?.
void ProcessLists::FinishGeometryDecalEffects()
{
	BSSimpleList<NiPointer<BSTempEffect> >* pelist = &GlobalTempEffectList;
	bool bEmpty = !pelist->m_pkNext && pelist->m_item == NiPointer<BSTempEffect>(0);
	if (bEmpty)
		return;
	for (BSSimpleList<NiPointer<BSTempEffect> >* pNode = (BSSimpleList<NiPointer<BSTempEffect> >*)&GlobalTempEffectList; pNode; pNode = pNode->m_pkNext) {
		NiRefObject* pObject = pNode->GetItem();
		if (pObject && NiObject::IsKindOf(&BSTempEffectGeometryDecal::ms_RTTI, (NiObject*)pObject))
			((BSTempEffectGeometryDecal*)pObject)->bFinished = true;
	}
}

// Removes the finished arrow and magic projectiles from the list.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00676E40 XB1.2.1 0x8242CD50 PC1.2 0x00676900 PC1.1 0x00661780 PC1.0 0x006619D0 XB1.0 ?.
void ProcessLists::PostProcessProjectiles()
{
    if (ProjectilePostProcessList.IsEmpty())
        return;
    BSSimpleList<MobileObject*>* plast = &ProjectilePostProcessList;
    BSSimpleList<MobileObject*>* pcurrent = plast;
    while (pcurrent)
    {
        if (pcurrent->IsEmpty())
            break;
        MobileObject* pmob = pcurrent->m_item;
        bool bremove;
        ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pmob);
        if (parrow)
            bremove = parrow->PostProcess();
        else
        {
            MagicProjectile* pmagic = dynamic_cast<MagicProjectile*>(pmob);
            bremove = pmagic ? pmagic->PostProcess() : false;
        }
        if (bremove)
        {
            ProjectilePostProcessList.Remove(pmob);
            if (pcurrent != plast)
                pcurrent = plast->m_pkNext;
        }
        else
        {
            plast = pcurrent;
            pcurrent = pcurrent->m_pkNext;
        }
    }
}

template void BSSimpleList<void*>::Append(void* item);

// Name src: inferred.
// FUNCTION PC1.2.1 0x0067B1E0 XB1.2.1 0x82110FB8 PC1.2 0x005B1460 PC1.1 0x006651D0 PC1.0 0x0050EE10 XB1.0 ?.
template <class T>
void BSSimpleList<T>::Append(T item)
{
    if (item)
        AddTail(item);
}
template void BSSimpleList<void*>::Append(void* item);
class DialogueItem;
class DialogueResponse;
class EffectItem;
class ExtraDataList;
class ItemChange;
class KFModel;
class MenuTopic;
class MobileObject;
class PathLowTarget;
class SpellItem;
class TESConditionItem;
class TESEyes;
class TESFile;
class TESGrass;
class TESHair;
class TESObjectREFR;
class TESPackage;
class TESPathGridPoint;
class TESQuestStage;
class TESQuestStageItem;
class TESQuestTarget;
class TESRegionGrassObject;
class TESRegionPointList;
class TESTopic;
class TESWorldSpace;
struct CREATURE_SOUND;
struct CastPowerItem;
struct CombatMagicItem;
struct CombatTarget;
struct FACTION_RANK;
struct GROUP_REACTION;
struct LEVELED_OBJECT;
struct ObjectstoAquire;
struct QUEST_INFO;
struct RANK_DATA;
struct SCRIPT_LINE;
struct SCRIPT_REFERENCED_OBJECT;
struct ScriptVariable;
template void BSSimpleList<DialogueItem*>::Append(DialogueItem* item);
template void BSSimpleList<DialogueResponse*>::Append(DialogueResponse* item);
#ifdef VIBLIVION  // x64 port: char* lists no longer fold into void* ones at link time
template void BSSimpleList<char*>::Append(char* item);
template void BSSimpleList<const char*>::Append(const char* item);
#endif
class Archive;
// Name src: inferred.
// FUNCTION PC1.2.1 F0x0067B1E0 XB1.2.1 0x82146200 PC1.2 F0x005B1460 PC1.1 F0x006651D0 PC1.0 F0x0050EE10 XB1.0 ?.
template void BSSimpleList<Archive*>::Append(Archive* item);
template void BSSimpleList<EffectItem*>::Append(EffectItem* item);
template void BSSimpleList<ExtraDataList*>::Append(ExtraDataList* item);
template void BSSimpleList<ItemChange*>::Append(ItemChange* item);
template void BSSimpleList<KFModel*>::Append(KFModel* item);
template void BSSimpleList<MenuTopic*>::Append(MenuTopic* item);
template void BSSimpleList<MobileObject*>::Append(MobileObject* item);
template void BSSimpleList<PathLowTarget*>::Append(PathLowTarget* item);
template void BSSimpleList<SpellItem*>::Append(SpellItem* item);
template void BSSimpleList<TESConditionItem*>::Append(TESConditionItem* item);
template void BSSimpleList<TESEyes*>::Append(TESEyes* item);
template void BSSimpleList<TESFile*>::Append(TESFile* item);
template void BSSimpleList<TESGrass*>::Append(TESGrass* item);
template void BSSimpleList<TESHair*>::Append(TESHair* item);
template void BSSimpleList<TESObjectREFR*>::Append(TESObjectREFR* item);
template void BSSimpleList<TESPackage*>::Append(TESPackage* item);
template void BSSimpleList<TESPathGridPoint*>::Append(TESPathGridPoint* item);
template void BSSimpleList<TESQuestStage*>::Append(TESQuestStage* item);
template void BSSimpleList<TESQuestStageItem*>::Append(TESQuestStageItem* item);
template void BSSimpleList<TESQuestTarget*>::Append(TESQuestTarget* item);
template void BSSimpleList<TESRegionGrassObject*>::Append(TESRegionGrassObject* item);
template void BSSimpleList<TESRegionPointList*>::Append(TESRegionPointList* item);
template void BSSimpleList<TESTopic*>::Append(TESTopic* item);
template void BSSimpleList<TESWorldSpace*>::Append(TESWorldSpace* item);
template void BSSimpleList<int>::Append(int item);
template void BSSimpleList<CREATURE_SOUND*>::Append(CREATURE_SOUND* item);
template void BSSimpleList<CastPowerItem*>::Append(CastPowerItem* item);
template void BSSimpleList<CombatMagicItem*>::Append(CombatMagicItem* item);
template void BSSimpleList<CombatTarget*>::Append(CombatTarget* item);
template void BSSimpleList<FACTION_RANK*>::Append(FACTION_RANK* item);
template void BSSimpleList<GROUP_REACTION*>::Append(GROUP_REACTION* item);
template void BSSimpleList<LEVELED_OBJECT*>::Append(LEVELED_OBJECT* item);
template void BSSimpleList<ObjectstoAquire*>::Append(ObjectstoAquire* item);
template void BSSimpleList<QUEST_INFO*>::Append(QUEST_INFO* item);
template void BSSimpleList<RANK_DATA*>::Append(RANK_DATA* item);
template void BSSimpleList<SCRIPT_LINE*>::Append(SCRIPT_LINE* item);
template void BSSimpleList<SCRIPT_REFERENCED_OBJECT*>::Append(SCRIPT_REFERENCED_OBJECT* item);
template void BSSimpleList<ScriptVariable*>::Append(ScriptVariable* item);
template void BSSimpleList<GenericMenu::GenericQueueItem*>::Append(GenericMenu::GenericQueueItem* item);
#ifdef __clang__   // MSVC x64 folds it in LinkFixes.cpp
#include "TESShared/RegionSystem/TESRegionDataSound.h"   // struct, as callers mangle it
template void BSSimpleList<TESRegionSound*>::Append(TESRegionSound* item);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline NiPointer<QueuedReference>& NiPointer<QueuedReference>::operator=(const NiPointer<QueuedReference>& arOther)
{
    if (m_pObject != arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->DecRefCount();
        m_pObject = arOther.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    return *this;
}

typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;
typedef RefMap::HashListNode RefMapNode;

// The reference-map destructor has the same body, but a different vtable.

typedef LockFreeMap<Actor*, NiPointer<LipTask> > LipMap;

// FUNCTION PC1.2.1 0x00677DD0 XB1.2.1 ? PC1.2 0x00677970 PC1.1 - PC1.0 - XB1.0 ?.
LipMap::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = (HashListNode* volatile*)new Bucket[auiNumBuckets];
    pReferencedNodes = (HashListNode**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}


// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00677CF0 XB1.2.1 0x8242FA20 PC1.2 0x00677800 PC1.1 0x00662DF0 PC1.0 0x00662F60 XB1.0 ?.
template <> void BSSimpleList<NiPointer<BSTempEffect> >::AddTail(NiPointer<BSTempEffect> aspItem)
{
    if (!aspItem)
        return;
    BSSimpleList<NiPointer<BSTempEffect> >* pkCur = this;
    while (pkCur->m_pkNext)
        pkCur = pkCur->m_pkNext;
    if (pkCur->m_item != NULL)
        pkCur->m_pkNext = new BSSimpleList<NiPointer<BSTempEffect> >(aspItem);
    else
        pkCur->m_item = aspItem;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 0x00661E80 PC1.0 0x006620D0 XB1.0 ?.
void ProcessLists::FlushNonPersistentActors(SInt32 aiSeverity)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    BSSimpleList<MobileObject*>* pNode = HighReferenceProcessList.GetHead();
    BSSimpleList<TESObjectREFR*>* pNearList = new BSSimpleList<TESObjectREFR*>;
    BSSimpleList<TESObjectREFR*>* pFarList = new BSSimpleList<TESObjectREFR*>;
    while (pNode && !pNode->IsEmpty())
    {
        if (pNode->GetItem()->IsActor())
        {
            Actor* pActor = (Actor*)pNode->GetItem();
            if (pActor && !pActor->TESForm::GetQuestObject())
            {
                if (aiSeverity == 2)
                {
                    delete pActor;
                    pNode = HighReferenceProcessList.GetHead();
                    continue;
                }
                if (pActor->GetDistanceFromReference(pPlayer) > 3000.0f)
                    pFarList->AddHead(pActor);
                else
                    pNearList->AddHead(pActor);
            }
        }
        pNode = pNode->m_pkNext;
    }
    if (aiSeverity == 1)
    {
        bool bNearOnly = false;
        BSSimpleList<TESObjectREFR*>* pList;
        if (pFarList->IsEmpty())
        {
            pList = pNearList;
            bNearOnly = true;
        }
        else
            pList = pFarList;
        Actor* pActor;
        while (pList && (pActor = (Actor*)pList->GetItem()) != 0)
        {
            if (pActor->IsCreature() && !bNearOnly)
            {
                BSSimpleList<TESObjectREFR*>* pIter = pNearList;
                Actor* pOther;
                while (pIter && (pOther = (Actor*)pIter->GetItem()) != 0)
                {
                    if (!_stricmp(pOther->GetActorBase(false)->GetModel(), pActor->GetActorBase(false)->GetModel()))
                    {
                        pNearList->Remove(pOther);
                        pIter->Remove(pOther);
                        delete pOther;
                        pIter = pNearList;
                    }
                    else
                        pIter = pIter->m_pkNext;
                }
            }
            pList->RemoveHead();
            delete pActor;
        }
    }
    else if (aiSeverity == 0)
    {
        Actor* pActor;
        while (pFarList && (pActor = (Actor*)pFarList->GetItem()) != 0)
        {
            pFarList->RemoveHead();
            delete pActor;
        }
    }
    pFarList->RemoveAll();
    delete pFarList;
    pNearList->RemoveAll();
#endif
}


// INIT PC1.2.1 0x009FE5F0 XB1.2.1 ? PC1.2 0x009FE310 PC1.1 0x009D1910 PC1.0 0x009C15E0 XB1.0 ?.
// DEST PC1.2.1 0x00A25DA0 XB1.2.1 ? PC1.2 0x00A25AC0 PC1.1 0x009FA030 PC1.0 0x009E89B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
ProcessLists g_processManager;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Actor* HighProcess::GetDialogTarget()
{
    return pDialogTarget;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool MagicShaderHitEffect::GetWeaponEnchantment()
{
    return bWeaponEnchantment ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool PlayerCharacter::GetActorInSneakRange()
{
    return bActorinSneakRange;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetActorInSneakRange(bool a)
{
    bActorinSneakRange = a;
}
