// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/AudioManager.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/NiObjectGarbage.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#ifdef XENON
#include <xaudfx.h>
#endif
#include <io.h>
#include <math.h>
#include <mbstring.h>
#include "TESShared/TESScript.h"
#ifndef XENON // no multimedia API in the XDK
#include <mmsystem.h>
#include <dsound.h>
#if !defined(VIBLIVION_SDL) || defined(_WIN32) // DirectShow music
#include <objbase.h>
#include <uuids.h>
#include <strmif.h>
#include <control.h>
#endif
#endif
#include "Port/Platform.h"
#ifdef VIBLIVION
#include "Port/FindOverlay.h"
#endif
#ifdef VIBLIVION
#include "FpsUnlock.h"
#endif
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Audio/MP3Decoder.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include <windows.h>
#include "xmmintrin.h"

// Destructors specialized in PlayerCharacter.cpp; declared before first use so instantiations don't define the
// primary ones.
template <> NiTPointerMap<int, TESGameSound*>::~NiTPointerMap();
template <> NiTPointerMap<int, NiPointer<NiAVObject> >::~NiTPointerMap();

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FF2E0 XB1.2.1 0x82A0AFD8 PC1.2 0x009FF000 PC1.1 0x009D7990 PC1.0 0x009C6B80 XB1.0 ?.
// DEST PC1.2.1 0x00A26240 XB1.2.1 0x82A21938 PC1.2 0x00A25F60 PC1.1 0x009FA230 PC1.0 0x009E8BC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161E0 XB1.2.1 0x82A751A0 PC1.2 0x00B161E0 PC1.1 0x00AFFEDC PC1.0 0x00AE63F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fDBVoiceAttenuationIn2D("fDBVoiceAttenuationIn2D:Audio", 0.0f);
#ifdef XENON // the Xbox caps the live sound objects
// GLOBAL PC1.2.1 - XB1.2.1 0x82A751A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iGlobalSoundCountMax("iGlobalSoundCountMax:Audio", 128);
#endif
// INIT PC1.2.1 0x009FF160 XB1.2.1 0x82A0AEE0 PC1.2 0x009FEE80 PC1.1 0x009D7910 PC1.0 0x009C6B00 XB1.0 ?.
// DEST PC1.2.1 0x00A26180 XB1.2.1 0x82A218F8 PC1.2 0x00A25EA0 PC1.1 0x009FA1F0 PC1.0 0x009E8B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161C0 XB1.2.1 ? PC1.2 0x00B161C0 PC1.1 0x00AFFEC8 PC1.0 0x00AE6418 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::bUseSoundDebugInfo("bUseSoundDebugInfo:Audio", true);
// INIT PC1.2.1 0x009FF1C0 XB1.2.1 0x82A0AF20 PC1.2 0x009FEEE0 PC1.1 0x009D7930 PC1.0 0x009C6B20 XB1.0 ?.
// DEST PC1.2.1 0x00A261B0 XB1.2.1 0x82A21908 PC1.2 0x00A25ED0 PC1.1 0x009FA200 PC1.0 0x009E8B90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161C8 XB1.2.1 ? PC1.2 0x00B161C8 PC1.1 0x00AFFEB0 PC1.0 0x00AE648C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fDialogAttenuationMin("fDialogAttenuationMin:Audio", 7.75f);
// INIT PC1.2.1 0x009FF220 XB1.2.1 0x82A0AF60 PC1.2 0x009FEF40 PC1.1 0x009D7950 PC1.0 0x009C6B40 XB1.0 ?.
// DEST PC1.2.1 0x00A261E0 XB1.2.1 0x82A21918 PC1.2 0x00A25F00 PC1.1 0x009FA210 PC1.0 0x009E8BA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161D0 XB1.2.1 ? PC1.2 0x00B161D0 PC1.1 0x00AFFF1C PC1.0 0x00AE6410 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fDialogAttenuationMax("fDialogAttenuationMax:Audio", 35.0f);

// INIT PC1.2.1 0x009FEE00 XB1.2.1 ? PC1.2 0x009FEB20 PC1.1 0x009D77F0 PC1.0 0x009C69C0 XB1.0 ?.
// DEST PC1.2.1 0x00A25FD0 XB1.2.1 ? PC1.2 0x00A25CF0 PC1.1 0x009FA160 PC1.0 0x009E8AE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16178 XB1.2.1 0x82A75198 PC1.2 0x00B16178 PC1.1 0x00AFFF14 PC1.0 0x00AE6484 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::bSoundEnabled("bSoundEnabled:Audio", true);
// INIT PC1.2.1 0x009FEE60 XB1.2.1 0x82A0ACE0 PC1.2 0x009FEB80 PC1.1 0x009D7810 PC1.0 0x009C69E0 XB1.0 ?.
// DEST PC1.2.1 0x00A26000 XB1.2.1 0x82A21878 PC1.2 0x00A25D20 PC1.1 0x009FA170 PC1.0 0x009E8AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16180 XB1.2.1 ? PC1.2 0x00B16180 PC1.1 0x00AFFEE4 PC1.0 0x00AE6454 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::bMusicEnabled("bMusicEnabled:Audio", true);
#if OBLIVION_VERSION < OBLIVION_1_1_425
// INIT PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x009C6AC0 XB1.0 ?.
// DEST PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x009E8B60 XB1.0 ?.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x00AE6494 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> AudioManager::bUseSoftwareAudio3D("bUseSoftwareAudio3D:Audio", false);
#endif
// INIT PC1.2.1 0x009FEEC0 XB1.2.1 0x82A0AD20 PC1.2 0x009FEBE0 PC1.1 0x009D7830 PC1.0 0x009C6A00 XB1.0 ?.
// DEST PC1.2.1 0x00A26030 XB1.2.1 0x82A21888 PC1.2 0x00A25D50 PC1.1 0x009FA180 PC1.0 0x009E8B00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16188 XB1.2.1 ? PC1.2 0x00B16188 PC1.1 0x00AFFEF0 PC1.0 0x00AE6460 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fMainMenuMusicVolume("fMainMenuMusicVolume:Audio", 0.6f);
// INIT PC1.2.1 0x009FEF20 XB1.2.1 0x82A0AD60 PC1.2 0x009FEC40 PC1.1 0x009D7850 PC1.0 0x009C6A20 XB1.0 ?.
// DEST PC1.2.1 0x00A26060 XB1.2.1 0x82A21898 PC1.2 0x00A25D80 PC1.1 0x009FA190 PC1.0 0x009E8B10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16190 XB1.2.1 ? PC1.2 0x00B16190 PC1.1 0x00AFFE84 PC1.0 0x00AE63FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fDefaultMasterVolume("fDefaultMasterVolume:Audio", 1.0f);
// INIT PC1.2.1 0x009FEF80 XB1.2.1 0x82A0ADA0 PC1.2 0x009FECA0 PC1.1 0x009D7870 PC1.0 0x009C6A40 XB1.0 ?.
// DEST PC1.2.1 0x00A26090 XB1.2.1 0x82A218A8 PC1.2 0x00A25DB0 PC1.1 0x009FA1A0 PC1.0 0x009E8B20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16198 XB1.2.1 ? PC1.2 0x00B16198 PC1.1 0x00AFFE7C PC1.0 0x00AE63EC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fDefaultFootVolume("fDefaultFootVolume:Audio", 0.8f);
// INIT PC1.2.1 0x009FEFE0 XB1.2.1 0x82A0ADE0 PC1.2 0x009FED00 PC1.1 0x009D7890 PC1.0 0x009C6A60 XB1.0 ?.
// DEST PC1.2.1 0x00A260C0 XB1.2.1 0x82A218B8 PC1.2 0x00A25DE0 PC1.1 0x009FA1B0 PC1.0 0x009E8B30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161A0 XB1.2.1 ? PC1.2 0x00B161A0 PC1.1 0x00AFFF0C PC1.0 0x00AE647C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fDefaultMusicVolume("fDefaultMusicVolume:Audio", 0.3f);
// INIT PC1.2.1 0x009FF040 XB1.2.1 0x82A0AE20 PC1.2 0x009FED60 PC1.1 0x009D78B0 PC1.0 0x009C6A80 XB1.0 ?.
// DEST PC1.2.1 0x00A260F0 XB1.2.1 0x82A218C8 PC1.2 0x00A25E10 PC1.1 0x009FA1C0 PC1.0 0x009E8B40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161A8 XB1.2.1 ? PC1.2 0x00B161A8 PC1.1 0x00AFFED0 PC1.0 0x00AE6440 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fDefaultEffectsVolume("fDefaultEffectsVolume:Audio", 0.8f);
// INIT PC1.2.1 0x009FF0A0 XB1.2.1 0x82A0AE60 PC1.2 0x009FEDC0 PC1.1 0x009D78D0 PC1.0 0x009C6AA0 XB1.0 ?.
// DEST PC1.2.1 0x00A26120 XB1.2.1 0x82A218D8 PC1.2 0x00A25E40 PC1.1 0x009FA1D0 PC1.0 0x009E8B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161B0 XB1.2.1 ? PC1.2 0x00B161B0 PC1.1 0x00AFFEFC PC1.0 0x00AE646C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fDefaultVoiceVolume("fDefaultVoiceVolume:Audio", 0.8f);
// INIT PC1.2.1 0x009FF100 XB1.2.1 0x82A0AEA0 PC1.2 0x009FEE20 PC1.1 0x009D78F0 PC1.0 0x009C6AE0 XB1.0 ?.
// DEST PC1.2.1 0x00A26150 XB1.2.1 0x82A218E8 PC1.2 0x00A25E70 PC1.1 0x009FA1E0 PC1.0 0x009E8B70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161B8 XB1.2.1 ? PC1.2 0x00B161B8 PC1.1 0x00AFFEBC PC1.0 0x00AE6438 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fUnderwaterFrequencyDelta("fUnderwaterFrequencyDelta:Audio", 0.0f);
// INIT PC1.2.1 0x009FF280 XB1.2.1 0x82A0AFA0 PC1.2 0x009FEFA0 PC1.1 0x009D7970 PC1.0 0x009C6B60 XB1.0 ?.
// DEST PC1.2.1 0x00A26210 XB1.2.1 0x82A21928 PC1.2 0x00A25F30 PC1.1 0x009FA220 PC1.0 0x009E8BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B161D8 XB1.2.1 ? PC1.2 0x00B161D8 PC1.1 0x00AFFE98 PC1.0 0x00AE644C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> AudioManager::fDSoundRolloffFactor("fDSoundRolloffFactor:Audio", 4.0f);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AC3D0 XB1.2.1 0x82469D88 PC1.2 0x006ABDB0 PC1.1 0x00692BF0 PC1.0 0x006929D0 XB1.0 ?.
void AudioManager::KillAllVoices()
{
#ifdef XENON // the Xbox posts to the audio thread, which runs the KILL_ALL_OFTYPE loop
    if (AudioManager::bSoundEnabled.uValue.b)
        ComposeMessage(KILL_ALL_OFTYPE, 0, 4, 0, 0);
#else
    KillAllOfType(4);
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006AB890 XB1.2.1 ? PC1.2 0x006AB250 PC1.1 0x006947B0 PC1.0 0x00694520 XB1.0 ?.
#ifndef XENON
HRESULT AudioManager::Stop(UInt32 aiID)
{
    if (AudioManager::bSoundEnabled.uValue.b)
    {
		TESGameSound* snd = GetTESGameSoundByID(aiID);
        if (snd)
            snd->Stop();
    }
    return 0;
}
#endif

// Type location src: inferred.
struct BSStringNode
{
    char* pString;  // Name src: inferred
    BSStringNode* pNext;  // Name src: inferred
};

#ifdef VIBLIVION
#include <string>
#include <vector>
namespace SoundPrefetch
{
    void Next(const char* apDir, const std::vector<std::string>& akNames, char* apPath);
    bool CachedList(const char* apPattern, std::vector<std::string>& akNames);
    void StoreList(const char* apPattern, const std::vector<std::string>& akNames);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A9CD0 XB1.2.1 0x822673E8 PC1.2 0x006A9800 PC1.1 0x00691A70 PC1.0 0x00691830 XB1.0 ?.
bool AudioManager::PickRandomFilename(char* apPath)
{
    char acPattern[260];
    strcpy(acPattern, apPath);
    strcat(acPattern, "*.wav");
#ifdef VIBLIVION
    // With mod folders the loose and layered listing has to be built whatever bInvalidateOlderFiles says, so that a
    // listed folder's sound can be picked. Without layers the retail early return stands.
    if (!ArchiveManager::bInvalidateOlderFiles.uValue.b && !port::HasModLayers())
        return ArchiveManager::GetRandomFileNameForDirectory(acPattern, apPath, ARCHIVE_TYPE_SOUNDS);
#else
    if (!ArchiveManager::bInvalidateOlderFiles.uValue.b)
        return ArchiveManager::GetRandomFileNameForDirectory(acPattern, apPath, ARCHIVE_TYPE_SOUNDS);
#endif
#ifdef VIBLIVION
    // The list as first built this session: each build opened the loose directory on the SD (6-9 ms on Switch).
    if (FpsUnlock::bOptSndPf)
    {
        std::vector<std::string> kCached;
        if (SoundPrefetch::CachedList(acPattern, kCached))
        {
            if (kCached.empty())
                return false;
            strcpy(apPath, kCached[(UInt32)Random() % (UInt32)kCached.size()].c_str());
            SoundPrefetch::Next(acPattern, kCached, apPath);
            return true;
        }
    }
#endif
    BSStringNode* pList = (BSStringNode*)FileFinder::BuildFileList(acPattern, apPath, 8, 0);
    if (pList)
    {
        SInt32 iCount = 0;
        for (BSStringNode* p = pList; p; p = p->pNext)
            if (p->pString)
                ++iCount;
        if (iCount)
        {
#ifdef VIBLIVION
            std::vector<std::string> kNames;
#endif
            SInt32 iPick = (UInt32)Random() % iCount;
            BSStringNode* p = pList;
            while (p)
            {
                if (!iPick)
                    strcpy(apPath, p->pString);
                --iPick;
#ifdef VIBLIVION
                if (p->pString)
                    kNames.push_back(p->pString);
#endif
                delete p->pString;
                p = p->pNext;
            }
            reinterpret_cast<BSSimpleList<char*>*>(pList)->RemoveAll();
            delete pList;
#ifdef VIBLIVION
            if (FpsUnlock::bOptSndPf)
            {
                SoundPrefetch::StoreList(acPattern, kNames);
                SoundPrefetch::Next(acPattern, kNames, apPath);
            }
#endif
            return true;
        }
        delete pList;
    }
#ifdef VIBLIVION
    if (FpsUnlock::bOptSndPf)
        SoundPrefetch::StoreList(acPattern, std::vector<std::string>());
#endif
    return false;
}

#ifdef XENON
// Picks the directory's smallest sound from the archives; loose files are not searched.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82267568 PC1.2 - PC1.1 - PC1.0 - XB1.0 -.
bool AudioManager::PickSmallestFilename(char* apPath)
{
    char acPattern[260];
    strcpy(acPattern, apPath);
    strcat(acPattern, "*.wav");
    if (!ArchiveManager::bInvalidateOlderFiles.uValue.b)
        return ArchiveManager::GetSmallestFileNameForDirectory(acPattern, apPath, ARCHIVE_TYPE_SOUNDS);
    return false;
}
#endif

#ifdef VIBLIVION
#include <deque>
// Joins an audio worker that has been told to stop. It stops at its next check (one file read or decode batch), so
// this waits for it however long that takes: one still running after audio teardown would use freed state.
static void JoinAudioThread(HANDLE& ahThread, const char* apName)
{
    if (!ahThread)
        return;
    if (WaitForSingleObject(ahThread, 2000) == WAIT_TIMEOUT)
    {
        fprintf(stderr, "audio: waiting for %s thread to stop\n", apName);
        WaitForSingleObject(ahThread, INFINITE);
    }
    CloseHandle(ahThread);
    ahThread = 0;
}

// Voice MP3s: the first frames decode inline, the rest on one worker; ~TESGameSound cancels before releasing.
SettingT<INISettingCollection> iVoiceSyncFrames("iVoiceSyncFrames:Audio", 16);
namespace VoiceDecoder
{
    struct Job { IDirectSoundBuffer* pBuffer; L3Stream* pReader; L3Decoder* pDecoder; UInt32 uiFrame; };
    static std::deque<Job> kQueue;
    static CRITICAL_SECTION kLock;
    static CRITICAL_SECTION kWork;   // held while a batch touches its buffer; Cancel/Shutdown take it to wait one out
    static IDirectSoundBuffer* pCurrent;     // buffer of the running job (under kWork)
    static IDirectSoundBuffer* pCancelled;   // set by Cancel: the running job stops before its next batch
    static HANDLE hWake;
    static HANDLE hThread;   // joined at Shutdown: on Switch the loader keeps the process after the game returns
    static volatile LONG iStarted;
    static volatile bool bStopped;
    static struct Init { Init() { InitializeCriticalSection(&kLock); InitializeCriticalSection(&kWork); hWake = CreateEventA(0, FALSE, FALSE, 0); } } kInit;

    static DWORD WINAPI Run(LPVOID)
    {
        for (;;)
        {
            WaitForSingleObject(hWake, INFINITE);
            if (bStopped)
                return 0;
            for (;;)
            {
                EnterCriticalSection(&kLock);
                if (kQueue.empty())
                {
                    LeaveCriticalSection(&kLock);
                    break;
                }
                Job kJob = kQueue.front();
                kQueue.pop_front();
                EnterCriticalSection(&kWork);   // before kLock drops, so Cancel sees the job queued or current
                LeaveCriticalSection(&kLock);
                pCurrent = kJob.pBuffer;
                pCancelled = 0;
                LeaveCriticalSection(&kWork);
                const UInt32 uiFrames = kJob.pDecoder->stream->FrameCount;
                bool bDropped = false;   // buffer destroyed or DirectSound gone: never touch it again
                for (;;)
                {
                    EnterCriticalSection(&kWork);
                    if (bStopped || pCancelled == kJob.pBuffer)
                    {
                        bDropped = true;
                        LeaveCriticalSection(&kWork);
                        break;
                    }
                    if (kJob.uiFrame >= uiFrames)
                    {
                        LeaveCriticalSection(&kWork);
                        break;
                    }
                    UInt32 uiBatch = uiFrames - kJob.uiFrame < 32 ? uiFrames - kJob.uiFrame : 32;
                    char* pDest = 0;
                    DWORD uiLen = 0;
                    if (kJob.pBuffer->Lock(kJob.uiFrame * 0x900, uiBatch * 0x900, (void**)&pDest, &uiLen, 0, 0, 0) < 0)
                    {
                        LeaveCriticalSection(&kWork);
                        break;
                    }
                    void* pLock = pDest;
                    UInt32 uiFit = uiLen / 0x900 < uiBatch ? uiLen / 0x900 : uiBatch;   // never past what Lock gave
                    UInt32 i = 0;
                    for (; i < uiFit; ++i)
                    {
                        void* pChunk = kJob.pDecoder->decode();
                        if (!pChunk)
                            break;
                        memcpy(pDest, pChunk, 0x900);
                        pDest += 0x900;
                    }
                    if (uiFit < uiBatch)
                        i = 0;   // short lock: stop this job
                    kJob.pBuffer->Unlock(pLock, uiLen, 0, 0);
                    kJob.uiFrame += i;
                    LeaveCriticalSection(&kWork);
                    if (i < uiBatch)
                        break;
                }
                EnterCriticalSection(&kWork);
                if (!bDropped && !bStopped && pCancelled != kJob.pBuffer)
                    kJob.pBuffer->Release();
                pCurrent = 0;
                pCancelled = 0;
                LeaveCriticalSection(&kWork);
                delete kJob.pReader;
                delete kJob.pDecoder;
            }
        }
    }

    static void Push(const Job& akJob)
    {
        if (!InterlockedCompareExchange(&iStarted, 1, 0))
            hThread = CreateThread(0, 0, Run, 0, 0, 0);
        EnterCriticalSection(&kLock);
        kQueue.push_back(akJob);
        LeaveCriticalSection(&kLock);
        SetEvent(hWake);
    }

    // Before a voice buffer is destroyed: drops its queued jobs and stops a running one after the current batch.
    void Cancel(IDirectSoundBuffer* apBuffer)
    {
        if (!iStarted || !apBuffer)
            return;
        EnterCriticalSection(&kLock);
        for (std::deque<Job>::iterator it = kQueue.begin(); it != kQueue.end();)
        {
            if (it->pBuffer == apBuffer)
            {
                delete it->pReader;
                delete it->pDecoder;
                it = kQueue.erase(it);
            }
            else
                ++it;
        }
        LeaveCriticalSection(&kLock);
        EnterCriticalSection(&kWork);
        if (pCurrent == apBuffer)
            pCancelled = apBuffer;
        LeaveCriticalSection(&kWork);
    }

    // Before DirectSound is released: waits out a running job and drops the rest.
    static void Shutdown()
    {
        if (!iStarted)
            return;
        EnterCriticalSection(&kWork);
        bStopped = true;
        LeaveCriticalSection(&kWork);
        SetEvent(hWake);
        JoinAudioThread(hThread, "voice decode");
    }
}
#endif


#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A9E00 XB1.2.1 - PC1.2 0x006A9930 PC1.1 0x006921F0 PC1.0 0x00691FD0 XB1.0 -.
UInt16 AudioManager::FillBufferFromMp3File(void* apBuffer, char* apPath, UInt32 auiFlags)
{
    char acPath[260];
    strcpy(acPath, apPath);
    bool bWavExists = NiFile::Access(acPath, NiFile::READ_ONLY);
    char* pExt = strstr(acPath, ".wav");
    if (pExt)
    {
        pExt[1] = 'm';
        pExt[2] = 'p';
        pExt[3] = '3';
    }
    if (!NiFile::Access(acPath, NiFile::READ_ONLY))
    {
        if (!bWavExists)
            Warning("MP3 file '%s' not found", acPath);
        return 0;
    }
    L3Stream* pReader = new L3Stream(acPath);
    if (!pReader->m_bReady || !pReader->FrameCount)
    {
        Warning("MP3 file '%s' is not compatible with current decoder.", apPath);
        delete pReader;
        return 0;
    }
    L3Decoder* pDecoder = new L3Decoder(pReader);
    // Mono 16-bit PCM at the stream's sample rate, one 0x900 byte block per MP3 frame.
    DSBUFFERDESC desc = {};
    desc.dwSize = sizeof(DSBUFFERDESC);
    WAVEFORMATEX wfx;
    wfx.cbSize = 0;
    UInt32 uiRate = pReader->m_FrameHeader->samplefrequency;
    wfx.wFormatTag = 1;
    wfx.nChannels = 1;
    wfx.nSamplesPerSec = uiRate;
    wfx.nAvgBytesPerSec = uiRate * 2;
    wfx.nBlockAlign = 2;
    wfx.wBitsPerSample = 16;
    desc.dwFlags = ((auiFlags & 2) ? 0x20010 : 0) | 0xA0;
    desc.dwBufferBytes = pDecoder->stream->FrameCount * 0x900;
    desc.lpwfxFormat = &wfx;
    desc.guid3DAlgorithm = DS3DALG_DEFAULT;
    UInt16 usDuration = (UInt16)((desc.dwBufferBytes / 2) / (uiRate / 1000));
    IDirectSoundBuffer** ppBuffer = (IDirectSoundBuffer**)apBuffer;
    if (pDirectSound)
    {
        if (pDirectSound->CreateSoundBuffer(&desc, ppBuffer, 0) < 0)
            Warning("CreateSoundBuffer failed while playing voice %s", apPath);
        else
        {
            IDirectSoundBuffer* pDSBuffer = *ppBuffer;
            char* pDest = 0;
            DWORD uiLen1 = 0;
            if (pDSBuffer->Lock(0, 0, (void**)&pDest, &uiLen1, 0, 0, DSBLOCK_ENTIREBUFFER) >= 0)
            {
                void* pLock1 = pDest;
#ifdef VIBLIVION
                UInt32 uiSync = iVoiceSyncFrames.uValue.i > 0 ? (UInt32)iVoiceSyncFrames.uValue.i : 0xFFFFFFFF;
                UInt32 uiDone = 0;
                while (uiDone < uiSync)
                {
                    void* pChunk = pDecoder->decode();
                    if (!pChunk)
                        break;
                    memcpy(pDest, pChunk, 0x900);
                    pDest += 0x900;
                    ++uiDone;
                }
                pDSBuffer->Unlock(pLock1, uiLen1, 0, 0);
                if (uiDone == uiSync && uiDone < pDecoder->stream->FrameCount)
                {
                    pDSBuffer->AddRef();
                    VoiceDecoder::Job kJob = { pDSBuffer, pReader, pDecoder, uiDone };
                    VoiceDecoder::Push(kJob);
                    return usDuration;
                }
#else
                while (void* pChunk = pDecoder->decode())
                {
                    memcpy(pDest, pChunk, 0x900);
                    pDest += 0x900;
                }
                pDSBuffer->Unlock(pLock1, uiLen1, 0, 0);
#endif
                delete pReader;
                delete pDecoder;
                return usDuration;
            }
        }
    }
    delete pReader;
    delete pDecoder;
    return 0;
}
#endif

// Type location src: inferred.
struct VoiceMMCKInfo
{
    UInt32 ckid;  // Name src: inferred
    UInt32 cksize;  // Name src: inferred
    UInt32 fccType;  // Name src: inferred
    UInt32 dwDataOffset;  // Name src: inferred
    UInt32 dwFlags;  // Name src: inferred
};

#if !defined(XENON) && defined(_WIN32) // Win32 multimedia I/O (mmio); not in the XDK or off Windows
// Reads wave files through the archive file system for mmioOpen.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006AAAA0 XB1.2.1 - PC1.2 0x006AA460 PC1.1 0x00691B90 PC1.0 0x00691950 XB1.0 -.
LRESULT CALLBACK MMIOReadBSFileProc(LPSTR lpmmioinfo, UINT uMsg, LPARAM lParam1, LPARAM lParam2)
{
    MMIOINFO* pInfo = (MMIOINFO*)lpmmioinfo;
    switch (uMsg)
    {
    case MMIOM_OPEN:
    {
        BSFile* pFile = FileFinder::GetBSFile((const char*)lParam1, NiFile::READ_ONLY, 0x2800, 8);
        if (pFile)
        {
            if (pFile->m_bGood)
            {
#ifdef VIBLIVION
                memcpy(pInfo->adwInfo, &pFile, sizeof(pFile));
#else
                pInfo->adwInfo[0] = (DWORD)(uintptr_t)pFile;
#endif
                pInfo->lDiskOffset = 0;
                return 0;
            }
            delete pFile;
        }
        return MMIOERR_FILENOTFOUND;
    }
    case MMIOM_CLOSE:
    {
#ifdef VIBLIVION  // the pointer spans adwInfo[0..1]
        BSFile* pFile; memcpy(&pFile, pInfo->adwInfo, sizeof(pFile));
#else
        BSFile* pFile = (BSFile*)(uintptr_t)pInfo->adwInfo[0];
#endif
        if (!pFile)
            return MMIOERR_CANNOTCLOSE;
        delete pFile;
        return 0;
    }
    case MMIOM_READ:
    {
#ifdef VIBLIVION  // the pointer spans adwInfo[0..1]
        BSFile* pFile; memcpy(&pFile, pInfo->adwInfo, sizeof(pFile));
#else
        BSFile* pFile = (BSFile*)(uintptr_t)pInfo->adwInfo[0];
#endif
        if (!pFile)
            return MMIOERR_CANNOTREAD;
        LRESULT iRead = pFile->ReadBytes((void*)lParam1, lParam2);
        pInfo->lDiskOffset += iRead;
        return iRead;
    }
    case MMIOM_SEEK:
    {
        SInt32 iOrigin = NiFile::ms_iSeekCur;
        if (lParam2 == SEEK_SET)
            iOrigin = NiFile::ms_iSeekSet;
        else if (lParam2 == SEEK_END)
            iOrigin = NiFile::ms_iSeekEnd;
#ifdef VIBLIVION  // the pointer spans adwInfo[0..1]
        BSFile* pFile; memcpy(&pFile, pInfo->adwInfo, sizeof(pFile));
#else
        BSFile* pFile = (BSFile*)(uintptr_t)pInfo->adwInfo[0];
#endif
        if (!pFile)
            return MMIOERR_CANNOTSEEK;
        pFile->Seek(lParam1, iOrigin);
        UInt32 uiPos = pFile->iAuxTrueFilePos;
        if (uiPos == 0xFFFFFFFF)
            uiPos = pFile->QTrueFilePos();
        pInfo->lDiskOffset = uiPos;
        return 0;
    }
    }
    Warning("Unhandled message %i in MMIOReadBSFileProc.", uMsg);
    return 0x10C;
}
#endif

#ifdef VIBLIVION
#include <list>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
// Decoded WAV cache, LRU capped by iSoundCacheKB (0 disables): each play used to stat, parse and byte-copy the file.
SettingT<INISettingCollection> iSoundCacheKB("iSoundCacheKB:Audio", 32768);
namespace SoundCache
{
    struct Entry { PCMWAVEFORMAT kFormat; std::string kData; };
    typedef std::list<std::pair<std::string, Entry> > List;
    static List kLru;
    static std::unordered_map<std::string, List::iterator> kIndex;
    static std::unordered_set<std::string> kMissing;
    static std::unordered_set<std::string> kLoading;   // being read by some thread: others wait, not read it twice
    static size_t uiBytes;
    static thread_local bool bPrefetch;
    static CRITICAL_SECTION kLock;
    static struct Init { Init() { InitializeCriticalSection(&kLock); } } kInit;

    static std::string Key(const char* apName)
    {
        std::string k(apName);
        for (size_t i = 0; i < k.size(); ++i)
            k[i] = (char)tolower((unsigned char)k[i]);
        return k;
    }

#ifdef VIBLIVION_SDL
    // RIFF/WAVE through the archive file system (the mmio IO proc's job): 'fmt ' then 'data', chunks word aligned.
    static bool ReadWav(BSFile* apFile, Entry& akOut)
    {
        UInt32 auiHeader[3];
        if (apFile->ReadBytes(auiHeader, 12) != 12 || auiHeader[0] != 0x46464952 || auiHeader[2] != 0x45564157)
            return false;
        bool bFormat = false;
        for (;;)
        {
            UInt32 auiChunk[2];
            if (apFile->ReadBytes(auiChunk, 8) != 8)
                return false;
            UInt32 uiSize = auiChunk[1];
            if (auiChunk[0] == 0x20746D66)
            {
                if (uiSize < sizeof(PCMWAVEFORMAT) || apFile->ReadBytes(&akOut.kFormat, sizeof(PCMWAVEFORMAT)) != sizeof(PCMWAVEFORMAT)
                    || akOut.kFormat.wf.wFormatTag != WAVE_FORMAT_PCM)
                    return false;
                uiSize -= sizeof(PCMWAVEFORMAT);
                bFormat = true;
            }
            else if (auiChunk[0] == 0x61746164 && bFormat)
            {
                akOut.kData.resize(uiSize);
                return !uiSize || apFile->ReadBytes(&akOut.kData[0], uiSize) == uiSize;
            }
            if (uiSize + (uiSize & 1))
                apFile->Seek(uiSize + (uiSize & 1), NiFile::ms_iSeekCur);
        }
    }
#endif

    // Parses apFileName (or data\sound\apFileName) into akOut; false if missing or not PCM.
    static bool Load(const char* apFileName, Entry& akOut)
    {
#ifdef VIBLIVION_SDL
        char acPath[0x100];
        if (FileFinder::pFinder && FileFinder::pFinder->Exist(apFileName, 0, 0, (UInt32)-1))
            strncpy(acPath, apFileName, sizeof(acPath) - 1);
        else
        {
            strcpy(acPath, "data\\sound\\");
            strncat(acPath, apFileName, sizeof(acPath) - 12);
            if (!FileFinder::pFinder || !FileFinder::pFinder->Exist(acPath, 0, 0, (UInt32)-1))
                return false;
        }
        acPath[sizeof(acPath) - 1] = 0;
        BSFile* pFile = FileFinder::GetBSFile(acPath, NiFile::READ_ONLY, 0x2800, 8);
        if (!pFile)
            return false;
        bool bOk = *pFile && ReadWav(pFile, akOut);   // operator bool: the file opened
        delete pFile;
        return bOk;
#else
        MMIOINFO kInfo;
        memset(&kInfo, 0, sizeof(kInfo));
        kInfo.fccIOProc = mmioFOURCC('W', 'A', 'V', 0);
        kInfo.pIOProc = (LPMMIOPROC)MMIOReadBSFileProc;
        char acPath[0x100];
        if (FileFinder::pFinder && FileFinder::pFinder->Exist(apFileName, 0, 0, (UInt32)-1))
            strncpy(acPath, apFileName, sizeof(acPath) - 1);
        else
        {
            strcpy(acPath, "data\\sound\\");
            strncat(acPath, apFileName, sizeof(acPath) - 12);
            if (!FileFinder::pFinder || !FileFinder::pFinder->Exist(acPath, 0, 0, (UInt32)-1))
                return false;
        }
        acPath[sizeof(acPath) - 1] = 0;
        HMMIO hFile = mmioOpenA(acPath, &kInfo, MMIO_ALLOCBUF);
        if (!hFile)
            return false;
        MMCKINFO kRiff, kChunk;
        bool bOk = mmioDescend(hFile, &kRiff, 0, 0) != MMIOERR_CHUNKNOTFOUND;
        kChunk.ckid = 0x20746D66;
        bOk = bOk && mmioDescend(hFile, &kChunk, &kRiff, MMIO_FINDCHUNK) != MMIOERR_CHUNKNOTFOUND
            && kChunk.cksize >= sizeof(PCMWAVEFORMAT);
        bOk = bOk && mmioRead(hFile, (HPSTR)&akOut.kFormat, sizeof(PCMWAVEFORMAT)) == sizeof(PCMWAVEFORMAT)
            && akOut.kFormat.wf.wFormatTag == WAVE_FORMAT_PCM;
        if (bOk)
        {
            mmioAscend(hFile, &kChunk, 0);
            kChunk.ckid = 0x61746164;
            mmioDescend(hFile, &kChunk, &kRiff, MMIO_FINDCHUNK);
            akOut.kData.resize(kChunk.cksize);
            bOk = !kChunk.cksize || mmioRead(hFile, &akOut.kData[0], (LONG)kChunk.cksize) == (LONG)kChunk.cksize;
        }
        mmioClose(hFile, 0);
        return bOk;
#endif
    }

    // Copy of the cached entry for apFileName, loading it on a miss; false if the file is missing or invalid.
    static bool Get(const char* apFileName, Entry& akOut)
    {
        std::string k = Key(apFileName);
        size_t uiCap = (size_t)iSoundCacheKB.uValue.i * 1024;
        EnterCriticalSection(&kLock);
        while (kLoading.count(k))
        {
            LeaveCriticalSection(&kLock);
            Sleep(1);
            EnterCriticalSection(&kLock);
        }
        if (kMissing.count(k))
        {
            LeaveCriticalSection(&kLock);
            return false;
        }
        std::unordered_map<std::string, List::iterator>::iterator it = kIndex.find(k);
        if (it != kIndex.end())
        {
            kLru.splice(kLru.begin(), kLru, it->second);
            akOut = it->second->second;
            LeaveCriticalSection(&kLock);
            return true;
        }
        kLoading.insert(k);
        unsigned uiCacheKB = (unsigned)(uiBytes >> 10), uiEntries = (unsigned)kIndex.size();
        LeaveCriticalSection(&kLock);
        LARGE_INTEGER kT0, kT1, kFreq;
        QueryPerformanceCounter(&kT0);
        bool bLoaded = Load(apFileName, akOut);
        if (FpsUnlock::QShowStats())
        {
            QueryPerformanceCounter(&kT1);
            QueryPerformanceFrequency(&kFreq);
            fprintf(stderr, "sound miss%s: %s %u bytes %.2f ms (cache %u KB, %u entries)\n", bPrefetch ? " bg" : "", k.c_str(), (unsigned)akOut.kData.size(),
                    (double)(kT1.QuadPart - kT0.QuadPart) * 1000.0 / (double)kFreq.QuadPart, uiCacheKB, uiEntries);
        }
        if (!bLoaded)
        {
            EnterCriticalSection(&kLock);
            kLoading.erase(k);
            if (kMissing.size() < 4096)
                kMissing.insert(k);
            LeaveCriticalSection(&kLock);
            return false;
        }
        EnterCriticalSection(&kLock);
        kLoading.erase(k);
        if (akOut.kData.size() > uiCap / 4)
        {
            LeaveCriticalSection(&kLock);
            return true;   // too big to keep
        }
        if (!kIndex.count(k))
        {
            kLru.push_front(std::make_pair(k, akOut));
            kIndex[k] = kLru.begin();
            uiBytes += akOut.kData.size();
            while (uiBytes > uiCap && !kLru.empty())
            {
                uiBytes -= kLru.back().second.kData.size();
                kIndex.erase(kLru.back().first);
                kLru.pop_back();
            }
        }
        LeaveCriticalSection(&kLock);
        return true;
    }
}

// Random sounds from a directory (ambient birds, wind gusts): each play takes the pick loaded ahead on the
// previous one, so the SD read (3-18 ms) is off the main thread. Retail's own pick, and its Random() call,
// becomes the next one; every play is still a uniform pick from the directory.
namespace SoundPrefetch
{
    static std::unordered_map<std::string, std::string> kNext;   // directory -> pick already queued for load
    static std::deque<std::string> kQueue;
    static CRITICAL_SECTION kLock;
    static HANDLE hWake;
    static HANDLE hThread;   // joined at Shutdown: on Switch the loader keeps the process after the game returns
    static volatile LONG iStarted;
    static volatile LONG iStopped;   // set by Shutdown on main, read by the worker
    static UInt32 uiSeed = 0x9E3779B9;
    static struct Init { Init() { InitializeCriticalSection(&kLock); hWake = CreateEventA(0, FALSE, FALSE, 0); } } kInit;

    static DWORD WINAPI Run(LPVOID)
    {
        SoundCache::bPrefetch = true;
        for (;;)
        {
            WaitForSingleObject(hWake, INFINITE);
            for (;;)
            {
                if (InterlockedCompareExchange(&iStopped, 0, 0))
                    return 0;
                EnterCriticalSection(&kLock);
                if (kQueue.empty())
                {
                    LeaveCriticalSection(&kLock);
                    break;
                }
                std::string kName = kQueue.front();
                kQueue.pop_front();
                LeaveCriticalSection(&kLock);
                SoundCache::Entry kWav;
                SoundCache::Get(kName.c_str(), kWav);
            }
        }
    }

    void Next(const char* apDir, const std::vector<std::string>& akNames, char* apPath)
    {
        if (akNames.empty() || iSoundCacheKB.uValue.i <= 0 || InterlockedCompareExchange(&iStopped, 0, 0))
            return;
        std::string kKey = SoundCache::Key(apDir);
        std::string kLoad;
        EnterCriticalSection(&kLock);
        std::unordered_map<std::string, std::string>::iterator it = kNext.find(kKey);
        if (it != kNext.end() && std::find(akNames.begin(), akNames.end(), it->second) != akNames.end())
        {
            kLoad = apPath;
            strcpy(apPath, it->second.c_str());
            it->second = kLoad;
        }
        else
        {
            uiSeed = uiSeed * 1664525 + 1013904223;
            kLoad = akNames[(uiSeed >> 8) % akNames.size()];
            if (kNext.size() < 4096)
                kNext[kKey] = kLoad;
        }
        // a one-file directory: the play loads it; a full queue: the next play reads from the SD
        bool bQueue = _stricmp(kLoad.c_str(), apPath) != 0 && kQueue.size() < 64;
        if (bQueue)
            kQueue.push_back(kLoad);
        LeaveCriticalSection(&kLock);
        if (!bQueue)
            return;
        if (!InterlockedCompareExchange(&iStarted, 1, 0))
            hThread = CreateThread(0, 0, Run, 0, 0, 0);
        SetEvent(hWake);
    }

    static std::unordered_map<std::string, std::vector<std::string> > kLists;   // pattern -> BuildFileList names (kLock)

    bool CachedList(const char* apPattern, std::vector<std::string>& akNames)
    {
        std::string kKey = SoundCache::Key(apPattern);
        EnterCriticalSection(&kLock);
        std::unordered_map<std::string, std::vector<std::string> >::iterator it = kLists.find(kKey);
        bool bFound = it != kLists.end();
        if (bFound)
            akNames = it->second;
        LeaveCriticalSection(&kLock);
        return bFound;
    }

    void StoreList(const char* apPattern, const std::vector<std::string>& akNames)
    {
        std::string kKey = SoundCache::Key(apPattern);
        EnterCriticalSection(&kLock);
        if (kLists.size() < 4096)
            kLists[kKey] = akNames;
        LeaveCriticalSection(&kLock);
    }

    static void Shutdown()
    {
        InterlockedExchange(&iStopped, 1);
        if (!iStarted)
            return;
        SetEvent(hWake);
        JoinAudioThread(hThread, "sound prefetch");
    }
}
#endif

typedef void* (__stdcall *MmioOpenFn)(char*, void*, UInt32);
typedef UInt32 (__stdcall *MmioDescendFn)(void*, VoiceMMCKInfo*, VoiceMMCKInfo*, UInt32);
typedef long (__stdcall *MmioReadFn)(void*, void*, long);
typedef UInt32 (__stdcall *MmioAscendFn)(void*, VoiceMMCKInfo*, UInt32);
typedef UInt32 (__stdcall *MmioCloseFn)(void*, UInt32);
typedef UInt32 (__stdcall *MmioGetInfoFn)(void*, void*, UInt32);
typedef UInt32 (__stdcall *MmioAdvanceFn)(void*, void*, UInt32);

#ifndef XENON // Win32 multimedia I/O (mmio); not in the XDK
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AABD0 XB1.2.1 - PC1.2 0x006AA590 PC1.1 0x00691CC0 PC1.0 0x00691A80 XB1.0 -.
UInt16 AudioManager::FillBufferFromWavFile(void** appBuffer, char* apFileName, UInt32 aiSoundType, void* apDescOut)
{
#ifdef VIBLIVION
#ifdef VIBLIVION_SDL
    if (pDirectSound)   // no mmio: every WAV goes through the parser; iSoundCacheKB=0 only stops keeping them
#else
    if (pDirectSound && iSoundCacheKB.uValue.i > 0)
#endif
    {
        SoundCache::Entry kWav;
        if (!SoundCache::Get(apFileName, kWav))
            return 0;
        UInt32 uiBytes = (UInt32)kWav.kData.size();
        DSBUFFERDESC kDesc;
        memset(&kDesc, 0, sizeof(kDesc));
        kDesc.dwSize = sizeof(DSBUFFERDESC);
        UInt32 uiFlags = 0;
        if (aiSoundType & 1)
            uiFlags = 0x40;
        else if ((aiSoundType & 4) && (aiSoundType & 2))
            uiFlags = 0x30010;
        else if ((aiSoundType & 0x10A) || (aiSoundType & 2))
            uiFlags = 0x20010;
        uiFlags |= 0xA0;
        if (iAudioFlags & 4)
            uiFlags |= 0x40000;
        kDesc.dwFlags = uiFlags;
        kDesc.dwBufferBytes = uiBytes;
        kDesc.guid3DAlgorithm = DS3DALG_DEFAULT;
        WAVEFORMATEX kWfx;
        memcpy(&kWfx, &kWav.kFormat, sizeof(PCMWAVEFORMAT));
        kWfx.cbSize = 0;
        kDesc.lpwfxFormat = &kWfx;
        UInt16 usDuration = (UInt16)((uiBytes / (kWfx.wBitsPerSample >> 3)) / (kWfx.nSamplesPerSec / 1000));
        if (pDirectSound->CreateSoundBuffer(&kDesc, (IDirectSoundBuffer**)appBuffer, 0) < 0)
        {
            if ((aiSoundType & 2) && kWfx.nChannels > 1)
                Warning("Attempting to play %i channel sound \"%s\" in 3D (must be mono)", kWfx.nChannels, apFileName);
            return 0;
        }
        IDirectSoundBuffer* pBuffer = *(IDirectSoundBuffer**)appBuffer;
        void* pLock1 = 0;
        DWORD uiLen1 = 0;
        if (pBuffer->Lock(0, uiBytes, &pLock1, &uiLen1, 0, 0, 0) < 0)
            return 0;
        memcpy(pLock1, kWav.kData.data(), uiLen1 < uiBytes ? uiLen1 : uiBytes);
        pBuffer->Unlock(pLock1, uiLen1, 0, 0);
        DSBUFFERDESC* pDescOut = (DSBUFFERDESC*)apDescOut;
        if (pDescOut)
        {
            *pDescOut = kDesc;
            pDescOut->lpwfxFormat = (WAVEFORMATEX*)operator new(sizeof(WAVEFORMATEX));
            *pDescOut->lpwfxFormat = kWfx;
        }
        return usDuration;
    }
#endif
#ifdef _WIN32   // mmio
    if (pDirectSound)
    {
        MMIOINFO kInfo;
        memset(&kInfo, 0, sizeof(kInfo));
        kInfo.fccIOProc = mmioFOURCC('W', 'A', 'V', 0);
        kInfo.pIOProc = (LPMMIOPROC)MMIOReadBSFileProc;
        HMMIO hFile;
        if (FileFinder::pFinder && FileFinder::pFinder->Exist(apFileName, 0, 0, (UInt32)-1))
            hFile = mmioOpenA(apFileName, &kInfo, MMIO_ALLOCBUF);
        else
        {
            char buffer[0x100];
            strcpy(buffer, "data\\sound\\");
            strcat(buffer, apFileName);
            if (!FileFinder::pFinder || !FileFinder::pFinder->Exist(buffer, 0, 0, (UInt32)-1))
                return 0;
            hFile = mmioOpenA(buffer, &kInfo, MMIO_ALLOCBUF);
        }
        if (!hFile)
            return 0;
        MMCKINFO kRiff;
        MMCKINFO kChunk;
        PCMWAVEFORMAT kFormat;
        if (mmioDescend(hFile, &kRiff, 0, 0) == MMIOERR_CHUNKNOTFOUND)
        {
            mmioClose(hFile, 0);
            return 0;
        }
        kChunk.ckid = 0x20746D66;
        if (mmioDescend(hFile, &kChunk, &kRiff, MMIO_FINDCHUNK) == MMIOERR_CHUNKNOTFOUND
            || kChunk.cksize < sizeof(PCMWAVEFORMAT))
        {
            mmioClose(hFile, 0);
            return 0;
        }
        mmioRead(hFile, (HPSTR)&kFormat, sizeof(PCMWAVEFORMAT));
        if (kFormat.wf.wFormatTag != WAVE_FORMAT_PCM)
        {
            mmioClose(hFile, 0);
            return 0;
        }
        mmioAscend(hFile, &kChunk, 0);
        kChunk.ckid = 0x61746164;
        mmioDescend(hFile, &kChunk, &kRiff, MMIO_FINDCHUNK);
        UInt32 uiBytes = kChunk.cksize;
        DSBUFFERDESC kDesc;
        memset(&kDesc, 0, sizeof(kDesc));
        kDesc.dwSize = sizeof(DSBUFFERDESC);
        UInt32 uiFlags = 0;
        if (aiSoundType & 1)
            uiFlags = 0x40;
        else if ((aiSoundType & 4) && (aiSoundType & 2))
            uiFlags = 0x30010;
        else if ((aiSoundType & 0x10A) || (aiSoundType & 2))
            uiFlags = 0x20010;
        uiFlags |= 0xA0;
        kDesc.dwFlags = uiFlags;
        if (iAudioFlags & 4)
        {
            uiFlags |= 0x40000;
            kDesc.dwFlags = uiFlags;
        }
        kDesc.dwBufferBytes = uiBytes;
        kDesc.guid3DAlgorithm = DS3DALG_DEFAULT;
        kDesc.lpwfxFormat = (WAVEFORMATEX*)operator new(sizeof(WAVEFORMATEX));
        memcpy(kDesc.lpwfxFormat, &kFormat, sizeof(PCMWAVEFORMAT));
        kDesc.lpwfxFormat->cbSize = 0;
        UInt16 usDuration = (UInt16)((kDesc.dwBufferBytes / (kDesc.lpwfxFormat->wBitsPerSample >> 3))
            / (kDesc.lpwfxFormat->nSamplesPerSec / 1000));
        HRESULT result = pDirectSound->CreateSoundBuffer(&kDesc, (IDirectSoundBuffer**)appBuffer, 0);
        IDirectSoundBuffer* pBuffer = *(IDirectSoundBuffer**)appBuffer;
        if (result < 0)
        {
            if ((aiSoundType & 2) && kFormat.wf.nChannels > 1)
                Warning("Attempting to play %i channel sound \"%s\" in 3D (must be mono)", kFormat.wf.nChannels, apFileName);
            delete kDesc.lpwfxFormat;
            mmioClose(hFile, 0);
            return 0;
        }
        void* pLock1 = 0;
        DWORD uiLen1 = 0;
        if (pBuffer->Lock(0, uiBytes, &pLock1, &uiLen1, 0, 0, 0) < 0)
        {
            mmioClose(hFile, 0);
            return 0;
        }
        UInt8* pDest = (UInt8*)pLock1;
        MMIOINFO kReadInfo;
        mmioGetInfo(hFile, &kReadInfo, 0);
        for (UInt32 i = 0; i < kChunk.cksize; i++)
        {
            if (kReadInfo.pchNext == kReadInfo.pchEndRead && mmioAdvance(hFile, &kReadInfo, MMIO_READ))
            {
                delete kDesc.lpwfxFormat;
                pBuffer->Unlock(pLock1, uiLen1, 0, 0);
                mmioClose(hFile, 0);
                return 0;
            }
            pDest[i] = *kReadInfo.pchNext;
            kReadInfo.pchNext++;
        }
        pBuffer->Unlock(pLock1, uiLen1, 0, 0);
        mmioClose(hFile, 0);
        DSBUFFERDESC* pDescOut = (DSBUFFERDESC*)apDescOut;
        if (pDescOut)
        {
            *pDescOut = kDesc;
            pDescOut->lpwfxFormat = (WAVEFORMATEX*)operator new(sizeof(WAVEFORMATEX));
            pDescOut->lpwfxFormat->cbSize = kDesc.lpwfxFormat->cbSize;
            pDescOut->lpwfxFormat->nAvgBytesPerSec = kDesc.lpwfxFormat->nAvgBytesPerSec;
            pDescOut->lpwfxFormat->nBlockAlign = kDesc.lpwfxFormat->nBlockAlign;
            pDescOut->lpwfxFormat->nChannels = kDesc.lpwfxFormat->nChannels;
            pDescOut->lpwfxFormat->nSamplesPerSec = kDesc.lpwfxFormat->nSamplesPerSec;
            pDescOut->lpwfxFormat->wBitsPerSample = kDesc.lpwfxFormat->wBitsPerSample;
            pDescOut->lpwfxFormat->wFormatTag = kDesc.lpwfxFormat->wFormatTag;
        }
        delete kDesc.lpwfxFormat;
        return usDuration;
    }
#endif
    return 0;
}
#endif

// Stops the moving pSoundList attached to the 3D of a reference: at once below 0.1 seconds, else fading out over the time.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AC420 XB1.2.1 0x82468ED0 PC1.2 0x006ABE00 PC1.1 0x00694FC0 PC1.0 0x00694D00 XB1.0 ?.
void AudioManager::StopMovingSounds(TESObjectREFR* apRef, float afFadeSeconds)
{
#ifdef XENON // the Xbox posts the stop to the audio thread
    if (AudioManager::bSoundEnabled.uValue.b && apRef && apRef->Get3D())
        ComposeMessage(STOP_MOVING_SOUNDS, 0, (SInt32)(afFadeSeconds * 100.0f), 0, apRef->Get3D());
#else
    TESGameSound* psnd = 0;
    AudioMovingObjPtr pobj = 0;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    NiAVObject* prefObj = apRef->m_spData3D;
#else
    NiPointer<NiAVObject> prefObj = apRef->m_spData3D;
#endif
    if (!prefObj || !AudioManager::bSoundEnabled)
        return;
    void* mapIt = pMovingRefrList->GetFirstPos();
    while (mapIt)
    {
        SInt32 ikey;
        pMovingRefrList->GetNext(mapIt, ikey, pobj);
        if (pobj != prefObj)
            continue;
        pSoundList->GetAt(ikey, psnd);
        if (!psnd)
            continue;
        UInt32 uiType = psnd->GetSoundType();
        psnd->SetSoundType(uiType | 0x100);
        pMovingRefrList->RemoveAt(ikey);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        if (pobj)
            NiObjectGarbage::Add(pobj);
#endif
        if (afFadeSeconds < 0.1)
            psnd->Stop();
        else
            FadeOver(ikey, true, (UInt32)(afFadeSeconds * 1000.0f));
        mapIt = pMovingRefrList->GetFirstPos();
    }
#endif
}

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AC610 XB1.2.1 - PC1.2 0x006ABFF0 PC1.1 0x00692C20 PC1.0 0x00692A10 XB1.0 -.
HRESULT AudioManager::CreateTESGameSound(TESGameSound** apSnd, char* apFileName, UInt32 aiSoundType, UInt32 aiID)
{
    char* ch = apFileName;
    if (!AudioManager::bSoundEnabled)
    {
        *apSnd = 0;
        return 1;
    }
    UInt32 uiSoundID = aiID;
    if (!uiSoundID)
        uiSoundID = iNextID++;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.1 change: 3D sounds no longer take the 0x80 type bit from the manager's audio flags.
    if ((iAudioFlags & 0x80) && (aiSoundType & 2))
        aiSoundType |= 0x80;
#endif
    if (!*apSnd)
        *apSnd = new TESGameSound(ch, uiSoundID, aiSoundType);
    IDirectSoundBuffer* pBuffer = 0;
    char dataPath[0x104];
    if (_strnicmp(ch, "data", 3) && _strnicmp(ch, ".\\data", 5))
    {
        strcpy(dataPath, "data\\sound\\");
        strcat(dataPath, ch);
    }
    else
    {
        strcpy(dataPath, ch);
    }
    for (char* pc = dataPath; *pc; pc++)
        *pc = (char)tolower(*pc);
    UInt16 uiDuration;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: the sound buffer description is zero-initialised.
    DSBUFFERDESC desc = {};
#else
    DSBUFFERDESC desc;
#endif
    desc.lpwfxFormat = 0;
    if (strstr(dataPath, "voice"))
    {
        uiDuration = FillBufferFromMp3File(&pBuffer, dataPath, aiSoundType);
#ifdef VIBLIVION
        if (uiDuration)
            FpsUnlock::CountAudio(FpsUnlock::AUDIO_VOICE);
#endif
        (*apSnd)->iDurationInMS = (UInt16)uiDuration;
        if (!(*apSnd)->iDurationInMS)
        {
            uiDuration = FillBufferFromWavFile((void**)&pBuffer, dataPath, aiSoundType, &desc);
            (*apSnd)->iDurationInMS = (UInt16)uiDuration;
            if (!(*apSnd)->iDurationInMS)
            {
                uiDuration = FillBufferFromWavFile((void**)&pBuffer, (char*)ch, aiSoundType, &desc);
                (*apSnd)->iDurationInMS = (UInt16)uiDuration;
                if (!(*apSnd)->iDurationInMS)
                {
#ifdef VIBLIVION
                    FpsUnlock::CountAudio(FpsUnlock::AUDIO_LOAD_FAILED);
#endif
                    delete *apSnd;
                    *apSnd = 0;
                    return 0x80004005;
                }
            }
        }
    }
    else
    {
        if (*apSnd)
        {
            if (dataPath[strlen(dataPath) - 1] == '\\')
                PickRandomFilename(dataPath);
            uiDuration = FillBufferFromWavFile((void**)&pBuffer, dataPath, aiSoundType, &desc);
            (*apSnd)->iDurationInMS = (UInt16)uiDuration;
            if (!(*apSnd)->iDurationInMS)
            {
                uiDuration = FillBufferFromWavFile((void**)&pBuffer, (char*)ch, aiSoundType, &desc);
                (*apSnd)->iDurationInMS = (UInt16)uiDuration;
                if (!(*apSnd)->iDurationInMS)
                {
#ifdef VIBLIVION
                    FpsUnlock::CountAudio(FpsUnlock::AUDIO_LOAD_FAILED);
#endif
                    delete *apSnd;
                    *apSnd = 0;
                    return 0x80004005;
                }
            }
        }
        (*apSnd)->dwBufferSize = desc.dwBufferBytes;
    }
    if (AudioManager::bUseSoundDebugInfo.uValue.b && !(*apSnd)->GetFileName())
    {
        char* point = strstr(dataPath, "\\");
        while (strstr(point + 1, "\\"))
            point = strstr(point + 1, "\\");
        (*apSnd)->SetName(point);
    }
#ifdef VIBLIVION
    FpsUnlock::CountAudio(pBuffer ? FpsUnlock::AUDIO_CREATED : FpsUnlock::AUDIO_LOAD_FAILED);
#endif
    if (*apSnd && pBuffer)
        (*apSnd)->QueryBufferInterfaces(pBuffer);
    (*apSnd)->SetVolumeF((*apSnd)->frealVolume);
    delete desc.lpwfxFormat;
    return 0;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82469B40 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT AudioManager::CreateTESGameSound(TESGameSound** apSnd, char* apFileName, UInt32 aiSoundType, UInt32 aiID)
{
    if (!AudioManager::bSoundEnabled.uValue.b)
        return 0;
    if (TESGameSound::iGlobalSoundCount >= iGlobalSoundCountMax.uValue.u)
    {
        ComposeMessage(ERROR_TOO_MANY_SOUNDS, 0, 0, 0, 0);
        return E_FAIL;
    }
    if (!aiID)
        aiID = iNextID++;
    if (!*apSnd)
        *apSnd = new TESGameSound(apFileName, aiID, aiSoundType);
    if (!(aiSoundType & 0x800))
        (*apSnd)->SetVolumeF((*apSnd)->frealVolume);
    return 0;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AC330 XB1.2.1 0x82469C38 PC1.2 0x006ABD10 PC1.1 0x00692B10 PC1.0 0x006928F0 XB1.0 ?.
void AudioManager::KillAllOfType(UInt32 aiTargetType)
{
#ifdef XENON // the audio thread kills its sounds; all-type kills also drop the status records
    if (!AudioManager::bSoundEnabled.uValue.b)
        return;
    ComposeMessage(KILL_ALL_OFTYPE, 0, aiTargetType, 0, 0);
    if (aiTargetType != (UInt32)-1 || kSoundStatusMap.IsEmpty())
        return;
    pMessageCritSection->Enter(0);
    void* it = kSoundStatusMap.GetFirstPos();
    while (it)
    {
        UInt32 uiID;
        AudioSoundStatus* pStatus;
        kSoundStatusMap.GetNext(it, uiID, pStatus);
        if (pStatus && !(pStatus->uiSoundType & 0x800))
        {
            kSoundStatusMap.RemoveAt(uiID);
            delete pStatus;
        }
    }
    pMessageCritSection->Leave();
    Sleep(50);
#else
    TESGameSound* lookup = 0;
    void* mapIt = pSoundList->GetFirstPos();
    while (mapIt)
    {
        SInt32 soundID;
        pSoundList->GetNext(mapIt, soundID, lookup);
        if (lookup->GetSoundType() & aiTargetType)
        {
            lookup->Stop();
            DeleteTESGameSound(&lookup);
        }
    }
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A9A10 XB1.2.1 ? PC1.2 0x006A9540 PC1.1 0x00691540 PC1.0 0x00691370 XB1.0 ?.
void AudioManager::MuteAllLoops()
{
#ifdef XENON // the audio thread handles its own loops
    if (AudioManager::bSoundEnabled)
        ComposeMessage(MUTE_ALL_LOOPS, 0, 0, 0, 0);
#else
    TESGameSound* sound = 0;
    void* mapIt = pSoundList->GetFirstPos();
    while (mapIt)
    {
        SInt32 soundID;
        pSoundList->GetNext(mapIt, soundID, sound);
        TESGameSound* lookup = sound;
        UInt32 flags = lookup->GetSoundType();
        if (flags & 0x10)
        {
            flags |= 0x200;
            lookup->SetSoundType(flags);
            if (flags & 1)
                lookup->SetSilent(true);
            else
                lookup->Pause();
        }
    }
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006ACC50 XB1.2.1 0x82468D48 PC1.2 0x006AC630 PC1.1 0x00695420 PC1.0 0x006950D0 XB1.0 ?.
void AudioManager::SetMinMaxDistanceExact(UInt32 aiID, float afMin, float afMax)
{
#ifdef XENON // the Xbox posts both distances to the audio thread
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        ComposeMessage(SET_MIN_DISTANCE_EXACT, aiID, (SInt32)(afMin * 100.0f), 0, 0);
        ComposeMessage(SET_MAX_DISTANCE_EXACT, aiID, (SInt32)(afMax * 100.0f), 0, 0);
    }
#else
    if (!AudioManager::bSoundEnabled)
        return;
    TESGameSound* snd = GetTESGameSoundByID(aiID);
    if (snd)
        snd->SetMinMaxExact(afMin, afMax, 0);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AC3E0 XB1.2.1 0x82468DF0 PC1.2 0x006ABDC0 PC1.1 0x00692C00 PC1.0 0x006929E0 XB1.0 ?.
void AudioManager::RegisterMovingSound(SInt32 aiID, TESObjectREFR* apObj)
{
#ifdef XENON // the Xbox posts the registration to the audio thread
    if (AudioManager::bSoundEnabled.uValue.b && apObj)
        RegisterMovingSound(aiID, apObj->Get3D());
#else
    if (apObj)
        RegisterMovingSound(aiID, (NiAVObject*)apObj->m_spData3D);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AA9C0 XB1.2.1 ? PC1.2 0x006AA380 PC1.1 - PC1.0 - XB1.0 ?.
HRESULT AudioManager::DeleteTESGameSound(TESGameSound** apSnd)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 uiMovingID = (*apSnd)->iSoundID;
    pMovingRefrList->RemoveAt(uiMovingID);
#else
    AudioMovingObjPtr pObj;
    UInt32 uiSoundID = (*apSnd)->GetID();
    pMovingRefrList->GetAt(uiSoundID, pObj);
    UInt32 uiMovingID = (*apSnd)->GetID();
    pMovingRefrList->RemoveAt(uiMovingID);
    if (pObj)
        NiObjectGarbage::Add(pObj);
#endif
    UInt32 uiRemoveID = (*apSnd)->GetID();
    pSoundList->RemoveAt(uiRemoveID);
    delete *apSnd;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AB130 XB1.2.1 ? PC1.2 0x006AAAF0 PC1.1 0x00692FF0 PC1.0 0x00692DD0 XB1.0 ?.
TESGameSound* AudioManager::GetTESGameSound(UInt32 aiID)
{
    TESGameSound* sound = GetTESGameSoundByID(aiID);
    return sound;
}

#ifndef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AA280 XB1.2.1 - PC1.2 0x006A9DB0 PC1.1 0x00692640 PC1.0 0x00692440 XB1.0 -.
void AudioManager::VolumeChanged()
{
    bMute = false;
    TESGameSound* lookup = 0;
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        void* mapIt = pSoundList->GetFirstPos();
        while (mapIt)
        {
            SInt32 soundID;
            pSoundList->GetNext(mapIt, soundID, lookup);
            lookup->VolumeChanged();
        }
    }
    MediaSetVolume(fCurrentMusicVolume, true);
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006AB850 XB1.2.1 ? PC1.2 0x006AB210 PC1.1 0x00694770 PC1.0 0x006944E0 XB1.0 ?.
#ifndef XENON
HRESULT AudioManager::Pause(UInt32 aiID)
{
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        TESGameSound* snd = GetTESGameSoundByID(aiID);
        if (snd)
            snd->Pause();
    }
    return 0;
}
#endif

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ABA60 XB1.2.1 - PC1.2 0x006AB420 PC1.1 0x00694980 PC1.0 0x006946B0 XB1.0 -.
HRESULT AudioManager::SetStaticAttenuation(UInt32 aiID, UInt16 aiNewAtt)
{
    if (!(AudioManager::bSoundEnabled.uValue.b))
        return 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (aiNewAtt > 10000)
        aiNewAtt = 10000;
    UInt16 usVolume = aiNewAtt;
#else
    UInt32 uiAttenuation = aiNewAtt;
    UInt16 usVolume = (UInt16)uiAttenuation > 10000 ? 10000 : uiAttenuation;
#endif
    TESGameSound* snd = GetTESGameSoundByID(aiID);
    if (snd)
        snd->SetStaticAttenuation(usVolume);
    return 0;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006ABAC0 XB1.2.1 ? PC1.2 0x006AB480 PC1.1 0x006949E0 PC1.0 0x00694710 XB1.0 ?.
float AudioManager::GetVolume(UInt32 aiID)
{
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        TESGameSound* sound = GetTESGameSoundByID(aiID);
        if (sound)
            return sound->frealVolume;
    }
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A8E40 XB1.2.1 ? PC1.2 0x006A89B0 PC1.1 0x006906C0 PC1.0 0x006908C0 XB1.0 ?.
HRESULT AudioManager::SetListenerOrientation(float afX, float afY, float afZ)
{
    vListenerOrientationFront.x = afX;
    vListenerOrientationFront.y = afY;
    vListenerOrientationFront.z = afZ;
    vListenerOrientationTop.x = 0.0f;
    vListenerOrientationTop.y = 0.0f;
    vListenerOrientationTop.z = 1.0f;
    return 0;
}

#include "TESShared/BSTimer.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AB8D0 XB1.2.1 0x8246BB08 PC1.2 0x006AB290 PC1.1 0x006947F0 PC1.0 0x00694560 XB1.0 ?.
void AudioManager::FadeOver(UInt32 aiID, bool abFadeIn, UInt32 auiDuration)
{
    if (!AudioManager::bSoundEnabled)
        return;
#ifdef XENON // the audio thread times fades by the system tick
    UInt32 uiStart = GetTickCount();
#else
    UInt32 uiStart = appTimer.GetTime();
#endif
    UInt32 uiEnd = uiStart + auiDuration;
#ifdef XENON // the Xbox posts to the audio thread's queue
    ComposeMessage(abFadeIn ? FADE_OUT : FADE_IN, aiID, uiStart, uiEnd, 0);
#else
    SoundMessage* pMessage;
    if (abFadeIn)
        pMessage = new SoundMessage(FADE_OUT, aiID, uiStart, uiEnd, 0);
    else
        pMessage = new SoundMessage(FADE_IN, aiID, uiStart, uiEnd, 0);
    pMessages->AddTail(pMessage);
#endif
}

#ifdef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82468458 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::ComposeMessage(SND_MSG aeType, SInt32 aiID, SInt32 aiStart, SInt32 aiEnd, NiPointer<NiAVObject> aspObject)
{
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        pMessageCritSection->Enter(0);
        SoundMessage* pMessage = new SoundMessage(aeType, aiID, aiStart, aiEnd, aspObject);
        pMessages[iMessageListIndex]->AddTail(pMessage);
        pMessageCritSection->Leave();
    }
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AC210 XB1.2.1 ? PC1.2 0x006ABBF0 PC1.1 0x006929B0 PC1.0 0x006927B0 XB1.0 ?.
void AudioManager::PurgeMovingSounds()
{
    TESGameSound* pSnd = 0;
    AudioMovingObjPtr pObj = 0;
    SInt32 ikey;
    void* mapIt = pMovingRefrList->GetFirstPos();
    while (mapIt)
    {
        pMovingRefrList->GetNext(mapIt, ikey, pObj);
        pMovingRefrList->RemoveAt(ikey);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        NiAVObject* raw = pObj;
        if (raw)
            NiObjectGarbage::Add(raw);
#endif
        pSoundList->GetAt(ikey, pSnd);
        if (pSnd)
        {
            pSnd->Stop();
            DeleteTESGameSound(&pSnd);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AC3C0 XB1.2.1 ? PC1.2 0x006ABDA0 PC1.1 0x00692BE0 PC1.0 0x006929C0 XB1.0 ?.
void AudioManager::KillAllRegionSounds()
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    KillAllOfType(0x1000);
#else
    // 1.1 change: the sound type flags above 0x400 moved up one bit (region 0x800 -> 0x1000).
    KillAllOfType(0x800);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A9AA0 XB1.2.1 ? PC1.2 0x006A95D0 PC1.1 0x006915F0 PC1.0 0x00691420 XB1.0 ?.
void AudioManager::UnMuteAllLoops()
{
#ifdef XENON // the audio thread handles its own loops
    if (AudioManager::bSoundEnabled)
        ComposeMessage(UNMUTE_ALL_LOOPS, 0, 0, 0, 0);
#else
    TESGameSound* sound = 0;
    void* mapIt = pSoundList->GetFirstPos();
    while (mapIt)
    {
        SInt32 soundID;
        pSoundList->GetNext(mapIt, soundID, sound);
        TESGameSound* lookup = sound;
        UInt32 uiType = lookup->GetSoundType();
        if (uiType & 0x10)
        {
            uiType &= ~0x200;
            lookup->SetSoundType(uiType);
            if (uiType & 1)
                lookup->SetSilent(false);
            else
                lookup->Play(true);
        }
    }
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AE720 XB1.2.1 0x8246CBC0 PC1.2 0x006AE100 PC1.1 0x00695DA0 PC1.0 0x00695A50 XB1.0 ?.
void AudioManager::SetUnderwaterSounds(bool abUnderwater)
{
	if (bIsUnderwater ^ abUnderwater)
	{
#ifdef XENON // the Xbox posts the underwater state to the audio thread
		bIsUnderwater = abUnderwater;
		ComposeMessage(SET_UNDERWATER, 0, abUnderwater, 0, 0);
		if (pUnderwaterSound && !abUnderwater)
		{
			pUnderwaterSound->Stop();
			pUnderwaterSound->Release();
			pUnderwaterSound = 0;
		}
		else if (abUnderwater && !pUnderwaterSound)
		{
			pUnderwaterSound = GetSoundHandleByEditorName("AMBUnderwaterLP", 0x11, true);
			if (pUnderwaterSound)
				pUnderwaterSound->Play(true);
		}
#else
		TESGameSound* lookup = 0;
		bIsUnderwater = abUnderwater;
		float freqMod = abUnderwater ? -AudioManager::fUnderwaterFrequencyDelta.uValue.f : AudioManager::fUnderwaterFrequencyDelta.uValue.f;
		if (AudioManager::bSoundEnabled.uValue.b)
		{
			void* mapIt = pSoundList->GetFirstPos();
			while (mapIt)
			{
				SInt32 soundID;
				pSoundList->GetNext(mapIt, soundID, lookup);
#if OBLIVION_VERSION < OBLIVION_1_1_425
				if (lookup->GetSoundType() & 0x800) // 1.0 underwater-only flag bit
#else
				if (lookup->GetSoundType() & 0x1000)
#endif
					lookup->Stop();
				if (!(lookup->GetSoundType() & 0x20) && lookup->IsPlaying())
					lookup->SetFrequency(lookup->GetFrequency() + freqMod);
			}
		}
		if (pUnderwaterSound && !abUnderwater)
		{
			pUnderwaterSound->Stop();
			pUnderwaterSound->Release();
			delete pUnderwaterSound;
			pUnderwaterSound = 0;
		}
		else if (abUnderwater && !pUnderwaterSound)
		{
			pUnderwaterSound = GetSoundHandleByEditorName("AMBUnderwaterLP", 0x11, true);
			if (pUnderwaterSound)
				pUnderwaterSound->Play(true);
		}
#endif
	}
}

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AB6F0 XB1.2.1 - PC1.2 0x006AB0B0 PC1.1 0x00694620 PC1.0 0x006943A0 XB1.0 -.
HRESULT AudioManager::Play(UInt32 aiID, SInt32 aiPlayFlags)
{
    TESGameSound* found = GetTESGameSoundByID(aiID);
    if (!AudioManager::bSoundEnabled)
        return 0;
    bool muted = bMute;
    if (muted && (!found || !(found->GetSoundType() & 0x21)))
        return 0;
    TESGameSound* snd = found;
    if (!snd)
        return 0;
    if (bIsUnderwater && !(snd->GetSoundType() & 0x20))
    {
        snd->SetFrequency(snd->GetFrequency() - AudioManager::fUnderwaterFrequencyDelta.uValue.f);
#if OBLIVION_VERSION < OBLIVION_1_1_425
        if (snd->GetSoundType() & 0x800) // 1.0 tests the 0x800 type flag
#else
        if (snd->GetSoundType() & 0x1000)
#endif
            return 0;
    }
    snd->VolumeChanged();
    if (snd->GetSoundType() & 2)
    {
        NiPoint3 position = snd->GetPosition();
        NiPoint3 kDiff = position - vListenerPosition;
        float distance = NiSqrt(kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z);
        snd->SetSilent(distance > (float)snd->GetMaxDist());
    }
    snd->Play(aiPlayFlags);
    return 0;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A9B40 XB1.2.1 ? PC1.2 0x006A9670 PC1.1 0x006916A0 PC1.0 0x006914D0 XB1.0 ?.
void AudioManager::Mute()
{
#ifdef XENON // the audio thread mutes its own sounds
    if (AudioManager::bSoundEnabled)
        ComposeMessage(MUTE, 0, 0, 0, 0);
#else
    bMute = true;
    TESGameSound* sound = 0;
    TESGameSound* lookup;
    if (!AudioManager::bSoundEnabled)
        return;
    for (void* mapIt = pSoundList->GetFirstPos(); mapIt;)
    {
        SInt32 soundID;
        pSoundList->GetNext(mapIt, soundID, sound);
        lookup = sound;
        if (lookup->IsPlaying() && !(lookup->GetSoundType() & 0x20))
        {
            lookup->uiSoundType |= 0x200;
            if (lookup->IsLoopingSound() && (lookup->GetSoundType() & 1))
                lookup->SetSilent(true);
            else
                lookup->Pause();
        }
    }
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A9C00 XB1.2.1 ? PC1.2 0x006A9730 PC1.1 0x00691760 PC1.0 0x00691590 XB1.0 ?.
void AudioManager::UnMute()
{
#ifdef XENON // the audio thread unmutes its own sounds
    if (AudioManager::bSoundEnabled)
        ComposeMessage(UNMUTE, 0, 0, 0, 0);
#else
    bMute = false;
    TESGameSound* sound = 0;
    if (!AudioManager::bSoundEnabled)
        return;
    for (void* mapIt = pSoundList->GetFirstPos(); mapIt;)
    {
        SInt32 soundID;
        pSoundList->GetNext(mapIt, soundID, sound);
        TESGameSound* lookup = sound;
        if (!(lookup->GetSoundType() & 0x200))
            continue;
        if (lookup->IsPlaying() && !(lookup->GetSoundType() & 1))
            continue;
        lookup->uiSoundType ^= 0x200;
        UInt32 uiType = lookup->GetSoundType();
        if (uiType & 0x10)
        {
            if (uiType & 1)
                lookup->SetSilent(false);
            lookup->Play(true);
        }
        else
            lookup->Play(false);
        lookup->VolumeChanged();
    }
#endif
}

#ifdef XENON // the Xbox reads the audio thread's status record
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82468CC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool AudioManager::IsValid(UInt32 aiID)
{
    if (!AudioManager::bSoundEnabled.uValue.b)
        return false;
    bool bValid = false;
    AudioSoundStatus* pStatus = 0;
    kSoundStatusMap.GetAt(aiID, pStatus);
    if (pStatus && pStatus->uiID == aiID)
        bValid = true;
    return bValid;
}
#else
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006ACA40 XB1.2.1 - PC1.2 0x006AC420 PC1.1 0x00695220 PC1.0 0x00694EC0 XB1.0 -.
bool AudioManager::IsValid(UInt32 aiID)
{
    TESGameSound* lookup = GetTESGameSoundByID(aiID);
    return lookup != 0;
}
#endif

// Looks a sound up by ID, or null.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline TESGameSound* LookupSound(NiTPointerMap<int, TESGameSound*>* apMap, UInt32 aiID)
{
    TESGameSound* pSound = 0;
    apMap->GetAt(aiID, pSound);
    return pSound;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A8E10 XB1.2.1 ? PC1.2 0x006A8980 PC1.1 0x00690690 PC1.0 0x006908A0 XB1.0 ?.
HRESULT AudioManager::SetListenerPosition(float afX, float afY, float afZ)
{
    vListenerPosition.x = afX;
    vListenerPosition.y = afY;
    vListenerPosition.z = afZ + 128.0f;
    return 0;
}

#ifdef XENON // the Xbox music is an ordinary game sound
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::MediaPause()
{
    if (pMediaHandle)
    {
        pMediaHandle->Pause();
        iMediaFlags |= 4;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::MediaUnPause()
{
    iMediaFlags &= ~4;
    if (pMediaHandle)
        pMediaHandle->Play(false);
}

// A music file of one music type.
// Type location src: inferred.
struct AudioManager::MediaFileEntry
{
    UInt32 uiType;         // 000. Name src: inferred
    char acPath[0x104];    // 004. Name src: inferred
};

// Adds a downloaded music file behind the first entry of its music type, or at the front.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246CEF0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::Unk_8246CEF0(UInt32 auiType, const char* apPath)
{
    BSSimpleList<MediaFileEntry*>* pList = &pMediaFileList;
    BSSimpleList<MediaFileEntry*>* pNode = pList;
    GetCurrentThreadId();
    if (!pList)
        return;
    if (!pList->IsEmpty())
    {
        for (; pNode; pNode = pNode->m_pkNext)
        {
            if (!pNode->m_item || pNode->m_item->uiType == auiType)
            {
                if (!pNode->IsEmpty())
                {
                    MediaFileEntry* pEntry = new MediaFileEntry;
                    if (pEntry)
                    {
                        pEntry->uiType = auiType;
                        strcpy(pEntry->acPath, apPath);
                    }
                    BSSimpleList<MediaFileEntry*>* pNew = new BSSimpleList<MediaFileEntry*>(pEntry);
                    pNew->m_pkNext = pNode->m_pkNext;
                    pNode->m_pkNext = pNew;
                    return;
                }
                break;
            }
        }
    }
    else if (!pList->IsEmpty())
        return;
    MediaFileEntry* pEntry = new MediaFileEntry;
    if (pEntry)
    {
        pEntry->uiType = auiType;
        strcpy(pEntry->acPath, apPath);
    }
    pList->AddHead(pEntry);
}
// Set while the combat sounds need no reload. Name src: inferred.
// GLOBAL PC1.2.1 - XB1.2.1 0x82A7DB89 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static bool bSkipCombatPrecache;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x824683E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::EndAudioEmbargo()
{
    bAudioEmbargo = false;
    if (!bSkipCombatPrecache)
        ComposeMessage(PRECACHE_COMBAT_SOUNDS, 0, 0, 0, 0);
    bSkipCombatPrecache = false;
}

// Collects the music files of every music type into the media file list.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246CC98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::BuildMediaFileList()
{
    char acPath[MAX_PATH];
    char acDir[MAX_PATH];
    _WIN32_FIND_DATAA kData;
    char acPattern[MAX_PATH];
    for (UInt32 i = 0; i < 5; ++i)
    {
        switch (i)
        {
        case 0:
            sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Explore\\");
            break;
        case 1:
            sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Public\\");
            break;
        case 2:
            sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Dungeon\\");
            break;
        case 4:
            sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Battle\\");
            break;
        default:
            continue;
        }
        sprintf(acPattern, "%s*.xma", acDir);
        HANDLE hFind = FindFirstFileA(acPattern, &kData);
        if (hFind == INVALID_HANDLE_VALUE)
            continue;
        do
        {
            strcpy(acPath, acDir);
            strcat(acPath, kData.cFileName);
            MediaFileEntry* pEntry = new MediaFileEntry;
            if (pEntry)
            {
                pEntry->uiType = i;
                strcpy(pEntry->acPath, acPath);
            }
            pMediaFileList.AddHead(pEntry);
        } while (FindNextFileA(hFind, &kData));
        FindClose(hFind);
    }
}
#else // DirectShow music; the Xbox plays through XAudio
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A8D00 XB1.2.1 - PC1.2 0x006A8870 PC1.1 0x006904E0 PC1.0 0x006906D0 XB1.0 -.
void AudioManager::MediaPause()
{
    if (pGraphBuilder)
    {
#ifdef VIBLIVION_SDL
        port::MusicPause();
        iMediaFlags |= 4;
#else
        IMediaControl* pControl;
        if (pGraphBuilder->QueryInterface(IID_IMediaControl, (void**)&pControl) >= 0 && pControl)
        {
            pControl->Pause();
            pControl->Release();
            iMediaFlags |= 4;
        }
#endif
    }
}
#endif

#ifndef XENON // DirectShow music; the Xbox plays through XAudio
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A8D50 XB1.2.1 - PC1.2 0x006A88C0 PC1.1 0x00690520 PC1.0 0x00690720 XB1.0 -.
void AudioManager::MediaUnPause()
{
    if (!(iMediaFlags & 2))
    {
        iMediaFlags &= ~4;
        return;
    }
    if (pGraphBuilder)
    {
#ifdef VIBLIVION_SDL
        port::MusicResume();
        iMediaFlags &= ~4;
#else
        IMediaControl* pControl;
        if (pGraphBuilder->QueryInterface(IID_IMediaControl, (void**)&pControl) >= 0)
        {
            pControl->Run();
            pControl->Release();
            iMediaFlags &= ~4;
        }
#endif
    }
}
#endif

#ifndef XENON // DirectShow music; the Xbox plays through XAudio
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A8DB0 XB1.2.1 - PC1.2 0x006A8920 PC1.1 0x00690570 PC1.0 0x00690780 XB1.0 -.
void AudioManager::MediaStop()
{
    if (iMediaFlags & 2)
    {
        if (pGraphBuilder)
        {
#ifdef VIBLIVION_SDL
            port::MusicStop();
            iMediaFlags &= ~3;
#else
            IMediaControl* pControl;
            if (pGraphBuilder->QueryInterface(IID_IMediaControl, (void**)&pControl) >= 0)
            {
                pControl->Stop();
                pControl->Release();
                iMediaFlags &= ~3;
            }
#endif
        }
    }
}
#endif

#ifndef XENON // DirectShow music; the Xbox plays through XAudio
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AA170 XB1.2.1 - PC1.2 0x006A9CA0 PC1.1 0x00692540 PC1.0 0x00692320 XB1.0 -.
void AudioManager::MediaClose()
{
    if (iMediaFlags & 1)
    {
        MediaStop();
#ifdef VIBLIVION_SDL
        port::MusicClose();
#else
        pBasicAudio->Release();
        pGraphBuilder->Release();
#endif
        iMediaFlags &= ~1;
    }
}
#else
#include "Oblivion/Misc/XFileCache.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246C298 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::MediaClose()
{
    if (pMediaHandle && (iMediaFlags & 1))
    {
        if (iMediaFlags & 2)
        {
            pMediaHandle->Stop();
            iMediaFlags &= ~2;
        }
        pMediaHandle->Release();
        pMediaHandle = 0;
        iMediaFlags &= ~1;
    }
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A8E80 XB1.2.1 0x8246D140 PC1.2 0x006A89F0 PC1.1 0x00690700 PC1.0 0x00690900 XB1.0 ?.
bool AudioManager::GetMediaFileName(char* apOut, UInt16 ausType)
{
#ifdef XENON // the Xbox picks from the music file list instead of scanning the folder
    UInt32 uiCount = 0;
    UInt32 uiPick = rand();
    *apOut = 0;
    BSSimpleList<MediaFileEntry*>* pNode = &pMediaFileList;
    if (pNode->IsEmpty())
        return true;
    while (pNode->m_item && pNode->m_item->uiType != ausType)
    {
        pNode = pNode->m_pkNext;
        if (!pNode)
            return false;
    }
    if (pNode->IsEmpty())
        return false;
    for (BSSimpleList<MediaFileEntry*>* pRun = pNode; pRun->m_item && pRun->m_pkNext && pRun->m_item->uiType == ausType;
         pRun = pRun->m_pkNext)
        uiCount++;
    uiPick %= uiCount;
    while (pNode->m_item)
    {
        if (!uiPick)
        {
            strcpy(apOut, pNode->m_item->acPath);
            return true;
        }
        pNode = pNode->m_pkNext;
        uiPick--;
        if (!pNode)
            return true;
    }
    return true;
#else
    char acDir[MAX_PATH];
    switch (ausType)
    {
    case 0:
        sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Explore\\");
        break;
    case 1:
        sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Public\\");
        break;
    case 2:
        sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Dungeon\\");
        break;
    case 4:
        sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Battle\\");
        break;
    default:
        sprintf(acDir, XENON_DATA_ROOT "Data\\Music\\Explore\\");
        break;
    }
    sprintf(apOut, "%s*.mp3", acDir);
    _WIN32_FIND_DATAA kData;
#ifdef VIBLIVION
    // Music in a mod folder joins the pool the random pick draws from.
    HANDLE hFind = port::FindFirstFileModA(apOut, &kData);
#else
    HANDLE hFind = FindFirstFileA(apOut, &kData);
#endif
    if (hFind != INVALID_HANDLE_VALUE)
    {
        SInt32 iCount = 1;
#ifdef VIBLIVION
        while (port::FindNextFileModA(hFind, &kData))
            ++iCount;
        port::FindCloseMod(hFind);
#else
        while (FindNextFileA(hFind, &kData))
            ++iCount;
        FindClose(hFind);
#endif
        if (iCount)
        {
            SInt32 iPick = Random() % iCount;
#ifdef VIBLIVION
            hFind = port::FindFirstFileModA(apOut, &kData);
#else
            hFind = FindFirstFileA(apOut, &kData);
#endif
            if (hFind != INVALID_HANDLE_VALUE)
            {
                while (iPick)
                {
                    --iPick;
#ifdef VIBLIVION
                    if (!port::FindNextFileModA(hFind, &kData))
                    {
                        port::FindCloseMod(hFind);
                        return false;
                    }
#else
                    if (!FindNextFileA(hFind, &kData))
                    {
                        FindClose(hFind);
                        return false;
                    }
#endif
                }
#ifdef VIBLIVION
                port::FindCloseMod(hFind);
#else
                FindClose(hFind);
#endif
                strcpy(apOut, acDir);
                strcat(apOut, kData.cFileName);
                return true;
            }
        }
    }
    return false;
#endif
}

#ifdef XENON // the sound is set up first, then handed to the audio thread
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AE4B0 XB1.2.1 0x82469798 PC1.2 0x006ADE90 PC1.1 0x00695B10 PC1.0 0x006957C0 XB1.0 ?.
TESGameSoundHandle* AudioManager::SpawnSoundReference(NiPoint3 aLoc, TESSound* apBaseSound, UInt32 aiID, bool aballowCopy,
    bool abAmbient)
{
    if (!AudioManager::bSoundEnabled || !apBaseSound)
        return 0;
    TESSound::SOUND_DATA2 kData = apBaseSound->GetData();
    UInt32 isndFlags = kData.iFlags;
    UInt32 isoundType = isndFlags & 0x10;
    if (isndFlags & 0x80)
        isoundType |= 0x40;
    UInt32 uiID = aiID;
    if (aballowCopy)
        uiID = 0;
    if (isndFlags & 0x40)
        isoundType |= 1;
    else
        isoundType |= 2;
    if (abAmbient)
        isoundType |= 0x2000;
    TESGameSound* pnew = 0;
    char acPath[0x104];
    strcpy(acPath, "D:\\data\\sound\\");
    const char* pcPath = apBaseSound->GetFilename();
    if (!pcPath)
        pcPath = "";
    strcat(acPath, pcPath);
    if (!aballowCopy && IsValid(uiID))
        return 0;
    if (CreateTESGameSound(&pnew, acPath, isoundType, uiID))
        return 0;
    float fBeginTime = (float)(apBaseSound->GetEndTime() * 0.09375);
    pnew->SetBeginTime(fBeginTime);
    float fEndTime = (float)(apBaseSound->GetStartTime() * 0.09375);
    pnew->SetEndTime(fEndTime);
    pnew->SetStaticAttenuation(apBaseSound->GetData().iAttenuation);
    pnew->SetVolume(1.0f);
    if (!(isndFlags & 0x40))
    {
        UInt8 iMax = apBaseSound->GetData().iMax;
        UInt8 iMin = apBaseSound->GetData().iMin;
        pnew->SetMinMax((float)(iMin * 5), (float)(iMax * 100));
        pnew->SetPosition(aLoc.x, aLoc.y, aLoc.z);
    }
    TESSound::SOUND_DATA2 kSoundData = apBaseSound->GetData();
    pnew->SetFrequency((float)((double)kSoundData.iPitch / 200.0 + 1.0));
    AddTESGameSound(pnew, pnew->GetID());
    Play(pnew->GetID(), (bool)((isoundType >> 4) & 1));
    return new TESGameSoundHandle(pnew->GetID());
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AE4B0 XB1.2.1 0x82469798 PC1.2 0x006ADE90 PC1.1 0x00695B10 PC1.0 0x006957C0 XB1.0 ?.
TESGameSoundHandle* AudioManager::SpawnSoundReference(NiPoint3 aLoc, TESSound* apBaseSound, UInt32 aiID, bool aballowCopy,
    bool abAmbient)
{
    if (!AudioManager::bSoundEnabled || !apBaseSound)
        return 0;
    TESSound::SOUND_DATA2 kData = apBaseSound->GetData();
    UInt32 isndFlags = kData.iFlags;
    UInt32 isoundType = isndFlags & 0x10;
    UInt32 uiID;
    if (aballowCopy)
        uiID = iNextID++;
    else
        uiID = aiID;
    if (isndFlags & 0x40)
        isoundType |= 1;
    else
        isoundType |= 2;
    if (abAmbient)
#if OBLIVION_VERSION >= OBLIVION_1_1_425
        isoundType |= 0x2000;
#else
        // 1.1 change: the ambient sound flag moved from 0x1000 to 0x2000.
        isoundType |= 0x1000;
#endif
    TESGameSound* pnew = 0;
    if (!aballowCopy)
    {
        TESGameSound* pExisting = GetTESGameSoundByID(uiID);
        if (pExisting)
            return 0;
    }
    const char* pcPath = apBaseSound->GetFilename();
    if (!pcPath)
        pcPath = "";
    if (CreateTESGameSound(&pnew, (char*)pcPath, isoundType, uiID))
        return 0;
    AddTESGameSound(pnew, pnew->GetID());
    float fBeginTime = (float)(apBaseSound->GetEndTime() * 0.09375f);
    pnew->SetBeginTime(fBeginTime);
    float fEndTime = (float)(apBaseSound->GetStartTime() * 0.09375f);
    pnew->SetEndTime(fEndTime);
    pnew->SetStaticAttenuation(apBaseSound->GetData().iAttenuation);
    pnew->SetVolume(1.0f);
    if (!(isndFlags & 0x40))
    {
        UInt8 iMax = apBaseSound->GetData().iMax;
        UInt8 iMin = apBaseSound->GetData().iMin;
        pnew->SetMinMax((float)(iMin * 5), (float)(iMax * 100));
        pnew->SetPosition(aLoc.x, aLoc.y, aLoc.z);
#ifndef XENON // DirectSound 3D listener
        pListener->CommitDeferredSettings();
#endif
    }
    if (isndFlags & 1)
    {
        TESSound::SOUND_DATA2 kSoundData = apBaseSound->GetData();
        pnew->SetFrequency((float)(kSoundData.iPitch / 200.0f + 1.0f));
    }
    else
    {
        TESSound::SOUND_DATA2 kSoundData = apBaseSound->GetData();
        pnew->SetFrequency((float)(kSoundData.iPitch / 200.0f + 1.0f));
    }
    Play(pnew->GetID(), (bool)((isoundType >> 4) & 1));
    return new TESGameSoundHandle(pnew->GetID());
}
#endif

#ifdef XENON // the audio thread owns the sound list; the game keeps a status record per sound
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
TESGameSound* AudioManager::AddTESGameSound(TESGameSound* apSnd, UInt32 aiID)
{
    kSoundStatusMap.SetAt(aiID, new AudioSoundStatus(apSnd->iSoundID, apSnd->frealVolume, apSnd->uiSoundType,
        apSnd->iDurationInMS));
    ComposeMessage(ADD_SOUND_TO_LIST, aiID, 0, (SInt32)apSnd, 0);
    return apSnd;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ACCA0 XB1.2.1 ? PC1.2 0x006AC680 PC1.1 0x00695470 PC1.0 0x00695120 XB1.0 ?.
TESGameSound* AudioManager::AddTESGameSound(TESGameSound* apSnd, UInt32 aiID)
{
    TESGameSound* ptest = 0;
    if (pSoundList->GetAt(aiID, ptest))
    {
        if (ptest == apSnd)
            return apSnd;
        TESGameSound* pFound = ptest;
        Warning("AudioID Collision(%i)", aiID);
        pFound->Stop();
        DeleteTESGameSound(aiID);
    }
    pSoundList->SetAt(aiID, apSnd);
    return apSnd;
}
#endif

// Out of line in another file.
template <> NiTPointerMap<int, unsigned int>::~NiTPointerMap();

#ifndef XENON // DirectSound/DirectShow; the Xbox plays through XAudio
// FUNCTION PC1.2.1 0x006AC020 XB1.2.1 - PC1.2 0x006ABA00 PC1.1 0x006927E0 PC1.0 0x006925E0 XB1.0 -.
AudioManager::~AudioManager()
{
    AudioManager::fDefaultMasterVolume.uValue.f = fMasterVolume;
    AudioManager::fDefaultFootVolume.uValue.f = fFootVolume;
    AudioManager::fDefaultEffectsVolume.uValue.f = fEffectsVolume;
    AudioManager::fDefaultMusicVolume.uValue.f = fMusicVolume;
    if (iMediaFlags & 1)
    {
        MediaStop();
#ifdef VIBLIVION_SDL
        port::MusicClose();
#else
        pBasicAudio->Release();
        pGraphBuilder->Release();
#endif
        iMediaFlags &= ~1;
    }
    if (pUnderwaterSound)
    {
        pUnderwaterSound->Release();
        delete pUnderwaterSound;
    }
    if (pSoundList)
    {
        void* it = pSoundList->GetFirstPos();
        while (it)
        {
            SInt32 soundID;
            TESGameSound* ptmp;
            pSoundList->GetNext(it, soundID, ptmp);
            TESGameSound* soundCopy = ptmp;
            delete soundCopy;
        }
        delete pSoundList;
    }
    delete pMovingRefrList;
    delete pKillList;
    if (pMessages)
    {
        while (!pMessages->IsEmpty())
        {
            SoundMessage* psoundMessage = pMessages->GetHead();
            pMessages->RemoveHead();
            delete psoundMessage;
        }
        delete pMessages;
    }
#ifdef VIBLIVION
    VoiceDecoder::Shutdown();
    SoundPrefetch::Shutdown();
#endif
    if (pDirectSound)
        this->pDirectSound->Release();
    CoUninitialize();
    ImpactMixer::DeInitialize();
}
#else
// FUNCTION PC1.2.1 - XB1.2.1 0x82468080 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
AudioManager::~AudioManager()
{
    if (!AudioManager::bSoundEnabled.uValue.b)
        return;
    ComposeMessage(TERMINATE_THREAD, 0, 0, 0, 0);
    WaitForSingleObject(m_hAudioStreamThread, INFINITE);
    if (m_hAudioStreamThread)
    {
        CloseHandle(m_hAudioStreamThread);
        m_hAudioStreamThread = 0;
    }
    while (!pMediaFileList.IsEmpty())
    {
        MediaFileEntry* pEntry = pMediaFileList.m_item;
        pMediaFileList.RemoveHead();
        delete pEntry;
    }
    AudioManager::fDefaultMasterVolume.uValue.f = fMasterVolume;
    AudioManager::fDefaultFootVolume.uValue.f = fFootVolume;
    AudioManager::fDefaultEffectsVolume.uValue.f = fEffectsVolume;
    if (pSoundList)
    {
        void* it = pSoundList->GetFirstPos();
        while (it)
        {
            SInt32 soundID;
            TESGameSound* ptmp;
            pSoundList->GetNext(it, soundID, ptmp);
            delete ptmp;
        }
        delete pSoundList;
    }
    if (!kSoundStatusMap.IsEmpty())
    {
        void* it = kSoundStatusMap.GetFirstPos();
        while (it)
        {
            UInt32 uiID;
            AudioSoundStatus* pStatus;
            kSoundStatusMap.GetNext(it, uiID, pStatus);
            kSoundStatusMap.RemoveAt(uiID);
            delete pStatus;
            it = kSoundStatusMap.GetFirstPos();
        }
    }
    delete pMovingRefrList;
    for (SInt32 i = 0; i < 2; ++i)
    {
        if (pMessages[i])
        {
            pMessages[i]->RemoveAll();
            delete pMessages[i];
        }
        if (pActiveRegionSoundList[i])
        {
            pActiveRegionSoundList[i]->RemoveAll();
            delete pActiveRegionSoundList[i];
        }
    }
    XAudioShutDown();
}
#endif

// FUNCTION PC1.2.1 0x006ABB00 XB1.2.1 ? PC1.2 0x006AB4C0 PC1.1 0x00694A20 PC1.0 0x00694750 XB1.0 ?.
template class NiTPointerMap<int, TESGameSound*>;

// FUNCTION PC1.2.1 0x006ABB50 XB1.2.1 ? PC1.2 0x006AB530 PC1.1 0x00694A70 PC1.0 0x006947A0 XB1.0 ?.
template class NiTPointerMap<int, AudioMovingObjPtr>;

#include "TESShared/BSTimer.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006AA730 XB1.2.1 0x8246BBE8 PC1.2 0x006AA0F0 PC1.1 0x00691830 PC1.0 0x00691660 XB1.0 ?.
void AudioManager::UpdateSoundPositions()
{
#ifdef XENON // runs on the audio thread, which throttles it; positions go out as SET_POS messages
    AudioMovingObjPtr pObj = 0;
    void* mapIt = pMovingRefrList->GetFirstPos();
    while (mapIt)
    {
        SInt32 ikey;
        pMovingRefrList->GetNext(mapIt, ikey, pObj);
        if (!pObj)
            continue;
        TESGameSound* pSnd = 0;
        pSoundList->GetAt(ikey, pSnd);
        if (pSnd)
        {
            if (!pSnd->bPlaying && !(pSnd->GetSoundType() & 0x100))
                continue;
            NiPoint3 loc = pObj->GetWorldTransform().m_Translate;
            NiPoint3* pPos;
            if (!(pSnd->GetSoundType() & 8))
                pPos = new NiPoint3(loc.x, loc.y, loc.z);
            else
                pPos = new NiPoint3(loc.x, loc.y, (float)(loc.z - 128.0f));
            ComposeMessage(SET_POS, ikey, 0, (SInt32)pPos, 0);
        }
        else
        {
            pMovingRefrList->RemoveAt(ikey);
            NiObjectGarbage::Add(pObj);
        }
    }
#else
    if (appTimer.GetTime() - uiLastPositionUpdate < 100)
        return;
    uiLastPositionUpdate = appTimer.GetTime();
    AudioMovingObjPtr pObj = 0;
    NiPoint3 plyr = pPlayer->GetData()->Location;
    void* mapIt = pMovingRefrList->GetFirstPos();
    while (mapIt)
    {
        SInt32 ikey;
        pMovingRefrList->GetNext(mapIt, ikey, pObj);
        if (!pObj)
            continue;
        bool bisplayer = false;
        TESGameSound* pSnd = 0;
        pSoundList->GetAt(ikey, pSnd);
        if (pSnd)
        {
            if (!pSnd->IsPlaying())
                continue;
            NiPoint3 loc = pObj->GetWorldTransform().m_Translate;
            if (loc.x == plyr.x && loc.y == plyr.y)
            {
                if (fabs((plyr.z - loc.z)) < 128.0f)
                {
                    bisplayer = true;
                    loc.x = vListenerPosition.x;
                    loc.y = vListenerPosition.y;
                }
            }
            if (!(pSnd->GetSoundType() & 8) && !bisplayer)
                pSnd->SetPosition(loc.x, loc.y, loc.z);
            else
                pSnd->SetPosition(loc.x, loc.y, (float)(loc.z - 128.0f));
        }
        else
        {
            pMovingRefrList->RemoveAt(ikey);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
            NiObjectGarbage::Add(pObj);
#endif
        }
    }
#endif
}

#ifndef XENON
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006ACA70 XB1.2.1 - PC1.2 0x006AC450 PC1.1 0x00695250 PC1.0 0x00694EF0 XB1.0 -.
UInt16 AudioManager::GetDuration(UInt32 aiID)
{
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        TESGameSound* snd = GetTESGameSoundByID(aiID);
        if (snd)
            return snd->iDurationInMS;
    }
    return 0;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ACBF0 XB1.2.1 ? PC1.2 0x006AC5D0 PC1.1 0x006953C0 PC1.0 0x00695000 XB1.0 ?.
HRESULT AudioManager::SetSoundPosition(UInt32 aiID, float x, float y, float z)
{
#ifdef XENON // the Xbox posts the position to the audio thread, which frees it
    if (AudioManager::bSoundEnabled.uValue.b)
        ComposeMessage(SET_POS, aiID, 0, (SInt32)new NiPoint3(x, y, z), 0);
    return 0;
#else
    if (!AudioManager::bSoundEnabled)
        return 0;
    TESGameSound* snd = GetTESGameSoundByID(aiID);
    if (snd)
    {
#if OBLIVION_VERSION < OBLIVION_1_1_425
        if (AudioManager::bUseSoftwareAudio3D.uValue.b)
        {
            x *= 0.014287756f;
            y *= 0.014287756f;
            z *= 0.014287756f;
            float dx = vListenerPosition.x - x;
            float dy = vListenerPosition.y - y;
            float dz = vListenerPosition.z - z;
            snd->iDistance = (SInt32)sqrtf(dx * dx + dy * dy + dz * dz);
        }
#endif
        return snd->SetPosition(x, y, z);
    }
    return 0x80004005;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A8E00 XB1.2.1 ? PC1.2 0x006A8970 PC1.1 0x006905C0 PC1.0 0x006907D0 XB1.0 ?.
float AudioManager::MediaGetVolume()
{
    return fMusicVolume;
}

// Attaches a sound to a node.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AA980 XB1.2.1 0x82468E60 PC1.2 0x006AA340 PC1.1 0x00691A30 PC1.0 0x00691810 XB1.0 ?.
void AudioManager::RegisterMovingSound(SInt32 aiID, NiAVObject* apObj)
{
#ifdef XENON // the Xbox posts the registration to the audio thread
    if (AudioManager::bSoundEnabled.uValue.b && apObj)
        ComposeMessage(REGISTER_MOVING_SOUND, aiID, 0, 0, apObj);
#else
    if (apObj)
        pMovingRefrList->SetAt(aiID, (NiNode*)apObj);
#endif
}

#ifndef XENON
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006AB500 XB1.2.1 - PC1.2 0x006AAEC0 PC1.1 0x00694440 PC1.0 0x006941D0 XB1.0 -.
HRESULT AudioManager::SetFrequency(UInt32 aiID, float NewFrequency)
{
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        TESGameSound* snd = GetTESGameSoundByID(aiID);
        if (snd)
            snd->SetFrequency(NewFrequency);
    }
    return 0;
}
#endif

#ifdef XENON
NiTPointerMap<UInt32, AudioSoundStatus*> kSoundStatusMap;
#else
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006AB9D0 XB1.2.1 - PC1.2 0x006AB390 PC1.1 0x006948F0 PC1.0 0x00694620 XB1.0 -.
bool AudioManager::IsPlaying(UInt32 aiID)
{
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        TESGameSound* snd = GetTESGameSoundByID(aiID);
        if (snd)
            return snd->IsPlaying() ? true : false;
    }
    return false;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AC9F0 XB1.2.1 ? PC1.2 0x006AC3D0 PC1.1 0x006951B0 PC1.0 0x00694E50 XB1.0 ?.
HRESULT AudioManager::DeleteTESGameSound(UInt32 aiID)
{
#ifdef XENON // the Xbox posts the deletion to the audio thread
    if (AudioManager::bSoundEnabled.uValue.b)
        ComposeMessage(DELETE_SOUND, aiID, 0, 0, 0);
    return 0;
#else
    TESGameSound* lookup = GetTESGameSoundByID(aiID);
    TESGameSound* pSound = lookup;
    if (!pSound)
        return 0x80004005;
    return DeleteTESGameSound(&pSound);
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006ABA20 XB1.2.1 0x8246BB80 PC1.2 0x006AB3E0 PC1.1 0x00694940 PC1.0 0x00694670 XB1.0 ?.
HRESULT AudioManager::SetVolumeF(UInt32 aiID, float NewVolume)
{
#ifdef XENON  // the Xbox posts the volume to the audio thread, scaled to an int
    if (AudioManager::bSoundEnabled.uValue.b)
        ComposeMessage(SET_VOLUME_AS_FLOAT, aiID, (SInt32)(NewVolume * 1000.0f), 0, 0);
    return 0;
#else
    if (AudioManager::bSoundEnabled.uValue.b)
    {
        TESGameSound* snd = GetTESGameSoundByID(aiID);
        if (snd)
            snd->SetVolumeF(NewVolume);
    }
    return 0;
#endif
}

// FUNCTION PC1.2.1 0x006AA6F0 XB1.2.1 ? PC1.2 0x006AA0B0 PC1.1 0x00703A00 PC1.0 - XB1.0 ?.

class INISettingCollection;
// Set while the main menu is open.

// GLOBAL PC1.2.1 0x00B3C0EC XB1.2.1 0x82AF1686 PC1.2 0x00B3C0EC PC1.1 0x00AFFE78 PC1.0 0x00AE63E8 XB1.0 ?. Name src: OR PDB
bool AudioManager::bMainMenuMusic;

#ifdef XENON
// The Xbox plays music through a sound handle: no clamp or squaring, and only the music volume is stored.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246CA40 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::MediaSetVolume(float volumeIn, bool abUpdate)
{
    if (abUpdate)
        fMusicVolume = volumeIn;
    if (AudioManager::bMainMenuMusic)
        volumeIn = AudioManager::fMainMenuMusicVolume.uValue.f;
    volumeIn = fMasterVolume * volumeIn;
    if (pMediaHandle && (iMediaFlags & 1))
    {
        if (volumeIn < 0.01f)
            pMediaHandle->SetVolume(0.0f);
        else
            pMediaHandle->SetVolume(volumeIn);
    }
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AA1A0 XB1.2.1 - PC1.2 0x006A9CD0 PC1.1 0x006905D0 PC1.0 0x006907E0 XB1.0 -.
void AudioManager::MediaSetVolume(float volumeIn, bool abUpdate)
{
    if (volumeIn < 0.0f)
        volumeIn = 0.0f;
    else if (volumeIn > 1.0f)
        volumeIn = 1.0f;
    if (abUpdate)
    {
        fMusicVolume = volumeIn;
        fCurrentMusicVolume = volumeIn;
    }
    if (AudioManager::bMainMenuMusic)
        volumeIn = AudioManager::fMainMenuMusicVolume.uValue.f;
    volumeIn = volumeIn * fMasterVolume;
    volumeIn = volumeIn * volumeIn;
#ifndef XENON // DirectShow music
    if (iMediaFlags & 1)
    {
#ifdef VIBLIVION_SDL
        port::MusicSetVolume(volumeIn < 0.01f ? -10000 : (SInt32)((float)log10(volumeIn) * 2000.0));
#else
        if (volumeIn < 0.01f)
            pBasicAudio->put_Volume(-10000);
        else
            pBasicAudio->put_Volume((long)((float)log10(volumeIn) * 2000.0));
#endif
    }
#endif
}
#endif

#ifndef XENON // DirectShow music; the Xbox plays through XAudio
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AB420 XB1.2.1 - PC1.2 0x006AADE0 PC1.1 0x00692570 PC1.0 0x00692360 XB1.0 -.
void AudioManager::MediaPlay()
{
    if (!AudioManager::bMusicEnabled.uValue.b || !(iMediaFlags & 1))
        return;
#ifdef VIBLIVION_SDL
    long lResult = port::MusicPlay((iMediaFlags & 4) != 0) ? 0 : -1;
#else
    IMediaControl* pControl;
    if (pGraphBuilder->QueryInterface(IID_IMediaControl, (void**)&pControl) < 0)
        return;
    IMediaPosition* pPosition;
    if (pGraphBuilder->QueryInterface(IID_IMediaPosition, (void**)&pPosition) >= 0)
        pPosition->put_CurrentPosition(0.0);
    pPosition->Release();
    long lResult = pControl->Run();
    if (iMediaFlags & 4)
        pControl->Pause();
    pControl->Release();
#endif
    if (lResult >= 0)
        iMediaFlags |= 2;
    if ((iMediaFlags & 1) && (!(iMediaFlags & 8) || !(iMediaFlags & 0x10)))
        MediaSetVolume(fCurrentMusicVolume, false);
}
#else
// The Xbox starts the music sound handle (paused if requested) instead of the DirectShow graph.
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246C318 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::MediaPlay()
{
    if (!pMediaHandle || !(iMediaFlags & 1))
        return;
    pMediaHandle->Play(false);
    if (pMediaHandle && (iMediaFlags & 4))
        pMediaHandle->Pause();
    iMediaFlags |= 2;
    if (!(iMediaFlags & 8) && !(iMediaFlags & 0x10))
        MediaSetVolume(fCurrentMusicVolume, false);
    else if (pMediaHandle && (iMediaFlags & 1))
        pMediaHandle->SetVolume(fCurrentMusicVolume);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AE370 XB1.2.1 0x82468870 PC1.2 0x006ADD50 PC1.1 0x006959E0 PC1.0 0x00695690 XB1.0 ?.
TESGameSoundHandle* AudioManager::GetSoundHandle(char* FileName, UInt32 aiSoundType, UInt32 aiID, float afDuration)
{
#ifdef XENON // the audio thread assigns the ID; a given duration overrides the file's
    if (FileName && strcmp(FileName, "") && AudioManager::bSoundEnabled)
    {
        TESGameSound* lookup = 0;
        if (!CreateTESGameSound(&lookup, FileName, aiSoundType, 0))
        {
            if (afDuration > 0.0f)
                lookup->iDurationInMS = (UInt16)(afDuration * 1000.0f);
            AddTESGameSound(lookup, lookup->iSoundID);
            return new TESGameSoundHandle(lookup->iSoundID);
        }
    }
    return 0;
#else
    if (!AudioManager::bSoundEnabled)
        return new TESGameSoundHandle(0);
    if (FileName && strcmp(FileName, ""))
    {
        TESGameSound* lookup = 0;
        if (!CreateTESGameSound(&lookup, FileName, aiSoundType, iNextID++))
        {
            UInt32 uiSoundID = lookup->GetID();
            AddTESGameSound(lookup, uiSoundID);
            UInt32 uiHandleID;
            TESGameSoundHandle* hndl = new TESGameSoundHandle(uiHandleID = lookup->GetID());
            lookup->SetVolume(1.0f);
            return hndl;
        }
    }
    return 0;
#endif
}

#include "TESShared/BSTimer.h"

// Delayed-play message id: 1.0 uses 0, renumbered to 3 in 1.1.
#if OBLIVION_VERSION < OBLIVION_1_1_425
#define AUDIO_MSG_PLAY_AFTER PLAY
#else
#define AUDIO_MSG_PLAY_AFTER PLAY_AFTER
#endif
#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ACAB0 XB1.2.1 - PC1.2 0x006AC490 PC1.1 0x00695290 PC1.0 0x00694F30 XB1.0 -.
HRESULT AudioManager::PlayAfter(UInt32 aiID, UInt32 aiDelay, SInt32 aiPlayFlags)
{
    if (!AudioManager::bSoundEnabled)
        return 0;
    TESGameSound* snd = GetTESGameSoundByID(aiID);
    if (snd)
    {
        UInt32 uiType = snd->GetSoundType();
        snd->SetSoundType(uiType | 0x200);
        SoundMessage* pnewMsg;
        if (bMenuMode)
            pnewMsg = new SoundMessage(AUDIO_MSG_PLAY_AFTER, aiID, -(SInt32)aiDelay, 0, 0);
        else
            pnewMsg = new SoundMessage(AUDIO_MSG_PLAY_AFTER, aiID, appTimer.GetTime() + aiDelay, 0, 0);
        pMessages->AddTail(pnewMsg);
        return 0;
    }
    return 0x80004005;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AB540 XB1.2.1 0x8246BA88 PC1.2 0x006AAF00 PC1.1 0x00694480 PC1.0 0x00694210 XB1.0 ?.
HRESULT AudioManager::Play(UInt32 aiID, bool bLoopPlayback)
{
    TESGameSound* snd = GetTESGameSoundByID(aiID);
    if (!snd || !AudioManager::bSoundEnabled)
        return 0;
    if (!snd->CanPlayNow())
        return 0x80004005;
    snd->VolumeChanged();
    if (bMute && !(snd->GetSoundType() & 0x21 | 4))
    {
        if (bLoopPlayback)
            snd->uiSoundType |= 0x10;
        snd->uiSoundType |= 0x200;
        return 0;
    }
    if (bIsUnderwater && !(snd->GetSoundType() & 0x20))
    {
        snd->SetFrequency(snd->GetFrequency() - *AudioManager::fUnderwaterFrequencyDelta.GetFloatPtr());
#if OBLIVION_VERSION < OBLIVION_1_1_425
        if (snd->GetSoundType() & 0x800) // 1.0 tests the 0x800 type flag
#else
        if (snd->GetSoundType() & 0x1000)
#endif
            return 0;
    }
    if (snd->GetSoundType() & 2)
    {
        NiPoint3 kPos = snd->GetPosition();
        NiPoint3 kDiff = kPos - vListenerPosition;
        snd->SetSilent(NiSqrt(kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z) > snd->GetMaxDist());
    }
    if (!(snd->GetSoundType() & 0x10) && !bLoopPlayback)
        snd->Play(false);
    else
        snd->Play(true);
    return 0;
}

#include "TESShared/BSTimer.h"

// The sound and node maps are instantiated in AudioManager.cpp.

#ifndef XENON // DirectSound/DirectShow; the Xbox plays through XAudio
// Creates the sound system: clears the state, creates the sound and node maps and message lists, creates the
// DirectSound device with priority cooperation, queries the primary buffer's 3D listener and sets its rolloff
// (clamped to 0..10, one when not positive), and reads the default volumes.
// FUNCTION PC1.2.1 0x006ABC80 XB1.2.1 - PC1.2 0x006AB660 PC1.1 0x00694BE0 PC1.0 0x00694910 XB1.0 -.
AudioManager::AudioManager(void* hWnd)
{
    memset(this, 0, sizeof(*this));
    uiLastUpdateTime = appTimer.GetTime();
    bMute = false;
    iNextID = 1000000000;
    pSoundList = new NiTPointerMap<int, TESGameSound*>(0x25);
    pMovingRefrList = new NiTPointerMap<int, AudioMovingObjPtr>(0x25);
    pKillList = new NiTList<unsigned int>;
    TESGameSoundHandle::SetAudioManager(this);
    pMessages = new NiTPointerList<SoundMessage*>;
    bMenuMode = false;
    AudioManager::fUnderwaterFrequencyDelta.uValue.f = 0.0f;
#ifdef VIBLIVION_SDL
    if (port::AudioCreateDevice(&pDirectSound))
        return;
#else
    if (DirectSoundCreate8(0, &pDirectSound, 0))
        return;
#endif
    if (pDirectSound->SetCooperativeLevel((HWND)hWnd, 2) < 0)
        return;
    // The device caps are kept at 0x10; dwSize is set before asking for them.
    pGraphBuilder = 0;
    kCaps.dwSize = sizeof(DSCAPS);
    if (pDirectSound->GetCaps((LPDSCAPS)&this->kCaps) < 0)
        return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    DSBUFFERDESC kDesc;
    memset(&kDesc, 0, sizeof(kDesc));
    kDesc.dwSize = sizeof(DSBUFFERDESC);
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (AudioManager::bUseSoftwareAudio3D.uValue.b)
        iAudioFlags |= 0x80;
    else
#endif
        iAudioFlags |= 1;
    // A second, unchecked caps query into a local whose dwSize is never set.
    DSCAPS kLocalCaps;
    pDirectSound->GetCaps((LPDSCAPS)&kLocalCaps);
#if OBLIVION_VERSION < OBLIVION_1_1_425
    kDesc.dwFlags = ((iAudioFlags & 0x80) ? 0x40 : 0x10) | 0x81;
#else
    kDesc.dwFlags = 0x91;
#endif
#else
    iAudioFlags |= 1;
    DSBUFFERDESC kDesc;
    memset(&kDesc, 0, sizeof(kDesc));
    kDesc.dwSize = sizeof(DSBUFFERDESC);
    // A second, unchecked caps query into a local whose dwSize is never set.
    DSCAPS kLocalCaps;
    pDirectSound->GetCaps((LPDSCAPS)&kLocalCaps);
    kDesc.dwFlags = 0x91;
#endif
    if (pDirectSound->CreateSoundBuffer(&kDesc, &pPrimaryBuffer, 0) < 0)
        return;
    IDirectSoundBuffer* pPrimary = pPrimaryBuffer;
    if (pPrimary->QueryInterface(IID_IDirectSound3DListener, (void**)&pListener) < 0)
        return;
    pListener->SetPosition(FLT_MAX, FLT_MAX, FLT_MAX, 0);
    if (*AudioManager::fDSoundRolloffFactor.GetFloatPtr() > 10.0f)
        AudioManager::fDSoundRolloffFactor.uValue.f = 10.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    else if (*AudioManager::fDSoundRolloffFactor.GetFloatPtr() < 0.0f)
#else
    if (*AudioManager::fDSoundRolloffFactor.GetFloatPtr() < 0.0f)
#endif
        AudioManager::fDSoundRolloffFactor.uValue.f = 1.0f;
    pListener->SetRolloffFactor(*AudioManager::fDSoundRolloffFactor.GetFloatPtr(), 0);
    bIsUnderwater = false;
    pBasicAudio = 0;
    if (kLocalCaps.dwMaxHw3DStreamingBuffers)
        iAudioFlags |= 4;
    pUnderwaterSound = 0;
    uiLastPositionUpdate = appTimer.GetTime();
    iMediaType = 0;
    CoInitialize(0);
    iMediaFlags = 0;
    fMasterVolume = AudioManager::fDefaultMasterVolume.GetFloat();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    fMusicVolume = AudioManager::fDefaultMusicVolume.uValue.f;
    fCurrentMusicVolume = fMusicVolume;
#else
    float fMusic = *AudioManager::fDefaultMusicVolume.GetFloatPtr();
    fMusicVolume = fMusic;
    fCurrentMusicVolume = fMusic;
#endif
    fEffectsVolume = *AudioManager::fDefaultEffectsVolume.GetFloatPtr();
    fFootVolume = AudioManager::fDefaultFootVolume.GetFloat();
    fVoiceVolume = AudioManager::fDefaultVoiceVolume.GetFloat();
    queuedVolume = 0.0f;
    iLastRegionUpdate = appTimer.GetTime();
}
#else
void SetThreadName(DWORD dwThreadID, const char* szThreadName);

// Creates the sound system: clears the state, starts XAudio and X3DAudio, creates the sound and node maps, the
// double-buffered message and region lists and their lock, reads the default volumes and starts the audio thread
// on hardware thread 5.
// FUNCTION PC1.2.1 - XB1.2.1 0x82467C98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
AudioManager::AudioManager(void* hWnd)
{
    memset(this, 0, sizeof(*this));
    if (!AudioManager::bSoundEnabled.uValue.b)
        return;
    bMute = false;
    iNextID = 1000000000;
    uiLastUpdateTime = appTimer.GetTime();
    pSoundList = new NiTPointerMap<int, TESGameSound*>(0x25);
    pMovingRefrList = new NiTPointerMap<int, AudioMovingObjPtr>(0x25);
    bMenuMode = false;
    bIsUnderwater = false;
    TESGameSoundHandle::SetAudioManager(this);
    XAUDIOENGINEINIT kInit = { 0 };
    kInit.MaxVoiceChannelCount = 6;
    kInit.pEffectTable = &XAudioDefaultEffectTable;
    XAudioInitialize(&kInit);
    X3DAudioInitialize(SPEAKER_XBOX, X3DAUDIO_SPEED_OF_SOUND, kX3DInstance);
    fMasterVolume = AudioManager::fDefaultMasterVolume.uValue.f;
    fFootVolume = AudioManager::fDefaultFootVolume.uValue.f;
    float fMusic = AudioManager::fDefaultMusicVolume.uValue.f;
    fMusicVolume = fMusic;
    fCurrentMusicVolume = fMusic;
    fEffectsVolume = AudioManager::fDefaultEffectsVolume.uValue.f;
    fVoiceVolume = AudioManager::fDefaultVoiceVolume.uValue.f;
    iMessageListIndex = 0;
    pMessages[0] = new NiTPointerList<SoundMessage*>;
    pMessages[1] = new NiTPointerList<SoundMessage*>;
    pActiveRegionSoundList[0] = new NiTList<unsigned int>;
    pActiveRegionSoundList[1] = new NiTList<unsigned int>;
    bRegionListUpdate = false;
    iActiveRegionListIndex = 0;
    MediaSetVolume(fCurrentMusicVolume, true);
    pMessageCritSection = new BSCriticalSection;
    DWORD dwThreadID;
    m_hAudioStreamThread = CreateThread(0, 0, AudioUpdateThreadProc, this, CREATE_SUSPENDED, &dwThreadID);
    XSetThreadProcessor(m_hAudioStreamThread, 5);
    ResumeThread(m_hAudioStreamThread);
    SetThreadName(dwThreadID, "AudioUpdate");
    pMediaHandle = 0;
    uiLastPositionUpdate = GetTickCount();
    BuildMediaFileList();
}
#endif

// Creates a sound from a sound form by editor ID: builds "data\sound\<file>", creates the game sound (with a new
// ID, or the form's ID when not already playing), applies the form's attenuation distances, static attenuation and
// frequency adjustment, and returns a handle to it.
#ifdef XENON // the audio thread assigns copies their ID and owns the sound list
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ADE50 XB1.2.1 0x82468A08 PC1.2 0x006AD830 PC1.1 0x006954E0 PC1.0 0x00695190 XB1.0 ?.
TESGameSoundHandle* AudioManager::GetSoundHandleByEditorName(const char* aiID, UInt32 aiSoundType, bool abAllowCopy)
{
    TESGameSound* pSound = 0;
    if (!AudioManager::bSoundEnabled)
        return 0;
    TESSound* pForm = (TESSound*)pDataHandler->GetSound(aiID);
    if (!pForm)
        return 0;
    if (pForm->GetData().iFlags & 0x80)
        aiSoundType |= 0x40;
    char acPath[0x104];
    strcpy(acPath, "D:\\data\\sound\\");
    const char* pcPath = pForm->GetFilename();
    if (!pcPath)
        pcPath = "";
    strcat(acPath, pcPath);
    UInt32 uiID = pForm->GetFormID();
    if (abAllowCopy)
        uiID = 0;
    else if (IsValid(uiID))
        return 0;
    if (CreateTESGameSound(&pSound, acPath, aiSoundType, uiID))
        return 0;
    float fBeginTime = pForm->GetEndTime() * 0.09375;
    pSound->SetBeginTime(fBeginTime);
    float fEndTime = pForm->GetStartTime() * 0.09375;
    pSound->SetEndTime(fEndTime);
    if (pForm->GetData().iMax && pForm->GetData().iMin)
        pSound->SetMinMax((float)(pForm->GetData().iMin * 5), (float)(pForm->GetData().iMax * 100));
    pSound->SetStaticAttenuation(pForm->GetData().iAttenuation);
    TESGameSoundHandle* pHandle = new TESGameSoundHandle(pSound->GetID());
    ComposeMessage(ADD_SOUND_TO_LIST, pSound->GetID(), 0, (SInt32)pSound, 0);
    SetVolumeF(pSound->GetID(), 1.0f);
    kSoundStatusMap.SetAt(pSound->GetID(), new AudioSoundStatus(pSound->iSoundID, pSound->frealVolume,
        pSound->uiSoundType, pSound->iDurationInMS));
    return pHandle;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ADE50 XB1.2.1 0x82468A08 PC1.2 0x006AD830 PC1.1 0x006954E0 PC1.0 0x00695190 XB1.0 ?.
TESGameSoundHandle* AudioManager::GetSoundHandleByEditorName(const char* aiID, UInt32 aiSoundType, bool abAllowCopy)
{
    if (!AudioManager::bSoundEnabled)
        return new TESGameSoundHandle(0);
    TESGameSound* pGame;
    TESSound* pForm;
    {
    TESGameSound* pSound = 0;
    pForm = (TESSound*)pDataHandler->GetSound(aiID);
    if (!pForm)
        return 0;
    char acPath[0x104];
    strcpy(acPath, "data\\sound\\");
    const char* pcFile = ((TESSoundFile*)pForm)->GetSoundFile();
    if (!pcFile)
        return 0;
    strcat(acPath, pcFile);
    UInt32 uiID = pForm->GetFormID();
    if (abAllowCopy)
        uiID = iNextID++;
    else if (GetTESGameSound(uiID))
        return 0;
    if (CreateTESGameSound(&pSound, acPath, aiSoundType, uiID))
        return 0;
    pGame = pSound;
    }
    if (pForm->GetData().iMax && pForm->GetData().iMin)
        pGame->SetMinMax((float)(pForm->GetData().iMin * 5), (float)(pForm->GetData().iMax * 100));
    pGame->SetStaticAttenuation(pForm->GetData().iAttenuation);
    pGame->SetName((char*)aiID);
    AddTESGameSound(pGame, pGame->iSoundID);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fBeginTime = pForm->GetEndTime() * 0.09375f;
    pGame->SetBeginTime(fBeginTime);
    float fEndTime = pForm->GetStartTime() * 0.09375f;
#else
    float fBeginTime = pForm->GetEndTime() * 0.09375;
    pGame->SetBeginTime(fBeginTime);
    float fEndTime = pForm->GetStartTime() * 0.09375;
#endif
    pGame->SetEndTime(fEndTime);
    pGame->SetVolumeF(1.0f);
    return new TESGameSoundHandle(pGame->GetID());
}
#endif

// Returns a handle to the sound of a sound form: the playing sound of that ID unless a new instance is wanted,
// else a new game sound made from the form's file with its frequency adjustment, attenuation distances and static
// attenuation.
#ifdef XENON // always a new game sound, handed to the audio thread
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AE0A0 XB1.2.1 0x82468560 PC1.2 0x006ADA80 PC1.1 0x00695710 PC1.0 0x006953C0 XB1.0 ?.
TESGameSoundHandle* AudioManager::GetSoundHandle(UInt32 aiID, UInt32 aiSoundType, bool abAllowCopy)
{
    if (!AudioManager::bSoundEnabled)
        return 0;
    TESGameSound* lookup = 0;
    TESSound* info = pDataHandler->GetSound(aiID);
    if (!info)
        return 0;
    if (info->GetData().iFlags & 0x10)
        aiSoundType |= 0x10;
    if (info->GetData().iFlags & 0x80)
        aiSoundType |= 0x40;
    if (abAllowCopy)
        aiID = iNextID++;
    else if (IsValid(aiID))
        return 0;
    char fileName[0x104];
    strcpy(fileName, "D:\\data\\sound\\");
    const char* pcPath = info->GetFilename();
    if (!pcPath)
        pcPath = "";
    strcat(fileName, pcPath);
    if (CreateTESGameSound(&lookup, fileName, aiSoundType, aiID))
        return 0;
    float fBeginTime = info->GetEndTime() * 0.09375;
    lookup->SetBeginTime(fBeginTime);
    float fEndTime = info->GetStartTime() * 0.09375;
    lookup->SetEndTime(fEndTime);
    if (info->GetData().iMax && info->GetData().iMin)
        lookup->SetMinMax((float)(info->GetData().iMin * 5), (float)(info->GetData().iMax * 100));
    AddTESGameSound(lookup, lookup->iSoundID);
    TESGameSoundHandle* hndl = new TESGameSoundHandle(lookup->GetID());
    SetStaticAttenuation(lookup->GetID(), info->GetData().iAttenuation);
    SetVolumeF(lookup->GetID(), 1.0f);
    return hndl;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AE0A0 XB1.2.1 0x82468560 PC1.2 0x006ADA80 PC1.1 0x00695710 PC1.0 0x006953C0 XB1.0 ?.
TESGameSoundHandle* AudioManager::GetSoundHandle(UInt32 aiID, UInt32 aiSoundType, bool abAllowCopy)
{
    if (!AudioManager::bSoundEnabled)
        return new TESGameSoundHandle(0);
    TESGameSound* lookup = GetTESGameSoundByID(aiID);
    if (!lookup || abAllowCopy)
    {
        TESSound* info = pDataHandler->GetSound(aiID);
        if (!info || !((TESSoundFile*)info)->cSoundFile.Length())
            return 0;
        TESSound::SOUND_DATA2 kData = info->GetData();
        if (kData.iFlags & 0x10)
            aiSoundType |= 0x10;
        char fileName[0x104];
        strcpy(fileName, "data\\sound\\");
        strcat(fileName, ((TESSoundFile*)info)->GetSoundFile());
        if (abAllowCopy)
            aiID = iNextID++;
        if (CreateTESGameSound(&lookup, fileName, aiSoundType, aiID))
            return 0;
        lookup->SetName((char*)info->GetFormEditorID());
        AddTESGameSound(lookup, lookup->iSoundID);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fBeginTime = info->GetEndTime() * 0.09375f;
        lookup->SetBeginTime(fBeginTime);
        float fEndTime = info->GetStartTime() * 0.09375f;
#else
        float fBeginTime = info->GetEndTime() * 0.09375;
        lookup->SetBeginTime(fBeginTime);
        float fEndTime = info->GetStartTime() * 0.09375;
#endif
        lookup->SetEndTime(fEndTime);
        if (info->GetData().iMax && info->GetData().iMin)
            lookup->SetMinMax((float)(info->GetData().iMin * 5), (float)(info->GetData().iMax * 100));
        lookup->SetStaticAttenuation(info->GetData().iAttenuation);
        lookup->SetVolume(1.0f);
        return new TESGameSoundHandle(lookup->GetID());
    }
    return new TESGameSoundHandle(lookup->iSoundID);
}
#endif

#ifndef XENON // DirectShow music; the Xbox plays through XAudio
// Starts a music track: the given file, else a random track of the music type (the current cell's music type when
// none is given). A death or success track only plays once over the battle music; a track already playing is kept.
// The track is loaded into a new DirectShow graph, its event interface queried, and the music volume applied.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AB160 XB1.2.1 - PC1.2 0x006AAB20 PC1.1 0x00693020 PC1.0 0x00692E00 XB1.0 -.
bool AudioManager::MediaOpen(UInt16 aiMusicType, char* apFileName, bool bForce)
{
    if (!AudioManager::bMusicEnabled.uValue.b)
        return false;
    if (strstr(mediaFilename, "death") && aiMusicType == 0xFFFF && !bForce)
        return false;
    if (strstr(mediaFilename, "success") && iMediaType == 8)
    {
        iMediaType = aiMusicType;
        return false;
    }
    if (iMediaType == 8 && !(iMediaFlags & 2) && !apFileName)
        apFileName = mediaFilename;
    if (iMediaType == 4 && aiMusicType == 8)
        iMediaType = 0;
    if (((iMediaType == 8 || iMediaType == 4) && aiMusicType != 0xFFFF) || iMediaType == aiMusicType)
    {
        if (iMediaFlags & 2)
            return false;
    }
    if (iMediaType != 8 && iMediaType != 4 && aiMusicType == 0xFFFF)
        return false;
    char filename[0x200];
    if (apFileName)
        strcpy(filename, apFileName);
    else
    {
        if (aiMusicType == 0xFFFF)
            aiMusicType = tes->GetCurrentCell() ? tes->GetCurrentCell()->GetMusicType(0) : 0;
        if (!GetMediaFileName(filename, aiMusicType))
            return false;
    }
#ifdef VIBLIVION
    if (port::AccessReadFile(filename, 0) == -1)
#else
    if (_access(filename, 0) == -1)
#endif
        return false;
    if (iMediaType != 8 && !strcmp(mediaFilename, filename))
        return false;
    MediaClose();
#ifdef VIBLIVION_SDL
    // The graph pointers only flag that a track was opened; the calls go to port::Music*.
    pGraphBuilder = (IGraphBuilder*)port::MusicHandle();
    pBasicAudio = (IBasicAudio*)port::MusicHandle();
    if (port::MusicOpen(filename))
#else
    if (CoCreateInstance(CLSID_FilterGraph, 0, CLSCTX_INPROC_SERVER, IID_IGraphBuilder,
            (void**)&pGraphBuilder) < 0)
        return false;
    wchar_t awcPath[0x104];
    MultiByteToWideChar(CP_ACP, 0, filename, -1, awcPath, 0x104);
    if (((IGraphBuilder*)pGraphBuilder)->RenderFile(awcPath, 0) >= 0)
#endif
    {
#ifndef VIBLIVION_SDL
        pGraphBuilder->QueryInterface(IID_IBasicAudio, (void**)&pBasicAudio);
#endif
        if (!(iMediaFlags & 0x18))
            MediaSetVolume(fCurrentMusicVolume, false);
        strcpy(mediaFilename, filename);
        iMediaFlags |= 1;
        iMediaType = aiMusicType;
#ifdef VIBLIVION
        FpsUnlock::CountAudio(FpsUnlock::AUDIO_MUSIC_OPENED);
#endif
        return true;
    }
#ifdef VIBLIVION
    FpsUnlock::CountAudio(FpsUnlock::AUDIO_MUSIC_FAILED);
#endif
    return false;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246BDC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool AudioManager::MediaOpen(UInt16 aiMusicType, char* apFileName, bool bForce)
{
    if (aiMusicType == 0xFFFF)
    {
        if (iMediaType == 8 || iMediaType == 4)
        {
            if (iMediaType == 8 && iQueuedMusicType == 4)
                iMediaType = iQueuedMusicType;
            else if (pPlayer && pPlayer->GetParentCell())
                iMediaType = pPlayer->GetParentCell()->GetMusicType(0);
            else
                iMediaType = 0;
            mediaFilename[0] = 0;
            MediaClose();
        }
        return false;
    }
    if ((strstr(mediaFilename, "success") || strstr(mediaFilename, "death")) && iMediaType == 8 && !bForce)
        return false;
    if (bAudioEmbargo)
    {
        if (aiMusicType == 8)
        {
            if (apFileName)
                strcpy(mediaFilename, apFileName);
            iMediaType = aiMusicType;
        }
        else if (aiMusicType != iMediaType)
            MediaQueue(aiMusicType, 0, 1.0f);
        return false;
    }
    char filename[0x200];
    if (apFileName)
        strcpy(filename, apFileName);
    else
    {
        if ((iMediaType == 8 || iMediaType == 4) && (iMediaFlags & 2))
            return false;
        if (iMediaType == aiMusicType && (iMediaFlags & 2))
            return false;
        if (aiMusicType != 8 && !GetMediaFileName(mediaFilename, aiMusicType))
            return false;
    }
    if (aiMusicType == iMediaType && aiMusicType == 8 && (iMediaFlags & 2))
        return false;
    if (apFileName)
        strcpy(mediaFilename, filename);
    char acPath[0x104];
    if (_strnicmp(mediaFilename, "d:\\", 3))
        sprintf(acPath, "D:\\%s", mediaFilename);
    else
        strcpy(acPath, mediaFilename);
    char* pExtension = acPath + strlen(acPath) - 3;
    if (!_stricmp(pExtension, "mp3"))
        strcpy(pExtension, "xma");
    if (pXFileCache->IsEntryCached(acPath))
    {
        strcat(strcpy(mediaFilename, "cache:\\"), acPath + 3);
    }
    MediaClose();
    wchar_t awcPath[0x104];
    MultiByteToWideChar(CP_ACP, 0, mediaFilename, -1, awcPath, 0x104);
    pMediaHandle = GetSoundHandle(mediaFilename, 0x921, 0, 0.0f);
    iMediaFlags |= 1;
    if (!(iMediaFlags & 8) && !(iMediaFlags & 0x10))
        MediaSetVolume(fCurrentMusicVolume, false);
    else if (pMediaHandle)
        pMediaHandle->SetVolume(fCurrentMusicVolume);
    iMediaType = aiMusicType;
    return true;
}
#endif

#include "TESShared/BSTimer.h"

// Fades the music over to a new track of a type: records the fade start, end and the new type, and unless the
// music is paused fades the current volume out and starts the track (muted, to fade in) before resuming the music.
// While paused only a change of type is recorded.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ACD10 XB1.2.1 0x8246C1F0 PC1.2 0x006AC6F0 PC1.1 0x006932E0 PC1.0 0x006930B0 XB1.0 ?.
void AudioManager::MediaQueue(UInt16 aiMusicType, UInt16 aiTransitionType, float afvolume)
{
    startQueueTime = appTimer.GetTime();
    stopQueueTime = startQueueTime + 0x6A4;
    iQueuedMusicType = aiMusicType;
    if (!(iMediaFlags & 2))
    {
        iMediaFlags = (iMediaFlags & ~8) | 0x10;
        queuedVolume = fMusicVolume;
        fCurrentMusicVolume = 0.0f;
        MediaOpen(aiMusicType, 0, false);
        MediaPlay();
    }
    else if (iMediaType != aiMusicType)
    {
        iMediaFlags |= 8;
        queuedVolume = fMusicVolume;
    }
}

#ifndef XENON // DirectShow music; the Xbox plays through XAudio
// Updates the music each frame. With no track loaded it fades in the music of the player's cell (or the battle
// music). Otherwise it steps the fade out of the old track and starts the queued one, steps the fade in, or eases
// the volume toward the music volume; it then starts the cell's music when nothing plays, handles the end of the
// track, and switches to the battle music when the player enters combat and back when it ends.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AD030 XB1.2.1 - PC1.2 0x006ACA10 PC1.1 0x00693620 PC1.0 0x006933E0 XB1.0 -.
void AudioManager::MediaUpdate()
{
    if (!AudioManager::bMusicEnabled.uValue.b)
        return;
    if (!pGraphBuilder)
    {
        TESObjectCELL* pcurrCell = pPlayer->GetParentCell();
        if (!pcurrCell)
            return;
        if (!pcurrCell->GetInterior())
        {
            float* pfPos = ((float*)&pPlayer->GetLocationOnReference());
            pcurrCell = pDataHandler->GetCellFromWorldCoord(pfPos[0], pPlayer->GetLocationOnReference().y, pcurrCell->GetWorldSpace(), 0);
        }
        if (iMediaType != 4 && pcurrCell)
            MediaQueue(pcurrCell->GetMusicType(0), 0, fMusicVolume);
        else
        {
            MediaOpen(4, 0, false);
            MediaPlay();
        }
        return;
    }
    IMediaEvent* pEvent;
    long lCode;
    LONG_PTR lParam1;  // == long on x86
    LONG_PTR lParam2;
    UInt32 icurrentTime = appTimer.GetTime();
    float fcurrPct = (float)(icurrentTime - startQueueTime) / 1700.0f;
    if (fcurrPct < 0.0f)
        fcurrPct = 0.0f;
    else if (fcurrPct > 1.0f)
        fcurrPct = 1.0f;
#ifndef VIBLIVION_SDL
    if (!pBasicAudio)
        pGraphBuilder->QueryInterface(IID_IBasicAudio, (void**)&pBasicAudio);
#endif
    if (iMediaFlags & 8)
    {
        // Fading the old track out.
        if (fCurrentMusicVolume < 0.05f)
        {
            iMediaFlags = (iMediaFlags & ~8) | 0x10;
            MediaOpen(iQueuedMusicType, 0, false);
            MediaPlay();
        }
        else if (iMediaFlags & 1)
        {
            if (fcurrPct > 0.5f)
                fCurrentMusicVolume = 0.0f;
            else
                fCurrentMusicVolume = fMusicVolume - (fcurrPct * 2) * fMusicVolume;
            MediaSetVolume(fCurrentMusicVolume, false);
        }
        else
            iMediaFlags &= ~8;
    }
    else if ((iMediaFlags & 1) && (iMediaFlags & 0x10))
    {
        // Fading the new track in.
        if (fCurrentMusicVolume >= queuedVolume)
            iMediaFlags &= ~0x10;
        else
        {
            if (icurrentTime > stopQueueTime)
                fCurrentMusicVolume = fMusicVolume;
            else
                fCurrentMusicVolume = ((fcurrPct - 0.5f) * 2) * fMusicVolume;
            MediaSetVolume(fCurrentMusicVolume, false);
        }
    }
    else if (!(iMediaFlags & 1))
    {
        TESObjectCELL* pcurrCell = pPlayer->GetParentCell();
        if (pcurrCell)
        {
            if (!pcurrCell->GetInterior())
            {
                float* pfPos = ((float*)&pPlayer->GetLocationOnReference());
                pcurrCell = pDataHandler->GetCellFromWorldCoord(pfPos[0], pPlayer->GetLocationOnReference().y, pcurrCell->GetWorldSpace(), 0);
            }
            if (strstr(mediaFilename, "death"))
                iMediaType = 0;
            if (iMediaType != 4 && pcurrCell)
                MediaQueue(pcurrCell->GetMusicType(0), 0, 1.0f);
            else
            {
                MediaOpen(4, 0, false);
                MediaPlay();
            }
        }
    }
    else
    {
        if (fCurrentMusicVolume != fMusicVolume)
        {
            // Easing the volume toward the music volume.
            float fDiff = fabs(fMusicVolume - fCurrentMusicVolume);
            if (fDiff < 0.02f)
                fCurrentMusicVolume = fMusicVolume;
            else if (fMusicVolume > fCurrentMusicVolume)
                fCurrentMusicVolume = fCurrentMusicVolume + 0.02f;
            else
                fCurrentMusicVolume = fCurrentMusicVolume - 0.02f;
            MediaSetVolume(fCurrentMusicVolume, false);
        }
    }
    if (!(iMediaFlags & 0x1A))
    {
        MediaQueue(iMediaType, 0, 1.0f);
        return;
    }
    if (iMediaFlags & 1)
    {
        // Handles the events of the track, its end among them.
#ifdef VIBLIVION_SDL
        if (port::MusicTakeFinished())
            MediaStop();
#else
        if (pGraphBuilder->QueryInterface(IID_IMediaEvent, (void**)&pEvent) >= 0)
        {
            while (pEvent->GetEvent(&lCode, &lParam1, &lParam2, 0) >= 0)
            {
                switch (lCode)
                {
                case 1:
                case 2:
                case 3:
                    MediaStop();
                }
                pEvent->FreeEventParams(lCode, lParam1, lParam2);
            }
            pEvent->Release();
        }
#endif
    }
    if (iMediaType == 4 && !pPlayer->IsPlayerCharacterInCombat(false))
    {
        MediaOpen(0xFFFF, 0, false);
        return;
    }
    if (iMediaType != 4 && iMediaType != 8 && pPlayer->IsPlayerCharacterInCombat(true))
    {
        if (MediaOpen(4, 0, false))
            MediaPlay();
    }
}
#else
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246C410 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::MediaUpdate()
{
    if (!pMediaHandle)
    {
        TESObjectCELL* pcurrCell = pPlayer->GetParentCell();
        if (iMediaType == 8)
        {
            if (!bAudioEmbargo && MediaOpen(8, mediaFilename, false))
                MediaPlay();
            return;
        }
        if (!pcurrCell)
            return;
        if (!pcurrCell->GetInterior())
        {
            pcurrCell = pDataHandler->GetCellFromWorldCoord(pPlayer->GetLocationOnReference().x, pPlayer->GetLocationOnReference().y,
                pcurrCell->GetWorldSpace(), 0);
        }
        if (iMediaType != 4 && pcurrCell)
            MediaQueue(pcurrCell->GetMusicType(0), 0, fMusicVolume);
        else
        {
            MediaOpen(4, 0, false);
            MediaPlay();
        }
        return;
    }
    if (!pMediaHandle->IsValid())
    {
        iMediaFlags &= ~2;
        if (iMediaType == 8 && (strstr(mediaFilename, "death") || strstr(mediaFilename, "success")))
        {
            if (pPlayer->GetParentCell())
                iMediaType = pPlayer->GetParentCell()->GetMusicType(0);
            else
                iMediaType = 0;
        }
    }
    if (iMediaFlags & 8)
    {
        // Fading the old track out.
        if (fCurrentMusicVolume <= 0.2f)
        {
            iMediaFlags = (iMediaFlags & ~8) | 0x10;
            MediaOpen(iQueuedMusicType, 0, false);
            MediaPlay();
            iQueuedMusicType = 0;
        }
        else if (pMediaHandle && (iMediaFlags & 1))
        {
            fCurrentMusicVolume = fCurrentMusicVolume - 0.05f;
            pMediaHandle->SetVolume(fCurrentMusicVolume);
        }
        else if (!(iMediaFlags & 1))
            iMediaFlags &= ~8;
    }
    else if (pMediaHandle && (iMediaFlags & 1) && (iMediaFlags & 0x10))
    {
        // Fading the new track in.
        if (fCurrentMusicVolume >= fCurrentMusicVolume)
            iMediaFlags &= ~0x10;
        else
        {
            fCurrentMusicVolume = fCurrentMusicVolume + 0.05f;
            fCurrentMusicVolume = fCurrentMusicVolume > 1.0f ? 1.0f : fCurrentMusicVolume;
            pMediaHandle->SetVolume(fCurrentMusicVolume);
        }
    }
    else if (!(iMediaFlags & 1))
    {
        TESObjectCELL* pcurrCell = pPlayer->GetParentCell();
        if (pcurrCell)
        {
            if (!pcurrCell->GetInterior())
            {
                pcurrCell = pDataHandler->GetCellFromWorldCoord(pPlayer->GetLocationOnReference().x, pPlayer->GetLocationOnReference().y,
                    pcurrCell->GetWorldSpace(), 0);
            }
            if (iMediaType != 4 && pcurrCell)
                MediaQueue(pcurrCell->GetMusicType(0), 0, 1.0f);
            else
            {
                MediaOpen(4, 0, false);
                MediaPlay();
            }
        }
    }
    else
    {
        if (fCurrentMusicVolume != fMusicVolume)
        {
            // Easing the volume toward the music volume.
            float fcurrPct = fabs(fMusicVolume - fCurrentMusicVolume);
            if (fcurrPct < 0.05f)
                fCurrentMusicVolume = fMusicVolume;
            else if (fMusicVolume > fCurrentMusicVolume)
                fCurrentMusicVolume = fCurrentMusicVolume + 0.05f;
            else
                fCurrentMusicVolume = fCurrentMusicVolume - 0.05f;
            MediaSetVolume(fCurrentMusicVolume, false);
        }
    }
    if (!(iMediaFlags & 2) && !(iMediaFlags & 8) && !(iMediaFlags & 0x10))
    {
        if (iQueuedMusicType == 4 && MediaOpen(4, 0, false))
        {
            MediaPlay();
            iMediaFlags &= ~0x10;
            return;
        }
        MediaQueue(iMediaType, 0, 1.0f);
        return;
    }
    if (iMediaType == 4 && !pPlayer->IsPlayerCharacterInCombat(false))
    {
        iQueuedMusicType = 0;
        MediaOpen(0xFFFF, 0, false);
    }
    else if (iMediaType != 4 && iMediaType != 8 && pPlayer->IsPlayerCharacterInCombat(true))
    {
        if (MediaOpen(4, 0, false))
            MediaPlay();
    }
    if (!bAudioEmbargo && iMediaType != 8 && iMediaType != 4 && pPlayer->GetParentCell()
        && pPlayer->GetParentCell()->GetMusicType(0) != iMediaType)
        MediaQueue(pPlayer->GetParentCell()->GetMusicType(0), 0, 1.0f);
}
#endif

#include "TESShared/BSTimer.h"
#include "TESShared/GlobalFunc.h"

void (SendProgramFlowMessage)(const char* fmt, ...);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#else
#endif

// Updates the sound system each frame. A menu that pauses the game (or the caller) mutes the pSoundList and unmutes them
// after, updating the music on a change; while paused, the paused pSoundList that stopped are deleted. Otherwise, at most
// every 30 ms, the listener is moved, the node pSoundList follow their nodes and the queued messages run: fade-ins and
// fade-outs step their attenuation on a log scale, and a voice start corrects a voice that is off by too much. Out of
// interiors the player's region pSoundList are started every half second when their hours (and weather) allow, by chance
// for one-shot pSoundList at a random spot near the player. Then every sound is silenced beyond its distance (a quarter
// of it underwater), faded in or out by its hours, and stopped pSoundList are removed.

#ifndef XENON // DirectSound 3D listener; the Xbox plays through XAudio
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AE860 XB1.2.1 - PC1.2 0x006AE240 PC1.1 0x00695F10 PC1.0 0x00695BC0 XB1.0 -.
HRESULT AudioManager::UpdateAudio(bool abIsInMenuMode, bool abDialogMenu)
{
    TESGameSound* ptesSound = 0;
    void* mapIt;
    SInt32 ikey;
    if (!pDirectSound || !AudioManager::bSoundEnabled)
        return 0;
    if ((MoviePlayer::GetPlaying() && !MoviePlayer::GetPlayingBackground()) || Interface::GetTopMenuID() == 0x3EF)
        abIsInMenuMode = true;
    if (!bMenuMode && abIsInMenuMode)
        Mute();
    else if (bMenuMode && !abIsInMenuMode)
        UnMute();
    else if (abIsInMenuMode && (bMenuMode || abDialogMenu))
        MediaUpdate();
    bMenuMode = abIsInMenuMode;
    if (abIsInMenuMode && !abDialogMenu)
    {
        mapIt = pSoundList->GetFirstPos();
        while (mapIt)
        {
            pSoundList->GetNext(mapIt, ikey, ptesSound);
            if ((ptesSound->GetSoundType() & 0x100) && (ptesSound->GetSoundType() & 0x21) && !ptesSound->IsPlaying())
            {
                pKillList->AddHead(ikey);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                // 1.2 change: dead sounds are no longer dropped from the moving reference list here.
                pMovingRefrList->RemoveAt(ikey);
#endif
            }
        }
        while (!pKillList->IsEmpty())
            DeleteTESGameSound(pKillList->RemoveHead());
        return 0;
    }
    if (!abDialogMenu)
    {
        float fNow = (float)appTimer.GetTime();
        SInt32 itimeDelta = (SInt32)(fNow - (float)uiLastUpdateTime);
        if (itimeDelta >= 1 && itimeDelta <= 0x1D)
            return 0;
        uiLastUpdateTime = (UInt32)fNow;
    }
    float fZ = vListenerPosition.y / 69.98999786376953;
    float fY = vListenerPosition.z / 69.98999786376953;
    float fX = vListenerPosition.x / 69.98999786376953;
    pListener->SetPosition(fX, fY, fZ, 1);
    pListener->SetOrientation(vListenerOrientationFront.x, vListenerOrientationFront.z, vListenerOrientationFront.y,
        vListenerOrientationTop.x, vListenerOrientationTop.z, vListenerOrientationTop.y, 1);
    pListener->CommitDeferredSettings();
    UpdateSoundPositions();

    if (pMessages->GetSize())
    {
        NiTListItem<SoundMessage*>* pItem = pMessages->GetHeadPos();
        while (pItem)
        {
            NiTListItem<SoundMessage*>* pPrev = pItem->m_pkPrev;
            SoundMessage* pMessage = pItem->m_element;
            switch (pMessage->msg)
            {
            case 7:
            {
                // Fade out.
                TESGameSound* ptesSound = GetTESGameSoundByID(pMessage->iID);
                if (!ptesSound)
                    break;
                if (appTimer.GetTime() < pMessage->ipData2.iData && ptesSound->GetSystemAttenuation() < 10000)
                {
                    float fLeft = (float)(pMessage->ipData2.iData - appTimer.GetTime()) / (float)(UInt32)(pMessage->ipData2.iData - pMessage->iData);
                    float fLog = log10(fLeft);
                    SInt32 iAttenuation = (SInt32)(fLog * -2000.0);
                    if (iAttenuation >= 10000)
                        iAttenuation = 10000;
                    ptesSound->SetSystemAttenuation((UInt16)iAttenuation);
                    break;
                }
                ptesSound->Stop();
                ptesSound->SetSystemAttenuation(10000);
                ptesSound->SetFading(0);
                pMessages->RemovePos(pItem);
                delete pMessage;
                if (pPrev)
                    pItem = pPrev->m_pkNext;
                else
                    pItem = pMessages->GetHeadPos();
                break;
            }
            case 8:
            {
                // Fade in.
                TESGameSound* ptesSound = GetTESGameSoundByID(pMessage->iID);
                if (!ptesSound)
                    break;
                if (!ptesSound->IsPlaying())
                {
                    ptesSound->SetSystemAttenuation(10000);
                    ptesSound->Play((bool)((ptesSound->GetSoundType() >> 4) & 1));
                }
                if (appTimer.GetTime() < pMessage->ipData2.iData && ptesSound->GetSystemAttenuation())
                {
                    float fLeft = (float)(pMessage->ipData2.iData - appTimer.GetTime()) / (float)(UInt32)(pMessage->ipData2.iData - pMessage->iData);
                    float fLog = log10(1.0f - fLeft);
                    SInt32 iAttenuation = (SInt32)(fLog * -2000.0);
                    if (iAttenuation >= 10000)
                        iAttenuation = 10000;
                    ptesSound->SetSystemAttenuation((UInt16)iAttenuation);
                    break;
                }
                ptesSound->SetSystemAttenuation(0);
                ptesSound->SetFading(0);
                pMessages->RemovePos(pItem);
                delete pMessage;
                if (pPrev)
                    pItem = pPrev->m_pkNext;
                else
                    pItem = pMessages->GetHeadPos();
                break;
            }
            case AUDIO_MSG_PLAY_AFTER:
                // Voice start: a negative start is a delay from now.
                if ((SInt32)pMessage->iData < 0)
                {
                    pMessage->iData = appTimer.GetTime() - pMessage->iData;
                    break;
                }
                if (appTimer.GetTime() < pMessage->iData - 20)
                    break;
                if (TESGameSound* pSnd = GetTESGameSound(pMessage->iID))
                {
                    SInt32 iOff = pMessage->iData - appTimer.GetTime();
                    if (iOff > 45 || iOff < -125)
                    {
                        SendProgramFlowMessage("Voice was off by %i milliseconds, attempting to correct", iOff);
                        if (IDirectSoundBuffer* pBuffer = pSnd->GetBuffer())
                        {
                            DWORD icurrTime = 0;
                            UInt32 uiFrequency = pSnd->GetSamplesPerSecond();
                            UInt8 ucBlockAlign = pSnd->GetBytesPerSample();
                            if (pBuffer->GetCurrentPosition(&icurrTime, 0) >= 0)
                                pBuffer->SetCurrentPosition(icurrTime - uiFrequency / 1000 * ucBlockAlign * iOff);
                        }
                    }
                    if (bIsUnderwater)
                    {
                        if (pSnd->GetSoundType() & 0x1000)
                            pSnd->SetVolume(0.0f);
                        pSnd->SetFrequency((float)(pSnd->GetFrequency() - *AudioManager::fUnderwaterFrequencyDelta.GetFloatPtr()));
                    }
                    pSnd->uiSoundType &= ~0x200;
                    if (pSnd->GetSoundType() & 0x10)
                        pSnd->Play(true);
                    else
                    {
                        pSnd->Play(false);
                        if (pSnd->GetSoundType() & 4)
                            pSnd->uiSoundType |= 0x100;
                    }
                }
                pMessages->RemovePos(pItem);
                delete pMessage;
                if (pPrev)
                    pItem = pPrev->m_pkNext;
                else
                    pItem = pMessages->GetHeadPos();
                break;
            }
            if (!pItem)
                break;
            pItem = pItem->m_pkNext;
        }
    }

    // Region pSoundList, out of interiors.
    BSSimpleList<TESRegionSound*>* prgnSounds = pPlayer->GetRegionSounds();
    bool bregionSoundsUpdated = false;
    if ((!pPlayer->GetParentCell() || !pPlayer->GetParentCell()->GetInterior())
        && abs((SInt32)(appTimer.GetTime() - iLastRegionUpdate)) > 500
        && (pPlayer->GetRegionSounds()->m_pkNext || pPlayer->GetRegionSounds()->m_item))
    {
        Sky* psky = tes->GetSky();
        float ftimeOfDay = psky->GetCurrentGameHour();
        bregionSoundsUpdated = true;
        while (prgnSounds)
        {
            TESRegionSound* prgnSound = prgnSounds->m_item;
            if (!prgnSound)
                break;
            TESSound* ptesSound = prgnSound->pSound;
            float fEndTime = ptesSound->GetEndTime() * 0.09375;
            float fBeginTime = ptesSound->GetStartTime() * 0.09375;
            UInt32 uiWeather = prgnSound->uiFlags;
            if ((uiWeather & 0xFFFF) && psky->pCurrentWeather
                && !(psky->GetCurrentWeather()->GetWeatherDataRaw(TESWeather::WD_FLAGS) & (UInt8)uiWeather))
            {
                prgnSounds = prgnSounds->m_pkNext;
                continue;
            }
            float fLength = fBeginTime - fEndTime;
            fLength = fabs(fLength);
            if (fLength >= 0.09375f)
            {
                if (fEndTime < fBeginTime)
                {
                    if (fEndTime > ftimeOfDay || fBeginTime < ftimeOfDay)
                    {
                        prgnSounds = prgnSounds->m_pkNext;
                        continue;
                    }
                }
                else if (fEndTime > fBeginTime && fEndTime > ftimeOfDay && fBeginTime < ftimeOfDay)
                {
                    prgnSounds = prgnSounds->m_pkNext;
                    continue;
                }
            }
            if ((TESSound::SOUND_DATA2(ptesSound->GetData()).iFlags & 0x40) && (TESSound::SOUND_DATA2(ptesSound->GetData()).iFlags & 0x10))
            {
                // A looping sound: start it once, faded in when its hours allow.
                if (IsValid(ptesSound->GetFormID()))
                {
                    prgnSounds = prgnSounds->m_pkNext;
                    continue;
                }
                TESGameSoundHandle* phandle = GetSoundHandle(ptesSound->GetFormID(), 0x1011, 0);
                TESGameSound* lookup;
                if (pSoundList->GetAt(ptesSound->GetFormID(), lookup))
                {
                    lookup->SetWeatherFlags((UInt16)prgnSound->uiFlags);
                    if (!lookup->CanPlayNow())
                    {
                        lookup->SetSystemAttenuation(10000);
                        lookup->Play(true);
                    }
                    else
                    {
                        lookup->SetFading(1);
                        FadeOver(ptesSound->GetFormID(), false, 5000);
                    }
                }
                if (phandle)
                    delete phandle;
                prgnSounds = prgnSounds->m_pkNext;
                continue;
            }
            if (TESSound::SOUND_DATA2(ptesSound->GetData()).iFlags & 0x10)
            {
                prgnSounds = prgnSounds->m_pkNext;
                continue;
            }
            float fchance = (float)prgnSound->uiChance / 10000000.0 * 0.5;
            if (!(Random() / 32767.0 < fchance))
            {
                prgnSounds = prgnSounds->m_pkNext;
                continue;
            }
            TESSound::SOUND_DATA2 kData = ptesSound->GetData();
            TESGameSoundHandle* phandle;
            if (kData.iFlags & 0x40)
                phandle = GetSoundHandle(ptesSound->GetFormID(), 0x1101, 0);
            else
                phandle = GetSoundHandle(ptesSound->GetFormID(), 0x1102, 0);
            if (!phandle)
            {
                prgnSounds = prgnSounds->m_pkNext;
                continue;
            }
            if (!(TESSound::SOUND_DATA2(ptesSound->GetData()).iFlags & 0x40))
            {
                // Somewhere around the player, above the head.
                NiPoint3 loc = pPlayer->GetLocationOnReference();
                SInt32 iSign = Random() % 2;
                double dOffset = Random() / 32767.0 * 500.0;
                loc.x = PowInt(-1.0f, iSign) * 700.0 + dOffset + loc.x;
                iSign = Random() % 2;
                float fSign = PowInt(-1.0f, iSign);
                loc.y = Random() / 32767.0 * 500.0 + fSign * 700.0 + loc.y;
                loc.z = loc.z + 256.0;
                phandle->SetPosition(loc.x, loc.y, loc.z);
            }
            phandle->Play(false);
            delete phandle;
            prgnSounds = prgnSounds->m_pkNext;
        }
    }

    MediaUpdate();
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (iAudioFlags & 0x80)
    {
        mapIt = pSoundList->GetFirstPos();
        while (mapIt)
        {
            pSoundList->GetNext(mapIt, ikey, ptesSound);
            if (ptesSound && (ptesSound->GetSoundType() & 2) && ptesSound->IsPlaying())
            {
                ptesSound->SetVolumeF(1.0f);
                ptesSound->UpdateSoftware3DDistance(vListenerPosition, pMediaHandle);
            }
        }
    }
#endif
    mapIt = pSoundList->GetFirstPos();
    while (mapIt)
    {
        pSoundList->GetNext(mapIt, ikey, ptesSound);
        if ((ptesSound->GetSoundType() & 0x1000) && (ptesSound->GetSoundType() & 0x10)
            && abs((SInt32)(appTimer.GetTime() - iLastRegionUpdate)) > 500)
        {
            // A region sound the player's regions no longer have fades out.
            bool bisInCurrentRegion = false;
            bregionSoundsUpdated = true;
            for (BSSimpleList<TESRegionSound*>* prgnSounds = pPlayer->GetRegionSounds(); prgnSounds; prgnSounds = prgnSounds->m_pkNext)
            {
                if (prgnSounds->m_item && prgnSounds->m_item->pSound->GetFormID() == ptesSound->GetID())
                    bisInCurrentRegion = true;
            }
            if (!bisInCurrentRegion && !ptesSound->IsFading())
            {
                ptesSound->SetFading(1);
                FadeOver(ptesSound->GetID(), true, 5000);
                ptesSound->uiSoundType |= 0x100;
            }
        }
        if (ptesSound->GetSoundType() & 2)
        {
            NiPoint3 kPosition = ptesSound->GetPosition();
            NiPoint3 kDelta;
            kDelta.x = kPosition.x - vListenerPosition.x;
            kDelta.y = kPosition.y - vListenerPosition.y;
            kDelta.z = kPosition.z - vListenerPosition.z;
            float ftestDistance = kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z;
            ftestDistance = sqrt(ftestDistance);
            float fMax = (float)ptesSound->GetMaxDist();
            if (Main::GetSceneIsComplex() && !(ptesSound->GetSoundType() & 4))
                fMax = fMax * 0.25;
            bool btoSilence = !(fMax >= ftestDistance);
            ptesSound->SetSilent(btoSilence);
            if (btoSilence && (ptesSound->GetSoundType() & 0x100))
                ptesSound->Stop();
        }
        if (ptesSound->IsPlaying() && !ptesSound->CanPlayNow() && !ptesSound->IsFading())
        {
            // Out of its hours: fade out.
            ptesSound->SetFading(1);
            if (!(ptesSound->GetSoundType() & 0x20))
                ptesSound->uiSoundType |= 0x100;
            FadeOver(ptesSound->GetID(), true, 5000);
        }
        else if (ptesSound->CanPlayNow() && (ptesSound->GetSoundType() & 0x10) && !ptesSound->IsFading() && ptesSound->iSystemAttenuation
            && !(ptesSound->GetSoundType() & 0x100) && !Main::GetSceneIsComplex())
        {
            // Back in its hours: fade in.
            ptesSound->Play(true);
            ptesSound->SetFading(1);
            FadeOver(ptesSound->GetID(), false, 5000);
        }
        if (Main::GetSceneIsComplex() && (ptesSound->GetSoundType() & 0x1000))
        {
            ptesSound->uiSoundType |= 0x100;
            ptesSound->Stop();
        }
        if ((ptesSound->GetSoundType() & 0x100) && !ptesSound->IsPlaying() && !(ptesSound->GetSoundType() & 0x200))
        {
            pKillList->AddHead(ikey);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.2 change: dead sounds are no longer dropped from the moving reference list here.
            pMovingRefrList->RemoveAt(ikey);
#endif
        }
    }
    pListener->CommitDeferredSettings();
    while (!pKillList->IsEmpty())
    {
        UInt32 ikey = pKillList->RemoveHead();
        TESGameSound* ptesSound = GetTESGameSoundByID(ikey);
        if (ptesSound)
            DeleteTESGameSound(&ptesSound);
    }
    if (bregionSoundsUpdated)
        iLastRegionUpdate = appTimer.GetTime();
    return 0;
}
#else
// Set while a file read is on the disk; region one-shots wait for it. Name src: inferred
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF16AD PC1.2 - PC1.1 - PC1.0 - XB1.0 ? (Xbox). Name src: inferred
bool bDiskReadActive;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF16AE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred. (Xbox)
bool bDiskReadPending;
// Status records the audio thread posted since the last update. Name src: inferred
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF3754 PC1.2 - PC1.1 - PC1.0 - XB1.0 ? (Xbox). Name src: inferred
NiTPointerMap<UInt32, AudioSoundStatus*> kPostedSoundStatusMap;

// FUNCTION PC1.2.1 - XB1.2.1 0x8246CAD0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void AudioManager::PostSoundStatus(UInt32 auiID, AudioSoundStatus akStatus, AudioManager* apManager)
{
    apManager->pMessageCritSection->Enter(0);
    AudioSoundStatus* pOld = 0;
    if (kPostedSoundStatusMap.GetAt(auiID, pOld) && pOld)
        delete pOld;
    kPostedSoundStatusMap.RemoveAt(auiID);
    kPostedSoundStatusMap.SetAt(auiID, new AudioSoundStatus(akStatus));
    apManager->pMessageCritSection->Leave();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246D9F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static bool IsDiskBusy()
{
    return bDiskReadActive || bDiskReadPending;
}

// The combat sounds PRECACHE_COMBAT_SOUNDS loads one at a time, under "d:\data\sound\fx\". Name src: inferred
// GLOBAL PC1.2.1 - XB1.2.1 0x82A666B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static const char* apCombatSounds[24] = {
    "wpn\\tes4-combat-blunt1handready.xma",
    "wpn\\wpn_blade2hand_equip.xma",
    "wpn\\wpn_blunt2hand_equip.xma",
    "wpn\\wpn_bow_equip.xma",
    "wpn\\wpn_bowdraw.xma",
    "wpn\\wpn_bowshoot.xma",
    "wpn\\swish\\large\\",
    "wpn\\swish\\medium\\",
    "wpn\\swish\\small\\",
    "wpn\\swish\\hand\\",
    "wpn\\weaponhit\\bladeflesh\\",
    "wpn\\weaponhit\\bluntflesh\\",
    "wpn\\weaponhit\\blunt\\",
    "wpn\\weaponhit\\blade\\",
    "wpn\\weaponhit\\hand\\",
    "wpn\\weaponhit\\arrow\\",
    "wpn\\weaponblock\\shieldheavy\\",
    "wpn\\weaponblock\\shieldlight\\",
    "wpn\\weaponblock\\blade\\",
    "phy\\combat\\damage\\flesh\\",
    "phy\\combat\\damage\\bone\\",
    "phy\\combat\\damage\\fur\\",
    "phy\\combat\\armorhit\\heavy\\",
    "phy\\combat\\armorhit\\light\\",
};

// Every 50 ms: swaps in the posted message list when the current one is empty, else runs all its messages; every
// 100 ms moves the sounds; then loads, updates, refills and retires every sound in the list.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82469DD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
DWORD WINAPI AudioManager::AudioUpdateThreadProc(void* apAudioManager)
{
    AudioManager* pManager = (AudioManager*)apAudioManager;
    NiTPointerList<SoundMessage*>* pList = pManager->pMessages[1];
    NiTPointerMap<int, TESGameSound*>* pSounds = pManager->pSoundList;
    UInt32 uiLastTime = 0;
    SInt32 iListIndex = 1;
    SInt32 iFadeOutAttenuation;
    SInt32 iFadeInAttenuation;
    char acPath[260];
    pManager->bAudioEmbargo = false;
    bool bMuted = false;
    pManager->bAudioReading = false;
    while (true)
    {
        UInt32 uiNow = GetTickCount();
        if (uiNow - uiLastTime < 50)
            Sleep(1);
        uiLastTime = uiNow;
        if (pList->IsEmpty())
        {
            pManager->pMessageCritSection->Enter(0);
            iListIndex = (iListIndex + 1) % 2;
            pList = pManager->pMessages[iListIndex];
            pManager->iMessageListIndex = (iListIndex + 1) % 2;
            pManager->pMessageCritSection->Leave();
        }
        else
        {
            do
            {
                TESGameSound* pSound = 0;
                SoundMessage* pMsg = pList->RemoveHead();
                switch (pMsg->msg)
                {
                case PLAY:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound && pSound->CanPlayNow() && pSound->bLoaded)
                    {
                        if (pSound->Play(false) >= 0)
                        {
                            AudioSoundStatus kStatus(pSound->iSoundID, pSound->frealVolume, pSound->uiSoundType,
                                pSound->iDurationInMS);
                            kStatus.bPlaying = true;
                            PostSoundStatus(pSound->iSoundID, kStatus, pManager);
                        }
                        if (bMuted && !(pSound->uiSoundType & 0x825))
                        {
                            pSound->Pause();
                            pSound->uiSoundType |= 0x200;
                        }
                    }
                    else if (pSound && !pSound->bLoaded)
                        pManager->ComposeMessage(PLAY, pSound->iSoundID, pMsg->iData, pMsg->ipData2.iData, 0);
                    break;
                case PAUSE:
                    if (pSounds->GetAt(pMsg->iID, pSound))
                    {
                        pSound->Pause();
                        PostSoundStatus(pSound->iSoundID, AudioSoundStatus(pSound->iSoundID, pSound->frealVolume,
                            pSound->uiSoundType, pSound->iDurationInMS), pManager);
                    }
                    break;
                case STOP:
                    if (pSounds->GetAt(pMsg->iID, pSound))
                    {
                        pSound->Stop();
                        PostSoundStatus(pSound->iSoundID, AudioSoundStatus(pSound->iSoundID, pSound->frealVolume,
                            pSound->uiSoundType, pSound->iDurationInMS), pManager);
                    }
                    break;
                case PLAY_AFTER:
                    if ((UInt32)pMsg->iData < uiNow)
                    {
                        if (pSounds->GetAt(pMsg->iID, pSound))
                            pSound->uiSoundType |= 0x100;
                        pList->AddTail(new SoundMessage(PLAY, pMsg->iID, 0, 0, 0));
                    }
                    else
                        pManager->ComposeMessage(PLAY_AFTER, pMsg->iID, pMsg->iData, 0, 0);
                    break;
                case STOP_AFTER:
                    if ((UInt32)pMsg->iData < uiNow)
                        pList->AddTail(new SoundMessage(STOP, pMsg->iID, 0, 0, 0));
                    else
                        pList->AddTail(new SoundMessage(STOP_AFTER, pMsg->iID, pMsg->iData, 0, 0));
                    break;
                case MUTE:
                {
                    bMuted = true;
                    void* pPos = pSounds->GetFirstPos();
                    while (pPos)
                    {
                        SInt32 iKey;
                        TESGameSound* pEach;
                        pSounds->GetNext(pPos, iKey, pEach);
                        if (pEach->bPlaying && !(pEach->uiSoundType & 0x820))
                        {
                            pEach->Pause();
                            pEach->uiSoundType |= 0x200;
                        }
                    }
                    break;
                }
                case UNMUTE:
                {
                    bMuted = false;
                    void* pPos = pSounds->GetFirstPos();
                    while (pPos)
                    {
                        SInt32 iKey;
                        TESGameSound* pEach;
                        pSounds->GetNext(pPos, iKey, pEach);
                        if (!pEach->bPlaying && (pEach->uiSoundType & 0x200))
                        {
                            pEach->uiSoundType &= ~0x200;
                            pEach->Play((pEach->uiSoundType & 0x10) != 0);
                        }
                    }
                    break;
                }
                case FADE_OUT:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound)
                    {
                        if (uiNow < (UInt32)pMsg->ipData2.iData)
                        {
                            float fLeft = (float)((double)((UInt32)pMsg->ipData2.iData - uiNow)
                                / (double)((UInt32)pMsg->ipData2.iData - (UInt32)pMsg->iData));
                            if ((SInt32)(log10(fLeft) * -5000.0) < 10000)
                                iFadeOutAttenuation = (SInt32)(log10(fLeft) * -5000.0);
                            pSound->iSystemAttenuation = (UInt16)iFadeOutAttenuation;
                            pSound->SetVolumeF(pSound->frealVolume);
                            pManager->ComposeMessage(FADE_OUT, pMsg->iID, pMsg->iData, pMsg->ipData2.iData, 0);
                        }
                        else
                        {
                            pSound->Stop();
                            pSound->iSystemAttenuation = 10000;
                            pSound->SetVolumeF(pSound->frealVolume);
                            pSound->bFading = false;
                            AudioSoundStatus kStatus(pSound->iSoundID, pSound->frealVolume, pSound->uiSoundType,
                                pSound->iDurationInMS);
                            kStatus.bPlaying = true;
                            PostSoundStatus(pSound->iSoundID, kStatus, pManager);
                        }
                    }
                    break;
                case FADE_IN:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound && pSound->CanPlayNow())
                    {
                        if (!pSound->bPlaying && !bMuted)
                        {
                            AudioSoundStatus kStatus(pSound->iSoundID, pSound->frealVolume, pSound->uiSoundType,
                                pSound->iDurationInMS);
                            kStatus.bPlaying = true;
                            PostSoundStatus(pSound->iSoundID, kStatus, pManager);
                            pSound->Play((pSound->uiSoundType & 0x10) != 0);
                        }
                        if (uiNow < (UInt32)pMsg->ipData2.iData)
                        {
                            float fIn = sqrt(1.0f - (float)((double)((UInt32)pMsg->ipData2.iData - uiNow)
                                / (double)((UInt32)pMsg->ipData2.iData - (UInt32)pMsg->iData)));
                            if ((SInt32)(log10(fIn) * -5000.0) < 10000)
                                iFadeInAttenuation = (SInt32)(log10(fIn) * -5000.0);
                            pSound->iSystemAttenuation = (UInt16)iFadeInAttenuation;
                            pSound->SetVolumeF(pSound->frealVolume);
                            pManager->ComposeMessage(FADE_IN, pMsg->iID, pMsg->iData, pMsg->ipData2.iData, 0);
                        }
                        else
                        {
                            pSound->iSystemAttenuation = 0;
                            pSound->SetVolumeF(pSound->frealVolume);
                            pSound->bFading = false;
                            AudioSoundStatus kStatus(pSound->iSoundID, pSound->frealVolume, pSound->uiSoundType,
                                pSound->iDurationInMS);
                            kStatus.bPlaying = true;
                            PostSoundStatus(pSound->iSoundID, kStatus, pManager);
                        }
                    }
                    break;
                case VOLUME_LEVELS_CHANGED:
                {
                    void* pPos = pSounds->GetFirstPos();
                    while (pPos)
                    {
                        SInt32 iKey;
                        TESGameSound* pEach;
                        pSounds->GetNext(pPos, iKey, pEach);
                        if (pEach)
                            pEach->SetVolumeF(pEach->frealVolume);
                    }
                    break;
                }
                case SET_VOLUME:
                    if (pSounds->GetAt(pMsg->iID, pSound))
                    {
                        pSound->SetVolume((UInt8)pMsg->iData);
                        AudioSoundStatus kStatus(pSound->iSoundID, pSound->frealVolume, pSound->uiSoundType,
                            pSound->iDurationInMS);
                        kStatus.bPlaying = pSound->bPlaying;
                        PostSoundStatus(pSound->iSoundID, kStatus, pManager);
                    }
                    break;
                case SET_VOLUME_AS_FLOAT:
                    if (pSounds->GetAt(pMsg->iID, pSound))
                    {
                        pSound->SetVolumeF(pMsg->iData * 0.001f);
                        AudioSoundStatus kStatus(pSound->iSoundID, pSound->frealVolume, pSound->uiSoundType,
                            pSound->iDurationInMS);
                        kStatus.bPlaying = pSound->bPlaying;
                        PostSoundStatus(pSound->iSoundID, kStatus, pManager);
                    }
                    break;
                case SET_POS:
                {
                    NiPoint3* pPos = (NiPoint3*)pMsg->ipData2.pData;
                    if (pSounds->GetAt(pMsg->iID, pSound))
                    {
                        pSound->kEmitter.Position.x = pPos->x * 0.0142857f;
                        pSound->kEmitter.Position.y = pPos->y * 0.0142857f;
                        pSound->kEmitter.Position.z = pPos->z * 0.0142857f;
                        pSound->Update3D(pManager->kListener);
                    }
                    delete pPos;
                    break;
                }
                case SET_STATIC_ATTENUATION:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound)
                    {
                        pSound->iStaticAttenuation = (UInt16)pMsg->iData;
                        pSound->SetVolumeF(pSound->frealVolume);
                    }
                    break;
                case SET_MIN_DISTANCE:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound)
                        pSound->SetMinMax((float)pMsg->iData, 0.0f);
                    break;
                case SET_MAX_DISTANCE:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound)
                        pSound->SetMinMax(0.0f, (float)pMsg->iData);
                    break;
                case SET_MIN_DISTANCE_EXACT:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound)
                        pSound->SetMinMaxExact(pMsg->iData * 0.01f, 0.0f, 0);
                    break;
                case SET_MAX_DISTANCE_EXACT:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound)
                        pSound->SetMinMaxExact(0.0f, pMsg->iData * 0.01f, 0);
                    break;
                case ADD_SOUND_TO_LIST:
                    if (pMsg->ipData2.pData)
                    {
                        TESGameSound* pNew = (TESGameSound*)pMsg->ipData2.pData;
                        if (!pManager->bAudioEmbargo)
                        {
                            pManager->bAudioReading = true;
                            pNew->LoadVoice();
                            pManager->bAudioReading = false;
                        }
                        pSounds->SetAt(pMsg->iID, pNew);
                    }
                    break;
                case DELETE_SOUND:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound)
                    {
                        pSound->bFinished = true;
                        pSound->bFading = false;
                    }
                    break;
                case REGISTER_MOVING_SOUND:
                    pManager->pMovingRefrList->SetAt(pMsg->iID, pMsg->spData);
                    break;
                case PURGE_MOVING_SOUNDS:
                {
                    TESGameSound* pEach = 0;
                    AudioMovingObjPtr spObj = 0;
                    void* pPos = pManager->pMovingRefrList->GetFirstPos();
                    while (pPos)
                    {
                        SInt32 iKey;
                        pManager->pMovingRefrList->GetNext(pPos, iKey, spObj);
                        pManager->pMovingRefrList->RemoveAt(iKey);
                        if (spObj)
                            NiObjectGarbage::Add(spObj);
                        pSounds->GetAt(iKey, pEach);
                        if (pEach)
                        {
                            pEach->Stop();
                            if (AudioManager::bSoundEnabled.uValue.b)
                                pManager->ComposeMessage(DELETE_SOUND, pEach->iSoundID, 0, 0, 0);
                        }
                    }
                    break;
                }
                case STOP_MOVING_SOUNDS:
                {
                    AudioMovingObjPtr spTarget = pMsg->spData;
                    TESGameSound* pEach = 0;
                    AudioMovingObjPtr spObj = 0;
                    if (!AudioManager::bSoundEnabled.uValue.b || !spTarget)
                        break;
                    void* pPos = pManager->pMovingRefrList->GetFirstPos();
                    while (pPos)
                    {
                        SInt32 iKey;
                        pManager->pMovingRefrList->GetNext(pPos, iKey, spObj);
                        if (spObj != spTarget)
                            continue;
                        pManager->pMovingRefrList->RemoveAt(iKey);
                        NiObjectGarbage::Add(spObj);
                        pSounds->GetAt(iKey, pEach);
                        if (pEach)
                        {
                            pEach->Stop();
                            if (AudioManager::bSoundEnabled.uValue.b)
                                pManager->ComposeMessage(DELETE_SOUND, pEach->iSoundID, 0, 0, 0);
                        }
                    }
                    break;
                }
                case KILL_ALL_VOICES:
                    pManager->KillAllOfType(4);
                    break;
                case KILL_ALL_REGIONSNDS:
                    pManager->KillAllOfType(0x1000);
                    break;
                case KILL_ALL_OFTYPE:
                {
                    UInt32 uiMask = pMsg->iData;
                    void* pPos = pSounds->GetFirstPos();
                    while (pPos)
                    {
                        SInt32 iKey;
                        TESGameSound* pEach;
                        pSounds->GetNext(pPos, iKey, pEach);
                        if ((pEach->uiSoundType & uiMask) && !(pEach->uiSoundType & 0x800))
                        {
                            pEach->Stop();
                            if (AudioManager::bSoundEnabled.uValue.b)
                                pManager->ComposeMessage(DELETE_SOUND, pEach->iSoundID, 0, 0, 0);
                        }
                    }
                    break;
                }
                case FORCE_LOOP:
                    if (pSounds->GetAt(pMsg->iID, pSound) && pSound && !(pSound->uiSoundType & 0x10))
                        pSound->uiSoundType |= 0x10;
                    break;
                case SET_WEATHER_TYPES:
                    if (pSounds->GetAt(pMsg->iID, pSound))
                        pSound->uiWeatherFlags = pMsg->iData;
                    break;
                case PRECACHE_COMBAT_SOUNDS:
                {
                    UInt32 uiIndex = pMsg->iData;
                    if (uiIndex >= 24)
                        break;
                    if (!pManager->bAudioEmbargo && !IsDiskBusy())
                    {
                        strcpy(acPath, "d:\\data\\sound\\fx\\");
                        strcat(acPath, apCombatSounds[uiIndex]);
                        pManager->bAudioReading = true;
                        TESGameSound::PreloadSound(acPath);
                        pManager->bAudioReading = false;
                        pManager->ComposeMessage(PRECACHE_COMBAT_SOUNDS, 0, uiIndex + 1, 0, 0);
                    }
                    else
                        pManager->ComposeMessage(PRECACHE_COMBAT_SOUNDS, 0, uiIndex, 0, 0);
                    break;
                }
                case ENABLE_SOUND_CACHE:
                    TESGameSound::SetSoundCacheEnabled(pMsg->iData != 0);
                    break;
                case CACHE_SIZE_CHANGED:
                    TESGameSound::TrimSoundCache();
                    break;
                case TERMINATE_THREAD:
                    delete pMsg;
                    ExitThread(0);
                    break;
                case ERROR_TOO_MANY_SOUNDS:
                    if (pSounds->GetCount() >= iGlobalSoundCountMax.uValue.u - 10)
                    {
                        char* apNames[128];
                        char acCounts[128];
                        memset(apNames, 0, sizeof(apNames));
                        memset(acCounts, 0, sizeof(acCounts));
                        void* pPos = pSounds->GetFirstPos();
                        while (pPos)
                        {
                            SInt32 iKey;
                            TESGameSound* pEach;
                            pSounds->GetNext(pPos, iKey, pEach);
                            if (!pEach->pName)
                                continue;
                            SInt32 i;
                            for (i = 0; apNames[i]; i++)
                            {
                                if (!_stricmp(apNames[i], pEach->pName))
                                {
                                    acCounts[i]++;
                                    break;
                                }
                                if (i + 1 >= 128)
                                    break;
                            }
                            if (i < 128 && !apNames[i])
                            {
                                apNames[i] = new char[260];
                                strcpy(apNames[i], pEach->pName);
                                acCounts[i] = 1;
                            }
                        }
                        SInt32 iMost = 0;
                        for (SInt32 i = 0; i < 128 && apNames[i]; i++)
                        {
                            if (acCounts[iMost] < acCounts[i])
                                iMost = i;
                        }
                        strcpy(acPath, apNames[iMost]);
                        for (SInt32 i = 0; i < 128 && apNames[i]; i++)
                            delete[] apNames[i];
                        pPos = pSounds->GetFirstPos();
                        while (pPos)
                        {
                            SInt32 iKey;
                            TESGameSound* pEach;
                            pSounds->GetNext(pPos, iKey, pEach);
                            if (!pEach->pName || _stricmp(acPath, pEach->pName))
                                continue;
                            pEach->Stop();
                            pSounds->RemoveAt(pEach->iSoundID);
                            AudioMovingObjPtr spObj = 0;
                            pManager->pMovingRefrList->GetAt(pEach->iSoundID, spObj);
                            pManager->pMovingRefrList->RemoveAt(pEach->iSoundID);
                            if (spObj)
                                NiObjectGarbage::Add(spObj);
                            AudioSoundStatus kStatus(0, 0.0f, 0, 0);
                            kStatus.fFrequency = 0.0f;
                            PostSoundStatus(pEach->iSoundID, kStatus, pManager);
                            delete pEach;
                        }
                    }
                    break;
                case SET_UNDERWATER:
                {
                    SInt32 iUnderwater = pMsg->iData;
                    void* pPos = pSounds->GetFirstPos();
                    while (pPos)
                    {
                        SInt32 iKey;
                        TESGameSound* pEach;
                        pSounds->GetNext(pPos, iKey, pEach);
                        if (!(pEach->uiSoundType & 0x1000))
                            continue;
                        if (!iUnderwater)
                        {
                            if (pEach->uiSoundType & 0x10)
                                pEach->Play(false);
                        }
                        else if (!(pEach->uiSoundType & 0x10))
                            pEach->Stop();
                        else
                            pEach->Pause();
                    }
                    break;
                }
                }
                if (pMsg->spData)
                    NiObjectGarbage::Add(pMsg->spData);
                delete pMsg;
            } while (!pList->IsEmpty());
        }
        bool bUpdatePositions = uiNow - pManager->uiLastPositionUpdate > 100;
        if (bUpdatePositions)
        {
            pManager->UpdateSoundPositions();
            pManager->uiLastPositionUpdate = uiNow;
        }
        void* pPos = pSounds->GetFirstPos();
        while (pPos)
        {
            SInt32 iKey;
            TESGameSound* pEach;
            pSounds->GetNext(pPos, iKey, pEach);
            XAUDIOSOURCESTATE ucState;
            if ((pEach->uiSoundType & 0x800) && pEach->pVoice && pEach->bVoiceReady && pEach->bPlaying
                && pEach->pVoice->GetVoiceState(&ucState) >= 0
                && !(ucState & XAUDIOSOURCESTATE_STARTED) && !(ucState & XAUDIOSOURCESTATE_STARTING))
                pEach->bFinished = true;
            if (!pManager->bAudioEmbargo && !pEach->bLoaded)
            {
                pManager->bAudioReading = true;
                pEach->LoadVoice();
                pManager->bAudioReading = false;
            }
            if (!pManager->bAudioEmbargo && !pEach->bFinished)
            {
                if (bUpdatePositions)
                    pEach->Update3D(pManager->kListener);
                if (pEach->uiFreePackets)
                {
                    pManager->bAudioReading = true;
                    pEach->RefillPackets();
                    pManager->bAudioReading = false;
                }
                if (pEach->bPlaying)
                {
                    if (!pEach->CanPlayNow() && (!(pEach->uiSoundType & 0x1000) || !(pEach->uiSoundType & 0x10)))
                    {
                        pEach->Stop();
                        AudioSoundStatus kStatus(pEach->iSoundID, pEach->frealVolume, pEach->uiSoundType,
                            pEach->iDurationInMS);
                        kStatus.bPlaying = pEach->bPlaying;
                        PostSoundStatus(pEach->iSoundID, kStatus, pManager);
                    }
                    else if (pEach->bPlaying && !pEach->CanPlayNow() && (pEach->uiSoundType & 0x1000)
                        && (pEach->uiSoundType & 0x10) && !pEach->bFading)
                    {
                        pEach->bFading = true;
                        pManager->FadeOver(pEach->iSoundID, true, 5000);
                    }
                }
            }
            else if (pEach->pVoice && pEach->uiSoundType && pEach->bVoiceReady)
            {
                pEach->pVoice->FlushPackets();
                pEach->pVoice->Stop(0);
                AudioSoundStatus kStatus(pEach->iSoundID, pEach->frealVolume, pEach->uiSoundType,
                    pEach->iDurationInMS);
                kStatus.bPlaying = pEach->bPlaying;
                PostSoundStatus(pEach->iSoundID, kStatus, pManager);
            }
            if (!pEach->bFinished || pEach->bFading)
            {
                if (pEach->bRestart)
                {
                    pEach->bRestart = false;
                    if (pEach->pVoice)
                        pEach->pVoice->Stop(1);
                    pEach->uiStreamPosition = 0;
                    for (SInt32 i = 0; i < pEach->ucPacketCount; i++)
                    {
                        if (pEach->ppPackets[i])
                            pEach->pPacketStates[i] |= 2;
                    }
                }
                if (!pManager->bRegionListUpdate)
                {
                    if ((pEach->uiSoundType & 0x1000) && (pEach->uiSoundType & 0x10))
                    {
                        bool bActive = false;
                        NiTListIterator kIter = pManager->pActiveRegionSoundList[pManager->iActiveRegionListIndex]->GetHeadPos();
                        while (kIter)
                        {
                            if (pEach->iSoundID == pManager->pActiveRegionSoundList[pManager->iActiveRegionListIndex]->GetNext(kIter))
                                bActive = true;
                        }
                        if (!bActive && !pEach->bFading)
                        {
                            pEach->bFading = true;
                            UInt32 uiID = pEach->iSoundID;
                            if (AudioManager::bSoundEnabled.uValue.b)
                            {
                                UInt32 uiStart = GetTickCount();
                                pManager->ComposeMessage(FADE_OUT, uiID, uiStart, uiStart + 10000, 0);
                            }
                            pEach->bFinished = true;
                        }
                    }
                }
                else
                {
                    pManager->bRegionListUpdate = false;
                    pManager->iActiveRegionListIndex = (pManager->iActiveRegionListIndex + 1) % 2;
                }
            }
            else
            {
                AudioMovingObjPtr spObj = 0;
                pSounds->RemoveAt(pEach->iSoundID);
                pManager->pMovingRefrList->GetAt(pEach->iSoundID, spObj);
                pManager->pMovingRefrList->RemoveAt(pEach->iSoundID);
                if (spObj && spObj->GetRefCount() == 1)
                    NiObjectGarbage::Add(spObj);
                AudioSoundStatus kStatus(0, 0.0f, 0, 0);
                kStatus.fFrequency = 0.0f;
                PostSoundStatus(pEach->iSoundID, kStatus, pManager);
                delete pEach;
            }
        }
    }
}

// The Xbox audio thread runs the messages and the per-sound updates: the game thread posts the mute, starts the
// region sounds and takes the status records the thread posted.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82468FB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT AudioManager::UpdateAudio(bool abIsInMenuMode, bool abDialogMenu)
{
    if (!AudioManager::bSoundEnabled.uValue.b)
        return 0;
    if ((MoviePlayer::GetPlaying() && !MoviePlayer::GetPlayingBackground()) || Interface::GetTopMenuID() == 0x3EF)
        abIsInMenuMode = true;
    if (!bMenuMode && abIsInMenuMode)
        ComposeMessage(MUTE, 0, 0, 0, 0);
    else if (bMenuMode && !abIsInMenuMode)
        ComposeMessage(UNMUTE, 0, 0, 0, 0);
    else if (abIsInMenuMode && (bMenuMode || abDialogMenu))
        MediaUpdate();

    // Region sounds, every half second.
    BSSimpleList<TESRegionSound*>* prgnSounds = pPlayer->GetRegionSounds();
    bool bregionSoundsUpdated = false;
    if (!bIsUnderwater && abs((SInt32)(appTimer.GetTime() - iLastRegionUpdate)) > 500)
    {
        if (!pPlayer->IsSleepingorResting() && !pPlayer->GetRegionSounds()->IsEmpty())
        {
            Sky* psky = tes->GetSky();
            float ftimeOfDay = psky->GetCurrentGameHour();
            bregionSoundsUpdated = true;
            for (BSSimpleList<TESRegionSound*>* pNode = prgnSounds; pNode; pNode = pNode->m_pkNext)
            {
            }
            if (!bRegionListUpdate)
                pActiveRegionSoundList[(iActiveRegionListIndex + 1) % 2]->RemoveAll();
            while (prgnSounds)
            {
                if (!prgnSounds->GetItem())
                    break;
                TESRegionSound* prgnSound = prgnSounds->GetItem();
                TESSound* ptesSound = prgnSound->pSound;
                float fEndTime = ptesSound->GetEndTime() * 0.09375f;
                float fBeginTime = ptesSound->GetStartTime() * 0.09375f;
                UInt32 uiWeather = prgnSound->uiFlags;
                if ((uiWeather & 0xFFFF) && psky->GetCurrentWeather()
                    && !(UInt16)(psky->GetCurrentWeather()->GetWeatherDataRaw(TESWeather::WD_FLAGS) & uiWeather))
                {
                    prgnSounds = prgnSounds->m_pkNext;
                    continue;
                }
                float fLength = fBeginTime - fEndTime;
                fLength = fabs(fLength);
                if (fLength >= 0.09375f)
                {
                    if (fEndTime < fBeginTime)
                    {
                        if (fEndTime > ftimeOfDay || fBeginTime < ftimeOfDay)
                        {
                            prgnSounds = prgnSounds->m_pkNext;
                            continue;
                        }
                    }
                    if (fEndTime > fBeginTime && fEndTime > ftimeOfDay && fBeginTime < ftimeOfDay)
                    {
                        prgnSounds = prgnSounds->m_pkNext;
                        continue;
                    }
                }
                TESSound::SOUND_DATA2 kData = ptesSound->GetData();
                if (!bRegionListUpdate && (kData.iFlags & 0x40) && (kData.iFlags & 0x10))
                    pActiveRegionSoundList[(iActiveRegionListIndex + 1) % 2]->AddHead(ptesSound->GetFormID());
                if ((kData.iFlags & 0x40) && (kData.iFlags & 0x10))
                {
                    // A looping sound: start it once, faded in.
                    if (IsValid(ptesSound->GetFormID()))
                    {
                        prgnSounds = prgnSounds->m_pkNext;
                        continue;
                    }
                    TESGameSoundHandle* phandle = GetSoundHandle(ptesSound->GetFormID(), 0x1011, 0);
                    if (phandle)
                    {
                        ComposeMessage(SET_WEATHER_TYPES, phandle->GetID(), (UInt16)prgnSound->uiFlags, 0, 0);
                        FadeOver(ptesSound->GetFormID(), false, 5000);
                        delete phandle;
                    }
                    prgnSounds = prgnSounds->m_pkNext;
                    continue;
                }
                if ((kData.iFlags & 0x10) || IsDiskBusy())
                {
                    prgnSounds = prgnSounds->m_pkNext;
                    continue;
                }
                float fchance = (float)prgnSound->uiChance / 10000000.0f * 0.5f;
                if (!(Random() / 32767.0f < fchance))
                {
                    prgnSounds = prgnSounds->m_pkNext;
                    continue;
                }
                TESGameSoundHandle* phandle;
                if (kData.iFlags & 0x40)
                    phandle = GetSoundHandle(ptesSound->GetFormID(), 0x1101, 0);
                else
                    phandle = GetSoundHandle(ptesSound->GetFormID(), 0x1102, 0);
                if (!phandle)
                {
                    prgnSounds = prgnSounds->m_pkNext;
                    continue;
                }
                if (!(kData.iFlags & 0x40))
                {
                    // Somewhere around the player, above the head.
                    NiPoint3 loc = pPlayer->GetLocationOnReference();
                    float fSign = PowInt(-1.0f, Random() % 2);
                    float fX = Random() / 32767.0f * 500.0f + fSign * 700.0f + loc.x;
                    fSign = PowInt(-1.0f, Random() % 2);
                    float fY = Random() / 32767.0f * 500.0f + fSign * 700.0f + loc.y;
                    phandle->SetPosition(fX, fY, loc.z + 256.0f);
                }
                phandle->Play(false);
                prgnSounds = prgnSounds->m_pkNext;
            }
        }
        if (!bIsUnderwater && !bRegionListUpdate)
            bRegionListUpdate = true;
    }
    if (bregionSoundsUpdated)
        iLastRegionUpdate = appTimer.GetTime();
    MediaUpdate();
    bMenuMode = abIsInMenuMode;

    // Take the status records the audio thread posted.
    pMessageCritSection->Enter(0);
    if (!kPostedSoundStatusMap.IsEmpty())
    {
        AudioSoundStatus* pStatus = 0;
        NiTMapIterator pos = kPostedSoundStatusMap.GetFirstPos();
        while (pos)
        {
            UInt32 uiID;
            AudioSoundStatus* pPosted;
            kPostedSoundStatusMap.GetNext(pos, uiID, pPosted);
            while (kSoundStatusMap.GetAt(uiID, pStatus))
            {
                kSoundStatusMap.RemoveAt(uiID);
                delete pStatus;
            }
            if (pPosted->uiID)
                kSoundStatusMap.SetAt(uiID, pPosted);
            else
                delete pPosted;
        }
        kPostedSoundStatusMap.RemoveAll();
    }
    pMessageCritSection->Leave();
    return 0;
}
#endif

extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

#ifndef XENON // DirectSound/DirectShow; the Xbox plays through XAudio
// Draws the audio debug page: the music type playing and its volume, the number of loaded and moving pSoundList, and a
// line per loaded sound with its file, attenuation, distances and state flags.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A9110 XB1.2.1 - PC1.2 0x006A8C40 PC1.1 0x00690CE0 PC1.0 0x00690B00 XB1.0 -.
void AudioManager::DisplayDebugText(AudioManager* apManager, SInt32 aiLineHeight, SInt32* apLeftY, SInt32* apRightY)
{
    SInt32 iY = *apLeftY;
    SInt32 iRightY = *apRightY;
    UInt32 uiLoaded = apManager->pSoundList->GetCount();
    Interface::Print("AUDIO INFO", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, (UInt32)-1);
    iY += aiLineHeight + aiLineHeight;
    char acLine[0xC8];
    char acType[0xC8];
    sprintf(acLine, "[%s] Music Playing: ", Main::GetSceneIsComplex() ? "C" : "N");
    switch (apManager->iMediaType)
    {
    case 0:
        sprintf(acType, "Explore!");
        break;
    case 1:
        sprintf(acType, "Public");
        break;
    case 2:
        sprintf(acType, "Dungeon?");
        break;
    case 4:
        sprintf(acType, "Battle!");
        break;
    case 8:
        sprintf(acType, "Special");
        break;
    }
    strcat(acLine, acType);
    sprintf(acType, "(%.3f)", (double)apManager->fCurrentMusicVolume);
    strcat(acLine, acType);
    Interface::Print(acLine, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, (UInt32)-1);
    iY += aiLineHeight;
    sprintf(acLine, "%d sounds loaded. %d moving sounds registered.", uiLoaded,
        apManager->pMovingRefrList->GetCount());
    Interface::Print(acLine, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, (UInt32)-1);
    iY += aiLineHeight + aiLineHeight;
    TESGameSound* pSound = 0;
    void* pPos = apManager->pSoundList->GetFirstPos();
    while (pPos)
    {
        SInt32 uiID;
        apManager->pSoundList->GetNext(pPos, uiID, pSound);
        UInt32 uiType = pSound->GetSoundType();
        const char* pszName = pSound->GetFileName();
        if (!pszName)
            sprintf(acLine, "%NoName:\t");
        else if (AudioManager::bUseSoundDebugInfo.uValue.b)
            sprintf(acLine, "%s:\t", pSound->GetFileName());
        else
            sprintf(acLine, "%d:\t", pSound->iSoundID);
        float fMinDistance = 0.0f;
        float fMaxDistance = 0.0f;
        if (IDirectSound3DBuffer* pBuffer = pSound->pDS3DBuffer)
        {
            pBuffer->GetMaxDistance(&fMaxDistance);
            pSound->pDS3DBuffer->GetMinDistance(&fMinDistance);
        }
        if (pSound->GetSoundType() & 2)
        {
            NiPoint3 kPos = pSound->GetPosition();
            double dFade;
            NiPoint3 kDelta;
            float fDistance;
            if (fMaxDistance > 1000000.0f)
            {
                dFade = pSound->bSilenced ? 100.0f : pSound->GetSystemAttenuation() / 100.0f;
                kDelta.x = kPos.x - apManager->vListenerPosition.x;
                kDelta.y = kPos.y - apManager->vListenerPosition.y;
                kDelta.z = kPos.z - apManager->vListenerPosition.z;
                fDistance = kDelta.Length();
                sprintf(acType, "(-%.1fdB)(-%.1fdB)(%.0f/Default) (%.0f)", pSound->iStaticAttenuation / 100.0f, dFade,
                    fMinDistance * 69.99, fDistance);
            }
            else
            {
                dFade = pSound->bSilenced ? 100.0f : pSound->GetSystemAttenuation() / 100.0f;
                kDelta.x = kPos.x - apManager->vListenerPosition.x;
                kDelta.y = kPos.y - apManager->vListenerPosition.y;
                kDelta.z = kPos.z - apManager->vListenerPosition.z;
                fDistance = sqrt(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z);
                sprintf(acType, "(-%.1fdB)(-%.1fdB)(%.0f/%.0f) (%.0f)", pSound->iStaticAttenuation / 100.0f, dFade,
                    fMinDistance * 69.99, fMaxDistance * 69.99, fDistance);
            }
        }
        else
        {
            double dFade = pSound->bSilenced ? 100.0f : pSound->GetSystemAttenuation() / 100.0f;
            sprintf(acType, "(-%.1fdB)(-%.1fdB)", pSound->iStaticAttenuation / 100.0f, dFade);
        }
        strcat(acLine, acType);
        if (pSound->IsPlaying())
            strcat(acLine, "[Play ]");
        else
            strcat(acLine, "[Pause]");
        strcat(acLine, "[");
        if (uiType & 1)
            strcat(acLine, "2D");
        if (uiType & 2)
            strcat(acLine, "3D");
        if (uiType & 4)
            strcat(acLine, "|VOCE");
        if (uiType & 8)
            strcat(acLine, "|FOOT");
        if (uiType & 0x10)
            strcat(acLine, "|LOOP");
        if (uiType & 0x20)
            strcat(acLine, "|SYST");
        if (uiType & 0x40)
            strcat(acLine, "|LOFR");
#if OBLIVION_VERSION < OBLIVION_1_1_425
        // 1.1 change: the 0x80 sound flag and its tag were removed.
        if (uiType & 0x80)
            strcat(acLine, "|EMMU");
#endif
        if (uiType & 0x100)
            strcat(acLine, "|1OFF");
#if OBLIVION_VERSION >= OBLIVION_1_1_425
        if (uiType & 0x1000)
            strcat(acLine, "|RGN");
#else
        // 1.1 change: the region sound flag moved from 0x800 to 0x1000.
        if (uiType & 0x800)
            strcat(acLine, "|RGN");
#endif
        if (pSound->bSilenced)
            strcat(acLine, "|X");
        strcat(acLine, "]");
        if (pSound->GetBuffer())
        {
            LONG lVolume;
            pSound->GetBuffer()->GetVolume(&lVolume);
            sprintf(acType, "[%i]", lVolume);
            strcat(acLine, acType);
            DWORD uiStatus;
            if (pSound->GetBuffer()->GetStatus(&uiStatus) & 2)
                strcat(acLine, "!!!");
        }
        Interface::Print(acLine, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, (UInt32)-1);
        iY += aiLineHeight;
    }
    *apLeftY = iY;
    *apRightY = iRightY;
}
#endif

// FUNCTION PC1.2.1 0x006AA6C0 XB1.2.1 ? PC1.2 0x006AA080 PC1.1 INLINEE PC1.0 F0x006FD190 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt8 TESGameSound::GetBytesPerSample()
{
    return iBytesPerSample;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESGameSound::GetMaxDist()
{
    return iMaxDist;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESGameSound::GetSamplesPerSecond()
{
    return iSamplesPerSecond;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESGameSound::GetSoundType()
{
    return uiSoundType;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt16 TESGameSound::GetSystemAttenuation()
{
    return iSystemAttenuation;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESGameSound::SetBeginTime(float a)
{
    fBeginTime = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESGameSound::SetEndTime(float a)
{
    fEndTime = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESGameSound::SetFading(bool a)
{
    bFading = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESGameSound::SetSoundType(UInt32 a)
{
    uiSoundType = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A90C0 XB1.2.1 ? PC1.2 0x006A8BF0 PC1.1 0x006904C0 PC1.0 0x006906B0 XB1.0 ?.
void TESGameSound::SetSystemAttenuation(UInt16 ausAttenuation)
{
    iSystemAttenuation = ausAttenuation;
    VolumeChanged();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESGameSound::SetWeatherFlags(UInt32 a)
{
    uiWeatherFlags = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESGameSoundHandle::SetAudioManager(AudioManager* a)
{
    m_pAudioManager = a;
}

// FUNCTION PC1.2.1 0x006A90E0 XB1.2.1 ? PC1.2 0x006A8C10 PC1.1 0x006908A0 PC1.0 0x00690AA0 XB1.0 ?.
template class NiTListBase<DFALL<unsigned int>,unsigned int>;

// FUNCTION PC1.2.1 0x006A90F0 XB1.2.1 0x8246D860 PC1.2 0x006A8C20 PC1.1 0x00690B50 PC1.0 0x00690AC0 XB1.0 ?.
template class NiTListBase<DFALL<unsigned int >, unsigned int >;
