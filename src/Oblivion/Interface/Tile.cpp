// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Tile.cpp).
#include "BSShared/BSAssert.h"
#ifdef VIBLIVION
#include "Port/PortLog.h"
#include "RenderThread.h"
#endif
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
#include "BSShared/BSArchive.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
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
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Interface/TileText.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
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
#include "TESShared/BSScissorTriShape.h"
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
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Oblivion/Interface/TileWindow.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include "Oblivion/Interface/Menus/AudioMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ClassMenu.h"
#include "Oblivion/Interface/Menus/ControlsMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/GameplayMenu.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/Interface/Menus/NegotiateMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/SaveMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/VideoDisplayMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/TextEditMenu.h"
#include <stdarg.h>
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <hkdynamics/world/hkWorldObject.h>
#include <hkvisualize/type/hkColor.h>
#include "Oblivion/Interface/TileRect.h"
#include "TESShared/BSScissorNode.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Interface/GamepadUI.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 Tile::CharToTextTableIndex(char acChar)
{
    SInt32 iIndex;
    if (acChar == '&')
        iIndex = 27;
    else if (acChar == '_')
        iIndex = kTextTableUser;
    else
    {
        iIndex = acChar - 0x40;
        if (iIndex > 0x20)
            iIndex -= 0x20;
        if (iIndex < 0 || iIndex > 26)
            iIndex = 0;
    }
    return iIndex;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x005817F0 XB1.2.1 0x822E0EB0 PC1.2 0x00581740 PC1.1 0x00573C30 PC1.0 0x00573E50 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00588B50 XB1.2.1 ? PC1.2 0x00588AE0 PC1.1 0x0057C440 PC1.0 0x0057C620 XB1.0 ?.
Tile::Value* Tile::GetValue(SInt32 aiTrait)
{
    void* xelem = xTraits.GetHeadPos();
    while (xelem)
    {
        Value* pvalue = xTraits.GetNext(xelem);
        if ((SInt32)pvalue->GetIndex() == (SInt32)aiTrait)
            return pvalue;
        if ((SInt32)pvalue->GetIndex() > (SInt32)aiTrait)
            return 0;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00588B80 XB1.2.1 ? PC1.2 0x00588B10 PC1.1 0x0057C470 PC1.0 0x0057C650 XB1.0 ?.
bool Tile::IsFloat(SInt32 aiTrait)
{
    Value* pvalue = GetValue(aiTrait);
    if (pvalue)
        return pvalue->IsFloat();
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00588BD0 XB1.2.1 0x822D8860 PC1.2 0x00588B60 PC1.1 0x0057C4D0 PC1.0 0x0057C6B0 XB1.0 ?.
float Tile::GetFloat(SInt32 aiTrait)
{
    Value* pvalue = GetValue(aiTrait);
    if (pvalue)
        return pvalue->fValue;
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00588C10 XB1.2.1 ? PC1.2 0x00588BA0 PC1.1 0x0057C510 PC1.0 0x0057C6F0 XB1.0 ?.
const char* Tile::GetString(SInt32 aiTrait)
{
    Value* pvalue = GetValue(aiTrait);
    if (pvalue)
        return pvalue->xString.m_data;
    return "";
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00588C50 XB1.2.1 0x822E9970 PC1.2 0x00588BE0 PC1.1 0x0057C550 PC1.0 0x0057C730 XB1.0 ?.
float Tile::GetRealX()
{
    float fx = GetFloat(Tile::eX);
    for (Tile* ptile = pParent; ptile; ptile = ptile->pParent)
    {
        float fLocus = ptile->GetFloat(Tile::eLocus);
        if (fLocus != 0.0f)
            fx += ptile->GetFloat(Tile::eX);
    }
    return fx;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00588CF0 XB1.2.1 0x822E9A58 PC1.2 0x00588C80 PC1.1 0x0057C5E0 PC1.0 0x0057C7C0 XB1.0 ?.
float Tile::GetRealY()
{
    float fy = GetFloat(Tile::eY);
    for (Tile* ptile = pParent; ptile; ptile = ptile->pParent)
    {
        float fLocus = ptile->GetFloat(Tile::eLocus);
        if (fLocus != 0.0f)
            fy += ptile->GetFloat(Tile::eY);
    }
    return fy;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00588D90 XB1.2.1 0x822E9B40 PC1.2 0x00588D20 PC1.1 0x0057C670 PC1.0 0x0057C850 XB1.0 ?.
float Tile::GetRealDepth()
{
    float fdepth = GetFloat(Tile::eDepth);
    for (Tile* pTile = pParent; pTile; pTile = pTile->pParent)
    {
        float fLocus = pTile->GetFloat(Tile::eLocus);
        if (fLocus != 2.0f)
        {
            Tile* ptile = pTile->pParent;
            if (ptile != InterfaceManager::Instance(false, true)->GetMenusRoot())
                continue;
        }
        fdepth += pTile->GetFloat(Tile::eDepth);
    }
    return fdepth;
}

// Replaces the <INCLUDE src="..."> tags of menu XML with the prefab files they name.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00589110 XB1.2.1 0x822EAAE0 PC1.2 0x005890A0 PC1.1 0x0057BD10 PC1.0 0x0057BEF0 XB1.0 ?.
XMLStorage* Tile::AddIncludeDirectives(XMLStorage* apdata, bool abdelete)
{
    SInt32 datalen = apdata->iFileSize;
    char* oldbuffer = 0;
    char* data = apdata->pXMLData;
    bool bfoundOne = false;
    char pincbuf[10];
    memset(pincbuf + 1, 0, 9);
    char fname[0x104];
    char path[0x104];
    for (SInt32 i = 0; i < datalen; i++)
    {
        for (SInt32 j = 0; j < 7; j++)
            pincbuf[j] = pincbuf[j + 1];
        pincbuf[7] = data[i];
        if (pincbuf[7] > 0x60)
            pincbuf[7] -= 0x20;
        if (!_stricmp(pincbuf, "<INCLUDE"))
        {
            bfoundOne = true;
            SInt32 iStart = i - 7;
            SInt32 n = 0;
            for (; i < datalen; i++)
            {
                if (data[i] == '"')
                    break;
            }
            if (i >= datalen)
                break;
            if (++i >= datalen)
                break;
            for (; i < datalen; n++, i++)
            {
                if (n >= 0x103 || data[i] <= ' ' || data[i] == '"')
                    break;
                fname[n] = data[i];
            }
            if (i >= datalen || n >= 0x104)
                break;
            fname[n] = 0;
            for (; i < datalen; i++)
            {
                if (data[i] == '>')
                    break;
            }
            i++;
#ifdef VIBLIVION
            // A prefab that is not there returns no storage from GetXML, which retail then dereferences. Splicing
            // in no bytes leaves out the include tag, so the rest of the menu still parses. snprintf, not sprintf:
            // the name fills fname, and the prefab folder in front of it does not fit into path.
            XMLStorage* pxmlstorage2 = 0;
            SInt32 iLen = snprintf(path, sizeof(path), XENON_DATA_ROOT "Data\\Menus\\Prefabs\\%s", fname);
            bool bFits = iLen >= 0 && iLen < (SInt32)sizeof(path);
            if (bFits)
                pxmlstorage2 = Menu::GetXML(path, false);
            bool bSkipped = false;
            if (!pxmlstorage2)
            {
                bSkipped = true;
                PortLog("menu: skipping the include of \"%s\": %s\n", fname,
                        bFits ? "the prefab was not found" : "the path does not fit the buffer");
            }
            char* data2 = pxmlstorage2 ? pxmlstorage2->pXMLData : 0;
            UInt32 data2len = pxmlstorage2 ? pxmlstorage2->iFileSize : 0;
#else
            sprintf(path, XENON_DATA_ROOT "Data\\Menus\\Prefabs\\%s", fname);
            XMLStorage* pxmlstorage2 = Menu::GetXML(path, false);
            char* data2 = pxmlstorage2->pXMLData;
            UInt32 data2len = pxmlstorage2->iFileSize;
#endif
            char* tempbuffer = (char*)FormHeap_Allocate(data2len + datalen + 1);
            SInt32 k = 0;
            for (; k < iStart; k++)
                tempbuffer[k] = data[k];
            for (UInt32 j = 0; j < data2len; j++)
                tempbuffer[k++] = data2[j];
            for (SInt32 j = i; j < datalen; j++)
                tempbuffer[k++] = data[j];
            tempbuffer[k] = 0;
            datalen = k;
            if (oldbuffer)
                delete oldbuffer;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            data = tempbuffer;
            oldbuffer = tempbuffer;
#else
            oldbuffer = tempbuffer;
            data = tempbuffer;
#endif
            if (abdelete)
                delete pxmlstorage2;
#ifdef VIBLIVION
            // The scan goes on at the index the tag ended at, which is how retail looks for includes inside the
            // bytes it just spliced in. Nothing was spliced in when the prefab was skipped, so that index lies in
            // the text behind the tag: return to the splice point, or the start of that text is lost from the menu.
            if (bSkipped)
                i = iStart - 1;
#endif
        }
    }
    if (!bfoundOne)
        return apdata;
    return new XMLStorage(datalen, data);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00589390 XB1.2.1 ? PC1.2 0x00589320 PC1.1 0x0057BFB0 PC1.0 0x0057C190 XB1.0 ?.
Tile* Tile::GetMenuTile()
{
    Tile* ptile = this;
    while (ptile && ptile->GetParent() && ptile->GetParent()->GetParent())
        ptile = ptile->GetParent();
    return ptile;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005893B0 XB1.2.1 0x822EC0C8 PC1.2 0x00589340 PC1.1 0x0057BFD0 PC1.0 0x0057C1B0 XB1.0 ?.
bool Tile::IsVisible()
{
    bool bhidden = false;
    if (pModel)
        bhidden = pModel->GetAppCulled();
    for (Tile* pparent = pParent; pparent; pparent = pparent->pParent)
    {
        if (pparent->pModel)
            bhidden |= pparent->pModel->GetAppCulled();
    }
    return !bhidden;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005893F0 XB1.2.1 0x822EC128 PC1.2 0x00589380 PC1.1 0x0057CA40 PC1.0 0x0057CC20 XB1.0 ?.
void Tile::DeleteChildren()
{
    void* xelem = xChildren.GetHeadPos();
    while (xelem)
    {
        Tile* child = xChildren.GetNext(xelem);
        if (child)
            delete child;
    }
    xChildren.RemoveAll();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005894A0 XB1.2.1 ? PC1.2 0x00589430 PC1.1 0x0057CBD0 PC1.0 0x0057CDB0 XB1.0 ?.
float Tile::GetFadeEndFor(SInt32 aiTrait)
{
    FadeControl* pfade = pFadeControls;
    while (pfade)
    {
        if (pfade->iTrait == aiTrait)
            return pfade->fEnd;
        pfade = pfade->pNext;
    }
    return GetFloat(aiTrait);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005894D0 XB1.2.1 ? PC1.2 0x00589460 PC1.1 0x0057C020 PC1.0 0x0057C200 XB1.0 ?.
NiNode* Tile::GetParentModel()
{
    Tile* ptile = this;
    while (ptile && !ptile->GetModel())
        ptile = ptile->GetParent();
    if (ptile && ptile->GetModel())
        return ptile->GetModel();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058B800 XB1.2.1 0x822EE680 PC1.2 0x0058B760 PC1.1 0x0057D3C0 PC1.0 0x0057D560 XB1.0 ?.
Tile* Tile::GetTileByName(Tile* apTarget, const char* apName)
{
    char pparam[0x800];
    pparam[0] = 0;
    int itrait = TextToTraitAndParam(apName, pparam);
    switch (itrait)
    {
    case 0x6B:
        return (Tile*)apTarget->GetMenu()->GetLastTile();
    case 0x1389:
        return apTarget->pParent;
    case 0x138A:
        return apTarget;
    case 0x138C:
        if (!pparam[0])
        {
            Tile* parent = apTarget->pParent;
            if (parent->xChildren.m_uiCount)
            {
                NiTListItem<Tile*>* xelem = parent->xChildren.GetHeadPos();
                while (xelem)
                {
                    if (parent->xChildren.GetNext(xelem) == apTarget)
                    {
                        if (xelem)
                            return xelem->m_element;
                        break;
                    }
                }
                return parent->xChildren.GetHead();
            }
        }
        else
        {
            Tile* parent = apTarget->pParent;
            if (parent->xChildren.m_uiCount)
            {
                Tile* ptile = 0;
                NiTListItem<Tile*>* xelem = parent->xChildren.m_pkHead;
                while (xelem)
                {
                    Tile* pitem = parent->xChildren.GetNext(xelem);
                    if (pitem->xName.String() && !_mbsicmp((const unsigned char*)pitem->xName.String(), (const unsigned char*)pparam))
                    {
                        ptile = pitem;
                        break;
                    }
                }
                return ptile;
            }
        }
        return 0;
    case 0x138D:
        if (!pparam[0] && apTarget->xChildren.m_uiCount)
            return apTarget->xChildren.m_pkHead->m_element;
        if (apTarget && pparam[0] && apTarget->xChildren.m_uiCount)
            return apTarget->GetChildByName(pparam);
        return 0;
    case 0x138E:
        return InterfaceManager::Instance(false, true)->GetMenusRoot();
    case 0x138F:
        return InterfaceManager::Instance(false, true)->GetStringRoot();
    }
    if (apTarget)
    {
        return SearchForTileByName(apTarget->GetMenuTile(), apName);
    }
    Tile* pMenuRoot = InterfaceManager::Instance(false, true)->GetMenusRoot();
    return SearchForTileByName(pMenuRoot, apName);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00592A60 XB1.2.1 ? PC1.2 0x00591CA0 PC1.1 0x00584CF0 PC1.0 0x00573E00 XB1.0 ?.
Tile* Tile::PostParse(SInt32 aiTrait, float afValue, const char* axString)
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00589B70 XB1.2.1 0x822EEA40 PC1.2 0x00589AF0 PC1.1 0x0057CD30 PC1.0 0x0057CF10 XB1.0 ?.
Tile* Tile::GetMenuByClass(SInt32 aiClass)
{
    if (aiClass >= 1001 && aiClass <= 1051)
        return Menu::GetMenuByClass(aiClass);
    return 0;
}

void (Error)(const char* format, ...);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005903E0 XB1.2.1 0x822EC1A0 PC1.2 0x00590340 PC1.1 0x005833D0 PC1.0 0x00583580 XB1.0 ?.
void Tile::UpdateAll()
{
    InterfaceManager* manager = InterfaceManager::Instance(false, true);
    if (manager->GetMenusRoot())
        manager->GetMenusRoot()->UpdateChildren(false);
    if (manager->bTextureRelease)
    {
        manager->bTextureRelease = false;
        spTexturePalette->PurgeUnusedTextures();
    }
}

// GLOBAL PC1.2.1 0x00B3AF10 XB1.2.1 ? PC1.2 0x00B3AF10 PC1.1 0x00AFACC0 PC1.0 0x00AE1770 XB1.0 ?. Name src: OR PDB
#ifdef VIBLIVION
thread_local Tile::Value* Tile::pLoopDetector[100];
#else
Tile::Value* Tile::pLoopDetector[100];
#endif

// GLOBAL PC1.2.1 0x00B3B0A8 XB1.2.1 0x82AF1554 PC1.2 0x00B3B0A8 PC1.1 0x00AFB658 PC1.0 0x00AE2108 XB1.0 ?. Name src: OR PDB
Tile::BuildStorage* Tile::pBuild;

// GLOBAL PC1.2.1 0x00B3B0AC XB1.2.1 ? PC1.2 0x00B3B0AC PC1.1 0x00AFB65C PC1.0 0x00AE210C XB1.0 ?. Name src: OR PDB
#ifdef VIBLIVION
thread_local SInt32 Tile::iLoopDetectorEnd;
#else
SInt32 Tile::iLoopDetectorEnd;
#endif

// Inlined NiIsKindOf(BSScissorTriShape, ...).
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsScissorShape(NiAVObject* apObject)
{
    for (const NiRTTI* rtti = apObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
    {
        if (rtti == &BSScissorTriShape::ms_RTTI)
            return true;
    }
    return false;
}

#ifdef VIBLIVION
// Scissor rectangles in pixels follow a fitted menu's scale about the screen centre.
static void FitScissor(Tile* apTile, float& afLeft, float& afTop, float& afRight, float& afBottom)
{
    float fFit = InterfaceManager::QMenuFit(apTile);
    if (fFit == 1.0f)
        return;
    float fCX = InterfaceManager::GetRealScreenWidth() * 0.5f, fCY = InterfaceManager::GetRealScreenHeight() * 0.5f;
    afLeft = fCX + (afLeft - fCX) * fFit;
    afRight = fCX + (afRight - fCX) * fFit;
    afTop = fCY + (afTop - fCY) * fFit;
    afBottom = fCY + (afBottom - fCY) * fFit;
}
#endif

// Sets the scissor rectangle of the scissored shapes of every child tile.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058B670 XB1.2.1 0x822EE0F0 PC1.2 0x0058B5D0 PC1.1 0x0057D280 PC1.0 0x0057D420 XB1.0 ?.
void Tile::ReClipChildren(float afx, float afy, float afx2, float afy2)
{
    NiTListItem<Tile*>* xelem = xChildren.m_pkHead;
    while (xelem)
    {
        Tile*& element = xelem->m_element;
        xelem = xelem->m_pkNext;
        Tile* pitem = element;
        if (pitem->GetFloat(Tile::eClips) == 2.0f && pitem->pModel)
        {
            NiNode* model = pitem->pModel;
            NiTArray<NiPointer<NiAVObject> >* children = &model->m_kChildren;
            UInt32 a = 0;
            model->m_kChildren.Compact();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            children->UpdateSize();
#else
            while (children->m_usSize > 0)
            {
                bool used = children->m_pBase[children->m_usSize - 1] != NiPointer<NiAVObject>(0);
                if (used)
                    break;
                --children->m_usSize;
            }
#endif
            for (; a < pitem->pModel->GetChildCount(); a++)
            {
                NiAVObject* obj = pitem->pModel->GetAt(a);
                BSScissorTriShape* ptri = 0;
                if (obj)
                {
                    bool isShape = IsScissorShape(obj);
                    ptri = isShape ? (BSScissorTriShape*)obj : 0;
                }
                if (ptri)
                {
#ifdef VIBLIVION
                    float fL = afx, fT = afy, fR = afx2, fB = afy2;
                    FitScissor(pitem, fL, fT, fR, fB);
                    ptri->SetScissorRect((SInt32)fL, (SInt32)fT, (SInt32)fR, (SInt32)fB);
#else
                    ptri->SetScissorRect((SInt32)afx, (SInt32)afy, (SInt32)afx2, (SInt32)afy2);
#endif
                }
            }
        }
        pitem->ReClipChildren(afx, afy, afx2, afy2);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058BAD0 XB1.2.1 0x822EEA80 PC1.2 0x0058BA30 PC1.1 0x0057EBF0 PC1.0 0x0057ED90 XB1.0 ?.
bool Tile::IncLoop(Value* apValue)
{
    BSStringT<char> kText;
    SInt32 i;
    for (i = 0; i < 100; i++)
    {
        if (!pLoopDetector[i])
            break;
        if (pLoopDetector[i] == apValue)
        {
            SendProgramFlowMessage("\n*****\n");
            SendProgramFlowMessage("***** ERROR: Loop Detected\n");
            SendProgramFlowMessage("***** Loop Involves Tiles:");
            for (; i < 100 && pLoopDetector[i]; i++)
            {
                kText.SPrintF("  %s", pLoopDetector[i]->pParent->xName.String());
                SendProgramFlowMessage(kText.m_data);
            }
            kText.SPrintF("\n***** [ All references targeting %s have been nullified. ]\n", apValue->pParent->xName.String());
            SendProgramFlowMessage(kText.m_data);
            SendProgramFlowMessage("*****\n\n");
            for (Action* pAction = (Action*)apValue->pActions; pAction; pAction = pAction->pNextAction)
                pAction->eAction = Tile::eNullAction;
            return true;
        }
    }
    pLoopDetector[iLoopDetectorEnd++] = apValue;
    BS_ASSERT_LINE(iLoopDetectorEnd < 100, "C:\\Projects\\tes4\\Oblivion\\Interface\\Tile.cpp", 3571);
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058CF10 XB1.2.1 ? PC1.2 0x0058CE70 PC1.1 0x0057FF50 PC1.0 0x00580100 XB1.0 ?.
void Tile::Set(SInt32 aiTrait, Tile* apTarget, SInt32 aiSourceTrait, UInt32 auiActionType)
{
    GetOrCreateValue(aiTrait)->AddAction(apTarget, aiSourceTrait, auiActionType);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005888A0 XB1.2.1 ? PC1.2 0x00588870 PC1.1 0x0057C040 PC1.0 0x0057C220 XB1.0 ?.
void Tile::ResetLoopDetector()
{
    for (UInt32 i = 0; i < 100; i++)
        pLoopDetector[i] = 0;
    iLoopDetectorEnd = 0;
}

// Out-of-line AddTail of xTraits.
// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x005B1E20 XB1.2.1 0x826DFD58 PC1.2 0x007C1150 PC1.1 0x00859B00 PC1.0 0x00856300 XB1.0 ?.
template void NiTPointerListBase<DFALL<Tile::Value*>, Tile::Value*>::AddTail(Tile::Value* const&);

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x00589640 XB1.2.1 0x82353C58 PC1.2 0x004FB5C0 PC1.1 0x00859B40 PC1.0 0x0053FE10 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058CB70 XB1.2.1 0x822E98C8 PC1.2 0x0058CAD0 PC1.1 0x0057FBF0 PC1.0 0x0057FDA0 XB1.0 ?.
Tile::Action* Tile::Value::Set(enumAction aeValue, enumAction aeAction)
{
    Action* pLast = pActions;
    while (pLast->pNextAction)
        pLast = pLast->pNextAction;
    Action* pMem = NiAlloc(Action, 1);
    Action* pNode = pMem ? new (pMem) Action(pLast, 0, 0.0f, aeAction, 0, 0) : 0;
    pLast->pNextAction = pNode;
    pNode->uValue.iValue = aeValue;
    Action* pResult = pLast->pNextAction;
    DoAll(false);
    return pResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058CBE0 XB1.2.1 ? PC1.2 0x0058CB40 PC1.1 0x0057FC50 PC1.0 0x0057FE00 XB1.0 ?.
Tile::Action* Tile::Value::Set(float afValue, enumAction aeAction)
{
    Action* pLast = pActions;
    while (pLast->pNextAction)
        pLast = pLast->pNextAction;
    Action* pNode = NiAlloc(Action, 1);
    Action* pResult;
    if (pNode)
        pResult = new (pNode) Action(pLast, 0, afValue, aeAction, 0, 0);
    else
        pResult = 0;
    pLast->pNextAction = pResult;
    DoAll(false);
    return pResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058CEF0 XB1.2.1 ? PC1.2 0x0058CE50 PC1.1 0x0057FF30 PC1.0 0x005800E0 XB1.0 ?.
void Tile::Set(SInt32 aiTrait, enumAction aeValue, enumAction aeAction)
{
    GetOrCreateValue(aiTrait)->Set(aeValue, aeAction);
}

// GLOBAL PC1.2.1 0x00B3B0A1 XB1.2.1 0x82AF155C PC1.2 0x00B3B0A1 PC1.1 0x00AFB660 PC1.0 0x00AE2110 XB1.0 ?. Name src: OR PDB
bool Tile::bIsMenuLoading;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00588B20 XB1.2.1 0x822E9378 PC1.2 0x00588AB0 PC1.1 0x0057C400 PC1.0 0x0057C5E0 XB1.0 ?.
void Tile::SetMenuDeleting()
{
    if (!bReleased && !bMenuDeleting)
    {
        bMenuDeleting = true;
        void* xelem = xChildren.GetHeadPos();
        while (xelem)
            xChildren.GetNext(xelem)->SetMenuDeleting();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058CF40 XB1.2.1 0x822EAEA8 PC1.2 0x0058CEA0 PC1.1 0x0057FF80 PC1.0 0x00580130 XB1.0 ?.
void Tile::ConnectTraitsToTree(TileTemplate* apTemplate)
{
    Tile* ptile = 0;
    Tile* first = 0;
    SInt32 itrait = 0;
    NiTListIterator pos = apTemplate->xList.GetHeadPos();
    while (pos)
    {
        TileTemplateItem* pitem = (TileTemplateItem*)apTemplate->xList.GetNext(pos);
        UInt32 type = pitem->iCmd;
        if (type == 0x28)
        {
            ptile = pitem->u.pTile;
            if (!first)
                first = ptile;
            Tile::bIsMenuLoading = true;
        }
        else if (type == 0x2D)
        {
            Tile::bIsMenuLoading = false;
            void* xelem = ptile->xTraits.GetHeadPos();
            while (xelem)
            {
                Value* pvalue = ptile->xTraits.GetNext(xelem);
                if (pvalue->GetIndex() != 0xFA2)
                    pvalue->DoAll(true);
            }
            ptile = ptile->pParent;
        }
        else if (type == 0x32)
        {
            if (ptile)
            {
                if ((pitem->fVal != 0.0f || !pitem->xStr.Length()) && pitem->u.iTA != 0xFDE && pitem->u.iTA != 0xFE6)
                {
                    float fValue = pitem->fVal;
                    Value* pvalue = ptile->GetOrCreateValue(pitem->u.iTA);
                    if (pvalue)
                        pvalue->Set(fValue);
                }
                else if (pitem->u.iTA == 0xBBA)
                {
                    ptile->SetName(pitem->xStr);
                }
                else
                {
                    const char* text = pitem->xStr.m_data;
                    if (pitem->u.iTA == 0xFE6)
                    {
                        Value* pvalue = ptile->GetOrCreateValue(pitem->u.iTA);
                        if (pvalue)
                            pvalue->Set(text);
                        ptile->bfNeedsUpdate |= 0x20;
                    }
                    else
                    {
                        Value* pvalue = ptile->GetOrCreateValue(pitem->u.iTA);
                        if (pvalue)
                            pvalue->Set(text);
                    }
                }
            }
            else
                Warning("Trait defined outside of any tile.");
        }
        else if (type == 0x1E)
            itrait = (SInt32)pitem->fVal;
        else if (type == 0x23)
            itrait = 0;
        else if (type == 0x37)
        {
            if (itrait)
            {
                UInt32 action = pitem->u.iTA;
                float fValue = pitem->fVal;
                ptile->GetOrCreateValue(itrait)->Set(fValue, (enumAction)action);
            }
            else
                Warning("Action defined outside of any trait.");
        }
        else if (type == 0x3C)
        {
            if (itrait)
            {
                Tile* target = Tile::GetTileByName(ptile, pitem->xStr.String());
                if (target)
                    ptile->Set(itrait, target, (SInt32)pitem->fVal, pitem->u.iTA);
            }
            else
                Warning("Action link defined outside of any trait.");
        }
        else if (type == 0x14)
        {
            if (itrait)
                ptile->Set(itrait, (enumAction)(SInt32)pitem->fVal, eGroupStart);
            else
                Warning("Action begun outside of any trait.");
        }
        else if (type == 0x19)
        {
            if (itrait)
                ptile->Set(itrait, (enumAction)(SInt32)pitem->fVal, eGroupEnd);
            else
                Warning("Action ended outside of any trait.");
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058DA70 XB1.2.1 0x822E7C30 PC1.2 0x0058D9D0 PC1.1 0x005804A0 PC1.0 0x00580650 XB1.0 ?.
void Tile::Release()
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread updates the menu tree this frees (breath menu)
#endif
    SetMenuDeleting();
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if (pim->pOverTileTarget == this)
    {
        pim->pOverTileTarget = 0;
        pim->pOverTileMenu = 0;
    }
    if (pim->pDragOverTileTarget == this)
    {
        pim->pDragOverTileTarget = 0;
        pim->pDragOverTileMenu = 0;
    }
#ifdef VIBLIVION
    if (InterfaceManager::spPickedTile == this)
        InterfaceManager::spPickedTile = 0;
#endif
    bReleased = true;
    SeverExtraData();
    SetParent(0, 0);
    while (xTraits.m_uiCount)
    {
        Value* pValue = ((NiTList<Tile::Value*>*)&xTraits)->RemoveHead();
        if (pValue)
            delete pValue;
    }
    if (pModel && pModel->GetParent())
    {
        SetDeviceThreadMode(3);
        pModel->GetParent()->DetachChild(pModel);
        SetDeviceThreadMode(2);
    }
    while (xChildren.m_uiCount)
    {
        Tile* pChild = ((NiTList<Tile*>*)&xChildren)->RemoveHead();
        if (pChild)
            delete pChild;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00589930 XB1.2.1 0x822EB810 PC1.2 0x005898B0 PC1.1 0x0057C9F0 PC1.0 0x0057CBD0 XB1.0 ?.
Tile* Tile::GetChildByName(const char* apName)
{
    NiTListItem<Tile*>* xelem = xChildren.m_pkHead;
    while (xelem)
    {
        Tile* pchild = xChildren.GetNext(xelem);
        if (!_mbscmp((const unsigned char*)pchild->xName.m_data, (const unsigned char*)apName))
            return pchild;
        Tile* ptile = pchild->GetChildByName(apName);
        if (ptile)
            return ptile;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058CA00 XB1.2.1 0x822EFAD0 PC1.2 0x0058C960 PC1.1 0x0057FAB0 PC1.0 0x0057FC60 XB1.0 ?.
void Tile::Value::Set(float afValue)
{
    bIsNumber = true;
    if (fValue != afValue || iIndex == 0xFDE)
    {
#ifdef VIBLIVION
        if (xString.String() || pActions->pNextAction)
            RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread's tile update reads what this frees
#endif
        xString.Set("", 0);
        fValue = afValue;
        ClearActions();
        DoAll(true);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0058CA50 XB1.2.1 0x822EFB78 PC1.2 0x0058C9B0 PC1.1 0x0057FB00 PC1.0 0x0057FCB0 XB1.0 ?.
void Tile::Value::Set(const char* apString)
{
    bool bwasNumber = bIsNumber;
    bIsNumber = false;
    BSStringT<char> xtemp(apString);
    if (!xtemp.m_data || !xtemp.Length())
        xtemp = " ";
    if (bwasNumber || xString.Compare(xtemp.m_data, false))
    {
#ifdef VIBLIVION
        RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread's tile update reads the string this frees
#endif
        xString = xtemp;
        fValue = 0.0f;
        ClearActions();
        DoAll(true);
    }
}

// Moves the tile under a new parent, next to a child it replaces.
#ifndef __clang__   // folded in LinkFixes.cpp; clang instantiates the primary
template <>
void NiTPointerListBase<DFALL<Tile*>, Tile*>::AddHead(Tile* const& element);
#endif

// FUNCTION PC1.2.1 0x0058FAB0 XB1.2.1 0x822E7AA8 PC1.2 0x0058FA10 PC1.1 0x005822C0 PC1.0 0x00582470 XB1.0 ?.
Tile::~Tile()
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if (pim->pOverTileTarget == this)
    {
        pim->pOverTileTarget = 0;
        pim->pOverTileMenu = 0;
    }
    if (pim->GetCurrentFocusTarget() == this)
        pim->pMouseOverTarget = 0;
#ifdef VIBLIVION
    if (InterfaceManager::spPickedTile == this)
        InterfaceManager::spPickedTile = 0;
#endif
    if (!bReleased)
    {
        SendProgramFlowMessage("WARNING: Base tile should have been released before deleted.");
        Release();
    }
    for (FadeControl* pthis = pFadeControls; pthis;)
    {
        FadeControl* pnext = pFadeControls->pNext;
        if (pthis)
            delete pthis;
        pthis = pnext;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058DA00 XB1.2.1 0x822E7B88 PC1.2 0x0058D960 PC1.1 0x00580430 PC1.0 0x005805E0 XB1.0 ?.
void Tile::Init(Tile* apParent, const char* apName, Tile* apReplacedTile)
{
    bReleased = 0;
    bMenuDeleting = 0;
    pParent = 0;
    bfNeedsUpdate = 2;
    pModel = 0;
    xName.Set("", 0);
    pFadeControls = 0;
    if (apParent)
        SetParent(apParent, apReplacedTile);
    if (apName)
        SetName(apName);
    if (!Tile::xTextTable[1].GetSize())
        LoadTextTable();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058D1C0 XB1.2.1 0x822EE370 PC1.2 0x0058D120 PC1.1 0x00580200 PC1.0 0x005803B0 XB1.0 ?.
void Tile::SetParent(Tile* apParent, Tile* apReplacedTile)
{
    Tile* pOld = pParent;
    if (pOld && !pOld->bReleased)
    {
        float fCount = pOld->GetFloat(Tile::eChildCount) - 1.0f;
        Value* pvalue = pOld->GetOrCreateValue(Tile::eChildCount);
        if (pvalue)
            pvalue->Set(fCount);
        ((NiTList<Tile*>*)&pParent->xChildren)->Remove(this);
    }
    pParent = apParent;
    if (!apParent)
        return;
    float fCount = apParent->GetFloat(Tile::eChildCount) + 1.0f;
    Value* pvalue = apParent->GetOrCreateValue(Tile::eChildCount);
    if (pvalue)
        pvalue->Set(fCount);
    if (apReplacedTile)
    {
        NiTListIterator xelem = ((NiTList<Tile*>*)&pParent->xChildren)->GetHeadPos();
        while (xelem)
        {
            NiTListIterator xlast_elem = xelem;
            if (((NiTList<Tile*>*)&pParent->xChildren)->GetNext(xelem) == apReplacedTile)
            {
                ((NiTList<Tile*>*)&pParent->xChildren)->Remove(this);
                ((NiTList<Tile*>*)&pParent->xChildren)->InsertAfter((NiTListItem<Tile*>*)xlast_elem, this);
                return;
            }
        }
        ((NiTList<Tile*>*)&pParent->xChildren)->AddHead(this);
        return;
    }
    ((NiTList<Tile*>*)&pParent->xChildren)->AddHead(this);
}

#if OBLIVION_VERSION < OBLIVION_1_1_425
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x0057CF50 XB1.0 ?.
void Tile::ForceTextureRelease(bool abChild)
{
    if (pModel)
    {
        NiAVObject* xnode = pModel->GetAt(0);
        if (GetType() == 0x386 && xnode)
        {
            NiTexturingProperty* ptex = (NiTexturingProperty*)xnode->GetProperty(NiProperty::TEXTURING);
            if (ptex)
            {
                ptex->SetBaseTexture(0);
                bfNeedsUpdate |= 0x20;
            }
        }
    }
    NiTListItem<Tile*>* node = xChildren.m_pkHead;
    while (node)
        xChildren.GetNext(node)->ForceTextureRelease(true);
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00589D60 XB1.2.1 0x822F0680 PC1.2 0x00589CE0 PC1.1 0x0057CD70 PC1.0 - XB1.0 -.
void Tile::ForceTextureRelease()
{
    if (pModel)
    {
        NiAVObject* xnode = pModel->GetAt(0);
        if (GetType() == 0x386 && xnode)
        {
            NiTexturingProperty* ptex = (NiTexturingProperty*)xnode->GetProperty(NiProperty::TEXTURING);
            if (ptex)
            {
                ptex->SetBaseTexture(0);
                bfNeedsUpdate |= 0x20;
            }
        }
    }
    NiTListItem<Tile*>* xelem = xChildren.m_pkHead;
    while (xelem)
    {
        Tile* ptile = xChildren.GetNext(xelem);
        if (ptile != HUDReticle::GetCrosshairTile() && ptile != HUDReticle::GetSneakTile()
            && ptile != HUDReticle::GetEnemyHealthTile())
            ptile->ForceTextureRelease();
    }
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0058CEB0 XB1.2.1 ? PC1.2 0x0058CE10 PC1.1 0x0057FEF0 PC1.0 0x005800A0 XB1.0 ?.
void Tile::Set(SInt32 aiTrait, float afValue)
{
    Value* pvalue = GetOrCreateValue(aiTrait);
    if (pvalue)
        pvalue->Set(afValue);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0058CED0 XB1.2.1 ? PC1.2 0x0058CE30 PC1.1 0x0057FF10 PC1.0 0x005800C0 XB1.0 ?.
void Tile::Set(SInt32 aiTrait, const char* apString)
{
    Value* pvalue = GetOrCreateValue(aiTrait);
    if (pvalue)
        pvalue->Set(apString);
}

// FUNCTION PC1.2.1 0x0057D440 XB1.2.1 0x822E0F20 PC1.2 0x0057D370 PC1.1 0x00570EF0 PC1.0 0x00571100 XB1.0 ?.
// FUNCTION PC1.2.1 0x0057D420 XB1.2.1 ? PC1.2 0x0057D350 PC1.1 0x00570ED0 PC1.0 0x005710E0 XB1.0 ?.
template class NiTListBase<DFALL<Tile::Value *>,Tile::Value *>;

// FUNCTION PC1.2.1 0x00580270 XB1.2.1 0x822E1000 PC1.2 0x005801C0 PC1.1 0x00572820 PC1.0 0x005729F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0057E450 XB1.2.1 0x822E0F78 PC1.2 0x0057E3A0 PC1.1 0x00572780 PC1.0 0x00572950 XB1.0 ?.
template class NiTPointerListBase<DFALL<Tile::Value *>,Tile::Value *>;

// FUNCTION PC1.2.1 0x00580250 XB1.2.1 ? PC1.2 0x005801A0 PC1.1 F0x00572780 PC1.0 F0x00572950 XB1.0 ?.
template class NiTList<Tile::Value *>;

// FUNCTION PC1.2.1 0x00588B00 XB1.2.1 0x822F0B58 PC1.2 0x00588A90 PC1.1 0x0057C300 PC1.0 0x0057C4E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00588AC0 XB1.2.1 ? PC1.2 0x00588A50 PC1.1 0x0057C270 PC1.0 0x0057C450 XB1.0 ?.
template class NiTListBase<DFALL<Tile::StringListElement *>,Tile::StringListElement *>;

// FUNCTION PC1.2.1 0x00589840 XB1.2.1 0x822F1200 PC1.2 0x005897F0 PC1.1 0x0057CF00 PC1.0 0x0057D0A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005897E0 XB1.2.1 ? PC1.2 0x00589760 PC1.1 0x0057CE00 PC1.0 0x0057CFC0 XB1.0 ?.
template class NiTPointerListBase<DFALL<Tile::StringListElement *>,Tile::StringListElement *>;

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00589860 XB1.2.1 ? PC1.2 0x005897C0 PC1.1 0x0057CEE0 PC1.0 0x0057D080 XB1.0 ?.
// FUNCTION PC1.2.1 0x00589880 XB1.2.1 ? PC1.2 0x005897E0 PC1.1 F0x0057CE00 PC1.0 F0x0057CFC0 XB1.0 ?.
template class NiTList<Tile::StringListElement *>;

// FUNCTION PC1.2.1 0x0058A080 XB1.2.1 0x822F0C80 PC1.2 0x005897F0 PC1.1 0x00578510 PC1.0 0x0057D060 XB1.0 ?.
// FUNCTION PC1.2.1 0x00584B30 XB1.2.1 0x822E3680 PC1.2 0x00584B20 PC1.1 0x005784C0 PC1.0 0x00578310 XB1.0 ?.
template class NiTPointerListBase<DFALL<Tile::TileTemplateItem *>,Tile::TileTemplateItem *>;

// FUNCTION PC1.2.1 0x00585210 XB1.2.1 ? PC1.2 0x005851E0 PC1.1 F0x005784C0 PC1.0 F0x00578310 XB1.0 ?.
template class NiTList<Tile::TileTemplateItem *>;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00589740 XB1.2.1 0x822F0950 PC1.2 0x005896C0 PC1.1 0x00861720 PC1.0 0x006E13F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00589750 XB1.2.1 0x822F0990 PC1.2 0x005896D0 PC1.1 0x00567AB0 PC1.0 0x00861610 XB1.0 ?.

// FUNCTION PC1.2.1 0x00588AD0 XB1.2.1 0x822F0BB0 PC1.2 0x00588A60 PC1.1 0x0057C2D0 PC1.0 0x0057C4B0 XB1.0 ?.
template class NiTArray<Tile::StringListElement * >;

// FUNCTION PC1.2.1 0x0057D430 XB1.2.1 ? PC1.2 0x0057D360 PC1.1 0x00570EE0 PC1.0 0x005710F0 XB1.0 ?.
template class NiTListBase<DFALL<Tile *>,Tile *>;

// FUNCTION PC1.2.1 0x0057D460 XB1.2.1 0x822E1060 PC1.2 0x0057D390 PC1.1 0x00570F10 PC1.0 0x00571120 XB1.0 ?.
template class NiTListBase<DFALL<Tile * >, Tile * >;

// FUNCTION PC1.2.1 0x0057E4B0 XB1.2.1 ? PC1.2 0x0057E400 PC1.1 0x005727D0 PC1.0 0x005729A0 XB1.0 ?.
template class NiTPointerListBase<DFALL<Tile *>,Tile *>;

// FUNCTION PC1.2.1 0x00580260 XB1.2.1 ? PC1.2 0x005801B0 PC1.1 F0x005727D0 PC1.0 F0x005729A0 XB1.0 ?.
template class NiTList<Tile *>;

// FUNCTION PC1.2.1 0x00580290 XB1.2.1 0x822E10B8 PC1.2 0x005801E0 PC1.1 0x00572840 PC1.0 0x00572A10 XB1.0 ?.

// FUNCTION PC1.2.1 0x00588A30 XB1.2.1 ? PC1.2 0x005889C0 PC1.1 0x0057C280 PC1.0 0x0057C460 XB1.0 ?.
template class NiTListBase<DFALL<float>,float>;

// FUNCTION PC1.2.1 0x00588A40 XB1.2.1 0x822F09A8 PC1.2 0x005889D0 PC1.1 0x0057C320 PC1.0 0x0057C500 XB1.0 ?.
template class NiTListBase<DFALL<float >, float >;

// FUNCTION PC1.2.1 0x00589690 XB1.2.1 0x822F0848 PC1.2 0x00589610 PC1.1 0x0057CE90 PC1.0 0x0057D010 XB1.0 ?.

// FUNCTION PC1.2.1 0x00589D30 XB1.2.1 ? PC1.2 0x00589CB0 PC1.1 F0x0057CE90 PC1.0 F0x0057D010 XB1.0 ?.
template class NiTList<float>;

// FUNCTION PC1.2.1 0x00589D40 XB1.2.1 0x822EFA70 PC1.2 0x00589CC0 PC1.1 0x0057D680 PC1.0 0x0057D820 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058E7D0 XB1.2.1 0x822EBFC8 PC1.2 0x0058E730 PC1.1 0x005809F0 PC1.0 0x00580BA0 XB1.0 ?.
void Tile::ScrollToListItem()
{
    SInt32 itype = 0;
    Tile* pscroll = pParent->GetFirstRefCopy(Tile::eXScroll, itype);
    if (!pscroll)
        return;
    Value* pValue = pscroll->GetOrCreateValue(Tile::eUser5);
    if (pValue)
        pValue->Set(-999999.0f);
    float fPos = GetFloat(Tile::eXScroll);
    pValue = pscroll->GetOrCreateValue(Tile::eUser5);
    if (pValue)
        pValue->Set(fPos);
    pValue = pscroll->GetOrCreateValue(Tile::eUser5);
    if (pValue)
        pValue->Set(0.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058BDD0 XB1.2.1 0x822EED50 PC1.2 0x0058BD30 PC1.1 0x0057EEA0 PC1.0 0x0057F050 XB1.0 ?.
void Tile::Value::OnChange()
{
    if (pParent->bMenuDeleting)
        return;
    Action* pOp;
    for (pOp = pReactions->pNextReaction; pOp; pOp = pOp->pNextReaction)
    {
        if (IsString())
        {
            Action* pRoot = pOp;
            while (pRoot->pPrevAction)
                pRoot = pRoot->pPrevAction;
            if (pRoot->uValue.pValue->xString.CompareI(xString.m_data))
            {
#ifdef VIBLIVION
                if (pRoot->uValue.pValue->xString.m_data)
                    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread's tile update reads the string this frees
#endif
                pRoot->uValue.pValue->xString = xString;
                pRoot->uValue.pValue->fValue = 0.0f;
                if (pRoot->uValue.pValue->pParent->GetType() == 0x387)
                    pRoot->uValue.pValue->pParent->bfNeedsUpdate |= 2;
                if (pRoot->uValue.pValue->iIndex == 0xFE6)
                    pRoot->uValue.pValue->pParent->bfNeedsUpdate |= 0x20;
            }
        }
        else
            pOp->uValue.fValue = fValue;
    }
    Value* plast_value = 0;
    for (pOp = pReactions->pNextReaction; pOp; pOp = pOp->pNextReaction)
    {
        Value* pTarget = 0;
        if (pOp->eAction)
        {
            Action* pRoot = pOp;
            while (pRoot->pPrevAction)
                pRoot = pRoot->pPrevAction;
            pTarget = pRoot->uValue.pValue;
            if (pTarget && pTarget != plast_value)
                pTarget->DoAll(false);
        }
        plast_value = pTarget;
    }
}

// Trait names: the runtime-added list and the lookup lists by first letter.
// INIT PC1.2.1 0x009FBCA0 XB1.2.1 ? PC1.2 0x009FB9C0 PC1.1 0x009C9AD0 PC1.0 0x009B9FE0 XB1.0 ?.
// DEST PC1.2.1 0x00A24A60 XB1.2.1 ? PC1.2 0x00A24780 PC1.1 0x009F9870 PC1.0 0x009E81F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B0B0 XB1.2.1 ? PC1.2 0x00B3B0B0 PC1.1 0x00AFB6B0 PC1.0 0x00AE2160 XB1.0 ?. Name src: OR PDB
NiTList<Tile::StringListElement*> Tile::xTextTable[28];

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058A0A0 XB1.2.1 0x822E7E68 PC1.2 0x0058A000 PC1.1 0x0057D9A0 PC1.0 0x0057DB40 XB1.0 ?.
void Tile::AddToTable(char* apText, SInt32 aiIndex)
{
    if (!apText || !*apText)
        return;
    char c = *apText;
    SInt32 iBucket;
    iBucket = CharToTextTableIndex(c);
    if (c == '_')
    {
        Tile::xTextTableUser.Add(new StringListElement(aiIndex, apText));
        return;
    }
    Tile::xTextTable[iBucket].AddHead(new StringListElement(aiIndex, apText));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058B040 XB1.2.1 0x822E9198 PC1.2 0x0058AFA0 PC1.1 0x0057E940 PC1.0 0x0057EAE0 XB1.0 ?.
SInt32 Tile::AddNewTrait(const char* apString, SInt32 aiIndex)
{
    char c = *apString;
    SInt32 iindex = CharToTextTableIndex(c);
    if (c == '_')
    {
        for (UInt32 a = 0; a < Tile::xTextTableUser.GetSize(); ++a)
        {
            StringListElement* pitem = reinterpret_cast<StringListElement*>(Tile::xTextTableUser.GetAt(a));
            if (*pitem->pString.m_data && !_mbsicmp((const unsigned char*)pitem->pString.m_data, (const unsigned char*)apString))
            {
                ++pitem->iAccessCount;
                return pitem->iIndex;
            }
        }
    }
    else
    {
        {
            NiTListItem<StringListElement*>* xelem = Tile::xTextTable[iindex].GetHeadPos();
            while (xelem)
            {
                StringListElement* pitem = Tile::xTextTable[iindex].GetNext(xelem);
                if (*pitem->pString.m_data && !_mbsicmp((const unsigned char*)pitem->pString.m_data, (const unsigned char*)apString))
                {
                    ++pitem->iAccessCount;
                    return pitem->iIndex;
                }
            }
        }
    }
    if (aiIndex == (UInt32)-1)
        aiIndex = Tile::xTextTableUser.GetSize() + 10000;
    StringListElement* pitem = new StringListElement(aiIndex, BSStringT<char>(apString));
    pitem->iAccessCount = 0;
    Tile::xTextTableUser.Add(pitem);
    return aiIndex;
}

// FUNCTION PC1.2.1 0x00589540 XB1.2.1 ? PC1.2 0x005894D0 PC1.1 0x0057C140 PC1.0 0x0057C320 XB1.0 ?.
Tile::Extra::~Extra()
{
    if (pTile)
    {
        pTile->pParent = GetTileFromNode(pNode->GetParent());
        Tile* tile = pTile;
        tile->pModel = 0;
    }
    pTile = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00588FC0 XB1.2.1 0x822E9F68 PC1.2 0x00588F50 PC1.1 0x0057C860 PC1.0 0x0057CA40 XB1.0 ?.
SInt32 Tile::TextToTraitAndParam(const char* apText, char* apParam)
{
    char text[256];
    if (!apText || !*apText || !apParam)
        return 0;
    SInt32 iParam = -1;
    *apParam = 0;
    text[0] = 0;
    for (SInt32 i = 0; i < 255 && apText[i]; i++)
    {
        apParam[i + 1] = 0;
        text[i + 1] = 0;
        char c = apText[i];
        if (c == '(')
            iParam = 0;
        else if (c == ')')
            i = 256;
        else if (iParam >= 0)
            apParam[iParam++] = c;
        else
            text[i] = c;
    }
    return TextToTrait(text);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00589080 XB1.2.1 ? PC1.2 0x00589010 PC1.1 0x0057C920 PC1.0 0x0057CB00 XB1.0 ?.
const char* Tile::TraitToText(SInt32 aiTrait)
{
    if ((SInt32)aiTrait >= 10000)
    {
        StringListElement* pItem = reinterpret_cast<StringListElement*>(Tile::xTextTableUser.m_pBase[aiTrait - aiTrait / 10000 * 10000]);
        if (pItem && aiTrait == pItem->iIndex && *pItem->pString.m_data)
            return pItem->pString.m_data;
        return 0;
    }
    for (SInt32 itrait = 0; itrait < 28; itrait++)
    {
        NiTListItem<StringListElement*>* piter = Tile::xTextTable[itrait].GetHeadPos();
        while (piter)
        {
            StringListElement* pItem = Tile::xTextTable[itrait].GetNext(piter);
            if (aiTrait == pItem->iIndex && *pItem->pString.m_data)
                return pItem->pString.m_data;
        }
    }
    return 0;
}

// FUNCTION PC1.2.1 0x005897C0 XB1.2.1 0x822F0CE0 PC1.2 0x00589740 PC1.1 0x0057C3E0 PC1.0 0x0057C5C0 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00588E60 XB1.2.1 0x822E9C88 PC1.2 0x00588DF0 PC1.1 0x0057BC70 PC1.0 0x0057BE50 XB1.0 ?.
Tile* Tile::GetTileFromNode(NiNode* apNode)
{
    if (!apNode || !apNode->GetExtraDataSize())
        return 0;
    Tile* ptile = 0;
    UInt32 a = 0;
    NiExtraData* pextra = apNode->m_ppkExtra[0];
    if (!pextra)
        pextra = apNode->GetParent()->m_ppkExtra[0];
    if (pextra)
    {
        do
        {
            if (!strcmp(pextra->GetName(), "Tileptr"))
            {
                ptile = ((Extra*)pextra)->pTile;
                break;
            }
            a++;
            if (a >= apNode->GetExtraDataSize())
                break;
            pextra = apNode->m_ppkExtra[(UInt16)a];
        } while (pextra);
    }
    return ptile;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00589430 XB1.2.1 0x822EE048 PC1.2 0x005893C0 PC1.1 0x0057CA70 PC1.0 0x0057CC50 XB1.0 ?.
void Tile::UpdateClipwindows()
{
    NiTListItem<Tile*>* xelem = xChildren.m_pkHead;
    while (xelem)
    {
        Tile* pitem = xChildren.GetNext(xelem);
        if (pitem->GetFloat(Tile::eClipWindow) == 2.0f)
            pitem->bfNeedsUpdate |= 0x100;
        else
            pitem->UpdateClipwindows();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00589B10 XB1.2.1 0x822EE8E8 PC1.2 0x00589A90 PC1.1 0x0057CC80 PC1.0 0x0057CE60 XB1.0 ?.
Tile* Tile::SearchForTileByName(Tile* apTarget, const char* apName)
{
    if (!apTarget)
        return 0;
    if (apTarget->xName.String() && !_mbsicmp((const unsigned char*)apTarget->xName.m_data, (const unsigned char*)apName))
        return apTarget;
    NiTListItem<Tile*>* xelem = apTarget->xChildren.m_pkHead;
    while (xelem)
    {
        Tile* pitem = SearchForTileByName(apTarget->xChildren.GetNext(xelem), apName);
        if (pitem)
            return pitem;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005894F0 XB1.2.1 0x822EE978 PC1.2 0x00589480 PC1.1 0x0057CCE0 PC1.0 0x0057CEC0 XB1.0 ?.
Tile* Tile::SearchForTileByID(Tile* apTarget, SInt32 aiID)
{
    if (apTarget && apTarget->GetFloat(Tile::eID) == (float)aiID)
        return apTarget;
    NiTListItem<Tile*>* xelem = apTarget->xChildren.m_pkHead;
    while (xelem)
    {
        Tile* child = apTarget->xChildren.GetNext(xelem);
        Tile* pitem = SearchForTileByID(child, aiID);
        if (pitem)
            return pitem;
    }
    return 0;
}

// FUNCTION PC1.2.1 0x005888E0 XB1.2.1 INLINEE PC1.2 0x005888B0 PC1.1 0x0057C080 PC1.0 0x0057C260 XB1.0 ?.
Tile::Action::~Action()
{
    Action* pRoot = this;
    while (pRoot->pPrevAction)
        pRoot = pRoot->pPrevAction;
    if (pPrevAction)
        pPrevAction->pNextAction = pNextAction;
    if (pNextAction)
        pNextAction->pPrevAction = pPrevAction;
    if (pPrevReaction)
        pPrevReaction->pNextReaction = pNextReaction;
    if (pNextReaction)
        pNextReaction->pPrevReaction = pPrevReaction;
    pPrevAction = 0;
    pNextAction = 0;
    pPrevReaction = 0;
    pNextReaction = 0;
}

// FUNCTION PC1.2.1 0x005888C0 XB1.2.1 ? PC1.2 0x00588890 PC1.1 0x0057C060 PC1.0 0x0057C240 XB1.0 ?.
Tile::Action::Action(Value* apOwner)
{
    pPrevAction = 0;
    pNextAction = 0;
    uValue.pValue = apOwner;
    eAction = eTop;
    pPrevReaction = 0;
    pNextReaction = 0;
}

// FUNCTION PC1.2.1 0x00589BB0 XB1.2.1 0x822EEBA8 PC1.2 0x00589B30 PC1.1 0x0057ED30 PC1.0 0x0057EEE0 XB1.0 ?.
Tile::Value::~Value()
{
    while (pActions->pNextAction)
    {
        Action* pNode = pActions->pNextAction;
        delete pNode;
    }
    delete pActions;
    pActions = 0;
    while (pReactions->pNextReaction)
    {
        Action* pNode = pReactions->pNextReaction;
        delete pNode;
    }
    delete pReactions;
    pReactions = 0;
    xString.Free(0);
    pParent = 0;
    fValue = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00588930 XB1.2.1 ? PC1.2 0x00588900 PC1.1 0x0057C0D0 PC1.0 0x0057C2B0 XB1.0 ?.
Tile::Action* Tile::Value::ClearActions()
{
    Action* pact = pActions;
    while (pact->pNextAction)
    {
        Action* pdel = pact->pNextAction;
        delete pdel;
    }
    return pActions;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00589AA0 XB1.2.1 0x822EE560 PC1.2 0x00589A20 PC1.1 0x0057CC00 PC1.0 0x0057CDE0 XB1.0 ?.
void Tile::DeleteModel()
{
    NiNode* pmodel = pModel;
    if (!pmodel)
        return;
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread draws the menu tree this node leaves
#endif
    SeverExtraData();
    if (pmodel->GetParent())
    {
        SetDeviceThreadMode(3);
        pmodel->GetParent()->DetachChild(pmodel);
        SetDeviceThreadMode(2);
    }
    pModel = 0;
}

// Finds the value of a trait in the sorted trait list, or creates and links it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058B220 XB1.2.1 0x822E96B0 PC1.2 0x0058B180 PC1.1 0x0057EB20 PC1.0 0x0057ECC0 XB1.0 ?.
Tile::Value* Tile::GetOrCreateValue(SInt32 aiTrait)
{
    bool insert_before = false;
    NiTListItem<Value*>* xelem = xTraits.m_pkHead;
    NiTListItem<Value*>* xelemLast = xelem;
    while (xelem)
    {
        xelemLast = xelem;
        Value* pvalue = xTraits.GetNext(xelem);
        if (pvalue)
        {
            if ((SInt32)pvalue->GetIndex() == (SInt32)aiTrait)
                return pvalue;
            if ((SInt32)pvalue->GetIndex() > (SInt32)aiTrait)
            {
                insert_before = true;
                break;
            }
        }
    }
    Value* pNew = new Value(aiTrait);
    if (pNew)
    {
        pNew->pParent = this;
        if (insert_before && xelemLast)
            xTraits.InsertBefore(xelemLast, pNew);
        else
            xTraits.AddTail(pNew);
    }
    return pNew;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00589890 XB1.2.1 0x822E9D68 PC1.2 0x00589810 PC1.1 0x0057C730 PC1.0 0x0057C910 XB1.0 ?.
void Tile::SeverExtraData()
{
    if (!pModel || !pModel->GetExtraDataSize())
        return;
    UInt16 a = 0;
    NiExtraData* pextra = pModel->m_ppkExtra[0];
    while (pextra)
    {
        if (NiIsKindOf(NiExtraData, pextra))
        {
            ((Extra*)pextra)->pTile = 0;
            return;
        }
        pextra = pModel->m_ppkExtra[++a];
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00588EF0 XB1.2.1 0x822E9E08 PC1.2 0x00588E80 PC1.1 0x0057C790 PC1.0 0x0057C970 XB1.0 ?.
SInt32 Tile::TextToTrait(const char* apText)
{
    if (!apText || !*apText)
        return 0;
    char c = *apText;
    UInt32 a;
    a = CharToTextTableIndex(c);
    if (c == '_')
    {
        for (UInt32 i = 0; i < Tile::xTextTableUser.GetSize(); ++i)
        {
            StringListElement* pitem = reinterpret_cast<StringListElement*>(Tile::xTextTableUser.GetAt(i));
            if (pitem->pString[0U] && !_mbsicmp((const unsigned char*)pitem->pString.String(), (const unsigned char*)apText))
            {
                ++pitem->iAccessCount;
                return pitem->iIndex;
            }
        }
        return 0;
    }
    NiTListItem<StringListElement*>* xelem = Tile::xTextTable[a].GetHeadPos();
    while (xelem)
    {
        StringListElement* pitem = Tile::xTextTable[a].GetNext(xelem);
        if (*pitem->pString.m_data && !_mbsicmp((const unsigned char*)pitem->pString.m_data, (const unsigned char*)apText))
        {
            ++pitem->iAccessCount;
            return pitem->iIndex;
        }
    }
    return 0;
}

// FUNCTION PC1.2.1 0x0058BCD0 XB1.2.1 0x822F0C10 PC1.2 0x0058BC30 PC1.1 0x0057D8E0 PC1.0 0x0057DA80 XB1.0 ?.
Tile::TileTemplate::TileTemplate(const char* apName, BuildStorage* apStorage)
{
    xName.Set(apName, 0);
    pParent = apStorage;
}

// FUNCTION PC1.2.1 0x005852C0 XB1.2.1 0x822E35B0 PC1.2 0x00585290 PC1.1 0x00578700 PC1.0 0x005788B0 XB1.0 ?.
Tile::TileTemplate::~TileTemplate()
{
    Clear();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058BC20 XB1.2.1 ? PC1.2 0x0058BB80 PC1.1 0x00580330 PC1.0 0x005804E0 XB1.0 ?.
void Tile::TileTemplate::Clear()
{
    while (xList.GetSize())
    {
        TileTemplateItem* pValue = (TileTemplateItem*)xList.RemoveHead();
        if (pValue)
            delete pValue;
    }
}

// FUNCTION PC1.2.1 0x00589FA0 XB1.2.1 ? PC1.2 0x00589F20 PC1.1 0x0057D870 PC1.0 0x0057DA10 XB1.0 ?.
Tile::TileTemplateItem::TileTemplateItem(SInt32 aiCmd, float afValue, const char* apString, SInt32 aiTA, SInt32 aiLine)
{
    iCmd = aiCmd;
    fVal = afValue;
    xStr.Set(apString, 0);
    u.iTA = aiTA;
    iLine = aiLine;
}

// FUNCTION PC1.2.1 0x0058CD30 XB1.2.1 0x822F0470 PC1.2 0x0058CC90 PC1.1 0x0057FDA0 PC1.0 0x0057FF50 XB1.0 ?.
Tile::BuildStorage::BuildStorage()
{
    pTemplate = new TileTemplate("main", this);
    pCurrentTemplate = 0;
    bDeleteTemplates = true;
}

// FUNCTION PC1.2.1 0x0058CDB0 XB1.2.1 0x822E18C8 PC1.2 0x0058CD10 PC1.1 0x00582260 PC1.0 0x00582410 XB1.0 ?.
Tile::BuildStorage::~BuildStorage()
{
    if (pTemplate)
        delete pTemplate;
    pCurrentTemplate = 0;
    if (bDeleteTemplates)
    {
        BSSimpleList<TileTemplate*>* node = &xSubTemplates;
        while (node)
        {
            if (node->m_item)
                delete node->m_item;
            node = node->m_pkNext;
        }
    }
    xSubTemplates.RemoveAll();
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0058CE30 XB1.2.1 0x822F04F8 PC1.2 0x0058CD90 PC1.1 0x0057FE10 PC1.0 0x0057FFC0 XB1.0 ?.
Tile::TileTemplate* Tile::BuildStorage::NewSubTemplate(const char* pName)
{
    TileTemplate* ptemplate = new TileTemplate(pName, this);
    ((BSSimpleList<void*>*)&xSubTemplates)->Append(ptemplate);
    return ptemplate;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void Tile_SetTraitValue(Tile* apTile, UInt32 aiTrait, float afValue)
{
    Tile::Value* pValue = apTile->GetOrCreateValue(aiTrait);
    if (pValue)
        pValue->Set(afValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058D960 XB1.2.1 ? PC1.2 0x0058D8C0 PC1.1 0x00580390 PC1.0 0x00580540 XB1.0 ?.
bool Tile::FadeControl::UpdateFadeControl()
{
    float fProgress = InterfaceManager::GetTimerPercent((Menu*)this);
    Tile_SetTraitValue(pParent, iTrait, (fEnd - fStart) * fProgress + fStart);
    pParent->bfNeedsUpdate |= 0x80;
    if (fProgress == 1.0f)
    {
        Tile_SetTraitValue(pParent, iTrait, fEnd);
        Terminate();
        return true;
    }
    return false;
}

// Lower bound of the trait IDs that cannot be linked.

// GLOBAL PC1.2.1 0x00B13BC0 XB1.2.1 ? PC1.2 0x00B13BC0 PC1.1 0x00AD4680 PC1.0 0x00ABF090 XB1.0 ?. Name src: OR PDB
SInt32 Tile::iTextTableNextNew = 10000;

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0058CC60 XB1.2.1 0x822EFC90 PC1.2 0x0058CBC0 PC1.1 0x0057FCD0 PC1.0 0x0057FE80 XB1.0 ?.
Tile::Action* Tile::Value::AddAction(Tile* apSourceTile, SInt32 aeSourceTrait, UInt32 aiActionType)
{
    if (aeSourceTrait >= 0xFA1 && (aeSourceTrait < Tile::iTextTableNextNew || aeSourceTrait >= 0x2710))
    {
        Action* pLast = pActions;
        pLast->eAction = Tile::eTop;
        while (pLast->pNextAction)
            pLast = pLast->pNextAction;
        Action* pNode = NiAlloc(Action, 1);
        Action* pNew;
        if (pNode)
        {
            pNew = new (pNode) Action(pLast, 0, apSourceTile->GetFloat(aeSourceTrait), (enumAction)aiActionType, 0, 0);
        }
        else
            pNew = 0;
        pLast->pNextAction = pNew;
        Action* pReaction = apSourceTile->GetOrCreateValue(aeSourceTrait)->pReactions;
        while (pReaction->pNextReaction)
            pReaction = pReaction->pNextReaction;
        pReaction->pNextReaction = pNew;
        pNew->pPrevReaction = pReaction;
        DoAll(false);
        return pNew;
    }
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00588890 XB1.2.1 ? PC1.2 0x00588860 PC1.1 0x0057BC60 PC1.0 0x0057BE40 XB1.0 ?.
float Tile::GetMaximumDepth()
{
    return Menu::GetMaxDepth();
}

// The ancestor just below the root tile.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline Tile* MenuRootChild(Tile* pTile)
{
    while (pTile && pTile->GetParent() && pTile->GetParent()->GetParent())
        pTile = pTile->GetParent();
    return pTile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005898F0 XB1.2.1 0x822EB778 PC1.2 0x00589870 PC1.1 0x0057C9B0 PC1.0 0x0057CB90 XB1.0 ?.
Menu* Tile::GetMenu()
{
    Tile* ptile = MenuRootChild(this);
    if (ptile && ptile->GetType() == 0x389)
        return ((TileMenu*)ptile)->GetMenu();
    return 0;
}

// FUNCTION PC1.2.1 0x00590580 XB1.2.1 ? PC1.2 0x005904E0 PC1.1 0x00583570 PC1.0 0x00583730 XB1.0 ?.
Tile::Extra::Extra(Tile* t, NiNode* n)
{
    pTile = t;
    pNode = n;
    SetName("Tileptr");
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x005896F0 XB1.2.1 ? PC1.2 0x00589670 PC1.1 0x0057CE50 PC1.0 0x00567B50 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x005889F0 XB1.2.1 0x822F08D0 PC1.2 0x00588980 PC1.1 0x0057C290 PC1.0 0x0057C470 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Tile::FadeControl::Init()
{
    InterfaceManager::NewTimer((Menu*)this, fLen);
    pNext = pParent->pFadeControls;
    pParent->pFadeControls = this;
    pParent->bfNeedsUpdate |= 0x80;
}

// FUNCTION PC1.2.1 0x00588A70 XB1.2.1 INLINEE PC1.2 0x00588A00 PC1.1 0x0057C390 PC1.0 0x0057C570 XB1.0 ?.
Tile::FadeControl::FadeControl(Tile* apParent, SInt32 aiTrait, float afStart, float afEnd, float afLen)
{
    pParent = apParent;
    iTrait = aiTrait;
    fStart = afStart;
    fEnd = afEnd;
    fLen = afLen;
    Init();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00589980 XB1.2.1 0x822EE250 PC1.2 0x00589900 PC1.1 0x0057CAD0 PC1.0 0x0057CCB0 XB1.0 ?.
void Tile::AddFadeControl(SInt32 aiTrait, float afStart, float afEnd, float afLength)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread runs and deletes fade controls as it updates the menus
#endif
    for (FadeControl* pfade = pFadeControls; pfade; )
    {
        if (pfade->iTrait == aiTrait)
        {
            float fEnd = pfade->fEnd;
            if (afEnd == fEnd)
                return;
            pfade = pfade->Terminate();
        }
        else
            pfade = pfade->pNext;
    }
    if (GetFloat(aiTrait) == afEnd)
        return;
    new FadeControl(this, aiTrait, afStart, afEnd, afLength);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005895E0 XB1.2.1 0x822F05D8 PC1.2 0x00589570 PC1.1 0x0057C1D0 PC1.0 0x0057C3B0 XB1.0 ?.
Tile::FadeControl* Tile::FadeControl::Terminate()
{
    Tile* pTile = pParent;
    FadeControl* pfadeprev = 0;
    FadeControl* pfade;
    for (pfade = pTile->pFadeControls; pfade; pfade = pfade->pNext)
    {
        if (pfade == this)
            break;
        pfadeprev = pfade;
    }
    FadeControl* ptemp;
    if (!pfade)
        ptemp = pTile->pFadeControls;
    else
    {
        if (pfadeprev)
        {
            pfadeprev->pNext = pfade->pNext;
            ptemp = pfadeprev->pNext;
        }
        else
        {
            pTile->pFadeControls = pfade->pNext;
            ptemp = pParent->pFadeControls;
        }
        delete pfade;
    }
    return ptemp;
}

// GLOBAL PC1.2.1 0x00B3B0A0 XB1.2.1 0x82AF1543 PC1.2 0x00B3B0A0 PC1.1 0x00AFB650 PC1.0 0x00AE2100 XB1.0 ?. Name src: OR PDB
bool gb_Parse_Error;

#ifdef XENON
// Set while a freshly read tree first updates. Name src: inferred
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF155E PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool g_bReadFileUpdate;

// The Xbox reuses parsed files kept in the archive and pauses the file cache while reading.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00590420 XB1.2.1 0x822EA110 PC1.2 0x00590380 PC1.1 0x00583410 PC1.0 0x005835C0 XB1.0 ?.
Tile* Tile::ReadFile(const char* apName)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread updates and culls the menu tiles
#endif
    gb_Parse_Error = false;
    bool bSaved = MessageHandler::QDisableWarningMessageBox();
    bool bCached = false;
    MessageHandler::SetDisableWarningMessageBox(true);
    XFileCachePause kPause;
    Tile::BuildStorage* pParsedBuild = 0;
    Menu::XMLParsedHash.GetAt(Menu::StripFileName(apName), pParsedBuild);
    if (pParsedBuild)
        bCached = true;
    else
        pParsedBuild = (Tile::BuildStorage*)Tile::ParseFile(apName, 0, 0);
    if (gb_Parse_Error)
        return 0;
    Tile* ptile = BuildAndNameTree(pParsedBuild->GetCurrentTemplate());
    if (gb_Parse_Error)
        return 0;
    ptile->ConnectTraitsToTree(pParsedBuild->GetCurrentTemplate());
    if (gb_Parse_Error)
        return 0;
    if (Tile::bIsMenuLoading)
        Tile::bIsMenuLoading = false;
    Menu* pmenu = ptile->GetMenu();
    if (pmenu)
    {
        for (BSSimpleList<TileTemplate*>* plist = &pParsedBuild->xSubTemplates; plist && plist->m_item; plist = plist->m_pkNext)
        {
            pmenu->AddTemplate(plist->m_item);
            pmenu->bForceFadeOut = !bCached;
            pParsedBuild->bDeleteTemplates = bCached;
            if (gb_Parse_Error)
                return 0;
        }
    }
    if (!bCached)
        delete pParsedBuild;
    bool bOldUpdate = g_bReadFileUpdate;
    g_bReadFileUpdate = true;
    ptile->UpdateChildren(false);
    g_bReadFileUpdate = bOldUpdate;
    MessageHandler::SetDisableWarningMessageBox(bSaved);
    gb_Parse_Error = false;
    return ptile;
}
#else
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00590420 XB1.2.1 0x822EA110 PC1.2 0x00590380 PC1.1 0x00583410 PC1.0 0x005835C0 XB1.0 ?.
Tile* Tile::ReadFile(const char* apName)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread updates and culls the menu tiles
#endif
    gb_Parse_Error = false;
    bool bSaved = MessageHandler::QDisableWarningMessageBox();
    SInt32 iwarncount = MessageHandler::QWarningCount();
    MessageHandler::SetDisableWarningMessageBox(true);
    Tile::BuildStorage* pParsedBuild = (Tile::BuildStorage*)Tile::ParseFile(apName, 0, 0);
    BS_ASSERT_LINE(pParsedBuild, "C:\\Projects\\tes4\\Oblivion\\Interface\\Tile.cpp", 1449);
    if (gb_Parse_Error)
        return 0;
    Tile* ptile = BuildAndNameTree(pParsedBuild->GetCurrentTemplate());
    if (gb_Parse_Error)
        return 0;
    ptile->ConnectTraitsToTree(pParsedBuild->GetCurrentTemplate());
    if (gb_Parse_Error)
        return 0;
    if (Tile::bIsMenuLoading)
    {
        Warning("A tile descriptor was not terminated... Check XML file.");
        Tile::bIsMenuLoading = false;
    }
    Menu* pmenu = ptile->GetMenu();
    if (pmenu)
    {
        for (BSSimpleList<TileTemplate*>* plist = &pParsedBuild->xSubTemplates; plist && plist->m_item; plist = plist->m_pkNext)
        {
            pmenu->AddTemplate(plist->m_item);
            pmenu->bForceFadeOut = 1;
            pParsedBuild->bDeleteTemplates = false;
            if (gb_Parse_Error)
                return 0;
        }
    }
    delete pParsedBuild;
    ptile->UpdateChildren(false);
    MessageHandler::SetDisableWarningMessageBox(bSaved);
    if (MessageHandler::QWarningCount() != iwarncount)
    {
        if (apName)
            Warning("Warnings were encountered in Tile::ReadFile for file '%s'.", apName);
        else
            Warning("Warnings were encountered in Tile::ReadFile for file NULL.", apName);
    }
    Menu::RemoveFromXMLArchive(apName, 0);
    gb_Parse_Error = false;
    return ptile;
}
#endif

#ifdef VIBLIVION
Tile* Tile::ReadXMLText(const char* apName, const char* apText)
{
    gb_Parse_Error = false;
    bool bSaved = MessageHandler::QDisableWarningMessageBox();
    MessageHandler::SetDisableWarningMessageBox(true);
    UInt32 uiSize = (UInt32)strlen(apText);
    char* pCopy = new char[uiSize + 1];
    memcpy(pCopy, apText, uiSize + 1);
    XMLStorage* pText = new XMLStorage(uiSize, pCopy);
    XMLStorage* pFull = AddIncludeDirectives(pText, true);
    Tile::BuildStorage* pParsedBuild = Tile::ParseFile(apName, pFull->pXMLData, pFull->iFileSize);
    if (pFull != pText)
        delete pFull;
    delete pText;
    Tile* ptile = (!gb_Parse_Error && pParsedBuild) ? BuildAndNameTree(pParsedBuild->GetCurrentTemplate()) : 0;
    if (ptile && !gb_Parse_Error)
        ptile->ConnectTraitsToTree(pParsedBuild->GetCurrentTemplate());
    if (!ptile || gb_Parse_Error)
    {
        MessageHandler::SetDisableWarningMessageBox(bSaved);
        return 0;
    }
    Tile::bIsMenuLoading = false;
    Menu* pmenu = ptile->GetMenu();
    if (pmenu)
    {
        for (BSSimpleList<TileTemplate*>* plist = &pParsedBuild->xSubTemplates; plist && plist->m_item; plist = plist->m_pkNext)
        {
            pmenu->AddTemplate(plist->m_item);
            pmenu->bForceFadeOut = 1;
            pParsedBuild->bDeleteTemplates = false;
        }
    }
    delete pParsedBuild;
    ptile->UpdateChildren(false);
    MessageHandler::SetDisableWarningMessageBox(bSaved);
    gb_Parse_Error = false;
    return ptile;
}
#endif

// GLOBAL PC1.2.1 0x00B3B0A2 XB1.2.1 0x82AF155D PC1.2 0x00B3B0A2 PC1.1 0x00AFB661 PC1.0 0x00AE2111 XB1.0 ?. Name src: OR PDB
bool Tile::bLoadHiddensAnyway;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058B2F0 XB1.2.1 0x822EB240 PC1.2 0x0058B250 PC1.1 0x0057CF20 PC1.0 0x0057D0C0 XB1.0 ?.
Tile* Tile::FinalPostParse(SInt32 aiTrait, float afValue, const char* axString)
{
    if (aiTrait == 0xFAD || aiTrait == 0xFAC || aiTrait == 0xFAB)
    {
        if (aiTrait == 0xFAB)
        {
            float fthickness = afValue;
            Tile* pTile = this;
            while (pTile->GetParent() && pTile->GetParent()->GetParent())
            {
                Tile::Value* pType = pTile->GetValue(Tile::eLocus);
                float fType = pType ? pType->fValue : 0.0f;
                if (fType == 2.0f)
                {
                    Tile::Value* pAdd = pTile->GetValue(Tile::eDepth);
                    float fAdd = pAdd ? pAdd->fValue : 0.0f;
                    fthickness += fAdd;
                }
                pTile = pTile->pParent;
            }
            Menu* pmenu = GetMenu();
            Tile* pparent = this;
            while (pparent && pparent->GetParent() && pparent->GetParent()->GetParent())
                pparent = pparent->pParent;
            if (pmenu && pparent && pparent != this && fthickness > pmenu->GetMenuThickness())
                pmenu->SetMenuThickness((SInt32)fthickness);
        }
        if (GetFloat(Tile::eClipWindow) == 2.0f)
            bfNeedsUpdate |= 0x100;
        bfNeedsUpdate |= 1;
        return this;
    }
    if (GetType() == 0x387 && (aiTrait == 0xFD4 || aiTrait == 0xFD5 || aiTrait == 0xFD6 || aiTrait == 0xFD7 || aiTrait == 0xFD8 || aiTrait == 0xFD3))
    {
        bfNeedsUpdate |= 2;
        return this;
    }
    if ((aiTrait == 0xFCB || aiTrait == 0xFCA || aiTrait == 0xFDA || aiTrait == 0xFD9) && (GetType() == 0x386 || GetType() == 0x385))
    {
        if (GetFloat(Tile::eClipWindow) == 2.0f)
            bfNeedsUpdate |= 0x100;
        bfNeedsUpdate |= 0x10;
        return this;
    }
    if (aiTrait == 0xFA4)
    {
        if (GetType() == 0x386 || GetType() == 0x385)
        {
            bfNeedsUpdate |= 0x100;
            return this;
        }
    }
    else if (aiTrait == 0xFC8)
    {
        if (GetType() == 0x386 || GetType() == 0x385 || GetType() == 0x387)
        {
            bfNeedsUpdate |= 0x200;
            return this;
        }
    }
    else if (aiTrait == 0xFA1 || aiTrait == 0xFA3)
    {
        bfNeedsUpdate |= 4;
        return this;
    }
    else if (aiTrait == 0xFA7 || aiTrait == 0xFCC || aiTrait == 0xFCD || aiTrait == 0xFCE)
    {
        bfNeedsUpdate |= 8;
        return this;
    }
    else if (aiTrait == 0xFE6)
    {
        if (GetType() == 0x386 && GetString(Tile::eFilename))
        {
            bfNeedsUpdate |= 0x20;
            return this;
        }
        if (GetType() == 0x388 && GetString(Tile::eFilename))
        {
            bfNeedsUpdate |= 0x40;
            return this;
        }
    }
    else if (aiTrait == 0xFA8)
    {
        Menu* pmenu = GetMenu();
        if (pmenu)
            pmenu->AttachTileByID((SInt32)afValue, this);
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058E3B0 XB1.2.1 0x822EB878 PC1.2 0x0058E310 PC1.1 0x00580610 PC1.0 0x005807C0 XB1.0 ?.
Tile* Tile::GetFirstRefCopy(SInt32 aiTrait, SInt32& aiType)
{
    Tile* pthis = this;
    {
        Value* pValue;
        for (;;)
        {
            pValue = pthis->GetValue(aiTrait);
            if (pValue)
                break;
            pthis = pthis->pParent;
            if (!pthis)
                return 0;
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (pValue->fValue == 105.0f)
#else
        if (pValue->fValue == 105.0)
#endif
        {
            Tile* ptarget = 0;
            SInt32 iBest = 0x7FFFFFFF;
            SInt32 iCurrent = (SInt32)pthis->GetFloat(Tile::eListIndex);
            Tile* pList = pthis->pParent;
            for (NiTListIterator elem = pList->xChildren.GetHeadPos(); elem; )
            {
                Tile* pChild = pList->xChildren.GetNext(elem);
                Value* pHidden = pChild->GetValue(Tile::eVisible);
                if (pHidden && 1.0f == pHidden->fValue)
                    continue;
                if (!pChild->GetValue(Tile::eXDefault))
                    continue;
                SInt32 ipos = (SInt32)pChild->GetFloat(Tile::eListIndex);
                if (ipos > iCurrent && ipos < iBest)
                {
                    ptarget = pChild;
                    iBest = ipos;
                }
            }
            if (ptarget)
            {
                ptarget->ScrollToListItem();
                return ptarget;
            }
            return pList->GetFirstRefCopy(aiTrait, aiType);
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        else if (pValue->fValue == 104.0f)
#else
        else if (pValue->fValue == 104.0)
#endif
        {
            Tile* ptarget = 0;
            SInt32 iBest = 0x80000000;
            SInt32 iCurrent = (SInt32)pthis->GetFloat(Tile::eListIndex);
            Tile* pList = pthis->pParent;
            for (NiTListIterator elem = pList->xChildren.GetHeadPos(); elem; )
            {
                Tile* pChild = pList->xChildren.GetNext(elem);
                Value* pHidden = pChild->GetValue(Tile::eVisible);
                if (pHidden && 1.0f == pHidden->fValue)
                    continue;
                if (!pChild->GetValue(Tile::eXDefault))
                    continue;
                SInt32 ipos = (SInt32)pChild->GetFloat(Tile::eListIndex);
                if (ipos < iCurrent && ipos > iBest)
                {
                    ptarget = pChild;
                    iBest = ipos;
                }
            }
            if (ptarget)
            {
                ptarget->ScrollToListItem();
                return ptarget;
            }
            return pList->GetFirstRefCopy(aiTrait, aiType);
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        else if (pValue->fValue == 106.0f)
#else
        else if (pValue->fValue == 106.0)
#endif
        {
            Tile* ptarget = 0;
            SInt32 iBest = 0x7FFFFFFF;
            for (NiTListIterator elem = pthis->xChildren.GetHeadPos(); elem; )
            {
                Tile* pChild = pthis->xChildren.GetNext(elem);
                if (pChild->GetFloat(Tile::eVisible) != 1.0f && pChild->GetValue(Tile::eXDefault))
                {
                    SInt32 ipos = (SInt32)pChild->GetFloat(Tile::eListIndex);
                    if (ipos < iBest)
                    {
                        ptarget = pChild;
                        iBest = ipos;
                    }
                }
            }
            if (ptarget)
            {
                ptarget->ScrollToListItem();
                return ptarget;
            }
            if (pthis->GetValue(Tile::eXDefault))
                pthis->Set(0xFF0, 0);
            SInt32 temp = 0x80000000;
            return InterfaceManager::Instance(false, true)->ScanForMaxFocus(temp, pthis->GetMenuTile());
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        else if (pValue->fValue == 107.0f)
#else
        else if (pValue->fValue == 107.0)
#endif
        {
                Tile* ptarget = 0;
                SInt32 iBest = 0x80000000;
                for (NiTListIterator elem = pthis->xChildren.GetHeadPos(); elem; )
            {
                Tile* pChild = pthis->xChildren.GetNext(elem);
                    if (pChild->GetFloat(Tile::eVisible) != 1.0f && pChild->GetValue(Tile::eXDefault))
                    {
                        SInt32 ipos = (SInt32)pChild->GetFloat(Tile::eListIndex);
                        if (ipos > iBest)
                        {
                            ptarget = pChild;
                            iBest = ipos;
                        }
                    }
                }
                if (ptarget)
                {
                    ptarget->ScrollToListItem();
                    return ptarget;
                }
                if (pthis->GetValue(Tile::eXDefault))
                    pthis->Set(0xFF0, 0);
                SInt32 temp = 0x80000000;
                return InterfaceManager::Instance(false, true)->ScanForMaxFocus(temp, pthis->GetMenuTile());
            }
        else
        {
                Action* pact = pValue->pActions;
                if (!pact)
                    return 0;
                while (pact->eAction != eRef)
                {
                    pact = pact->pNextAction;
                    if (!pact)
                        return 0;
                }
                while (pact->pPrevReaction)
                    pact = pact->pPrevReaction;
                aiType = pact->uValue.pValue->GetIndex();
                return pact->uValue.pValue->pParent;
            }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058FBA0 XB1.2.1 0x822EC208 PC1.2 0x0058FB00 PC1.1 0x00582BE0 PC1.0 0x00582D90 XB1.0 ?.
void Tile::UpdateChildren(bool abParentWillUpdate)
{
    Tile* pThis = this;
    if (bMenuDeleting)
        return;
    Tile* pParentTile = pParent;
    if (pParentTile == InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        if (GetFloat(Tile::eStackingType) == 102.0f)
        {
            Value* pValue = GetOrCreateValue(Tile::eStackingType);
            if (pValue)
                pValue->Set(6006.0f);
        }
        else if (GetFloat(Tile::eStackingType) == 103.0f)
        {
            Value* pValue = GetOrCreateValue(Tile::eStackingType);
            if (pValue)
                pValue->Set(6007.0f);
        }
    }
    bool bwas = Tile::bLoadHiddensAnyway;
    Tile::bLoadHiddensAnyway = true;
    bool bneeds_niupdate = UpdateTile();
    Tile::bLoadHiddensAnyway = bwas;
    void* xelem = xChildren.GetHeadPos();
    while (xelem)
    {
        Tile* pChild = xChildren.GetNext(xelem);
        bool bSkip = false;
        if (pChild->GetFloat(Tile::eVisible) == 1.0f || pChild->GetFloat(Tile::eListClip) == 2.0f)
        {
            bool bHidden = 0;
            if (pChild->pModel)
                bHidden = pChild->pModel->GetAppCulled();
            for (Tile* ptile = pChild->pParent; ptile; ptile = ptile->pParent)
            {
                if (ptile->pModel)
                    bHidden |= ptile->pModel->GetAppCulled();
            }
            if (bHidden)
                bSkip = true;
        }
        if (!bSkip)
            pChild->UpdateChildren(abParentWillUpdate || bneeds_niupdate);
        if (pChild->GetType() == 0x388)
            ((Tile3D*)pChild)->UpdateSequence(((Tile3D*)pChild)->GetTime());
    }
    if (!abParentWillUpdate && bneeds_niupdate)
        pThis->pModel->Update(0.0f, true);
}

// Rounding helpers. Names unknown.
float FloorValue(float afValue);
float CeilF(float afValue);

typedef NiTList<Tile::TileTemplateItem*> TemplateValueList;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline Tile::TileTemplateItem* TemplateValueAt(NiTListItem<Tile::TileTemplateItem*>* apItem)
{
    return (Tile::TileTemplateItem*)apItem->m_element;
}

// Adds one value read from a menu file to the template.

// Reads a menu file (or the given text) into tile templates: a small XML state machine over
// tags, attributes, comments and content.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0058DBD0 XB1.2.1 0x822EA3C0 PC1.2 0x0058DB30 PC1.1 0x005823C0 PC1.0 0x00582570 XB1.0 ?.
Tile::BuildStorage* Tile::ParseFile(const char* apName, char* apData, UInt32 apSize)
{
    Tile::BuildStorage* pNewBuild = new Tile::BuildStorage;
    XMLStorage* pxmlstorage = 0;
    char* data;
    UInt32 datalen;
    if (apData)
    {
        data = apData;
        datalen = apSize;
    }
    else
    {
        pxmlstorage = Menu::GetXML(apName, false);
#ifdef VIBLIVION
        // GetXML returns nothing for a file it cannot open, which retail then dereferences. Name the file and
        // likely causes (missing Data/mod asset, wrong working dir) instead of claiming Data is always missing.
        if (!pxmlstorage)
        {
            char acBuffer[0x400];
            // snprintf, not _snprintf: the latter leaves the buffer unterminated when the text is truncated.
            snprintf(acBuffer, sizeof(acBuffer),
                     "Failed to read menu file:\n%s\n\n"
                     "The file is missing or unreadable. Check that Data/ (and any mod) contains this menu file "
                     "and that the game is running from the correct folder.",
                     apName ? apName : "<unknown>");
            // A fatal startup failure has to report failure; exit code 0 reads as a clean shutdown.
            MessageBoxA(0, acBuffer, "Oblivion", MB_OK | MB_ICONERROR);
            ExitProcess(1);
        }
#endif
        data = pxmlstorage->pXMLData;
        datalen = pxmlstorage->iFileSize;
    }
    int mode = 0;
    char collect[4096];
    char tag[0x80];
    collect[0] = 0;
    bool flag = false;
    int itrait = 0;
    bool bquotes = false;
    bool bendtag = false;
    int ilinenum = 1;
    XMLStorage* pnewxmlstorage = 0;
    UInt32 b = 0;
    if (pxmlstorage)
    {
        pnewxmlstorage = Tile::AddIncludeDirectives(pxmlstorage, true);
        if (pnewxmlstorage != pxmlstorage)
        {
            data = pnewxmlstorage->pXMLData;
            datalen = pnewxmlstorage->iFileSize;
        }
        else
            pnewxmlstorage = 0;
    }

    for (UInt32 a = 0; a < datalen; a++)
    {
        if (data[a] == '\n')
            ilinenum++;
        if (mode == 0)
        {
            if (data[a] != '<')
                continue;
            if (a + 3 < datalen && data[a + 1] == '!' && data[a + 2] == '-' && data[a + 3] == '-')
            {
                flag = false;
                mode = 4;
                continue;
            }
            mode = 1;
            tag[0] = 0;
            bendtag = false;
            b = 0;
            continue;
        }
        else if (mode == 1)
        {
            if (!tag[0] && data[a] == '/')
            {
                bendtag = true;
                continue;
            }
            if (data[a] == '>' || (a + 1 < datalen && data[a] == '/' && data[a + 1] == '>'))
            {
                if (tag[0])
                {
                    if (bendtag)
                        pNewBuild->GetCurrentTemplate()->AddPair(0xF, tag, ilinenum, false);
                    else
                        pNewBuild->GetCurrentTemplate()->AddPair(0xA, tag, ilinenum, false);
                }
                else if (!flag)
                {
                    Warning("XML ERROR: %s -- in file '%s' on line %a.", "Empty tag name", apName, ilinenum);
                    gb_Parse_Error = true;
                    return 0;
                }
                b = 0;
                mode = data[a] == '/' ? 2 : 3;
                flag = false;
                continue;
            }
            if ((UInt8)data[a] <= ' ')
            {
                if (!tag[0])
                    continue;
                if (bendtag)
                    pNewBuild->GetCurrentTemplate()->AddPair(0xF, tag, ilinenum, false);
                else
                    pNewBuild->GetCurrentTemplate()->AddPair(0xA, tag, ilinenum, false);
                b = 0;
                flag = true;
                continue;
            }
            if (flag)
            {
                a--;
                mode = 5;
                flag = false;
                continue;
            }
            tag[b++] = data[a];
            tag[b] = 0;
            continue;
        }
        else if (mode == 4)
        {
            if (a + 2 < datalen && data[a] == '-' && data[a + 1] == '-' && data[a + 2] == '>')
            {
                a += 2;
                mode = 3;
                flag = false;
            }
            continue;
        }
        else if (mode == 5)
        {
            if (data[a] == '>' || (a + 1 < datalen && data[a] == '/' && data[a + 1] == '>'))
            {
                Warning("XML ERROR: %s -- in file '%s' on line %a.", "Attribute with no value", apName, ilinenum);
                gb_Parse_Error = true;
                return 0;
            }
            if (data[a] == '=')
            {
                if (!collect[0])
                {
                    Warning("XML ERROR: %s -- in file '%s' on line %a.", "Missing attribute name", apName, ilinenum);
                    gb_Parse_Error = true;
                    return 0;
                }
                itrait = Tile::TextToTrait(collect);
                b = 0;
                collect[0] = 0;
                mode = 6;
                flag = false;
                continue;
            }
            if ((UInt8)data[a] <= ' ')
            {
                if (!collect[0])
                    continue;
                itrait = Tile::TextToTrait(collect);
                collect[0] = 0;
                b = 0;
                flag = true;
                continue;
            }
            if (flag)
            {
                Warning("XML ERROR: %s -- in file '%s' on line %a.", "Unexpected word after attribute name", apName, ilinenum);
                gb_Parse_Error = true;
                return 0;
            }
            collect[b++] = data[a];
            collect[b] = 0;
            if ((SInt32)b > 0x1000)
                Warning("XML Read buffer too small!");
            continue;
        }
        else if (mode == 6)
        {
            if (data[a] == '"')
            {
                bquotes = !bquotes;
                continue;
            }
            if (!bquotes)
            {
                if (data[a] == '>' || (a + 1 < datalen && data[a] == '/' && data[a + 1] == '>'))
                {
                    if (collect[0])
                        pNewBuild->GetCurrentTemplate()->AddPair(itrait, collect, ilinenum, false);
                    else if (!flag)
                    {
                        Warning("XML ERROR: %s -- in file '%s' on line %a.", "Missing attribute's value", apName, ilinenum);
                        gb_Parse_Error = true;
                        return 0;
                    }
                    b = 0;
                    collect[0] = 0;
                    mode = data[a] == '/' ? 2 : 3;
                    flag = false;
                    continue;
                }
                if ((UInt8)data[a] <= ' ')
                {
                    if (!collect[0])
                        continue;
                    pNewBuild->GetCurrentTemplate()->AddPair(itrait, collect, ilinenum, false);
                    collect[0] = 0;
                    b = 0;
                    flag = true;
                    continue;
                }
                if (flag)
                {
                    a--;
                    mode = 5;
                    flag = false;
                    continue;
                }
            }
            collect[b++] = data[a];
            collect[b] = 0;
            if ((SInt32)b > 0x1000)
                Warning("XML Read buffer too small!");
            continue;
        }
        else if (mode == 2)
        {
            if (data[a] != '>')
            {
                Warning("XML ERROR: %s -- in file '%s' on line %a.", "Close-tag marker '/' not followed by end-of-tag marker '>'", apName, ilinenum);
                gb_Parse_Error = true;
                return 0;
            }
            pNewBuild->GetCurrentTemplate()->AddPair(0xF, tag, ilinenum, false);
            mode = 3;
            tag[0] = 0;
            continue;
        }
        else if (mode == 3)
        {
            if (data[a] == '<')
            {
                if (a + 3 < datalen && data[a + 1] == '!' && data[a + 2] == '-' && data[a + 3] == '-')
                {
                    flag = false;
                    mode = 4;
                    continue;
                }
                if (collect[0])
                {
                    b = strlen(collect) - 1;
                    do
                    {
                        if ((UInt8)collect[b] > ' ')
                            break;
                        b--;
                    } while (collect[0]);
                    collect[b + 1] = 0;
#ifdef VIBLIVION_SDL
                    // a pad entity reads as <copy src="screen()" trait="_pad..."/>, which follows the device in use
                    const char* pPadTrait = collect[0] == '&' ? GamepadUI::PadEntityTrait(collect, apName) : 0;
                    if (pPadTrait)
                    {
                        pNewBuild->GetCurrentTemplate()->AddPair(0xA, "copy", ilinenum, false);
                        pNewBuild->GetCurrentTemplate()->AddPair(0xBBB, "screen()", ilinenum, false);
                        pNewBuild->GetCurrentTemplate()->AddPair(0xBBC, pPadTrait, ilinenum, false);
                        pNewBuild->GetCurrentTemplate()->AddPair(0xF, "copy", ilinenum, false);
                    }
                    else
#endif
                    if (collect[0] == '&')
                        pNewBuild->GetCurrentTemplate()->AddPair(0xBB9, collect, ilinenum, false);
                    else if (collect[0])
                        pNewBuild->GetCurrentTemplate()->AddPair(0xBB9, collect, ilinenum, true);
                }
                b = 0;
                collect[0] = 0;
                flag = false;
                bendtag = false;
                mode = 1;
                tag[0] = 0;
                continue;
            }
            if (a + 1 < datalen && data[a] == '/' && data[a + 1] == '>')
            {
                Warning("XML ERROR: %s -- in file '%s' on line %a.", "Unballanced close-tag marker pair '/>' found", apName, ilinenum);
                gb_Parse_Error = true;
                return 0;
            }
            if (data[a] == '>')
            {
                Warning("XML ERROR: %s -- in file '%s' on line %a.", "Unballanced end-of-tag marker '>' found", apName, ilinenum);
                gb_Parse_Error = true;
                return 0;
            }
            if ((UInt8)data[a] <= ' ' && flag != true)
                continue;
            collect[b++] = data[a];
            collect[b] = 0;
            if ((SInt32)b > 0x1000)
                Warning("XML Read buffer too small!");
            flag = true;
            continue;
        }
    }

    if (pnewxmlstorage)
        delete pnewxmlstorage;
    if (pxmlstorage)
        delete pxmlstorage;
    return pNewBuild;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058D2F0 XB1.2.1 0x822EFDC0 PC1.2 0x0058D250 PC1.1 0x00581BB0 PC1.0 0x00581D60 XB1.0 ?.
void Tile::TileTemplate::AddPair(SInt32 aiCmd, const char* apStr, SInt32 aiLine, bool aiPreserveStrings)
{
    float fvalue = 0.0f;
    if (!aiPreserveStrings)
        fvalue = (float)TextToTrait(apStr);
    if ((aiPreserveStrings || fvalue == 0.0f) && *apStr == '_')
        fvalue = (float)(SInt32)AddNewTrait(apStr, (UInt32)-1);
    TileTemplateItem* pitem = new TileTemplateItem(aiCmd, fvalue, apStr, (SInt32)fvalue, aiLine);

    for (UInt32 i = 0;; i++)
    {
        if (i >= strlen(apStr))
        {
            if (fvalue == -1.0f)
                sscanf(apStr, "%f", &fvalue);
            if (fvalue == 0.0f)
                sscanf(apStr, "%f", &fvalue);
            pitem->xStr.Set("", 0);
            pitem->fVal = fvalue;
            pitem->u.iTA = (SInt32)fvalue;
            break;
        }
        char c = apStr[i];
        if ((c < '0' || c > '9') && c != '-' && c != '.')
            break;
    }

    TileTemplateItem* plast1 = 0;
    TileTemplateItem* plast2 = 0;
    TileTemplateItem* plast3 = 0;
    NiTListIterator xelem = xList.GetTailPos();
    if (xelem)
        plast1 = xList.GetPrev(xelem);
    if (xelem)
        plast2 = xList.GetPrev(xelem);
    if (xelem)
        plast3 = xList.GetPrev(xelem);

    if (aiCmd == 0xBBA && plast1 && plast1->iCmd == 0xA && plast1->fVal == 999.0f)
    {
        if (pParent->pCurrentTemplate)
            Warning("Can't have nested template definitions in an XML file.");
        else
        {
            pParent->pCurrentTemplate = pParent->GetSubTemplateByName(apStr);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            BuildStorage* pStorage = pParent;
            if (!pStorage->pCurrentTemplate)
                pParent->pCurrentTemplate = pStorage->NewSubTemplate(apStr);
#else
            if (!pParent->pCurrentTemplate)
                pParent->pCurrentTemplate = pParent->NewSubTemplate(apStr);
#endif
        }
        delete (TileTemplateItem*)xList.RemoveTail();
        delete pitem;
        return;
    }

    if (aiCmd == 0xF)
    {
        if (fvalue == 999.0f && pParent->pCurrentTemplate)
        {
            pParent->pCurrentTemplate = 0;
            delete pitem;
            return;
        }
    }

    if (aiCmd == 0xBBA)
    {
        if (plast1 && plast1->iCmd == 0xA && plast1->fVal >= 901.0f && plast1->fVal <= 907.0f)
        {
            plast1->iCmd = 0x28;
            plast1->xStr.Set(apStr, 0);
            delete pitem;
            return;
        }
        pitem->iCmd = 0x32;
        pitem->u.iTA = 0xBBA;
        xList.AddTail(pitem);
        return;
    }

    if (aiCmd == 0xF)
    {
        if (plast1)
        {
            if (plast1->iCmd == 0xBB9 && plast2 && (plast2->iCmd == 0x1E || plast2->iCmd == 0x14)
                && plast2->fVal == fvalue)
            {
                if ((pitem->fVal >= 4001.0f && pitem->fVal <= 4097.0f) || pitem->u.iTA >= 10000)
                    plast2->iCmd = 0x32;
                else if (pitem->fVal >= 2001.0f && pitem->fVal <= 2027.0f)
                    plast2->iCmd = 0x37;
                else
                {
                    plast2->iCmd = (UInt32)-1;
                    Warning("Bad trait/action type in XML");
                }
                plast2->u.iTA = (SInt32)plast2->fVal;
                plast2->fVal = plast1->fVal;
                plast2->xStr = plast1->xStr;
                delete (TileTemplateItem*)xList.RemoveTail();
                delete pitem;
                return;
            }

        }
    }

    if (aiCmd == 0xF && plast1 && plast1->iCmd == 0xBBC && plast2 && plast2->iCmd == 0xBBB && plast3 && plast3->iCmd == 0x14
        && plast3->fVal == fvalue)
    {
        plast3->iCmd = 0x3C;
        plast3->u.iTA = (SInt32)plast3->fVal;
        plast3->fVal = plast1->fVal;
        plast3->xStr.SetFromString(plast2->xStr);
        delete (TileTemplateItem*)xList.RemoveTail();
        delete (TileTemplateItem*)xList.RemoveTail();
        delete pitem;
    }
    else
    {
        SInt32 a = (SInt32)pitem->u.iTA;
        if ((a >= 0xFA1 && a <= 0x1001) || a >= 0x2710)
        {
            if (pitem->iCmd == 0xA)
                pitem->iCmd = 0x1E;
            else if (pitem->iCmd == 0xF)
                pitem->iCmd = 0x23;
        }
        else
        {
            if (a < 0x7D1)
                a = 0x7EC;
            if (a <= 0x7EB)
            {
                if (pitem->iCmd == 0xA)
                    pitem->iCmd = 0x14;
                else if (pitem->iCmd == 0xF)
                    pitem->iCmd = 0x19;
            }
            else if (pitem->iCmd == 0xF && pitem->fVal >= 901.0f && pitem->fVal <= 907.0f)
                pitem->iCmd = 0x2D;
        }
        xList.AddTail(pitem);
    }
}

class Tile;

// Registers the named constants and trait names of the menu XML files ("&true;", "&left;", the trait tags
// and their codes) in the lookup tables.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058A1C0 XB1.2.1 0x822E8008 PC1.2 0x0058A120 PC1.1 0x0057DAC0 PC1.0 0x0057DC60 XB1.0 ?.
void Tile::LoadTextTable()
{
    AddToTable("&generic;", -1);
    AddToTable("&false;", 1);
    AddToTable("&true;", 2);
    AddToTable("&left;", 1);
    AddToTable("&center;", 2);
    AddToTable("&right;", 4);
    AddToTable("&scale;", -1);
    AddToTable("&click_past;", 0x65);
    AddToTable("&no_click_past;", 0x66);
    AddToTable("&does_not_stack;", 0x1778);
    AddToTable("&mixed_menu;", 0x67);
#ifdef XENON
    AddToTable("&xenon;", 2);
    AddToTable("&xbox;", 2);
#else
    AddToTable("&xenon;", 1);
    AddToTable("&xbox;", 1);
#endif
    AddToTable("&prev;", 0x68);
    AddToTable("&next;", 0x69);
    AddToTable("&first;", 0x6A);
    AddToTable("&last;", 0x6B);
    AddToTable("&xlist;", 0x6C);
    AddToTable("&xitem;", 0x6D);
#ifdef XENON
    AddToTable("&xboxhint;", -99);
    AddToTable("&xbuttona;", 0xFF7);
    AddToTable("&xbuttonb;", 0xFF8);
    AddToTable("&xbuttonx;", 0xFF9);
    AddToTable("&xbuttony;", 0xFFA);
    AddToTable("&xbuttonlt;", 0xFFB);
    AddToTable("&xbuttonrt;", 0xFFC);
    AddToTable("&xbuttonlb;", 0xFFD);
    AddToTable("&xbuttonrb;", 0xFFE);
    AddToTable("&xbuttonls;", 0xFFF);
    AddToTable("&xbuttonrs;", 0x1000);
#else
    AddToTable("&xboxhint;", 1);
    AddToTable("&xbuttona;", 1);
    AddToTable("&xbuttonb;", 1);
    AddToTable("&xbuttonx;", 1);
    AddToTable("&xbuttony;", 1);
    AddToTable("&xbuttonlt;", 1);
    AddToTable("&xbuttonrt;", 1);
    AddToTable("&xbuttonlb;", 1);
    AddToTable("&xbuttonrb;", 1);
    AddToTable("&xbuttonls;", 1);
    AddToTable("&xbuttonrs;", 1);
#endif
    AddToTable("image", 0x386);
    AddToTable("menu", 0x389);
    AddToTable("3d", 0x388);
    AddToTable("nif", 0x388);
    AddToTable("rect", 0x385);
    AddToTable("template", 0x3E7);
    AddToTable("text", 0x387);
    AddToTable("window", 0x38B);
    AddToTable("&AudioMenu;", 0x3F9);
    AddToTable("&BookMenu;", 0x402);
    AddToTable("&SigilStoneMenu;", 0x418);
    AddToTable("&ContainerMenu;", 0x3F0);
    AddToTable("&ControlsMenu;", 0x3FD);
    AddToTable("&DialogMenu;", 0x3F1);
    AddToTable("&GameplayMenu;", 0x3FC);
    AddToTable("&GenericMenu;", 0x3F3);
    AddToTable("&HUDInfoMenu;", 0x3ED);
    AddToTable("&HUDMainMenu;", 0x3EC);
    AddToTable("&HUDReticle;", 0x3EE);
    AddToTable("&HUDSubtitleMenu;", 0x3F2);
    AddToTable("&InventoryMenu;", 0x3EA);
    AddToTable("&LoadingMenu;", 0x3EF);
    AddToTable("&LockPickMenu;", 0x3F6);
    AddToTable("&MagicMenu;", 0x3FE);
    AddToTable("&MagicPopupMenu;", 0x400);
    AddToTable("&MapMenu;", 0x3FF);
    AddToTable("&MessageMenu;", 0x3E9);
    AddToTable("&TextEditMenu;", 0x41B);
    AddToTable("&NegotiateMenu;", 0x401);
    AddToTable("&OptionsMenu;", 0x3F7);
    AddToTable("&PauseMenu;", 0x3F5);
    AddToTable("&QuantityMenu;", 0x3F8);
    AddToTable("&RaceSexMenu;", 0x40C);
    AddToTable("&SleepWaitMenu;", 0x3F4);
    AddToTable("&StatsMenu;", 0x3EB);
#ifdef XENON
    AddToTable("&DownloadsMenu;", 0x41A);
#else
    AddToTable("&VideoDisplayMenu;", 0x3FB);
#endif
    AddToTable("&VideoMenu;", 0x3FA);
    AddToTable("&LevelUpMenu;", 0x403);
    AddToTable("&TrainingMenu;", 0x404);
    AddToTable("&BirthSignMenu;", 0x405);
    AddToTable("&ClassMenu;", 0x406);
    AddToTable("&SkillsMenu;", 0x408);
    AddToTable("&PersuasionMenu;", 0x40A);
    AddToTable("&RepairMenu;", 0x40B);
    AddToTable("&RechargeMenu;", 0x419);
    AddToTable("&SpellPurchaseMenu;", 0x40D);
    AddToTable("&LoadMenu;", 0x40E);
    AddToTable("&SaveMenu;", 0x40F);
    AddToTable("&AlchemyMenu;", 0x410);
    AddToTable("&EnchantmentMenu;", 0x412);
    AddToTable("&SpellmakingMenu;", 0x411);
    AddToTable("&EffectSettingMenu;", 0x413);
    AddToTable("&MainMenu;", 0x414);
    AddToTable("&BreathMenu;", 0x415);
    AddToTable("&QuickKeysMenu;", 0x416);
    AddToTable("&CreditsMenu;", 0x417);
    AddToTable("abs", 0x7E4);
    AddToTable("add", 0x7D2);
    AddToTable("and", 0x7DF);
    AddToTable("ceil", 0x7E9);
    AddToTable("copy", 0x7D1);
    AddToTable("div", 0x7D5);
    AddToTable("eq", 0x7DA);
    AddToTable("floor", 0x7E3);
    AddToTable("gt", 0x7D8);
    AddToTable("gte", 0x7D9);
    AddToTable("log", 0x7E8);
    AddToTable("ln", 0x7E7);
    AddToTable("lt", 0x7DC);
    AddToTable("lte", 0x7DB);
    AddToTable("max", 0x7DE);
    AddToTable("min", 0x7DD);
    AddToTable("mod", 0x7E2);
    AddToTable("mul", 0x7D4);
    AddToTable("mult", 0x7D4);
    AddToTable("neq", 0x7E1);
    AddToTable("not", 0x7EA);
    AddToTable("onlyif", 0x7E5);
    AddToTable("onlyifnot", 0x7E6);
    AddToTable("or", 0x7E0);
    AddToTable("rand", 0x7D6);
    AddToTable("ref", 0x7EB);
    AddToTable("sub", 0x7D3);
    AddToTable("trunc", 0x7E3);
    AddToTable("user", 0x7D7);
    AddToTable("name", 0xBBA);
    AddToTable("src", 0xBBB);
    AddToTable("trait", 0xBBC);
    AddToTable("value", 0xBB9);
    AddToTable("alpha", 0xFA7);
    AddToTable("animation", 0xFEC);
    AddToTable("blue", 0xFCE);
    AddToTable("child_count", 0xFD0);
    AddToTable("childcount", 0xFD0);
    AddToTable("class", 0xFA2);
    AddToTable("clickcountafter", 0xFE3);
    AddToTable("clickcountbefore", 0xFE2);
    AddToTable("clicked", 0xFE1);
    AddToTable("clickedfunc", 0xFE4);
    AddToTable("clicksound", 0xFE5);
    AddToTable("disablefade", 0xFA9);
    AddToTable("cropoffsetx", 0xFDA);
    AddToTable("cropoffsety", 0xFD9);
    AddToTable("cropx", 0xFDA);
    AddToTable("cropy", 0xFD9);
    AddToTable("clips", 0xFC8);
    AddToTable("clipwindow", 0xFA4);
    AddToTable("depth", 0xFAB);
    AddToTable("depth3d", 0xFED);
    AddToTable("explorefade", 0xFDC);
    AddToTable("fileheight", 0xFE8);
    AddToTable("filename", 0xFE6);
    AddToTable("filewidth", 0xFE7);
    AddToTable("focusinset", 0xFE0);
    AddToTable("font", 0xFD3);
    AddToTable("green", 0xFCD);
    AddToTable("height", 0xFCA);
    AddToTable("id", 0xFA8);
    AddToTable("ishtml", 0xFD8);
    AddToTable("justify", 0xFD1);
    AddToTable("linecount", 0xFEE);
    AddToTable("listclip", 0xFA3);
    AddToTable("listindex", 0xFAA);
    AddToTable("locus", 0xFA6);
    AddToTable("menufade", 0xFDB);
    AddToTable("mouseover", 0xFDD);
    AddToTable("pagecount", 0xFEF);
    AddToTable("pagenum", 0xFD7);
    AddToTable("red", 0xFCC);
    AddToTable("repeatvertical", 0xFE9);
    AddToTable("repeathorizontal", 0xFEA);
    AddToTable("returnvalue", 0xFEB);
    AddToTable("shiftclicked", 0xFDF);
    AddToTable("stackingtype", 0xFA5);
    AddToTable("string", 0xFDE);
    AddToTable("target", 0xFC9);
    AddToTable("tile", 0xFCF);
    AddToTable("user0", 0xFAE);
    AddToTable("user1", 0xFAF);
    AddToTable("user2", 0xFB0);
    AddToTable("user3", 0xFB1);
    AddToTable("user4", 0xFB2);
    AddToTable("user5", 0xFB3);
    AddToTable("user6", 0xFB4);
    AddToTable("user7", 0xFB5);
    AddToTable("user8", 0xFB6);
    AddToTable("user9", 0xFB7);
    AddToTable("user10", 0xFB8);
    AddToTable("user11", 0xFB9);
    AddToTable("user12", 0xFBA);
    AddToTable("user13", 0xFBB);
    AddToTable("user14", 0xFBC);
    AddToTable("user15", 0xFBD);
    AddToTable("user16", 0xFBE);
    AddToTable("user17", 0xFBF);
    AddToTable("user18", 0xFC0);
    AddToTable("user19", 0xFC1);
    AddToTable("user20", 0xFC2);
    AddToTable("user21", 0xFC3);
    AddToTable("user22", 0xFC4);
    AddToTable("user23", 0xFC5);
    AddToTable("user24", 0xFC6);
    AddToTable("user25", 0xFC7);
    AddToTable("visible", 0xFA1);
    AddToTable("width", 0xFCB);
    AddToTable("wraplimit", 0xFD5);
    AddToTable("wraplines", 0xFD6);
    AddToTable("wrapwidth", 0xFD4);
    AddToTable("xbuttona", 0xFF7);
    AddToTable("xbuttonb", 0xFF8);
    AddToTable("xbuttonx", 0xFF9);
    AddToTable("xbuttony", 0xFFA);
    AddToTable("xbuttonlt", 0xFFB);
    AddToTable("xbuttonrt", 0xFFC);
    AddToTable("xbuttonlb", 0xFFD);
    AddToTable("xbuttonrb", 0xFFE);
    AddToTable("xbuttonstart", 0x1001);
    AddToTable("xdefault", 0xFF0);
    AddToTable("xlist", 0xFF6);
    AddToTable("xup", 0xFF1);
    AddToTable("xdown", 0xFF2);
    AddToTable("xleft", 0xFF3);
    AddToTable("xright", 0xFF4);
    AddToTable("xscroll", 0xFF5);
    AddToTable("x", 0xFAD);
    AddToTable("y", 0xFAC);
    AddToTable("zoom", 0xFD2);
    AddToTable("child", 0x138D);
    AddToTable("me", 0x138A);
    AddToTable("parent", 0x1389);
    AddToTable("screen", 0x138E);
    AddToTable("sibling", 0x138C);
    AddToTable("strings", 0x138F);
}

// Applies the pending changes of a tile to its 3D, one update bit at a time, and returns whether anything
// changed: 2 rebuilds the node, 0x80 steps the fades, 4 shows or hides it, 0x20 reloads an image texture,
// 0x10 sizes the image quad and its texture coordinates, 0x40 updates a 3D model, 1 places the node, 0x100 sets
// the clip rectangle of the children, 0x200 the scissor rectangle of the clip window, and 8 the color and alpha.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058E870 XB1.2.1 0x822EC4D0 PC1.2 0x0058E7D0 PC1.1 0x00580A80 PC1.0 0x00580C30 XB1.0 ?.
bool Tile::UpdateTile()
{
    bool bupdated = false;
    if (bfNeedsUpdate)
    {
        if (pModel && (bfNeedsUpdate & 0x200))
        {
            bool bhidden = GetFloat(Tile::eClipWindow) == 2.0f;
            if (GetType() == 0x386)
            {
                if ((bhidden && !((TileImage*)this)->bIsScissor) || (!bhidden && ((TileImage*)this)->bIsScissor))
                    bfNeedsUpdate |= 2;
            }
        }
        if (bfNeedsUpdate & 2)
        {
#ifdef VIBLIVION
            RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread draws the menu tree this node leaves and joins
#endif
            if (GetMenu() && GetMenu()->GetClass() != 0x3EF)
                Interface::ChaseBarUpdate();
            DeleteModel();
            if (MakeNode())
            {
                bupdated = true;
                if (bfNeedsUpdate & 2)
                    bfNeedsUpdate ^= 2;
            }
        }
        if ((bfNeedsUpdate & 0x80) && pFadeControls)
        {
            FadeControl* pfader;
            do
            {
                pfader = pFadeControls;
                while (pfader)
                {
                    if (pfader->UpdateFadeControl())
                        break;
                    pfader = pfader->pNext;
                }
            } while (pfader);
        }
        if ((bfNeedsUpdate & 4) && pModel)
        {
            NiNode* pnode = pModel;
            pnode->SetAppCulled(GetFloat(Tile::eVisible) == 1.0f || GetFloat(Tile::eListClip) == 2.0f);
            bupdated = true;
            if (bfNeedsUpdate & 4)
                bfNeedsUpdate ^= 4;
        }

        // A hidden node (or one under a hidden parent) only takes the changes that do not need it shown.
        bool bis_window;
        if (pModel)
            bis_window = pModel->m_uFlags & 1;
        else
            bis_window = true;
        for (NiAVObject* pUp = pModel; pUp && !bis_window; )
        {
            pUp = pUp->GetParent();
            if (!pUp)
                break;
            bis_window = pUp->m_uFlags & 1;
        }
        bool bis_image = GetType() == 0x386;
        if (InterfaceManager::Instance(false, true)->bTextureRelease && bis_window)
        {
            NiAVObject* xnode = pModel->GetAt(0);
            if (GetType() == 0x386 && xnode)
            {
                NiTexturingProperty* ptex = (NiTexturingProperty*)xnode->GetProperty(NiProperty::TEXTURING);
                if (ptex)
                {
                    ptex->SetBaseTexture(0);
                    bfNeedsUpdate |= 0x20;
                }
            }
        }

        if (bis_image && (bfNeedsUpdate & 0x20) && pModel && (!bis_window || Tile::bLoadHiddensAnyway))
        {
            NiAVObject* xnode = pModel->GetAt(0);
            NiTexturingProperty* ptex;
            if (xnode && (ptex = (NiTexturingProperty*)xnode->GetProperty(NiProperty::TEXTURING)) != 0)
            {
                TileImage* pImage = (TileImage*)this;
                NiPointer<NiTexture> ptexture;
                const char* pstr = GetString(Tile::eFilename);
                if (pstr)
                {
                    ptexture = TileImage::AddToTesTextures(pstr, BSStringT<char>(xName.m_data), pImage->fScale, GetFloat(Tile::eZoom),
                        pImage->spTexture);
                    if (ptexture)
                    {
                        ptex->SetBaseTexture(ptexture);
                        ptex->SetBaseClampMode(GetFloat(Tile::eTile) == 2.0f ? NiTexturingProperty::WRAP_S_WRAP_T
                            : NiTexturingProperty::CLAMP_S_CLAMP_T);
                        float fScale = GetFloat(Tile::eZoom);
                        BSStringT<char> xtemp(GetString(Tile::eFilename));
                        if (GetFloat(Tile::eTile) == -1.0f)
                        {
                            if (xtemp.m_data && xtemp.GetLength() && !xtemp.IsEqualI(" "))
                            {
                                Set(Tile::eFilewidth, (float)((double)ptexture->GetWidth() / pImage->GetScale()));
                                Set(Tile::eFileheight, (float)((double)ptexture->GetHeight() / pImage->GetScale()));
                            }
                            else
                            {
                                Set(0xFE7, ptexture->GetWidth());
                                Set(0xFE8, ptexture->GetHeight());
                            }
                            bfNeedsUpdate |= 0x10;
                        }
                        else if (fScale >= 0.0f)
                        {
                            if (fScale == 0.0f)
                                fScale = 100.0f;
                            double dScale = fScale / 100.0;
                            if (xtemp.m_data && xtemp.GetLength() && !xtemp.IsEqualI(" "))
                            {
                                Set(Tile::eFilewidth, (float)((double)ptexture->GetWidth() * dScale / pImage->GetScale()));
                                Set(Tile::eFileheight, (float)((double)ptexture->GetHeight() * dScale / pImage->GetScale()));
                            }
                            else
                            {
                                Set(Tile::eFilewidth, (float)((double)ptexture->GetWidth() * dScale));
                                Set(Tile::eFileheight, (float)((double)ptexture->GetHeight() * dScale));
                            }
                            bfNeedsUpdate |= 0x10;
                        }
                        bupdated = true;
                        if (bfNeedsUpdate & 0x20)
                            bfNeedsUpdate ^= 0x20;
                    }
                }
            }
        }

        if ((bfNeedsUpdate & 0x10) && pModel && !bis_window)
        {
            NiTriShape* ptri = (NiTriShape*)pModel->GetAt(0);
            float fheight = GetFloat(Tile::eWidth);
            float fwidth = GetFloat(Tile::eHeight);
            float foffsetx = GetFloat(Tile::eCropx);
            float foffsety = GetFloat(Tile::eCropy);
            if (ptri)
            {
                NiGeometryData* pgd = ptri->GetModelData();
                NiPoint3* pvertices = pgd->GetVertices();
                pvertices[0] = NiPoint3(0.0f, 0.0f, 0.0f);
                pvertices[1] = NiPoint3(0.0f, 0.0f, -fwidth);
                pvertices[2] = NiPoint3(fheight, 0.0f, 0.0f);
                pvertices[3] = NiPoint3(fheight, 0.0f, -fwidth);
                float ftex_width = fheight;
                float ftex_height = fwidth;
                NiTexturingProperty* ptex = (NiTexturingProperty*)ptri->GetProperty(NiProperty::TEXTURING);
                NiTexturingProperty::Map* pMap;
                if (ptex && bis_image && (pMap = ptex->GetMaps().m_pBase[0]) != 0 && pMap->GetTexture())
                {
                    ptex->SetBaseClampMode(GetFloat(Tile::eTile) == 2.0f ? NiTexturingProperty::WRAP_S_WRAP_T
                        : NiTexturingProperty::CLAMP_S_CLAMP_T);
                    float fScale = GetFloat(Tile::eZoom);
                    if (GetFloat(Tile::eTile) != -1.0f && !(fScale < 0.0f))
                    {
                        if (fScale == 0.0f)
                            fScale = 100.0f;
                        BSStringT<char> xtemp(GetString(Tile::eFilename));
                        double dScale = fScale / 100.0;
                        NiTexture* ptextures;
                        if (xtemp.m_data && xtemp.GetLength() && !xtemp.IsEqualI(" "))
                        {
                            pMap = ptex->GetMaps().m_pBase[0];
                            ptextures = pMap ? pMap->GetTexture() : 0;
                            float fImageScale = ((TileImage*)this)->GetScale();
                            ftex_width = (float)((double)ptextures->GetWidth() * dScale / fImageScale);
                            pMap = ptex->GetMaps().m_pBase[0];
                            ptextures = pMap ? pMap->GetTexture() : 0;
                            fImageScale = ((TileImage*)this)->GetScale();
                            ftex_height = (float)((double)ptextures->GetHeight() * dScale / fImageScale);
                        }
                        else
                        {
                            pMap = ptex->GetMaps().m_pBase[0];
                            ptextures = pMap ? pMap->GetTexture() : 0;
                            ftex_width = (float)((double)ptextures->GetWidth() * dScale);
                            pMap = ptex->GetMaps().m_pBase[0];
                            ptextures = pMap ? pMap->GetTexture() : 0;
                            ftex_height = (float)((double)ptextures->GetHeight() * dScale);
                        }
                    }
                }
                NiPoint2* ptextures = pgd->GetTextures();
                if (ptextures)
                {
                    float fU = foffsetx / ftex_width;
                    float fV = foffsety / ftex_height;
                    float fUSize = fheight / ftex_width;
                    float fVSize = fwidth / ftex_height;
                    ptextures[0] = NiPoint2(fU, fV);
                    ptextures[1] = NiPoint2(fU, fV + fVSize);
                    ptextures[2] = NiPoint2(fU + fUSize, fV);
                    ptextures[3] = NiPoint2(fU + fUSize, fV + fVSize);
                }
                pgd->MarkAsChanged(9);
                pgd->GetBound().ComputeFromData(pgd->GetVertexCount(), pgd->GetVertices());
                bupdated = true;
                if (bfNeedsUpdate & 0x10)
                    bfNeedsUpdate ^= 0x10;
                if (ptri->GetModelData())
                    ptri->GetModelData()->SetConsistency(NiGeometryData::VOLATILE);
            }
        }

        if ((bfNeedsUpdate & 0x40) && pModel && !bis_window)
        {
            if (GetType() == 0x388)
                ((Tile3D*)this)->UpdateNIF();
            bupdated = true;
            if (bfNeedsUpdate & 0x40)
                bfNeedsUpdate ^= 0x40;
        }

        if (bfNeedsUpdate & 1)
        {
            if (pModel)
            {
                if (!bis_window)
                {
                    if (GetFloat(Tile::eLocus) != 2.0f && pParent != InterfaceManager::Instance(false, true)->GetMenusRoot())
                    {
                        // Placed relative to the parent: the node stays at the origin and its shapes move.
                        float fdepth = GetFloat(Tile::eDepth);
                        pModel->SetTranslate(NiPoint3::ZERO);
                        NiPoint3 xpos = NiPoint3::ZERO;
                        xpos.x = GetFloat(Tile::eX) + xpos.x;
                        xpos.z = (float)((double)xpos.z - GetFloat(Tile::eY));
                        xpos.y = (float)(fdepth * -0.00800000037997961 + xpos.y);
                        if (GetType() == 0x388)
                            xpos.y = (float)((double)xpos.y - GetFloat(Tile::eDepth3D));
                        NiNode* pnode = pModel;
                        for (UInt32 a = 0; a < pnode->GetChildCount(); a++)
                        {
                            NiAVObject* xnode = pnode->GetAt(a);
                            NiTriShape* ptri = (NiTriShape*)NiObject::DynamicCast(&NiTriShape::ms_RTTI, xnode);
                            if (ptri)
                                ptri->SetTranslate(xpos);
                        }
                    }
                    else
                    {
                        NiPoint3 xpos = NiPoint3::ZERO;
                        xpos.x = GetFloat(Tile::eX);
                        xpos.z = -GetFloat(Tile::eY);
                        xpos.y = (float)(GetFloat(Tile::eDepth) * -0.00800000037997961);
                        if (GetType() == 0x388)
                            xpos.y = (float)((double)xpos.y - GetFloat(Tile::eDepth3D));
                        if (pParent == InterfaceManager::Instance(false, true)->GetMenusRoot())
                        {
                            xpos.x = (float)((double)xpos.x - InterfaceManager::GetScreenWidth() * 0.5);
                            xpos.z = (float)((double)(InterfaceManager::GetScreenHeight() + xpos.z)
                                - InterfaceManager::GetScreenHeight() * 0.5);
#ifdef VIBLIVION
                            // A menu too big for the UI scale shrinks about the canvas centre (picking follows).
                            float fFit = InterfaceManager::QMenuFit(this);
                            xpos.x *= fFit;
                            xpos.z *= fFit;
                            pModel->SetScale(fFit);
#endif
                        }
                        pModel->SetTranslate(xpos);
                        NiNode* pnode = pModel;
                        for (UInt32 a = 0; a < pnode->GetChildCount(); a++)
                        {
                            NiAVObject* xnode = pnode->GetAt(a);
                            NiTriShape* ptri = (NiTriShape*)NiObject::DynamicCast(&NiTriShape::ms_RTTI, xnode);
                            if (ptri && !bManualUpdateTris)
                                ptri->SetTranslate(NiPoint3::ZERO);
                        }
                        UpdateClipwindows();
                    }
                    bupdated = true;
                    if (bfNeedsUpdate & 1)
                        bfNeedsUpdate ^= 1;
                }
            }
        }
        if (pModel)
        {
            if (bfNeedsUpdate & 0x100)
            {
                float fScaleX = (float)((double)InterfaceManager::GetRealScreenWidth() / InterfaceManager::GetScreenWidth());
                float fScaleY = (float)((double)InterfaceManager::GetRealScreenHeight() / InterfaceManager::GetScreenHeight());
                float fx = GetRealX();
                float fy = GetRealY();
                ReClipChildren(fx * fScaleX, fy * fScaleY, (fx + GetFloat(Tile::eWidth)) * fScaleX, (fy + GetFloat(Tile::eHeight)) * fScaleY);
                bupdated = true;
                if (bfNeedsUpdate & 1)
                    bfNeedsUpdate ^= 0x100;
            }
            if (pModel)
            {
                if (bfNeedsUpdate & 0x200)
                {
                    // The scissor rectangle comes from the nearest parent marked as a clip window.
                    Tile* pparent;
                    for (pparent = pParent; pparent; pparent = pparent->pParent)
                    {
                        Value* pValue = pparent->GetValue(Tile::eClipWindow);
                        if (pValue && pValue->fValue == 2.0f)
                            break;
                    }
                    if (pparent)
                    {
                        float fScaleX = (float)((double)InterfaceManager::GetRealScreenWidth() / InterfaceManager::GetScreenWidth());
                        float fScaleY = (float)((double)InterfaceManager::GetRealScreenHeight() / InterfaceManager::GetScreenHeight());
                        float fx = pparent->GetRealX();
                        float fy = pparent->GetRealY();
                        float fRight = (pparent->GetFloat(Tile::eWidth) + fx) * fScaleX;
                        float fBottom = (fy + pparent->GetFloat(Tile::eHeight)) * fScaleY;
                        float fLeft = fx * fScaleX;
                        float fTop = fy * fScaleY;
#ifdef VIBLIVION
                        FitScissor(this, fLeft, fTop, fRight, fBottom);
#endif
                        pModel->CompactChildArray();
                        for (UInt32 a = 0; a < pModel->GetChildCount(); a++)
                        {
                            NiAVObject* xnode = pModel->GetAt(a);
                            if (!xnode)
                                continue;
                            BSScissorTriShape* pScissor = NiObject::IsKindOf(&BSScissorTriShape::ms_RTTI, xnode) ? (BSScissorTriShape*)xnode : 0;
                            if (pScissor)
                                pScissor->SetScissorRect((SInt32)fLeft, (SInt32)fTop, (SInt32)fRight, (SInt32)fBottom);
                        }
                    }
                    bupdated = true;
                    if (bfNeedsUpdate & 0x200)
                        bfNeedsUpdate ^= 0x200;
                }

            }
        }
        if ((bfNeedsUpdate & 8) && !bis_window && pModel)
        {
            NiNode* pnode = pModel;
            for (UInt32 a = 0; a < pnode->GetChildCount(); a++)
            {
                NiAVObject* xnode = pnode->GetAt(a);
                if (!xnode)
                    continue;
                NiMaterialProperty* pmaterial = (NiMaterialProperty*)xnode->GetProperty(NiProperty::MATERIAL);
                Tile* ptile = Tile::GetTileFromNode(pnode);
                float fAlpha = (float)(ptile->GetFloat(Tile::eAlpha) / 255.0);
                float fred = (float)(ptile->GetFloat(Tile::eRed) / 255.0);
                float fgreen = (float)(ptile->GetFloat(Tile::eGreen) / 255.0);
                float fblue = (float)(ptile->GetFloat(Tile::eBlue) / 255.0);
                NiTriShape* ptri = (NiTriShape*)NiObject::DynamicCast(&NiTriShape::ms_RTTI, xnode);
                if (pmaterial)
                {
                    pmaterial->m_uiRevID += 2;
                    pmaterial->m_fAlpha = fAlpha;
                    pmaterial->m_emit.r = fred;
                    pmaterial->m_emit.g = fgreen;
                    pmaterial->m_emit.b = fblue;
                }
                else
                {
                    if (!ptri)
                        continue;
                    NiGeometryData* pgd = ptri->GetModelData();
                    NiColorA* pcolors = pgd->GetColors();
                    if (!pcolors)
                        continue;
                    if (ptile->GetType() != 0x387 || !((TileText*)ptile)->bIsHyper)
                    {
                        for (SInt32 j = pgd->GetVertexCount(); j > 0; j--, pcolors++)
                        {
                            pcolors->r = fred;
                            pcolors->g = fgreen;
                            pcolors->b = fblue;
                            pcolors->a = fAlpha;
                        }
                        ptri->GetModelData()->MarkAsChanged(4);
                    }
                }
                bupdated = true;
                if (bfNeedsUpdate & 8)
                    bfNeedsUpdate ^= 8;
            }
        }
    }
    return bupdated;
}

float FloorValue(float value);
float CeilF(float afValue);

// Re-evaluates a tile value: runs its action list into the value, resolving the actions that read a numbered
// trait of another tile, then refreshes the tile and the values that react to it when the value changed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0058BEE0 XB1.2.1 0x822EEF18 PC1.2 0x0058BE40 PC1.1 0x0057EFF0 PC1.0 0x0057F1A0 XB1.0 ?.
void Tile::Value::DoAll(bool abForceChange)
{
    if (Tile::bIsMenuLoading && iIndex != 0xFA2)
        return;
    if (!pParent || pParent->bMenuDeleting)
        return;
    BSStringT<char> xmessage;
    if (IncLoop(this))
        return;
    float fwas = fValue;
    NiTList<float> xstack;
    for (Action* pact = ((Action*)pActions)->pNextAction; pact; pact = pact->pNextAction)
    {
        float fval = pact->uValue.fValue;
        UInt32 itype = pact->eAction;
        BSStringT<char> xtrait;
        Action* ptemp_act = pact;
        while (ptemp_act->pPrevReaction)
            ptemp_act = ptemp_act->pPrevReaction;
        while (ptemp_act->pPrevAction)
            ptemp_act = ptemp_act->pPrevAction;
        Value* psource_value = ptemp_act->uValue.pValue;
        Tile* psource_tile = psource_value->pParent;
        if (itype == 0xF)
        {
            if (xstack.GetSize())
            {
                itype = (UInt32)(uintptr_t)pact->uValue.pValue;
                fval = fValue;
                fValue = xstack.GetHead();
                xstack.RemoveHead();
            }
        }
        if (itype == 0xA)
        {
            xstack.AddHead(fValue);
            continue;
        }
        SInt32 iSuffix = 0;
        if (psource_value->iIndex >= 10000)
        {
            xtrait.Set(TraitToText(psource_value->iIndex), 0);
            char ptemp[256];
            memset(ptemp, ' ', sizeof(ptemp) - 1);
            ptemp[sizeof(ptemp) - 1] = 0;
            UInt32 i = xtrait.Length() - 1;
            while (i)
            {
                char c = xtrait[i];
                if (c == '_')
                    break;
                ptemp[i--] = c;
            }
            if (i)
                iSuffix = atoi(ptemp);
        }
        if (xtrait.Length() && fValue != 0.0f
            && (xtrait[xtrait.Length() - 1] == '_' || (iSuffix && fValue != (float)iSuffix)))
        {
            BSStringT<char> xnew_trait;
            xnew_trait = xtrait;
            UInt32 i;
            UInt32 uiLength = xtrait.GetLength();
            for (i = 2; i < uiLength; i++)
            {
                if (xtrait[i - 1] == '_')
                    break;
            }
            if (xtrait[i - 1] == '_')
                xnew_trait[i] = 0;
            xnew_trait.SPrintF("%s%i", xnew_trait.m_data, (SInt32)fValue);
            fValue = 0.0f;
            UInt32 itarget = AddNewTrait(xnew_trait.m_data, -1);
            Value* pnew_source_value = psource_tile->GetValue(itarget);
            if (!pnew_source_value)
            {
                Value* pvalue = psource_tile->GetOrCreateValue(itarget);
                if (pvalue)
                    pvalue->Set(0.0f);
                pnew_source_value = psource_tile->GetValue(itarget);
            }
            if (pnew_source_value)
            {
                if (pact->pPrevReaction && pact->pNextReaction)
                {
                    pact->pNextReaction->pPrevReaction = pact->pPrevReaction;
                    pact->pPrevReaction->pNextReaction = pact->pNextReaction;
                    pact->pPrevReaction = 0;
                    pact->pNextReaction = 0;
                }
                else if (pact->pPrevReaction)
                {
                    pact->pPrevReaction->pNextReaction = 0;
                    pact->pPrevReaction = 0;
                }
                else if (pact->pNextReaction)
                {
                    pact->pNextReaction->pPrevReaction = 0;
                    pact->pNextReaction = 0;
                }
                Action* preact = (Action*)pnew_source_value->pReactions;
                while (preact->pNextReaction)
                    preact = preact->pNextReaction;
                preact->pNextReaction = pact;
                pact->pPrevReaction = preact;
                pact->uValue.fValue = pnew_source_value->fValue;
                psource_value = pnew_source_value;
                fval = pnew_source_value->fValue;
            }
        }
        switch (itype)
        {
        case 0:
        case 0x23:
        case 0x65:
            break;
        case 0x7D1:
            if (pact->pPrevAction)
            {
                if (iIndex == 0xFDE && pParent->GetType() == 0x387
                    && xString != psource_value->xString)
                    pParent->bfNeedsUpdate |= 2;
                if (iIndex == 0xFE6 && pParent->GetType() == 0x386
                    && xString != psource_value->xString)
                    pParent->bfNeedsUpdate |= 0x20;
#ifdef VIBLIVION
                if (xString.m_data && xString != psource_value->xString)
                    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread's tile update reads the string this frees
#endif
                xString = psource_value->xString;
                fValue = fval;
            }
            break;
        case 0x7D2:
            fValue += fval;
            break;
        case 0x7D3:
            fValue -= fval;
            break;
        case 0x7D4:
            fValue *= fval;
            break;
        case 0x7D5:
            if (fval != 0.0f)
                fValue /= fval;
            break;
        case 0x7D6:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fValue = FloorValue((float)(Random() / 32767.0f * fval)) + 1.0f;
#else
            fValue = FloorValue((float)(Random() / 32767.0 * fval)) + 1.0;
#endif
            break;
        case 0x7D8:
            fValue = (float)(fValue > fval ? 2 : 1);
            break;
        case 0x7D9:
            fValue = (float)(fValue >= fval ? 2 : 1);
            break;
        case 0x7DA:
            fValue = (float)(fValue == fval ? 2 : 1);
            break;
        case 0x7DB:
            fValue = (float)(fValue <= fval ? 2 : 1);
            break;
        case 0x7DC:
            fValue = (float)(fValue < fval ? 2 : 1);
            break;
        case 0x7DD:
            fValue = fval <= fValue ? fval : fValue;
            break;
        case 0x7DE:
            fValue = fval >= fValue ? fval : fValue;
            break;
        case 0x7DF:
            fValue = (float)(fValue == 2.0f && fval == 2.0f ? 2 : 1);
            break;
        case 0x7E0:
            fValue = (float)(fValue == 2.0f || fval == 2.0f ? 2 : 1);
            break;
        case 0x7E1:
            fValue = (float)(fValue != fval ? 2 : 1);
            break;
        case 0x7E2:
            if (fValue < 0.0f)
                fValue += (SInt32)(fabs(fValue) / fval + 1) * fval;
            fValue = fmod(fValue, fval);
            break;
        case 0x7E3:
            fValue = FloorValue(fval + fValue);
            break;
        case 0x7E4:
            if (fValue < 0.0f)
                fValue = fabs(fval + fValue);
            break;
        case 0x7E5:
            fValue = fval == 2.0f ? fValue : 0.0f;
            break;
        case 0x7E6:
            fValue = fval == 1.0f ? fValue : 0.0f;
            break;
        case 0x7E7:
            fValue = log(fValue);
            break;
        case 0x7E8:
            fValue = log10(fValue);
            break;
        case 0x7E9:
            fValue = CeilF(fval + fValue);
            break;
        case 0x7EA:
            fValue = (float)(fval == 2.0f ? 1 : 2);
            break;
        case 0x7EB:
            break;
        default:
            Warning("ERROR: Unknown action enumeration %i \n", itype);
            break;
        }
    }
    while (xstack.GetSize())
    {
        fValue = xstack.GetHead();
        xstack.RemoveHead();
    }
    if (((Action*)pActions)->pNextAction && iIndex == 0xFDE && fValue != fwas)
    {
#ifdef VIBLIVION
        if (xString.m_data)
            RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread's tile update reads the string this frees
#endif
        xString.SPrintF("%i", (SInt32)fValue);
    }
    if (fValue != fwas || IsString() || abForceChange)
    {
        OnChange();
        if (pParent && !pParent->bReleased && !pParent->PostParse(iIndex, fValue, xString.m_data))
            pParent->FinalPostParse(iIndex, fValue, xString.m_data);
    }
    DecLoop();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0058BC80 XB1.2.1 ? PC1.2 0x0058BBE0 PC1.1 0x0057D6A0 PC1.0 0x0057D840 XB1.0 ?.
Tile::TileTemplate* Tile::BuildStorage::GetSubTemplateByName(const char* pName)
{
    for (BSSimpleList<TileTemplate*>* pNode = &xSubTemplates; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        if (!pNode->m_item->xName.CompareI(pName))
            return pNode->m_item;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00588A60 XB1.2.1 0x822F0D70 PC1.2 0x005889F0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Trait names added at run time.
// INIT PC1.2.1 0x009FBCD0 XB1.2.1 ? PC1.2 0x009FB9F0 PC1.1 0x009C9B00 PC1.0 0x009BA010 XB1.0 ?.
// DEST PC1.2.1 0x00A24A40 XB1.2.1 ? PC1.2 0x00A24760 PC1.1 0x009F9850 PC1.0 0x009E81D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13BC4 XB1.2.1 0x82A74D4C PC1.2 0x00B13BC4 PC1.1 0x00AD4684 PC1.0 0x00ABF094 XB1.0 ?. Name src: OR PDB
NiTArray<Tile::StringListElement*> Tile::xTextTableUser;

// Frees every entry of the interface string tables.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058BD50 XB1.2.1 ? PC1.2 0x0058BCB0 PC1.1 0x0057FE80 PC1.0 0x00580030 XB1.0 ?.
void Tile::FreeTraitList()
{
    for (SInt32 i = 0; i < 28; i++)
    {
        while (!xTextTable[i].IsEmpty())
        {
            StringListElement* pEntry = xTextTable[i].RemoveHead();
            if (pEntry)
                delete pEntry;
        }
    }
}

// Creates a tile for a tile type trait.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005902A0 XB1.2.1 0x822E93E0 PC1.2 0x00590200 PC1.1 0x00583290 PC1.0 0x00583440 XB1.0 ?.
Tile* Tile::BuildTile(Tile* apParent, SInt32 aeType)
{
    switch (aeType)
    {
    case 0x385:
        return TileRect::BuildTile(apParent);
    case 0x386:
        return TileImage::BuildTile(apParent);
    case 0x388:
        return Tile3D::BuildTile(apParent);
    case 0x387:
        return TileText::BuildTile(apParent);
    case 0x389:
        return TileMenu::BuildTile(apParent);
    case 0x38B:
        return TileWindow::BuildTile(apParent);
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Tile* Menu::GetLastTile()
{
    return pLastTile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 Menu::GetMenuThickness()
{
    return iMenuThickness;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Menu::SetMenuThickness(SInt32 a)
{
    iMenuThickness = a;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00590330 XB1.2.1 0x822EADD8 PC1.2 0x00590290 PC1.1 0x00583320 PC1.0 0x005834D0 XB1.0 ?.
Tile* Tile::BuildAndNameTree(TileTemplate* apTemplate)
{
    Tile* pparent = this;
    Tile* pfirst_tile = 0;
    NiTListIterator xelem = apTemplate->xList.GetHeadPos();
    while (xelem)
    {
        TileTemplateItem* pitem = (TileTemplateItem*)apTemplate->xList.GetNext(xelem);
        if (pitem->iCmd == 0x28)
        {
            Tile* ptile = BuildTile(pparent, (SInt32)pitem->fVal);
            if (!ptile)
            {
                Warning("Unable to create tile. Aborting menu creation.");
                return 0;
            }
            ptile->Init(pparent, 0, 0);
            ptile->SetName(pitem->xStr.m_data);
            if (!pfirst_tile)
                pfirst_tile = ptile;
            pitem->u.pTile = ptile;
            pparent = ptile;
        }
        else if (pitem->iCmd == 0x2D)
        {
            pparent = pparent->pParent;
        }
    }
    return pfirst_tile;
}

// Name src: FNV PDB. Inline value action
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Tile::Action::Action(Action* apPrevAction, Action* apNextAction, float afValue, enumAction aeAction, Action* apPrevReaction, Action* apNextReaction)
{
    pPrevAction = apPrevAction;
    pNextAction = apNextAction;
    uValue.fValue = afValue;
    eAction = aeAction;
    pPrevReaction = apPrevReaction;
    pNextReaction = apNextReaction;
}
