// Windows mod-folder overlay and the INI/list helpers used by Modlist.ini / Loadorder.ini / Archives.ini.
// The retail project file lists this unit, so it has to exclude itself when the port is not being built: a
// retail build compiles nothing from it. FilesPosix.cpp and MusicMp3.cpp guard themselves the same way.
#if defined(_WIN32) && defined(VIBLIVION)

#include "Port/Platform.h"
#include "Port/FindOverlay.h"
#include "Port/PortLog.h"

#include <windows.h>
#include <io.h>
#include <sys/stat.h>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
static std::string g_kUserDir;
static std::string g_kDataRoot;
static std::vector<std::string> g_kModLayers;
// Lowercased copies: every lookup compares a path against the fixed side many times, and the copies keep that
// side from being lowered again per call. They follow the originals wherever those are assigned.
static std::string g_kDataRootLow;
static std::vector<std::string> g_kModLayersLow;
static std::shared_timed_mutex g_kLayerLock;
static std::unordered_map<std::string, std::string> g_kLayerHits;

static void Trim(std::string& akText)
{
    size_t uiStart = 0;
    while (uiStart < akText.size() &&
           (akText[uiStart] == ' ' || akText[uiStart] == '\t' || akText[uiStart] == '\r' || akText[uiStart] == '\n'))
        uiStart++;
    size_t uiEnd = akText.size();
    while (uiEnd > uiStart && (akText[uiEnd - 1] == ' ' || akText[uiEnd - 1] == '\t' || akText[uiEnd - 1] == '\r' ||
                               akText[uiEnd - 1] == '\n'))
        uiEnd--;
    akText = akText.substr(uiStart, uiEnd - uiStart);
}

static bool KeyMatch(const char* apLeft, const char* apRight)
{
    if (!apLeft || !apRight)
        return false;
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
    return *apLeft == 0 && *apRight == 0;
}

static bool StartsWithNoCase(const char* apText, const char* apPrefix)
{
    if (!apText || !apPrefix)
        return false;
    while (*apPrefix)
    {
        char cLeft = *apText++;
        char cRight = *apPrefix++;
        if (!cLeft)
            return false;
        if (cLeft >= 'A' && cLeft <= 'Z')
            cLeft = (char)(cLeft - 'A' + 'a');
        if (cRight >= 'A' && cRight <= 'Z')
            cRight = (char)(cRight - 'A' + 'a');
        if (cLeft != cRight)
            return false;
    }
    return true;
}

static std::string Lower(std::string akText)
{
    for (size_t i = 0; i < akText.size(); i++)
    {
        if (akText[i] >= 'A' && akText[i] <= 'Z')
            akText[i] = (char)(akText[i] - 'A' + 'a');
    }
    return akText;
}

static std::string Backslashes(const std::string& akPath)
{
    std::string kPath = akPath;
    for (size_t i = 0; i < kPath.size(); i++)
    {
        if (kPath[i] == '/')
            kPath[i] = '\\';
    }
    return kPath;
}

static std::string TrimSeparator(std::string akPath)
{
    while (akPath.size() > 3 && (akPath.back() == '\\' || akPath.back() == '/'))
        akPath.pop_back();
    return akPath;
}

static std::string FullPath(const std::string& akPath)
{
    if (akPath.empty())
        return std::string();
    std::string kPath = Backslashes(akPath);
        // sdmc:/ is an absolute path on Switch; Windows cannot resolve it, so keep it verbatim.
    if (StartsWithNoCase(kPath.c_str(), "sdmc:"))
        return kPath;
    // The resolver hands out paths up to 2048 characters, so a full path longer than the old MAX_PATH must survive
    // here instead of being thrown away by truncation.
    char acBuffer[2048];
    DWORD uiLength = GetFullPathNameA(kPath.c_str(), sizeof(acBuffer), acBuffer, NULL);
    if (!uiLength || uiLength >= sizeof(acBuffer))
        return kPath;
    return std::string(acBuffer, uiLength);
}

static std::string DirOf(const std::string& akPath)
{
    size_t uiSlash = akPath.find_last_of("\\/");
    return uiSlash == std::string::npos ? std::string(".\\") : akPath.substr(0, uiSlash + 1);
}

static std::string JoinPath(const std::string& akRoot, const std::string& akName)
{
    if (akRoot.empty())
        return akName;
    if (akRoot.back() == '\\' || akRoot.back() == '/')
        return akRoot + akName;
    return akRoot + "\\" + akName;
}

static std::string HomeDir()
{
    const char* pHome = getenv("USERPROFILE");
    if (!pHome || !*pHome)
        pHome = getenv("HOME");
    return pHome && *pHome ? FullPath(pHome) : std::string();
}

static std::vector<std::string> ReadSectionLines(const char* apPath, const char* apSection)
{
    std::vector<std::string> kLines;
    if (!apPath || !*apPath || !apSection || !*apSection)
        return kLines;
    HANDLE hFile = CreateFileA(apPath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
                               FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return kLines;
    DWORD uiSize = GetFileSize(hFile, NULL);
    if (uiSize == INVALID_FILE_SIZE || uiSize == 0)
    {
        CloseHandle(hFile);
        return kLines;
    }
    std::string kBuffer;
    kBuffer.resize(uiSize);
    DWORD uiRead = 0;
    if (!ReadFile(hFile, &kBuffer[0], uiSize, &uiRead, NULL))
    {
        CloseHandle(hFile);
        return kLines;
    }
    CloseHandle(hFile);
    kBuffer.resize(uiRead);

    bool bInSection = false;
    size_t uiPos = 0;
    while (uiPos < kBuffer.size())
    {
        size_t uiEnd = uiPos;
        while (uiEnd < kBuffer.size() && kBuffer[uiEnd] != '\n' && kBuffer[uiEnd] != '\r')
            uiEnd++;
        std::string kLine = kBuffer.substr(uiPos, uiEnd - uiPos);
        uiPos = uiEnd;
        while (uiPos < kBuffer.size() && (kBuffer[uiPos] == '\n' || kBuffer[uiPos] == '\r'))
            uiPos++;
        Trim(kLine);
        if (kLine.empty() || kLine[0] == ';' || kLine[0] == '#')
            continue;
        if (kLine.front() == '[' && kLine.back() == ']')
        {
            std::string kSection = kLine.substr(1, kLine.size() - 2);
            Trim(kSection);
            bInSection = KeyMatch(kSection.c_str(), apSection);
            continue;
        }
        if (bInSection)
            kLines.push_back(kLine);
    }
    return kLines;
}

// The entries and their separators, followed by the extra NUL that ends the block. The return value counts the
// entry bytes only, so a missing file, a missing section and a section that holds no line all read as nothing
// listed: callers test it to decide whether the user listed anything, and an empty section must not win over the
// list built into the game. Same contract as the POSIX port.
static UInt32 CopyList(const std::vector<std::string>& akItems, char* acOut, UInt32 auiSize)
{
    if (!acOut || auiSize < 2)
        return 0;
    UInt32 uiPos = 0;
    for (size_t i = 0; i < akItems.size(); i++)
    {
        const std::string& akItem = akItems[i];
        UInt32 uiNeed = (UInt32)akItem.size() + 1;
        if (uiPos + uiNeed + 1 > auiSize)
        {
            // Out of room: the block is still terminated, and a full buffer reports the truncated entries.
            acOut[uiPos] = 0;
            if (uiPos + 1 < auiSize)
                acOut[uiPos + 1] = 0;
            return auiSize - 2;
        }
        memcpy(acOut + uiPos, akItem.c_str(), uiNeed);
        uiPos += uiNeed;
    }
    acOut[uiPos] = 0;
    if (uiPos == 0 && auiSize > 1)
        acOut[1] = 0;
    return uiPos;
}

static std::vector<std::string> ModNames(const std::string& akIniPath)
{
    char acListFile[0x104];
    std::string kListFile = akIniPath;
    if (port::UserFilePath("Modlist.ini", acListFile, sizeof(acListFile)))
        kListFile = acListFile;
    PortLog("mods: list from \"%s\"\n", kListFile.c_str());

    std::vector<char> kBuffer(0x4000);
    UInt32 uiUsed = port::ReadUserList("Mods", "Mod", kBuffer.data(), (UInt32)kBuffer.size(), kListFile.c_str());
    std::vector<std::string> kNames;
    for (char* p = kBuffer.data(); *p && (size_t)(p - kBuffer.data()) < uiUsed; p += strlen(p) + 1)
        kNames.push_back(p);
    return kNames;
}

static std::vector<std::string> ModLayers(const std::string& akIniPath)
{
    const char* pRoot = getenv("VIBLIVION_MODS");
    std::string kRoot = FullPath(pRoot && *pRoot ? pRoot : "Mods");
    std::vector<std::string> kLayers;
    std::vector<std::string> kNames = ModNames(akIniPath);
    for (size_t i = 0; i < kNames.size(); i++)
    {
        std::string kName = kNames[i];
        Trim(kName);
        if (kName.empty() || kName[0] == ';' || kName[0] == '#')
            continue;
        std::string kPath;
        if (kName[0] == '~' && (kName.size() == 1 || kName[1] == '\\' || kName[1] == '/'))
        {
            std::string kHome = HomeDir();
            if (kHome.empty())
            {
                PortLog("mods: no home folder for the mod \"%s\"\n", kName.c_str());
                continue;
            }
            kPath = JoinPath(kHome, kName.substr(kName.size() == 1 ? 1 : 2));
        }
        else if (port::IsAbsolutePath(kName.c_str()))
            kPath = kName;
        else
            kPath = JoinPath(kRoot, kName);
        kPath = FullPath(kPath);

        DWORD uiAttrs = GetFileAttributesA(kPath.c_str());
        if (uiAttrs == INVALID_FILE_ATTRIBUTES || !(uiAttrs & FILE_ATTRIBUTE_DIRECTORY))
        {
            PortLog("mods: no folder \"%s\" for the mod \"%s\"\n", kPath.c_str(), kName.c_str());
            continue;
        }
            // A repeated name keeps its last place: the later entry is the one that wins.
        std::string kKey = Lower(kPath);
        for (size_t j = 0; j < kLayers.size(); j++)
        {
            if (Lower(kLayers[j]) == kKey)
            {
                kLayers.erase(kLayers.begin() + j);
                break;
            }
        }
        kLayers.push_back(kPath);
    }
    return kLayers;
}

static bool UnderLayer(const std::string& akPath)
{
    std::string kPath = Lower(akPath);
    for (size_t i = 0; i < g_kModLayersLow.size(); i++)
    {
        const std::string& kLayer = g_kModLayersLow[i];
        if (kPath == kLayer || (kPath.size() > kLayer.size() && kPath[kLayer.size()] == '\\' &&
                                kPath.compare(0, kLayer.size(), kLayer) == 0))
            return true;
    }
    return false;
}

static bool DataRemainder(const std::string& akPath, std::string& akRemainder)
{
    if (g_kDataRootLow.empty())
        return false;
    std::string kPath = Lower(akPath);
    size_t uiRoot = g_kDataRootLow.size();
    if (kPath.size() <= uiRoot + 1 || kPath[uiRoot] != '\\' || kPath.compare(0, uiRoot, g_kDataRootLow) != 0)
        return false;
    akRemainder = akPath.substr(uiRoot + 1);
    return !akRemainder.empty();
}

// The layer entry standing in for a resolved Data path, or empty. abFolder asks for a folder: a file of the same
// name does not hide a folder in the layers below it. Any entry answers a file probe, because a mod is allowed to
// ship a folder where Data has a file of that name, and the POSIX port treats it as a hit; matching that keeps the
// two platforms resolving the same mod setup to the same file.
static std::string LayerPath(const std::string& akRemainder, bool abFolder)
{
    for (size_t i = g_kModLayers.size(); i-- > 0;)
    {
        std::string kPath = JoinPath(g_kModLayers[i], akRemainder);
        DWORD uiAttrs = GetFileAttributesA(kPath.c_str());
        if (uiAttrs == INVALID_FILE_ATTRIBUTES)
            continue;
        if (!abFolder || (uiAttrs & FILE_ATTRIBUTE_DIRECTORY) != 0)
            return kPath;
    }
    return std::string();
}

static std::string ResolveReadString(const char* apPath)
{
    std::string kPath = FullPath(apPath ? apPath : "");
    if (kPath.empty() || g_kModLayers.empty() || UnderLayer(kPath))
        return kPath;
    std::string kRemainder;
    if (!DataRemainder(kPath, kRemainder))
        return kPath;
    std::string kKey = Lower(kPath);
    {
        std::shared_lock<std::shared_timed_mutex> kLock(g_kLayerLock);
        std::unordered_map<std::string, std::string>::const_iterator it = g_kLayerHits.find(kKey);
        if (it != g_kLayerHits.end())
            return it->second.empty() ? kPath : it->second;
    }
    std::string kHit = LayerPath(kRemainder, false);
    std::unique_lock<std::shared_timed_mutex> kLock(g_kLayerLock);
    g_kLayerHits[kKey] = kHit;
    return kHit.empty() ? kPath : kHit;
}

    // A find handle is a snapshot of the merged listing: the first entry is handed out by FindFirst, the rest by
    // FindNext. Snapshotting avoids keeping a live Win32 search handle open per listing.
struct ModFind
{
    std::vector<WIN32_FIND_DATAA> kEntries;
    size_t uiNext;
};

static time_t FindFileTime(const FILETIME& akTime)
{
    ULARGE_INTEGER kValue;
    kValue.LowPart = akTime.dwLowDateTime;
    kValue.HighPart = akTime.dwHighDateTime;
    // A file system without timestamps reports 0; subtracting the epoch shift would wrap that into 1601.
    if (kValue.QuadPart <= 116444736000000000ULL)
        return 0;
    return (time_t)(kValue.QuadPart / 10000000ULL - 11644473600ULL);
}

static void ToFindData(const WIN32_FIND_DATAA& akSrc, struct _finddata64i32_t* apDst)
{
    apDst->attrib = akSrc.dwFileAttributes & 0x3F;
    apDst->time_create = FindFileTime(akSrc.ftCreationTime);
    apDst->time_access = FindFileTime(akSrc.ftLastAccessTime);
    apDst->time_write = FindFileTime(akSrc.ftLastWriteTime);
    apDst->size = akSrc.nFileSizeLow;
    snprintf(apDst->name, sizeof(apDst->name), "%s", akSrc.cFileName);
}

    // Adds a folder's matches to the listing, keeping the first name seen. Callers list higher priority folders
    // first, so a name supplied by a later mod hides the same name in an earlier mod or in Data.
static bool ListFindMatches(const std::string& akDir, const std::string& akPattern,
                            std::vector<WIN32_FIND_DATAA>& arOut, std::unordered_set<std::string>& arSeen)
{
    WIN32_FIND_DATAA kData;
    HANDLE h = FindFirstFileA(JoinPath(akDir, akPattern).c_str(), &kData);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    do
    {
        if (!strcmp(kData.cFileName, ".") || !strcmp(kData.cFileName, ".."))
            continue;
        if (!arSeen.insert(Lower(kData.cFileName)).second)
            continue;
        arOut.push_back(kData);
    } while (FindNextFileA(h, &kData));
    FindClose(h);
    return true;
}

    // The part of a search folder below Data; empty when the folder is Data itself.
static bool FindRemainder(const std::string& akDir, std::string& akRemainder)
{
    if (g_kDataRootLow.empty())
        return false;
    std::string kPath = Lower(akDir);
    if (kPath == g_kDataRootLow)
    {
        akRemainder.clear();
        return true;
    }
    size_t uiRoot = g_kDataRootLow.size();
    if (kPath.size() <= uiRoot || kPath[uiRoot] != '\\' || kPath.compare(0, uiRoot, g_kDataRootLow) != 0)
        return false;
    akRemainder = akDir.substr(uiRoot + 1);
    return true;
}

    // A merged directory listing together with the write times the listed folders had at the time of the listing.
    // The game asks for a folder's files per reference, and without a kept listing every question re-walked the
    // Data folder and every mod folder below it.
struct FindCache
{
    std::vector<std::pair<std::string, FILETIME>> kFolders;  // the folders listed, in priority order
    std::vector<WIN32_FIND_DATAA> kEntries;                  // the pattern-free merged listing, first name wins
};
static std::unordered_map<std::string, FindCache> g_kFindLists;  // full directory -> listing, keyed case-free
static std::mutex g_kFindLock;
static const size_t kMaxFindLists = 4096;  // the folders the game lists stay far below this; the map rebuilds whole

    // The last write time of a folder. A missing folder times as zero, so creating it later does not look fresh.
static void FolderTime(const std::string& akFolder, FILETIME& arTime)
{
    WIN32_FILE_ATTRIBUTE_DATA kData;
    if (!GetFileAttributesExA(akFolder.c_str(), GetFileExInfoStandard, &kData))
    {
        arTime.dwLowDateTime = 0;
        arTime.dwHighDateTime = 0;
        return;
    }
    arTime = kData.ftLastWriteTime;
}

    // Whether every listed folder still has the time the listing was taken at. One attribute read per folder finds
    // files added, removed or renamed in Data or in a mod folder without a restart.
static bool ListingFresh(const FindCache& akCache)
{
    for (size_t i = 0; i < akCache.kFolders.size(); i++)
    {
        FILETIME kNow;
        FolderTime(akCache.kFolders[i].first, kNow);
        if (kNow.dwLowDateTime != akCache.kFolders[i].second.dwLowDateTime ||
            kNow.dwHighDateTime != akCache.kFolders[i].second.dwHighDateTime)
            return false;
    }
    return true;
}

static char LowerChar(char acText) { return acText >= 'A' && acText <= 'Z' ? (char)(acText - 'A' + 'a') : acText; }

    // The Win32 search match as the API itself behaves it: '*' stands for any run of characters, '?' for one, and
    // the comparison ignores case.
static bool MatchSpec(const char* apName, const char* apSpec)
{
    size_t uiName = 0;
    size_t uiSpec = 0;
    size_t uiStar = (size_t)-1;
    size_t uiResume = 0;
    while (apName[uiName])
    {
        char cSpec = apSpec[uiSpec];
        if (cSpec == '*')
        {
            uiStar = uiSpec++;
            uiResume = uiName;
        }
        else if (cSpec == '?' || LowerChar(cSpec) == LowerChar(apName[uiName]))
        {
            uiSpec++;
            uiName++;
        }
        else if (uiStar != (size_t)-1)
        {
            uiSpec = uiStar + 1;
            uiName = ++uiResume;
        }
        else
            return false;
    }
    while (apSpec[uiSpec] == '*')
        uiSpec++;
    return apSpec[uiSpec] == 0;
}

static void BuildFindList(const char* apSpec, std::vector<WIN32_FIND_DATAA>& arOut)
{
    std::string kSpec = Backslashes(apSpec ? apSpec : "");
    size_t uiSlash = kSpec.find_last_of("\\/");
    std::string kDir = uiSlash == std::string::npos ? std::string(".\\") : kSpec.substr(0, uiSlash);
    std::string kPattern = uiSlash == std::string::npos ? kSpec : kSpec.substr(uiSlash + 1);
    if (kPattern == "*.*")
        kPattern = "*";
    std::string kFull = FullPath(kDir);
    std::string kRemainder;
    bool bUnder = FindRemainder(kFull, kRemainder);
    std::string kKey = Lower(kFull);
    std::lock_guard<std::mutex> kLock(g_kFindLock);
    FindCache* pCache = NULL;
    std::unordered_map<std::string, FindCache>::iterator it = g_kFindLists.find(kKey);
    if (it != g_kFindLists.end())
    {
        if (ListingFresh(it->second))
            pCache = &it->second;
        else
            g_kFindLists.erase(it);
    }
    if (!pCache)
    {
        if (g_kFindLists.size() >= kMaxFindLists)
            g_kFindLists.clear();
        FindCache kCache;
        std::unordered_set<std::string> kSeen;
        if (bUnder)
        {
                // Walk the mods backwards: the last listed mod keeps its name when several supply one.
            for (size_t i = g_kModLayers.size(); i-- > 0;)
            {
                std::string kLayer = JoinPath(g_kModLayers[i], kRemainder);
                FILETIME kTime;
                FolderTime(kLayer, kTime);
                kCache.kFolders.push_back(std::make_pair(kLayer, kTime));
                ListFindMatches(kLayer, "*", kCache.kEntries, kSeen);
            }
        }
        FILETIME kOwnTime;
        FolderTime(kFull, kOwnTime);
        kCache.kFolders.push_back(std::make_pair(kFull, kOwnTime));
        ListFindMatches(kFull, "*", kCache.kEntries, kSeen);
        pCache = &g_kFindLists.emplace(kKey, std::move(kCache)).first->second;
    }
    for (size_t i = 0; i < pCache->kEntries.size(); i++)
        if (kPattern == "*" || MatchSpec(pCache->kEntries[i].cFileName, kPattern.c_str()))
            arOut.push_back(pCache->kEntries[i]);
}
}  // namespace

namespace port
{
void SetModList(const char* apIniPath)
{
    g_kUserDir = DirOf(apIniPath && *apIniPath ? apIniPath : "Oblivion.ini");
    g_kDataRoot = TrimSeparator(FullPath("Data"));
    // The caller names the INI the game actually read; hardcoding "Oblivion.ini" would miss a mod list held in a
    // differently named profile INI. Modlist.ini beside it still wins inside ModNames.
    std::vector<std::string> kLayers = ModLayers(apIniPath && *apIniPath ? apIniPath : "Oblivion.ini");
    {
        std::unique_lock<std::shared_timed_mutex> kLock(g_kLayerLock);
        g_kModLayers = kLayers;
        g_kModLayersLow.clear();
        for (size_t i = 0; i < g_kModLayers.size(); i++)
            g_kModLayersLow.push_back(Lower(g_kModLayers[i]));
        g_kLayerHits.clear();
    }
    {
            // A merged listing shows the mod folders in it, so a new list invalidates every kept listing.
        std::lock_guard<std::mutex> kFindLock(g_kFindLock);
        g_kFindLists.clear();
    }
    g_kDataRootLow = Lower(g_kDataRoot);
    PortLog("mods: %u Windows mod folder(s) enabled\n", (UInt32)g_kModLayers.size());
}

bool IsModLayerFile(const char* apPath)
{
    if (!apPath || g_kModLayers.empty())
        return false;
    std::string kPath = FullPath(apPath);
    std::string kRead = ResolveReadString(kPath.c_str());
    return !KeyMatch(kRead.c_str(), kPath.c_str());
}

bool HasModLayers() { return !g_kModLayers.empty(); }

const char* ResolveReadPathTemp(const char* apPath)
{
    static thread_local char s_acBuffer[4][2048];
    static thread_local UInt32 s_iNext = 0;
    char* p = s_acBuffer[s_iNext++ & 3];
    std::string kPath = ResolveReadString(apPath);
    snprintf(p, sizeof(s_acBuffer[0]), "%s", kPath.c_str());
    return p;
}

FILE* OpenReadFile(const char* apPath, const char* apMode)
{
    return apPath && apMode ? fopen(ResolveReadPathTemp(apPath), apMode) : NULL;
}

int AccessReadFile(const char* apPath, int aiMode)
{
    return apPath ? _access(ResolveReadPathTemp(apPath), aiMode) : -1;
}

int StatReadFile(const char* apPath, struct _stat* apStat)
{
    return apPath && apStat ? _stat(ResolveReadPathTemp(apPath), apStat) : -1;
}

HANDLE FindFirstFileModA(const char* apFileName, LPWIN32_FIND_DATAA apData)
{
    if (!apFileName || !apData)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return INVALID_HANDLE_VALUE;
    }
    std::vector<WIN32_FIND_DATAA> kEntries;
    BuildFindList(apFileName, kEntries);
    if (kEntries.empty())
    {
        SetLastError(ERROR_FILE_NOT_FOUND);
        return INVALID_HANDLE_VALUE;
    }
    ModFind* p = new ModFind;
    p->kEntries = kEntries;
    p->uiNext = 1;
    *apData = p->kEntries[0];
    return reinterpret_cast<HANDLE>(p);
}

BOOL FindNextFileModA(HANDLE aHandle, LPWIN32_FIND_DATAA apData)
{
    if (!aHandle || aHandle == INVALID_HANDLE_VALUE || !apData)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    ModFind* p = reinterpret_cast<ModFind*>(aHandle);
    if (p->uiNext >= p->kEntries.size())
    {
        SetLastError(ERROR_NO_MORE_FILES);
        return FALSE;
    }
    *apData = p->kEntries[p->uiNext++];
    return TRUE;
}

BOOL FindCloseMod(HANDLE aHandle)
{
    if (!aHandle || aHandle == INVALID_HANDLE_VALUE)
        return FALSE;
    delete reinterpret_cast<ModFind*>(aHandle);
    return TRUE;
}

intptr_t FindFirstFileModI64(const char* apFilespec, struct _finddata64i32_t* apInfo)
{
    WIN32_FIND_DATAA kData;
    HANDLE h = FindFirstFileModA(apFilespec, &kData);
    if (h == INVALID_HANDLE_VALUE)
    {
        errno = ENOENT;
        return -1;
    }
    ToFindData(kData, apInfo);
    return (intptr_t)h;
}

int FindNextFileModI64(intptr_t aHandle, struct _finddata64i32_t* apInfo)
{
    WIN32_FIND_DATAA kData;
    if (!FindNextFileModA((HANDLE)aHandle, &kData))
    {
        errno = ENOENT;
        return -1;
    }
    ToFindData(kData, apInfo);
    return 0;
}

int FindCloseModI64(intptr_t aHandle) { return FindCloseMod((HANDLE)aHandle) ? 0 : -1; }

bool UserFilePath(const char* apName, char* acPath, UInt32 auiSize)
{
    if (!apName || !*apName || !acPath || auiSize < 2)
        return false;
    std::string kPath = JoinPath(g_kUserDir.empty() ? std::string(".\\") : g_kUserDir, apName);
    DWORD uiAttrs = GetFileAttributesA(kPath.c_str());
    if (uiAttrs == INVALID_FILE_ATTRIBUTES || (uiAttrs & FILE_ATTRIBUTE_DIRECTORY))
        return false;
    if (kPath.size() + 1 > auiSize)
        return false;
    memcpy(acPath, kPath.c_str(), kPath.size() + 1);
    return true;
}

UInt32 ReadUserList(const char* apSection, const char* apKey, char* acOut, UInt32 auiSize, const char* apPath)
{
    if (!acOut || auiSize < 2)
        return 0;
    acOut[0] = 0;
    acOut[1] = 0;
    std::vector<std::string> kLines = ReadSectionLines(apPath, apSection);
    std::vector<std::string> kOut;
    for (size_t i = 0; i < kLines.size(); i++)
    {
        std::string kLine = kLines[i];
        if (!apKey || !*apKey)
        {
                // Bare-line mode: skip key=value entries, keep plain lines.
            if (kLine.find('=') != std::string::npos)
                continue;
            Trim(kLine);
            if (!kLine.empty())
                kOut.push_back(kLine);
            continue;
        }
        size_t uiEquals = kLine.find('=');
        if (uiEquals == std::string::npos)
            continue;
        std::string kKey = kLine.substr(0, uiEquals);
        std::string kValue = kLine.substr(uiEquals + 1);
        Trim(kKey);
        Trim(kValue);
        if (!KeyMatch(kKey.c_str(), apKey))
            continue;
        if (!kValue.empty())
            kOut.push_back(kValue);
    }
    return CopyList(kOut, acOut, auiSize);
}
}  // namespace port

#endif
