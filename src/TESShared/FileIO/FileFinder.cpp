// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FileIO/FileFinder.cpp).
#ifdef VIBLIVION
#include "Port/Platform.h"
#endif
#include "BSShared/BSArchive.h"
#include "TESShared/FileIO/BSFileLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include <io.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/FileIO/FileFinder.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <mbstring.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/XRegSetting.h"
#include "Types.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include <intrin.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/Interface/Tile.h"
#include "TESShared/MessageHandler.h"
#include "SDK/zlib/zlib121/zlib.h"
#include "TESShared/FileIO/Archive.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTexture.h"
#include "TESShared/BSTexturePalette.h"
#ifdef VIBLIVION
#include "Port/FindOverlay.h"
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <io.h>
#ifdef _WIN32
// Caches _access for relative asset paths (dir\file, not Saves): archive misses probed the disk on every lookup.
// File scope, not function-local: the build has /Zc:threadSafeInit-, and loader threads call this at startup.
static std::unordered_map<std::string, int> g_kAccessCache;
static SRWLOCK g_kAccessLock = SRWLOCK_INIT;
// Loose files under Data, listed once (they do not change while the game runs): a first lookup of a file that is
// not loose needs no disk probe either. 1 = exists, 0 = missing, -1 = not covered (ask the file system).
static INIT_ONCE s_kLooseOnce = INIT_ONCE_STATIC_INIT;
static std::unordered_set<std::string>* s_pLoose;      // "data/..." files and folders, lower case
static std::unordered_set<std::string>* s_pLooseRoot;  // folders in the working folder

static void LooseList(std::string& arPath)
{
    WIN32_FIND_DATAA kFind;
    size_t uiLen = arPath.size();
    arPath += "\\*";
    HANDLE h = FindFirstFileExA(arPath.c_str(), FindExInfoBasic, &kFind, FindExSearchNameMatch, 0, FIND_FIRST_EX_LARGE_FETCH);
    arPath.resize(uiLen);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do
    {
        if (!strcmp(kFind.cFileName, ".") || !strcmp(kFind.cFileName, ".."))
            continue;
        arPath += '\\';
        arPath += _strlwr(kFind.cFileName);
        s_pLoose->insert(arPath);
        if (kFind.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            LooseList(arPath);
        arPath.resize(uiLen);
    } while (FindNextFileA(h, &kFind));
    FindClose(h);
}

static BOOL CALLBACK LooseBuild(PINIT_ONCE, PVOID, PVOID*)
{
    s_pLoose = new std::unordered_set<std::string>();
    s_pLooseRoot = new std::unordered_set<std::string>();
    WIN32_FIND_DATAA kFind;
    HANDLE h = FindFirstFileExA("*", FindExInfoBasic, &kFind, FindExSearchNameMatch, 0, 0);
    if (h != INVALID_HANDLE_VALUE)
    {
        do
            if (kFind.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                s_pLooseRoot->insert(_strlwr(kFind.cFileName));
        while (FindNextFileA(h, &kFind));
        FindClose(h);
    }
    std::string kPath = "data";
    if (s_pLooseRoot->count(kPath))
    {
        s_pLoose->insert(kPath);
        LooseList(kPath);
    }
    return TRUE;
}

int LooseFileExists(const char* apPath)
{
    char ac[MAX_PATH];
    if (apPath[0] == '.' && (apPath[1] == '\\' || apPath[1] == '/'))
        apPath += 2;
    size_t n = strlen(apPath);
    if (n >= sizeof(ac))
        return -1;
    size_t uiSlash = 0;
    for (size_t i = 0; i <= n; i++)
    {
        char c = apPath[i] == '/' ? '\\' : apPath[i];
        if (c == ':' || (c == '\\' && (i == 0 || ac[i - 1] == '\\')) || (c == '.' && i && ac[i - 1] == '.'))
            return -1;
        if (c == '\\' && !uiSlash)
            uiSlash = i;
        ac[i] = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
    }
    if (!uiSlash)
        return -1;  // the working folder itself: the game writes files there
    InitOnceExecuteOnce(&s_kLooseOnce, LooseBuild, 0, 0);
    std::string kFirst(ac, uiSlash);
    if (kFirst != "data")
        return s_pLooseRoot->count(kFirst) ? -1 : 0;
    if (uiSlash == n - 1)
        ac[uiSlash] = 0;  // "data/" is the folder
    return s_pLoose->count(ac) ? 1 : 0;
}

static int CachedAccess(const char* apPath)
{
    if (!strchr(apPath, '\\') || strchr(apPath, ':') || apPath[0] == '\\' || !_strnicmp(apPath, "saves", 5))
        return port::AccessReadFile(apPath, 0);
    std::string k(apPath);
    for (size_t i = 0; i < k.size(); ++i)
        k[i] = k[i] == '/' ? '\\' : (char)tolower((unsigned char)k[i]);
    AcquireSRWLockShared(&g_kAccessLock);
    std::unordered_map<std::string, int>::const_iterator it = g_kAccessCache.find(k);
    int iResult = it != g_kAccessCache.end() ? it->second : 1;
    ReleaseSRWLockShared(&g_kAccessLock);
    if (iResult != 1)
        return iResult;
    // A mod-only loose file is not in the Data listing, but the overlay still answers for it.
    iResult = (LooseFileExists(apPath) || port::IsModLayerFile(apPath)) ? port::AccessReadFile(apPath, 0) : -1;
    AcquireSRWLockExclusive(&g_kAccessLock);
    if (g_kAccessCache.size() < 200000)
        g_kAccessCache[k] = iResult;
    ReleaseSRWLockExclusive(&g_kAccessLock);
    return iResult;
}
#define _access(p, m) CachedAccess(p)
#else
// POSIX: the Win32 loose-file listing cache is not available; the overlay-aware port access layer answers.
int LooseFileExists(const char* /*apPath*/)
{
    return -1;
}
#endif
#endif

// GLOBAL PC1.2.1 0x00B33A04 XB1.2.1 0x82AF1228 PC1.2 0x00B33A04 PC1.1 0x00AEBE0C PC1.0 0x00AD5E04 XB1.0 ?. Name src: OR PDB
BSArchiveFileFinder* FileFinder::pFinder;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00431C10 XB1.2.1 0x82148E10 PC1.2 0x004319C0 PC1.1 0x00432000 PC1.0 0x004320B0 XB1.0 ?.
void FileFinder::GetViewerStrings(NiTArray<char*>* pStringsA)
{
    pStringsA->Add(NiGetViewerString("FileFinder Paths", NumPaths()));
    for (UInt32 i = 0; i < NumPaths(); i++)
    {
        const char* path = Path(i);
        char* pString = NiGetViewerString(" ", path);
        UInt32 I = pStringsA->m_usSize;
        if (I >= pStringsA->m_usMaxSize)
            pStringsA->SetSize(I + pStringsA->m_usGrowBy);
        if (I >= pStringsA->m_usSize)
        {
            pStringsA->m_usSize = static_cast<UInt16>(I + 1);
            if (pString)
                ++pStringsA->m_usESize;
        }
        else if (pString)
        {
            if (!pStringsA->m_pBase[I])
                ++pStringsA->m_usESize;
        }
        else if (pStringsA->m_pBase[I])
        {
            --pStringsA->m_usESize;
        }
        pStringsA->m_pBase[I] = pString;
    }
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00431020 XB1.2.1 0x82148A28 PC1.2 0x00430D60 PC1.1 - PC1.0 - XB1.0 -.
FileFinder::FILE_LOCATION FileFinder::Exist(const char* apName, char* apFilePath, UInt32 aiFlags, UInt32 aiArchiveType)
{
    if (aiArchiveType == 0xFFFFFFFF)
        aiArchiveType = 0xFFFF;
#else
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00431400 PC1.0 0x004314B0 XB1.0 ?.
FileFinder::FILE_LOCATION FileFinder::Exist(const char* apName, char* apFilePath, UInt32 aiFlags)
{
#endif
    char dataPath[0x104];
    if (apName[1] == ':')
        aiFlags |= SKIP_ARCHIVE | SKIP_PATHS;
    else if (apName[0] == '.' && apName[1] == '\\')
    {
        aiFlags |= SKIP_PATHS;
        apName += 2;
    }
    if (*apName == '\\')
        strcpy(dataPath, apName + 1);
    else
        strcpy(dataPath, apName);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    UInt32 eres = LookForFile(dataPath, aiFlags, aiArchiveType);
#else
    UInt32 eres = LookForFile(dataPath, aiFlags);
#endif
    if (!eres)
    {
        if (apFilePath)
            *apFilePath = 0;
    }
    else if (apFilePath)
        strcpy(apFilePath, dataPath);
    return (FileFinder::FILE_LOCATION)eres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00431110 XB1.2.1 0x82148C80 PC1.2 0x00430E50 PC1.1 0x004314E0 PC1.0 0x00431590 XB1.0 ?.
FileFinder::FILE_LOCATION FileFinder::LookForFile(char* apFilePath, UInt32 aiFlags)
{
    return LookForFile(apFilePath, aiFlags, 0xFFFF);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00431800 XB1.2.1 0x82148C98 PC1.2 0x004315B0 PC1.1 0x00431930 PC1.0 0x004319E0 XB1.0 ?.
FileFinder::FILE_LOCATION FileFinder::LookForFile(char* apFilePath, UInt32 aiFlags, UInt32 aiArchiveType)
{
#ifdef VIBLIVION
    // A mod folder file wins over the archive copy of it without waiting for the archive to be invalidated.
    if (!(aiFlags & SKIP_CWD))
    {
        if (port::IsModLayerFile(apFilePath))
            return HARDDRIVE;
        // Many callers pass asset paths without the Data\ prefix (e.g. "Textures\..."); check the Data-relative
        // mod location too so mod-only loose files are not hidden by the BSA. Not when the caller asked for no base
        // path probing, and not for a name that already says where it lives: prefixing those finds nothing.
        if (!(aiFlags & SKIP_PATHS) && apFilePath && *apFilePath && _strnicmp(apFilePath, "Data\\", 5) &&
            _strnicmp(apFilePath, "Data/", 5) && !port::IsAbsolutePath(apFilePath))
        {
            // Callers hand one of the game's path buffers, 0x104 wide as Exist's own and as the search paths below
            // assume; the name handed back has to fit that, which is why the prefix is measured, not guessed.
            char acDataPath[0x104];
            snprintf(acDataPath, sizeof(acDataPath), "Data\\%s", apFilePath);
            if (strlen(acDataPath) == strlen(apFilePath) + 5 && port::IsModLayerFile(acDataPath))
            {
                // Callers keep the returned name and open it relative to the working directory, so an unprefixed
                // name resolves to nothing and a master archive is dropped instead of read from the mod folder.
                // Hand back the Data-relative name that was found, as the search paths below do.
                strcpy(apFilePath, acDataPath);
                return HARDDRIVE;
            }
        }
    }
#endif
    if (!(aiFlags & SKIP_ARCHIVE) && ArchiveManager::FindFile(apFilePath, (ARCHIVE_TYPE)aiArchiveType))
        return ARCHIVE;
    if (!(aiFlags & SKIP_CWD) && _access(apFilePath, 0) != -1)
        return HARDDRIVE;
    if (!(aiFlags & SKIP_PATHS))
    {
        UInt32 J = NumPaths();
        for (UInt32 I = 0; I < J; I++)
        {
            const char* pSearchPath = Path(I);
            if (_strnicmp(apFilePath, pSearchPath, strlen(pSearchPath)))
            {
                char pname[0x104];
                strcpy(pname, Path(I));
                strcat(pname, apFilePath);
                if (_access(pname, 0) != -1)
                {
                    strcpy(apFilePath, pname);
                    return HARDDRIVE;
                }
            }
        }
    }
    return NOTFOUND;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00431B60 XB1.2.1 0x821486D0 PC1.2 0x00431910 PC1.1 0x00431F50 PC1.0 0x00432000 XB1.0 ?.
void FileFinder::_AddPath(const char* apPath)
{
    if (apPath)
    {
        UInt32 uilen = strlen(apPath);
        bool bslash = apPath[uilen - 1] != 0x5C;
        char* cp = (char*)FormHeap_Allocate(bslash + strlen(apPath) + 1);
        strcpy(cp, apPath);
        if (bslash)
        {
            cp[uilen] = 0x5C;
            cp[uilen + 1] = 0;
        }
        PathA.Add(cp);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00431370 XB1.2.1 0x821487C0 PC1.2 0x00431120 PC1.1 0x00431200 PC1.0 0x004312B0 XB1.0 ?.
bool FileFinder::AccessFile(const char* apName, NiFile::OpenMode aeMode)
{
    bool bResult;
    if (!aeMode)
        bResult = (FileFinder::pFinder ? FileFinder::pFinder->Exist(apName, 0, 0, -1) : 0) != 0;
    else
    {
        NiFile tempFile(apName, aeMode, 0);
        bResult = tempFile;
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00431440 XB1.2.1 ? PC1.2 0x004311F0 PC1.1 0x00431910 PC1.0 0x004319C0 XB1.0 ?.
NiFile* FileFinder::GetFile(const char* apName, NiFile::OpenMode aeMode, UInt32 aiSize)
{
    return FileFinder::GetFile(apName, aeMode, aiSize, 0xFFFF);
}

// Adds one file to a file list when it exists loose or in the archives.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00431460 XB1.2.1 0x82149140 PC1.2 0x00431210 PC1.1 0x00431AC0 PC1.0 0x00431B70 XB1.0 ?.
BSSimpleList<const char*>* FileFinder::BuildSingleFileList(const char* apSearchName, const char* apBaseFilename, UInt32 aiArchiveType,
    BSSimpleList<const char*>* apFileList)
{
    BSSimpleList<const char*>* pList = apFileList;
    if (!apFileList)
        pList = new BSSimpleList<const char*>;
    bool bFound = false;
#ifdef VIBLIVION
    // Listed folders are searched even with bInvalidateOlderFiles off, where the game has layers.
    if (ArchiveManager::bInvalidateOlderFiles.uValue.b || port::HasModLayers())
#else
    if (ArchiveManager::bInvalidateOlderFiles.uValue.b)
#endif
    {
        WIN32_FIND_DATAA kData;
#ifdef VIBLIVION
        HANDLE hFind = port::FindFirstFileModA(apSearchName, &kData);
#else
        HANDLE hFind = FindFirstFileA(apSearchName, &kData);
#endif
        if (hFind != INVALID_HANDLE_VALUE)
        {
#ifdef VIBLIVION
            port::FindCloseMod(hFind);
#else
            FindClose(hFind);
#endif
            bFound = true;
        }
    }
    if (bFound || ArchiveManager::FindFile(apSearchName, (ARCHIVE_TYPE)aiArchiveType))
    {
        UInt32 uiLength = strlen(apBaseFilename);
        const char* pOutputName = strrchr(apBaseFilename, '\\');
        const char* pName = strrchr(apSearchName, '\\');
        if (pOutputName && pName)
        {
            uiLength -= strlen(pOutputName + 1);
            char* pFile = (char*)FormHeap_Allocate(strlen(pName + 1) + uiLength + 1);
            memcpy(pFile, apBaseFilename, uiLength);
            pFile[uiLength] = 0;
            strcat(pFile, pName + 1);
            pList->AddHead(pFile);
        }
    }
    if (pList->IsEmpty())
    {
        delete pList;
        pList = 0;
    }
    return pList;
}

// FUNCTION PC1.2.1 0x004316E0 XB1.2.1 ? PC1.2 0x00431490 PC1.1 0x00431C90 PC1.0 0x00431D40 XB1.0 ?.
FileFinder::FileFinder()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pFileLoader = 0;
#endif
    if (!FileFinder::pFinder)
        FileFinder::pFinder = this;
    NiFile::SetFileCreateFunc(GetFile);
    NiFile::SetFileAccessFunc(AccessFile);
}

// FUNCTION PC1.2.1 0x00431770 XB1.2.1 0x821485D0 PC1.2 0x00431520 PC1.1 0x00431840 PC1.0 0x004318F0 XB1.0 ?.
FileFinder::~FileFinder()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    delete pFileLoader;
#endif
    for (UInt32 i = PathA.GetEffectiveSize(); i; )
    {
        --i;
        _RemovePath(i);
    }
    if (FileFinder::pFinder == this)
        FileFinder::pFinder = 0;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00404810 PC1.0 0x004046B0 XB1.0 ?.
BSFileLoader* FileFinder::GetFinderFileLoader()
{
    return FileFinder::pFinder ? FileFinder::pFinder->pFileLoader : 0;
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00430EF0 XB1.2.1 0x821488A8 PC1.2 0x00430C30 PC1.1 0x004312B0 PC1.0 0x00431360 XB1.0 ?.
NiFile* FileFinder::GetFile(const char* apName, NiFile::OpenMode aeMode,
    UInt32 aiSize, UInt32 aiArchiveType)
{
    NiFile* pfile = 0;
    if (FileFinder::pFinder)
    {
        if (aeMode == 1)
            pfile = new BSFile(apName, static_cast<NiFile::OpenMode>(aeMode), aiSize);
        else
        {
            char pfileName[780];
            UInt32 ewhere = FileFinder::pFinder->Exist(apName, pfileName, 0, 0xFFFFFFFF);
            if (ewhere)
            {
                if (ewhere == 2)
                {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    if (FileFinder::pFinder && FileFinder::pFinder->pFileLoader)
                        pfile = FileFinder::GetFinderFileLoader()->OpenArchiveFile(pfileName, aiArchiveType, true);
                    if (!pfile)
#endif
                    pfile = ArchiveManager::GetFile(pfileName, aiSize, (ARCHIVE_TYPE)aiArchiveType);
                }
                else
                    pfile = new BSFile(pfileName, static_cast<NiFile::OpenMode>(aeMode), aiSize);
            }
        }
    }
    return pfile;
}

// Builds the list of files matching a path, loose and in the archives.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00431970 XB1.2.1 0x82148EE8 PC1.2 0x00431720 PC1.1 0x00431D10 PC1.0 0x00431DC0 XB1.0 ?.
BSSimpleList<const char*>* FileFinder::BuildFileList(const char* apSearchName, const char* apBaseFilename, UInt32 aiArchiveType,
    BSSimpleList<const char*>* apFileList)
{
    if (!apSearchName || !apBaseFilename)
        return 0;
    if (!strstr(apSearchName, "*") && !strstr(apSearchName, "?"))
        return FileFinder::BuildSingleFileList(apSearchName, apBaseFilename, aiArchiveType, apFileList);
    BSSimpleList<const char*>* plist = apFileList;
    if (!apFileList)
        plist = new BSSimpleList<const char*>;
#ifdef VIBLIVION
    // Listed folders are listed even with bInvalidateOlderFiles off, where the game has layers.
    if (ArchiveManager::bInvalidateOlderFiles.uValue.b || port::HasModLayers())
#else
    if (ArchiveManager::bInvalidateOlderFiles.uValue.b)
#endif
    {
        WIN32_FIND_DATAA fileData;
#ifdef VIBLIVION
        HANDLE hfile = port::FindFirstFileModA(apSearchName, &fileData);
#else
        HANDLE hfile = FindFirstFileA(apSearchName, &fileData);
#endif
        if (hfile != INVALID_HANDLE_VALUE)
        {
            UInt32 iPathSize = strlen(apBaseFilename);
            const char* pbaseSlash = strrchr(apBaseFilename, '\\');
            if (pbaseSlash)
                iPathSize -= strlen(pbaseSlash + 1);
            do
            {
                char* pfound = (char*)FormHeap_Allocate(iPathSize + strlen(fileData.cFileName) + 1);
                memcpy(pfound, apBaseFilename, iPathSize);
                pfound[iPathSize] = 0;
                char* paddSlash = strrchr(pfound, '\\');
                if (paddSlash)
                {
                    strcpy(paddSlash + 1, fileData.cFileName);
                    plist->AddHead(pfound);
                }
            }
#ifdef VIBLIVION
            while (port::FindNextFileModA(hfile, &fileData));
            port::FindCloseMod(hfile);
#else
            while (FindNextFileA(hfile, &fileData));
            FindClose(hfile);
#endif
        }
    }
    ArchiveManager::AddToFileList(plist, apSearchName, apBaseFilename, (ARCHIVE_TYPE)aiArchiveType);
    if (plist->IsEmpty())
    {
        delete plist;
        plist = 0;
    }
    return plist;
}

// Loads a file and casts it to a BSFile.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00431130 XB1.2.1 0x821493F0 PC1.2 0x00430E70 PC1.1 0x004315A0 PC1.0 0x00431650 XB1.0 ?.
BSFile* FileFinder::GetBSFile(const char* apName, NiFile::OpenMode aeMode,
    UInt32 aiSize, UInt32 aiArchiveType)
{
    NiFile* pniFile = FileFinder::GetFile(apName, aeMode, aiSize, aiArchiveType);
    BSFile* pbsFile = dynamic_cast<BSFile*>(pniFile);
    if (!pbsFile)
    {
        delete pniFile;
        return 0;
    }
    return pbsFile;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00431690 XB1.2.1 0x821493F0 PC1.2 0x00431440 PC1.1 0x00431C40 PC1.0 0x00431CF0 XB1.0 ?.
BSFile* FileFinder::GetBSFile(const char* apName, NiFile::OpenMode aeMode,
    UInt32 aiSize)
{
    NiFile* pniFile = FileFinder::GetFile(apName, aeMode, aiSize,
        0xFFFF);
    BSFile* pbsFile = dynamic_cast<BSFile*>(pniFile);
    if (!pbsFile)
    {
        delete pniFile;
        return 0;
    }
    return pbsFile;
}

// Last write time of a file, or of the archive that holds it.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004315F0 XB1.2.1 0x82149350 PC1.2 0x004313A0 PC1.1 0x00431500 PC1.0 0x004315B0 XB1.0 ?.
bool BSArchiveFileFinder_GetFileTime(const char* path, FILETIME* fileTime,
    UInt32 typeMask)
{
    WIN32_FIND_DATAA findData;
    memset(fileTime, 0, sizeof(*fileTime));
    Archive* archive = ArchiveManager::GetArchiveForFile(path, (ARCHIVE_TYPE)typeMask);
    if (archive)
        path = archive->pFileName;
#ifdef VIBLIVION
    HANDLE find = port::FindFirstFileModA(path, &findData);
#else
    HANDLE find = FindFirstFileA(path, &findData);
#endif
    if (find != INVALID_HANDLE_VALUE)
    {
        fileTime->dwLowDateTime = findData.ftLastWriteTime.dwLowDateTime;
        fileTime->dwHighDateTime = findData.ftLastWriteTime.dwHighDateTime;
#ifdef VIBLIVION
        port::FindCloseMod(find);
#else
        FindClose(find);
#endif
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 FileFinder::NumPaths()
{
    return PathA.GetEffectiveSize();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const char* FileFinder::Path(UInt32 auiIndex)
{
    return this->PathA.GetAt(auiIndex);
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
extern SettingT<INISettingCollection> bUseBackgroundFileLoader;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00431770 PC1.0 0x00431820 XB1.0 ?.
void FileFinder::CreateFileLoader()
{
    if (pFinder && !pFinder->pFileLoader && bUseBackgroundFileLoader.uValue.b)
    {
        NiProcessorAffinity kAffinity = { 4, 0xC };
        pFinder->pFileLoader = new BSFileLoader(kAffinity);
    }
}
#endif
