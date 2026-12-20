// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESResponse.cpp).
#include "TESShared/FileIO/FileFinder.h"
#include "BSShared/BSArchive.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include <time.h>
#include "TESShared/DiskLayout.h"
#ifdef VIBLIVION
#include <atomic>
#include "Port/PortLog.h"
#endif

// INIT PC1.2.1 0x009E4000 XB1.2.1 0x829E5BF0 PC1.2 0x009E3D20 PC1.1 0x009B16C0 PC1.0 0x009A46A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C3E0 XB1.2.1 0x82A199A0 PC1.2 0x00A1C100 PC1.1 0x009F2390 PC1.0 0x009E0D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D60 XB1.2.1 ? PC1.2 0x00B10D60 PC1.1 0x00AF4B10 PC1.0 0x00ADC0B8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESResponse::sFileTypeGame("sFileTypeGame:Voice", "mp3");

// FUNCTION PC1.2.1 0x0052E1C0 XB1.2.1 ? PC1.2 0x0052DED0 PC1.1 0x00522D60 PC1.0 0x005231C0 XB1.0 ?.
TESResponse::~TESResponse()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052E100 XB1.2.1 ? PC1.2 0x0052DE10 PC1.1 0x00522CB0 PC1.0 0x00523110 XB1.0 ?.
const char* TESResponse::GetResponseText() const
{
    return cResponseText.c_str();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E110 XB1.2.1 ? PC1.2 0x0052DE20 PC1.1 0x00522CC0 PC1.0 0x00523120 XB1.0 ?.
void TESResponse::Copy(TESResponse* apCopy)
{
    Data = apCopy->Data;
    cResponseText.Set(apCopy->cResponseText.c_str(), 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E0D0 XB1.2.1 ? PC1.2 0x0052DDE0 PC1.1 0x00522C80 PC1.0 0x005230E0 XB1.0 ?.
void TESResponse::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == 'TDRT')
#ifdef VIBLIVION  // file layout: emotion, value, topic ID, response ID (4 bytes each)
    {
        static const DiskField kFields[] = { VIBLIVION_DISK_FIELD(RESPONSE_DATA, eEmotion, 0),
            VIBLIVION_DISK_FIELD(RESPONSE_DATA, iEmotionValue, 4),
            VIBLIVION_DISK_FIELD(RESPONSE_DATA, pConversationTopic, 8),
            VIBLIVION_DISK_FIELD(RESPONSE_DATA, ucResponseID, 12) };
        UInt8 aucDisk[16];
        memset(aucDisk, 0, sizeof(aucDisk));
        UInt32 uiSize = apFile->GetChunkSize();
        apFile->GetChunkData(aucDisk, sizeof(aucDisk));
        DiskToMem(&Data, aucDisk, uiSize < sizeof(aucDisk) ? uiSize : sizeof(aucDisk), kFields,
            VIBLIVION_DISK_COUNT(kFields));
    }
#else
        apFile->GetChunkData(&Data, sizeof(RESPONSE_DATA));
#endif
}


// FUNCTION PC1.2.1 0x0052E150 XB1.2.1 0x822814F0 PC1.2 0x0052DE60 PC1.1 0x00522D00 PC1.0 0x00523160 XB1.0 ?.
TESResponse::TESResponse()
{
    cResponseText.Free(0);
}


// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool TESTopic_IsFlagBit3(TESForm* apForm) { return ((apForm->GetFormFlags() >> 3) & 1) ? true : false; }

#ifdef VIBLIVION
// Whether the voice path lookup writes the names it tries to the log; opt in with the environment variable. The
// value stays cached, and the cache is atomic: the build has /Zc:threadSafeInit-, so a plain function-local static
// would race the first time two threads ask. It is read lazily on purpose: the Switch port sets up its environment
// during start-up, so a value settled before main could miss it.
static bool VoiceDebugEnabled()
{
    static std::atomic<SInt32> asiEnabled{-1};
    SInt32 siEnabled = asiEnabled.load(std::memory_order_relaxed);
    if (siEnabled < 0)
    {
        const char* pValue = getenv("VIBLIVION_VOICE_DEBUG");
        siEnabled = (pValue && *pValue && strcmp(pValue, "0") != 0) ? 1 : 0;
        asiEnabled.store(siEnabled, std::memory_order_relaxed);
    }
    return siEnabled != 0;
}

// Compares folder names as the file system does on Windows: ASCII letters ignore case, other bytes are exact.
static bool SameVoiceName(const char* apLeft, const char* apRight)
{
    while (*apLeft && *apRight)
    {
        char cLeft = *apLeft++;
        char cRight = *apRight++;
        if (cLeft >= 'A' && cLeft <= 'Z')
            cLeft = (char)(cLeft - 'A' + 'a');
        if (cRight >= 'A' && cRight <= 'Z')
            cRight = (char)(cRight - 'A' + 'a');
        if (cLeft != cRight)
            return false;
    }
    return *apLeft == *apRight;
}

// Appends a race folder name to the candidate list, skipping empty, duplicate and unusable names.
static void AddVoiceCandidate(char (*apCandidates)[128], UInt32& auiCount, const char* apName)
{
    if (!apName || !*apName || auiCount >= 12)
        return;
    // A name with a path separator would leave the race folder and must never be tried.
    if (strchr(apName, '\\') || strchr(apName, '/'))
        return;
    const char* pStart = apName;
    while (*pStart == ' ' || *pStart == '\t')
        pStart++;
    const char* pEnd = pStart + strlen(pStart);
    while (pEnd > pStart && (pEnd[-1] == ' ' || pEnd[-1] == '\t'))
        pEnd--;
    UInt32 uiLength = (UInt32)(pEnd - pStart);
    if (uiLength == 0 || uiLength >= 128)
        return;
    char pName[128];
    memcpy(pName, pStart, uiLength);
    pName[uiLength] = 0;
    for (UInt32 i = 0; i < auiCount; i++)
    {
        if (SameVoiceName(apCandidates[i], pName))
            return;
    }
    memcpy(apCandidates[auiCount], pName, uiLength + 1);
    auiCount++;
}

// Turns an editor ID such as "DarkSeducer" into the spaced folder name "Dark Seducer". With abBreakAcronym an
// acronym also breaks before the word it runs into, so "XXRace" gives "XX Race". The caller keeps the unbroken
// spelling as a candidate of its own, which is why a wrong guess here costs a probe rather than the right name.
static bool NormalizeEditorID(const char* apEditorID, char* apBuffer, UInt32 auiBufferSize, bool abBreakAcronym)
{
    if (!apEditorID || !*apEditorID || !apBuffer || auiBufferSize < 2)
        return false;
    UInt32 uiOut = 0;
    bool bSpace = false;
    for (const char* p = apEditorID; *p; p++)
    {
        if (*p == '_' || *p == '-')
        {
            bSpace = uiOut > 0;
            continue;
        }
        if (*p >= 'A' && *p <= 'Z' && uiOut > 0 && !bSpace)
        {
            const char cPrev = p[-1];
            if ((cPrev >= 'a' && cPrev <= 'z') || (cPrev >= '0' && cPrev <= '9'))
                bSpace = true;
            else if (abBreakAcronym && cPrev >= 'A' && cPrev <= 'Z' && p[1] >= 'a' && p[1] <= 'z')
                bSpace = true;
        }
        if (bSpace)
        {
            if (uiOut + 2 > auiBufferSize)
                return false;
            apBuffer[uiOut++] = ' ';
            bSpace = false;
        }
        if (uiOut + 2 > auiBufferSize)
            return false;
        apBuffer[uiOut++] = *p;
    }
    apBuffer[uiOut] = 0;
    return uiOut > 0;
}

// Adds the names a race's voice folder may use: FULL as localized and with its spaces removed, then the editor ID
// raw and in both spellings it splits into.
static void AddRaceNameCandidates(char (*apCandidates)[128], UInt32& auiCount, TESRace* apRace)
{
    if (!apRace)
        return;
    const char* pFullName = apRace->GetFullName();
    AddVoiceCandidate(apCandidates, auiCount, pFullName);
    if (pFullName && *pFullName)
    {
        char pUnspaced[128];
        UInt32 uiOut = 0;
        bool bFits = true;
        for (const char* p = pFullName; *p; p++)
        {
            if (*p == ' ' || *p == '\t')
                continue;
            // A name that would not fit is dropped rather than clipped: the clipped form is not a folder anybody
            // ships, and AddVoiceCandidate rejects a name of 128 characters or more anyway.
            if (uiOut + 1 >= sizeof(pUnspaced))
            {
                bFits = false;
                break;
            }
            pUnspaced[uiOut++] = *p;
        }
        if (bFits && uiOut > 0)
        {
            pUnspaced[uiOut] = 0;
            AddVoiceCandidate(apCandidates, auiCount, pUnspaced);
        }
    }
    const char* pEditorID = apRace->GetFormEditorID();
    AddVoiceCandidate(apCandidates, auiCount, pEditorID);
    if (pEditorID && *pEditorID)
    {
        char pSpaced[128];
        bool bSpaced = NormalizeEditorID(pEditorID, pSpaced, sizeof(pSpaced), false);
        if (bSpaced)
            AddVoiceCandidate(apCandidates, auiCount, pSpaced);
        char pBroken[128];
        if (bSpaced && NormalizeEditorID(pEditorID, pBroken, sizeof(pBroken), true) &&
            !SameVoiceName(pSpaced, pBroken))
            AddVoiceCandidate(apCandidates, auiCount, pBroken);
    }
}

// Builds the voice file name the way retail does, with a bound: false when the name does not fit the buffer.
static bool BuildVoicePath(char* acPath, size_t auiSize, const char* apDirPath, const char* apMPFileName,
    const char* apRaceName, const char* apSexName, const char* apFileName, const char* apFileExt)
{
    SInt32 iLength = snprintf(acPath, auiSize, "%s\\%s\\%s\\%s%s%s.%s", apDirPath, apMPFileName, apRaceName,
        *apSexName ? apSexName : "", *apSexName ? "\\" : "", apFileName, apFileExt);
    return iLength >= 0 && (size_t)iLength < auiSize;
}

// Builds one candidate voice path into acPathOut and reports whether a file of that extension is on disk. A name
// that does not fit leaves acPathOut empty, which is how the caller tells an unbuildable name from a missing file.
// The path it builds keeps the extension it was tested with: LipSynchAnim::ChangeFilenameToLipSynch swaps the sound
// extension for the animation one itself, so a caller looking for a .lip file still wants the .mp3 name.
static bool VoicePathProbe(char* acPathOut, size_t auiSize, const char* apDirPath, const char* apMPFileName,
    const char* apRaceName, const char* apSexName, const char* apFileName, const char* apFileExt)
{
    if (!BuildVoicePath(acPathOut, auiSize, apDirPath, apMPFileName, apRaceName, apSexName, apFileName, apFileExt))
    {
        acPathOut[0] = 0;
        return false;
    }
    return FileFinder::pFinder && FileFinder::pFinder->Exist(acPathOut, 0, 0, 0xFFFFFFFF) ? true : false;
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052E1E0 XB1.2.1 0x82281550 PC1.2 0x0052DEF0 PC1.1 0x00522D80 PC1.0 0x005231E0 XB1.0 ?.
bool TESResponse::TestAudioFullPath(BSStringT<char>& aFullPath, const char* apDirPath, const char* apMPFileName,
                                    const char* apRaceName, const char* apSexName, const char* apFileName,
                                    const char* apFileExt)
{
#ifdef VIBLIVION
    // The names come from mod data, so the path is built with a bound and a name that does not fit is skipped
    // instead of overflowing the buffer.
    if (!apDirPath || !apMPFileName || !apRaceName || !apSexName || !apFileName || !apFileExt)
        return false;
    char ptempPath[260];
    bool bFound = VoicePathProbe(ptempPath, sizeof(ptempPath), apDirPath, apMPFileName, apRaceName, apSexName,
        apFileName, apFileExt);
    if (!ptempPath[0])
    {
        if (VoiceDebugEnabled())
            PortLog("voice: path too long for plugin \"%s\", race \"%s\", file \"%s\"\n", apMPFileName, apRaceName,
                apFileName);
        return false;
    }
    // Always set the built candidate path (retail behavior). Callers use it for subtitle timing/save even when
    // the voice file is missing; only the return value reports whether the file exists.
    aFullPath.Set(ptempPath, 0);
    return bFound;
#else
    char ptempPath[260];
    char* pout = ptempPath;
    while (*apDirPath)
        *pout++ = *apDirPath++;
    *pout++ = '\\';
    while (*apMPFileName)
        *pout++ = *apMPFileName++;
    *pout++ = '\\';
    while (*apRaceName)
        *pout++ = *apRaceName++;
    *pout++ = '\\';
    if (*apSexName)
    {
        while (*apSexName)
            *pout++ = *apSexName++;
        *pout++ = '\\';
    }
    while (*apFileName)
        *pout++ = *apFileName++;
    *pout++ = '.';
    while (*apFileExt)
        *pout++ = *apFileExt++;
    *pout = 0;
    bool bfound = FileFinder::pFinder ? FileFinder::pFinder->Exist(ptempPath, 0, 0, 0xFFFFFFFF) : 0;
    aFullPath.Set(ptempPath, 0);
    return bfound ? true : false;
#endif
}

// Builds the voice file name "quest_topic_infoID_number" of the response, or "New Response" when it has no number.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0052E320 XB1.2.1 0x82281960 PC1.2 0x0052E030 PC1.1 0x00522EA0 PC1.0 0x00523300 XB1.0 ?.
void TESResponse::GetAudioFilename(TESQuest* apOwnerQuest, TESTopic* apOwnerTopic, TESTopicInfo* apOwnerInfo, BSStringT<char>& aFilename
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    , UInt32 auiInfoID
#endif
    )
{
    if (!apOwnerQuest || !apOwnerTopic || !apOwnerInfo)
        return;
    UInt32 ucNumber = GetResponseID();
    if (ucNumber > 0)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        UInt32 uiID = apOwnerInfo->GetFormID() & 0xFFFFFF;
#else
        UInt32 uiID = auiInfoID ? (auiInfoID & 0xFFFFFF) : (apOwnerInfo->GetFormID() & 0xFFFFFF);
#endif
        BSStringT<char> sFormat("%s_%s_%08X_%u");
        aFilename.SPrintF(sFormat.m_data, apOwnerQuest->GetFormEditorID(), apOwnerTopic->GetFormEditorID(), uiID, ucNumber);
    }
    else
        aFilename.Set("New Response", 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E410 XB1.2.1 0x822816E0 PC1.2 0x0052E120 PC1.1 0x00522F90 PC1.0 0x005233F0 XB1.0 ?.
bool TESResponse::GetAudioFullPath(TESObjectREFR* apSpeaker, TESQuest* apQuest, TESTopic* apOwnerTopic, TESTopicInfo* apOwnerInfo, BSStringT<char>& aFullPath)
{
#ifdef VIBLIVION
    BSStringT<char> fileName;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    GetAudioFilename(apQuest, apOwnerTopic, apOwnerInfo, fileName);
#else
    GetAudioFilename(apQuest, apOwnerTopic, apOwnerInfo, fileName, 0);
#endif
    Actor* pActor = dynamic_cast<Actor*>(apSpeaker);
    if (!pActor)
        return false;
    // GetFile reads the form's own source-file list, so a null owner faults before the test below it can report
    // the miss. GetAudioFilename leaves the response name empty for a null owner, so nothing is lost by stopping.
    if (!apOwnerInfo)
        return false;
    TESFile* plastFile = apOwnerInfo->GetFile(-1);
    TESFile* pmasterFile = apOwnerInfo->GetFile(0);
    if (!plastFile && !pmasterFile)
        return false;
    if (!plastFile)
        plastFile = pmasterFile;
    SEX esex = (SEX)pActor->GetSex();
    TESRace* pRace = pActor->GetRace();
    if (!pRace)
        return false;
    TESRace* pVoiceRace = pRace->GetVoiceRace(esex);
    if (!pVoiceRace)
        pVoiceRace = pRace;
    const char* psexName;
    switch (pActor->GetSex())
    {
    case SEX_MALE:
        psexName = "M";
        break;
    case SEX_FEMALE:
        psexName = "F";
        break;
    default:
        psexName = "";
        break;
    }
    const char* pextension = TESResponse::sFileTypeGame.StringMBCS();
    // GetAudioFilename writes nothing when the quest, topic or info is missing, and a BSStringT holds no buffer
    // until something of a length is set, so the name has to be tested before it reaches a path or a log.
    const char* pfileName = fileName.String();
    const char* plipExtension = TESResponse::sFileTypeLip.StringMBCS();
    if (!pfileName || !*pfileName || !pextension || !plipExtension)
        return false;
    // The localized FULL works for the German folders; the editor ID names the English folders the Russian voices
    // ship in. Both races contribute, since the voice race is a different one for several races (VNAM).
    char pCandidates[12][128];
    UInt32 uiCandidateCount = 0;
    AddRaceNameCandidates(pCandidates, uiCandidateCount, pVoiceRace);
    if (pVoiceRace != pRace)
        AddRaceNameCandidates(pCandidates, uiCandidateCount, pRace);
    if (uiCandidateCount == 0)
        return false;
    if (VoiceDebugEnabled())
    {
        PortLog("voice: race %08X \"%s\" FULL \"%s\", voice race %08X \"%s\" FULL \"%s\", actor %08X\n",
            pRace->GetFormID(), pRace->GetFormEditorID(), pRace->GetFullName(), pVoiceRace->GetFormID(),
            pVoiceRace->GetFormEditorID(), pVoiceRace->GetFullName(), pActor->GetFormID());
    }
    // The info's last plugin overrides its master, so every name is tried against that file first. Only a file
    // the plugin list selects holds forms at run time, so an unselected name is not tried. GetActive is the
    // wrong test here: it marks the save's active file, which is skipped when the compile indexes are built.
    TESFile* apPlugins[2];
    UInt32 uiPluginCount = 0;
    if (plastFile->GetChecked())
        apPlugins[uiPluginCount++] = plastFile;
    if (pmasterFile && pmasterFile != plastFile && pmasterFile->GetChecked())
        apPlugins[uiPluginCount++] = pmasterFile;
    // Retail left the last tried name in the caller's path even when nothing was found. The first candidate that
    // builds is kept instead - the info's own plugin with the localized race name - because subtitle timing, the
    // save size and the lip file name all read that string without testing it, and it is the likeliest folder for
    // a line this install cannot voice. Every probe stays on the stack and the caller's string is written once: a
    // silent line tries a dozen names, and each copy would otherwise go through the form heap.
    char ptempPath[260];
    char ptestPath[260];
    char pFallbackPath[260] = "";
    char pLipPath[260] = "";
    const char* pvoiceDir = XENON_DATA_ROOT "Data\\Sound\\Voice";
    for (UInt32 uiPlugin = 0; uiPlugin < uiPluginCount; uiPlugin++)
    {
        const char* pmpfileName = apPlugins[uiPlugin]->GetFilename();
        if (!pmpfileName || !*pmpfileName)
            continue;
        for (UInt32 uiCandidate = 0; uiCandidate < uiCandidateCount; uiCandidate++)
        {
            bool bFound = VoicePathProbe(ptempPath, sizeof(ptempPath), pvoiceDir, pmpfileName,
                pCandidates[uiCandidate], psexName, pfileName, pextension);
            if (!ptempPath[0])
            {
                if (VoiceDebugEnabled())
                    PortLog("voice: path too long for plugin \"%s\", race \"%s\", file \"%s\"\n", pmpfileName,
                        pCandidates[uiCandidate], pfileName);
                continue;
            }
            if (!pFallbackPath[0])
                memcpy(pFallbackPath, ptempPath, strlen(ptempPath) + 1);
            if (VoiceDebugEnabled())
                PortLog("voice: %s plugin \"%s\" race \"%s\" file \"%s\"\n", bFound ? "hit" : "miss", pmpfileName,
                    pCandidates[uiCandidate], pfileName);
            if (bFound)
            {
                aFullPath.Set(ptempPath, 0);
                if (VoiceDebugEnabled())
                    PortLog("voice: %s\n", ptempPath);
                return true;
            }
        }
    }
    // Nothing played, so the fallbacks decide, in the order the loop above established: a folder that ships the
    // animation wins over the first path that built. Asking in a second pass rather than inside that loop saves a
    // disk probe for every name tried before the sound that exists, the normal case for a modded line voiced under
    // its master. The name keeps the sound extension, as ChangeFilenameToLipSynch swaps that extension itself.
    for (UInt32 uiPlugin = 0; uiPlugin < uiPluginCount && !pLipPath[0]; uiPlugin++)
    {
        const char* pmpfileName = apPlugins[uiPlugin]->GetFilename();
        if (!pmpfileName || !*pmpfileName)
            continue;
        for (UInt32 uiCandidate = 0; uiCandidate < uiCandidateCount; uiCandidate++)
        {
            if (!VoicePathProbe(ptestPath, sizeof(ptestPath), pvoiceDir, pmpfileName, pCandidates[uiCandidate],
                    psexName, pfileName, plipExtension))
                continue;
            if (BuildVoicePath(ptempPath, sizeof(ptempPath), pvoiceDir, pmpfileName, pCandidates[uiCandidate],
                    psexName, pfileName, pextension))
            {
                memcpy(pLipPath, ptempPath, strlen(ptempPath) + 1);
                break;   // the first folder in candidate order wins, as for the sound
            }
        }
    }
    // An empty string is never set here: BSStringT frees the buffer for a zero length, and the callers strlen,
    // strcpy and save the path without testing it.
    if (pLipPath[0])
        aFullPath.Set(pLipPath, 0);
    else if (pFallbackPath[0])
        aFullPath.Set(pFallbackPath, 0);
    if (aFullPath.m_data && aFullPath.m_data[0])
    {
        if (VoiceDebugEnabled())
            PortLog("voice: miss, fallback path \"%s\"\n", aFullPath.c_str());
    }
    else if (VoiceDebugEnabled())
        PortLog("voice: miss, no candidate path\n");
    return false;
#else
    BSStringT<char> path;
    BSStringT<char> fileName;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    GetAudioFilename(apQuest, apOwnerTopic, apOwnerInfo, fileName);
#else
    GetAudioFilename(apQuest, apOwnerTopic, apOwnerInfo, fileName, 0);
#endif
    Actor* pActor = dynamic_cast<Actor*>(apSpeaker);
    if (!pActor)
        return false;
    TESFile* plastFile = apOwnerInfo->GetFile(-1);
    TESFile* pmasterFile = apOwnerInfo->GetFile(0);
    if (!plastFile && !pmasterFile)
        return false;
    if (!plastFile)
        plastFile = pmasterFile;
    SEX esex = (SEX)pActor->GetSex();
    TESRace* pRace = pActor->GetRace();
    if (!pRace)
        return false;
    TESRace* prace = pRace->GetVoiceRace(esex);
    if (!prace)
        return false;
    const char* pdirPath = prace->GetFullName();
    if (!pdirPath)
        return false;
    const char* pmpfileName = 0;
    if (plastFile)
    {
        pmpfileName = plastFile->GetFilename();
        if (!pmpfileName)
        {
            plastFile = pmasterFile;
            pmpfileName = pmasterFile->GetFilename();
            if (!pmpfileName)
                return false;
        }
    }
    const char* psexName;
    switch (pActor->GetSex())
    {
    case SEX_MALE:
        psexName = "M";
        break;
    case SEX_FEMALE:
        psexName = "F";
        break;
    default:
        psexName = "";
        break;
    }
    const char* pextension = TESResponse::sFileTypeGame.StringMBCS();
    if (TestAudioFullPath(aFullPath, XENON_DATA_ROOT "Data\\Sound\\Voice", pmpfileName, pdirPath, psexName, fileName.String(), pextension))
        return true;
    if (plastFile != pmasterFile)
    {
        pmpfileName = pmasterFile->GetFilename();
        if (pmpfileName && TestAudioFullPath(aFullPath, XENON_DATA_ROOT "Data\\Sound\\Voice", pmpfileName, pdirPath, psexName, fileName.String(), pextension))
            return true;
    }
    return false;
#endif
}

// INIT PC1.2.1 0x009E4060 XB1.2.1 0x829E5C30 PC1.2 0x009E3D80 PC1.1 0x009B16E0 PC1.0 0x009A46C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C410 XB1.2.1 0x82A199B0 PC1.2 0x00A1C130 PC1.1 0x009F23A0 PC1.0 0x009E0D20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D68 XB1.2.1 ? PC1.2 0x00B10D68 PC1.1 0x00AF4AF0 PC1.0 0x00ADC098 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESResponse::sFileTypeSource("sFileTypeSource:Voice", "wav");
// INIT PC1.2.1 0x009E40C0 XB1.2.1 0x829E5C70 PC1.2 0x009E3DE0 PC1.1 0x009B1700 PC1.0 0x009A46E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C440 XB1.2.1 0x82A199C0 PC1.2 0x00A1C160 PC1.1 0x009F23B0 PC1.0 0x009E0D30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D70 XB1.2.1 ? PC1.2 0x00B10D70 PC1.1 0x00AF4AF8 PC1.0 0x00ADC0A0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESResponse::sFileTypeLip("sFileTypeLip:Voice", "lip");
// INIT PC1.2.1 0x009E4120 XB1.2.1 0x829E5CB0 PC1.2 0x009E3E40 PC1.1 0x009B1720 PC1.0 0x009A4700 XB1.0 ?.
// DEST PC1.2.1 0x00A1C470 XB1.2.1 0x82A199D0 PC1.2 0x00A1C190 PC1.1 0x009F23C0 PC1.0 0x009E0D40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D78 XB1.2.1 ? PC1.2 0x00B10D78 PC1.1 0x00AF4AC0 PC1.0 0x00ADC068 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESResponse::sFileTypeLTF("sFileTypeLTF:Voice", "ltf");

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESResponse::GetResponseID() const
{
    return this->Data.ucResponseID;
}
