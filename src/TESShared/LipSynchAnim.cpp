// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/LipSynchAnim.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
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
#include "TESShared/LipSynchAnim.h"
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
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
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

// FUNCTION PC1.2.1 0x00493B70 XB1.2.1 0x821C4BD0 PC1.2 0x004939A0 PC1.1 0x0048C4A0 PC1.0 0x0048C5D0 XB1.0 ?.
LipSynchAnim::~LipSynchAnim()
{
    delete ppPhonemes[0];
    delete this->ppPhonemes;
    delete ppModifiers;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00493BD0 XB1.2.1 0x821C4A70 PC1.2 0x00493A00 PC1.1 0x0048C620 PC1.0 0x0048C750 XB1.0 ?.
LipSynchAnim* LipSynchAnim::Scatter(const char* pBuffer, UInt32 nBufferSize)
{
    if (!pBuffer || !nBufferSize || nBufferSize < 4)
        return 0;
    UInt32 nNumFrames = *(UInt32*)pBuffer;
    if (nNumFrames > 1000000 || nBufferSize < 8)
        return 0;
    UInt32 nIndex = 8;
    SInt32 iStartingFrame = *(SInt32*)(pBuffer + 4);
    LipSynchAnim* pRet = new LipSynchAnim(nNumFrames, iStartingFrame);
    for (UInt32 nFrame = 0; nFrame < nNumFrames; nFrame++)
    {
        for (UInt32 nPhon = 0; nPhon < 16; nPhon++)
        {
            if (nIndex + 4 > nBufferSize)
            {
                delete pRet;
                return 0;
            }
            pRet->ppPhonemes[nFrame][nPhon] = *(float*)(pBuffer + nIndex);
            nIndex += 4;
        }
        for (UInt32 nMod = 0; nMod < 17; nMod++)
        {
            if (nIndex + 4 > nBufferSize)
                {
                delete pRet;
                return 0;
            }
            pRet->ppModifiers[nFrame][nMod] = *(float*)(pBuffer + nIndex);
            nIndex += 4;
        }
    }
    return pRet;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00493ED0 XB1.2.1 ? PC1.2 0x00493D00 PC1.1 0x0048C7C0 PC1.0 0x0048C8F0 XB1.0 ?.
bool LipSynchAnim::Decompress(BSFile* apFile, char* apDest, UInt32 aiBufferSize, UInt32 aiDecompSize)
{
    while (aiBufferSize > 0)
    {
        UInt8 c;
        UInt32 uiSize = 1;
        apFile->BinaryRead(&c, 1, &uiSize, 1);
        if (c)
        {
            *apDest = c;
            apDest += 1;
            aiBufferSize -= 1;
        }
        else
        {
            UInt16 scount;
            uiSize = 1;
            apFile->BinaryRead(&scount, 2, &uiSize, 1);
            memset(apDest, 0, scount);
            apDest += scount;
            aiBufferSize -= 3;
        }
    }
    return true;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.0/1.1 have the body in LoadFromFile(const char*)
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00493F60 XB1.2.1 0x821C4780 PC1.2 0x00493D90 PC1.1 - PC1.0 - XB1.0 -.
LipSynchAnim* LipSynchAnim::LoadFromFile(BSFile* apFile)
{
    if (apFile)
    {
        UInt32 uiOne = 1;
        if (apFile->Open(uiOne, 0))
        {
            UInt32 uiRaw = apFile->GetSize();
            UInt32 uiHeader[3];
            UInt32 uiRead = uiOne;
            apFile->BinaryRead(uiHeader, 0xC, &uiRead, uiOne);
            if (uiHeader[0] != uiOne)
            {
                uiRaw -= uiOne;
                apFile->Seek(uiOne, NiFile::ms_iSeekSet);
                UInt8* pRaw = new UInt8[uiRaw];
                uiRead = uiOne;
                apFile->BinaryRead(pRaw, uiRaw, &uiRead, uiOne);
                UInt32 uiDecoded = 0;
                UInt8* pEnd = pRaw + uiRaw;
                if (pRaw < pEnd)
                for (UInt8* p = pRaw; p < pEnd;)
                {
                    if (*p)
                    {
                        uiDecoded += uiOne;
                        p += uiOne;
                    }
                    else
                    {
                        p += uiOne;
                        uiDecoded += *(UInt16*)p;
                        p += 2;
                        uiOne = 1;
                    }
                }
                uiHeader[1] = uiDecoded;
                uiHeader[0] = uiOne;
                uiHeader[2] = uiOne;
                apFile->Seek(uiOne, NiFile::ms_iSeekSet);
                delete[] pRaw;
            }
            else
            {
                uiRaw -= 0xC;
            }
            char* pdata = new char[uiHeader[1] + 0x10];
            if (uiHeader[2] & uiOne)
                Decompress(apFile, pdata, uiRaw, uiHeader[1]);
            else
            {
                uiRead = uiOne;
                apFile->BinaryRead(pdata, uiHeader[1], &uiRead, uiOne);
            }
            LipSynchAnim* pretval = Scatter(pdata, uiHeader[1]);
            delete apFile;
            delete[] pdata;
            return pretval;
        }
        delete apFile;
    }
    return 0;
}
#endif

// Resets the speech morphs (over at most 0.2 seconds), feeds one phoneme and one modifier keyframe per frame at 30 per
// second, then adds empty speech keyframes for the phoneme and modifier channels.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00493D50 XB1.2.1 0x821C4C58 PC1.2 0x00493B80 PC1.1 0x0048C4D0 PC1.0 0x0048C600 XB1.0 ?.
bool LipSynchAnim::ApplyToNode(BSFaceGenAnimationData* apData, float afEmptyAtEnd)
{
    if (!apData)
        return false;
    float fTime = GetStartingDelay() > 0.2f ? 0.2f : GetStartingDelay();
    apData->ResetSpeechCurrentMorphs(fTime, false, true, true, true, false);
    for (UInt32 iframe = 0; iframe < iNumFrames; iframe++)
    {
        float pphon[16];
        float pmod[17];
        memcpy(pphon, ppPhonemes[iframe], sizeof(pphon));
        memcpy(pmod, ppModifiers[iframe], sizeof(pmod));
        apData->AddPhonemeKeyframe(pphon, 1.0f / 30.0f);
        apData->AddModifiersKeyframe(pmod, 1.0f / 30.0f);
    }
    if (afEmptyAtEnd > 0.0f)
    {
        apData->AddSpeechEmptyKeyframe(BS_FG_MORPH_PHONEME, afEmptyAtEnd, true);
        apData->AddSpeechEmptyKeyframe(BS_FG_MORPH_MODIFIER, afEmptyAtEnd, true);
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004940C0 XB1.2.1 0x821C4E10 PC1.2 0x00493EF0 PC1.1 0x0048C9E0 PC1.0 0x0048CB10 XB1.0 ?.
bool LipSynchAnim::ChangeFilenameToLipSynch(BSStringT<char>& aFilename)
{
    char pnewname[0x104];
#ifdef VIBLIVION
    // A silent line can reach here with no voice name, and without a name there is no lip file to name either.
    if (!aFilename.m_data)
        return false;
#endif
    strcpy(pnewname, aFilename.m_data);
    char* pext = strrchr(pnewname, '.');
    if (!pext)
        return false;
    *pext = 0;
    aFilename.SPrintF("%s.lip", pnewname);
    return true;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0048C860 PC1.0 0x0048C990 XB1.0 ?.
LipSynchAnim* LipSynchAnim::LoadFromFile(const char* apPath)
{
    if (!apPath || !FileFinder::pFinder || !FileFinder::pFinder->Exist(apPath, 0, 0))
        return 0;
    BSFile* pFile = FileFinder::GetBSFile(apPath, NiFile::READ_ONLY, 0x2800, 0x10);
    UInt32 uiOne = 1;
    if (!pFile->Open(uiOne, 0))
    {
        delete pFile;
        return 0;
    }
    UInt32 uiRaw = pFile->GetSize();
    UInt32 uiHeader[3];
    UInt32 uiRead = uiOne;
    pFile->BinaryRead(uiHeader, 0xC, &uiRead, uiOne);
    if (uiHeader[0] != uiOne)
    {
        uiRaw -= uiOne;
        pFile->Seek(uiOne, NiFile::ms_iSeekSet);
        UInt8* pRaw = new UInt8[uiRaw];
        pFile->NiBinaryStream::Read(pRaw, uiRaw);
        UInt32 uiDecoded = 0;
        UInt8* pEnd = pRaw + uiRaw;
        if (pRaw < pEnd)
        for (UInt8* p = pRaw; p < pEnd;)
        {
            if (*p)
            {
                uiDecoded += uiOne;
                p += uiOne;
            }
            else
            {
                p += uiOne;
                uiDecoded += *(UInt16*)p;
                p += 2;
                uiOne = 1;
            }
        }
        uiHeader[1] = uiDecoded;
        uiHeader[0] = uiOne;
        uiHeader[2] = uiOne;
        pFile->Seek(uiOne, NiFile::ms_iSeekSet);
        delete[] pRaw;
    }
    else
    {
        uiRaw -= 0xC;
    }
    char* pdata = new char[uiHeader[1] + 0x10];
    if (uiHeader[2] & uiOne)
        Decompress(pFile, pdata, uiRaw, uiHeader[1]);
    else
    {
        pFile->NiBinaryStream::Read(pdata, uiHeader[1]);
    }
    LipSynchAnim* pretval = Scatter(pdata, uiHeader[1]);
    delete pFile;
    delete[] pdata;
    return pretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0048C9D0 PC1.0 0x0048CB00 XB1.0 ?.
LipSynchAnim* LipSynchAnim::LoadFromFile(const BSStringT<char>& aFilename)
{
    return LipSynchAnim::LoadFromFile(aFilename.String());
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00494150 XB1.2.1 0x821C46E8 PC1.2 0x00493F80 PC1.1 - PC1.0 - XB1.0 -.
LipSynchAnim* LipSynchAnim::LoadFromFile(const BSStringT<char>& aFilename)
{
    const char* pPath = aFilename.m_data;
    if (!pPath || !FileFinder::pFinder || !FileFinder::pFinder->Exist(pPath, 0, 0, 0xFFFFFFFF))
        return 0;
    BSFile* pFile = FileFinder::GetBSFile(pPath, NiFile::READ_ONLY, 0x2800, 0x10);
    return LipSynchAnim::LoadFromFile(pFile);
}
#endif

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00493AD0 XB1.2.1 0x821C45F0 PC1.2 0x00493900 PC1.1 0x0048C410 PC1.0 0x0048C540 XB1.0 ?.
LipSynchAnim::LipSynchAnim(UInt32 aiNumFrames, SInt32 aiStartingFrame)
{
    iNumFrames = aiNumFrames;
    iStartingFrame = aiStartingFrame;
    ppPhonemes = new float*[this->iNumFrames];
    ppModifiers = new float*[iNumFrames];
    float* pBlock = new float[iNumFrames * 0x110];
    memset(pBlock, 0, iNumFrames * 0x440);
    for (UInt32 i = 0; i < iNumFrames; i++)
    {
        this->ppPhonemes[i] = pBlock;
        pBlock += 0x10;
        this->ppModifiers[i] = pBlock;
        pBlock += 0x11;
    }
}
