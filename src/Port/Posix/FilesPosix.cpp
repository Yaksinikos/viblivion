// Win32Compat.h on POSIX: path resolution, the file and find API, INI files and shell folders.
// Paths: backslashes become slashes and each component is matched case-insensitively. Directory listings are
// cached; Data is indexed once at startup and treated as read-only, other folders are re-listed when a name is
// missing and the folder changed. Files the game creates through this layer go into the cache directly.
#ifndef _WIN32

#include "Port/Platform.h"
#include "Port/Win32Compat.h"
#include "Port/Posix/HandlePosix.h"
#include "Port/PortLog.h"
#include <dirent.h>
#include <fnmatch.h>
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace port
{
    void FlushIniWrites();   // Port/Platform.h
}
#include <sys/statvfs.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#define st_mtim st_mtimespec
#define st_atim st_atimespec
#endif

#undef fopen
// The link wraps fopen (-Wl,--wrap=fopen): the macro in Win32Compat.h is undone by <cstdio>, so every fopen in
// the game's objects reaches OpenFile through __wrap_fopen; __real_fopen is libc's.
#ifdef __APPLE__
// No --wrap in ld64; libc++ keeps the Win32Compat.h macro, so only this file reaches libc's fopen.
static FILE* __real_fopen(const char* apPath, const char* apMode) { return fopen(apPath, apMode); }
#else
extern "C" FILE* __real_fopen(const char* apPath, const char* apMode);
#endif

namespace
{
    struct DirCache
    {
        std::unordered_map<std::string, std::string> kNames;   // lower case -> on disk
        struct timespec kMtime;
        bool bFixed;   // Data: never re-listed
    };

    std::shared_timed_mutex g_kCacheLock;
    std::unordered_map<std::string, DirCache>* g_pDirs;
    std::string* g_pDataRoot;   // resolved Data folder; set once at startup
    std::string* g_pDataRootAbs;   // the same folder with the working directory in front; see IndexDataFolder

    // Whether a resolved path is this root folder or a folder below it, ignoring case: Resolve keeps a name as
    // given once a folder is missing, so one folder reaches the callers in more than one spelling.
    static bool AtOrBelow(const std::string& akPath, const std::string& arRoot)
    {
        return akPath.size() >= arRoot.size() && !strncasecmp(akPath.c_str(), arRoot.c_str(), arRoot.size()) &&
               (akPath.size() == arRoot.size() || akPath[arRoot.size()] == '/');
    }

    // Data is read-only while the game runs (writes through this layer update the cache): a folder listed once is
    // never re-listed, so misses cost no stat. The absolute root counts too, see IndexDataFolder.
    bool UnderData(const std::string& akDir)
    {
        if (!g_pDataRoot)
            return false;
        return AtOrBelow(akDir, *g_pDataRoot) || (g_pDataRootAbs && AtOrBelow(akDir, *g_pDataRootAbs));
    }

    // Mod layers: one folder per mod, read through the Data folder they override (SetModList). The list is in
    // config order, so index 0 is the lowest priority and the last entry wins.
    std::vector<std::string> g_kModLayers;
    std::unordered_map<std::string, std::string>* g_pLayerHits;   // resolved path -> layer file, empty for none
    const size_t kMaxLayerHits = 200000;   // the game's loose-file cache is the same order: answers stop being kept

    // A folder below a mod layer; the layers hold no writes and are listed as little as Data is (UnderData).
    bool UnderLayer(const std::string& akDir)
    {
        for (const std::string& r : g_kModLayers)
            if (AtOrBelow(akDir, r))
                return true;
        return false;
    }

    // The part of a resolved path below one Data root, or null when it is not below it.
    static const char* BelowRoot(const std::string& akPath, const std::string& arRoot)
    {
        if (akPath.size() <= arRoot.size() + 1 || !AtOrBelow(akPath, arRoot))
            return 0;
        return akPath.c_str() + arRoot.size() + 1;
    }

    // The part of a resolved path below the Data folder, or null when it is not below it. Resolve keeps the name
    // as given once a folder is missing, so the root is compared without case.
    const char* DataRemainder(const std::string& akPath)
    {
        if (!g_pDataRoot)
            return 0;
        const char* pRest = BelowRoot(akPath, *g_pDataRoot);
        if (!pRest && g_pDataRootAbs)
            pRest = BelowRoot(akPath, *g_pDataRootAbs);
        return pRest;
    }

    std::string Lower(const char* p, size_t n)
    {
        std::string s(p, n);
        for (char& c : s)
            c = (char)tolower((unsigned char)c);
        return s;
    }

    bool ListDir(const std::string& akDir, DirCache& akOut)
    {
        DIR* d = opendir(akDir.empty() ? "." : akDir.c_str());
        if (!d)
            return false;
        akOut.kNames.clear();
        while (dirent* e = readdir(d))
        {
            if (e->d_name[0] == '.' && (!e->d_name[1] || (e->d_name[1] == '.' && !e->d_name[2])))
                continue;
            akOut.kNames.emplace(Lower(e->d_name, strlen(e->d_name)), e->d_name);
        }
        closedir(d);
        struct stat s;
        if (!stat(akDir.empty() ? "." : akDir.c_str(), &s))
            akOut.kMtime = s.st_mtim;
        return true;
    }

    // On-disk name of akName in akDir, or empty. Caller holds no lock.
    std::string Lookup(const std::string& akDir, const char* apName, size_t auiLen)
    {
        std::string kLow = Lower(apName, auiLen);
        {
            std::shared_lock<std::shared_timed_mutex> l(g_kCacheLock);
            if (g_pDirs)
            {
                auto it = g_pDirs->find(akDir);
                if (it != g_pDirs->end())
                {
                    auto n = it->second.kNames.find(kLow);
                    if (n != it->second.kNames.end())
                        return n->second;
                    if (it->second.bFixed)
                        return std::string();
                    struct stat s;
                    if (stat(akDir.empty() ? "." : akDir.c_str(), &s) ||
                        (s.st_mtim.tv_sec == it->second.kMtime.tv_sec && s.st_mtim.tv_nsec == it->second.kMtime.tv_nsec))
                        return std::string();
                }
            }
        }
        DirCache kNew;
        kNew.bFixed = UnderData(akDir) || UnderLayer(akDir);
        if (!ListDir(akDir, kNew))
            return std::string();
        std::string kFound;
        auto n = kNew.kNames.find(kLow);
        if (n != kNew.kNames.end())
            kFound = n->second;
        std::unique_lock<std::shared_timed_mutex> l(g_kCacheLock);
        if (!g_pDirs)
            g_pDirs = new std::unordered_map<std::string, DirCache>;
        (*g_pDirs)[akDir] = std::move(kNew);
        return kFound;
    }

    void SplitParent(const std::string& akPath, std::string& akDir, std::string& akName)
    {
        size_t i = akPath.rfind('/');
        if (i == std::string::npos)
        {
            akDir.clear();
            akName = akPath;
        }
        else
        {
            akDir = i ? akPath.substr(0, i) : std::string("/");
            akName = akPath.substr(i + 1);
        }
    }

    // FindFirstFile listings under Data: random sound picks list a folder each time (an SD opendir per footstep).
    struct FindList
    {
        std::vector<std::string> kNames;
        std::vector<unsigned char> kTypes;
        std::vector<std::string> kDirs;  // folder each name was listed in (a mod layer for merged names)
    };
    std::mutex g_kFindLock;
    std::unordered_map<std::string, FindList>* g_pFindLists;

    // A file or folder appeared or went away through this layer.
    void CacheUpdate(const char* apResolved, bool abExists)
    {
        std::string kDir, kName;
        SplitParent(apResolved, kDir, kName);
        {
            std::lock_guard<std::mutex> kFind(g_kFindLock);
            if (g_pFindLists)
                g_pFindLists->erase(kDir);
        }
        std::unique_lock<std::shared_timed_mutex> l(g_kCacheLock);
        if (!g_pDirs)
            return;
        auto it = g_pDirs->find(kDir);
        if (it == g_pDirs->end())
            return;
        std::string kLow = Lower(kName.c_str(), kName.size());
        if (abExists)
            it->second.kNames[kLow] = kName;
        else
            it->second.kNames.erase(kLow);
    }

    // A leading volume label as paths written on that device carry it ("C:", "sdmc:"): a letter, up to seven more
    // alphanumerics, then a colon, the form both Windows and Switch use. Its length, or 0 when the name has none.
    static size_t LabelLength(const char* apPath)
    {
        if (!apPath || !isalpha((unsigned char)apPath[0]))
            return 0;
        size_t i = 1;
        while (i < 8 && apPath[i] && isalnum((unsigned char)apPath[i]))
            i++;
        return apPath[i] == ':' ? i + 1 : 0;
    }

    // The name with every folder and file spelled as the disk spells it. abFound, when given, says the whole name was
    // found: a caller that only asks whether something is there needs no stat after this, which on the Switch's SD
    // card costs a round trip per mod folder.
    std::string Resolve(const char* apPath, bool* pbFound = 0)
    {
        std::string kIn(apPath);
        for (char& c : kIn)
            if (c == '\\')
                c = '/';
        // Volume labels only reach here from data written on that device; drop the label, keep the rest. Switch
        // names its root "sdmc:", so a single letter would leave the label as a folder of its own, and a path that
        // starts with one is no longer matched against the Data folder or found by its real casing.
        size_t uiLabel = LabelLength(kIn.c_str());
        if (uiLabel)
            kIn.erase(0, uiLabel);
        std::string kOut;
        size_t i = 0;
        if (!kIn.empty() && kIn[0] == '/')
        {
            kOut = "/";
            i = 1;
        }
        bool bMissing = false;
        while (i <= kIn.size())
        {
            size_t j = kIn.find('/', i);
            if (j == std::string::npos)
                j = kIn.size();
            if (j > i)
            {
                const char* pName = kIn.c_str() + i;
                size_t uiLen = j - i;
                std::string kPart(pName, uiLen);
                if (kPart != "." && kPart != ".." && !bMissing)
                {
                    std::string kDir = kOut;
                    if (kDir.size() > 1 && kDir.back() == '/')
                        kDir.pop_back();
                    std::string kFound = Lookup(kDir, pName, uiLen);
                    if (kFound.empty())
                        bMissing = true;   // keep the rest as given
                    else
                        kPart = kFound;
                }
                if (!kOut.empty() && kOut.back() != '/')
                    kOut += '/';
                kOut += kPart;
            }
            i = j + 1;
        }
        if (kOut.empty())
            kOut = ".";
        if (pbFound)
            *pbFound = !bMissing && kOut != ".";  // an empty name is the working folder, not a found file
        return kOut;
    }

    // The layer file standing in for a resolved Data path, or empty when no layer has that name. A folder ask is
    // LayerFolderAt's, not this one's.
    std::string LayerPath(const std::string& akPath)
    {
        const char* pRest = DataRemainder(akPath);
        if (!pRest)
            return std::string();
        for (size_t i = g_kModLayers.size(); i-- > 0;)
        {
            // The resolver spells the name as the disk spells it, and it says whether every part was there: a name
            // no layer holds is answered from the folder listing it already needed, not by another stat per layer.
            bool bFound = false;
            std::string kTried = Resolve((g_kModLayers[i] + "/" + pRest).c_str(), &bFound);
            if (bFound)
                return kTried;
        }
        return std::string();
    }

    // The mod directory at aiIndex mirroring a resolved Data folder, empty when it has none. Only for a folder
    // below Data: DataRemainder answers 0 for the Data folder itself, which is the mod directory's root.
    std::string LayerFolderAt(const std::string& akDir, size_t aiIndex)
    {
        const char* pRest = DataRemainder(akDir);
        std::string kTried =
            Resolve(pRest ? (g_kModLayers[aiIndex] + "/" + pRest).c_str() : g_kModLayers[aiIndex].c_str());
        struct stat s;
        return !stat(kTried.c_str(), &s) && S_ISDIR(s.st_mode) ? kTried : std::string();
    }

    static std::string LowerKey(const std::string& s)
    {
        std::string k = s;
        for (size_t i = 0; i < k.size(); ++i)
            k[i] = (k[i] >= 'A' && k[i] <= 'Z') ? (char)(k[i] - 'A' + 'a') : k[i];
        return k;
    }

    // The layer file that stands in for a resolved Data path, empty when no layer has it. Cached by the lowercased
    // name; a caller that already resolved the path asks once, the resolver and the layer test alike.
    std::string LayerHit(const std::string& akPath)
    {
        // Only a name below Data can stand in for a layer file; remembering the others would grow with every save,
        // log and config name the game opens.
        if (UnderLayer(akPath) || !DataRemainder(akPath))
            return std::string();
        const std::string kKey = LowerKey(akPath);  // normalize case to avoid duplicate cache misses/scans
        {
            std::shared_lock<std::shared_timed_mutex> l(g_kCacheLock);
            if (g_pLayerHits)
            {
                auto it = g_pLayerHits->find(kKey);
                if (it != g_pLayerHits->end())
                    return it->second;
            }
        }
        std::string kHit = LayerPath(akPath);
        std::unique_lock<std::shared_timed_mutex> l(g_kCacheLock);
        if (!g_pLayerHits)
            g_pLayerHits = new std::unordered_map<std::string, std::string>;
        if (g_pLayerHits->size() < kMaxLayerHits)
            g_pLayerHits->insert(std::make_pair(kKey, kHit));  // the first answer wins, no key is rewritten
        return kHit;
    }

    // The resolved path a read should use: the layer file when one holds the name, else the path itself. Callers
    // hand a path Resolve() answered, so the layers are consulted without resolving the name a second time.
    std::string ReadFrom(const std::string& akPath)
    {
        if (g_kModLayers.empty())
            return akPath;
        std::string kHit = LayerHit(akPath);
        return kHit.empty() ? akPath : kHit;
    }

    // Read path with the mod layers in front of the Data folder: the file a layer has, else the resolved path.
    std::string ResolveRead(const char* apPath) { return ReadFrom(Resolve(apPath)); }
}

namespace port
{
    const char* ResolvePathTemp(const char* apPath)
    {
        static __thread char s_acBuffer[4][1024];
        static __thread int s_iNext;
        char* p = s_acBuffer[s_iNext++ & 3];
        if (!ResolvePath(apPath, p, sizeof(s_acBuffer[0])))
            snprintf(p, sizeof(s_acBuffer[0]), "%s", apPath);
        return p;
    }

    bool ResolvePath(const char* apPath, char* apOut, size_t auiSize)
    {
        if (!apPath)
            return false;
        std::string s = Resolve(apPath);
        if (s.size() + 1 > auiSize)
            return false;
        memcpy(apOut, s.c_str(), s.size() + 1);
        return true;
    }

    // As ResolvePathTemp, but a mod layer holding the file answers instead of the Data folder. Never for a write:
    // the layers are read-only, and a file created in one would be lost with the mod.
    const char* ResolveReadPathTemp(const char* apPath)
    {
        static __thread char s_acBuffer[4][1024];
        static __thread int s_iNext;
        char* p = s_acBuffer[s_iNext++ & 3];
        std::string s = apPath ? ResolveRead(apPath) : std::string();
        snprintf(p, sizeof(s_acBuffer[0]), "%s", s.c_str());
        return p;
    }

    bool HasModLayers() { return !g_kModLayers.empty(); }

    // The rules Resolve reads a name by: a rooted path, a UNC pair, or a volume label ("C:", "sdmc:").
    bool IsAbsolutePath(const char* apPath)
    {
        return apPath && (apPath[0] == '/' || (apPath[0] == '\\' && apPath[1] == '\\') || LabelLength(apPath) != 0);
    }

    bool IsModLayerFile(const char* apPath)
    {
        if (!apPath || g_kModLayers.empty())
            return false;
        // The same cached answer a file open uses, so a lookup that goes on to open the file resolves the name once.
        return !LayerHit(Resolve(apPath)).empty();
    }

    FILE* OpenReadFile(const char* apPath, const char* apMode) { return OpenFile(apPath, apMode); }

    int AccessReadFile(const char* apPath, int aiMode) { return AccessFile(apPath, aiMode); }

    int StatReadFile(const char* apPath, struct _stat* apStat) { return _stat(apPath, apStat); }

    // The Win32 find shims in this file already merge mod folders, so the overlay-aware calls are the same calls.
    HANDLE FindFirstFileModA(const char* apFileName, LPWIN32_FIND_DATAA apData)
    {
        return FindFirstFileA(apFileName, apData);
    }

    BOOL FindNextFileModA(HANDLE aHandle, LPWIN32_FIND_DATAA apData) { return FindNextFileA(aHandle, apData); }

    BOOL FindCloseMod(HANDLE aHandle) { return FindClose(aHandle); }

    intptr_t FindFirstFileModI64(const char* apFilespec, struct _finddata64i32_t* apInfo)
    {
        return _findfirst64i32(apFilespec, apInfo);
    }

    int FindNextFileModI64(intptr_t aHandle, struct _finddata64i32_t* apInfo)
    {
        return _findnext64i32(aHandle, apInfo);
    }

    int FindCloseModI64(intptr_t aHandle) { return _findclose(aHandle); }
    int MakeDirectory(const char* apPath)
    {
        const char* p = ResolvePathTemp(apPath);
        int r = mkdir(p, 0755);
        if (!r)
            CacheUpdate(p, true);
        return r;
    }

    // Folders under Data are listed when first used (UnderData): walking the whole tree up front stats every
    // file, which took ~20 s over WSL's 9P mount.
    void IndexDataFolder()
    {
        if (g_pDataRoot)
            return;
        g_pDataRoot = new std::string(Resolve("Data"));
        // Data is also named absolutely: the Switch build runs from sdmc:/switch/oblivion and asks for its files
        // that way, and an absolute -Data works on every platform. Resolve drops the label and keeps the folder it
        // names, so the layers are matched against the same folder with the working directory in front. Without it
        // an absolute path is never below Data, and the mod folders are skipped for it.
        char acCwd[4096];
        if (!g_pDataRoot->empty() && (*g_pDataRoot)[0] != '/' && getcwd(acCwd, sizeof(acCwd)))
        {
            std::string kAbs(acCwd);
            if (kAbs.size() > 1 && kAbs.back() == '/')
                kAbs.pop_back();
            g_pDataRootAbs = new std::string(kAbs + "/" + *g_pDataRoot);
        }
    }

    FILE* OpenFile(const char* apPath, const char* apMode)
    {
        if (!apPath || !apMode)
            return 0;
        // A mode that does not write may be answered from a mod layer; a writing one always uses the real file.
        bool bRead = !strpbrk(apMode, "wa+");
        const char* p = bRead ? ResolveReadPathTemp(apPath) : ResolvePathTemp(apPath);
        FILE* f = __real_fopen(p, apMode);
        if (f && !bRead)
            CacheUpdate(p, true);
        return f;
    }
}

// ---------------------------------------------------------------------------------------------------------------
// File handles
namespace
{
    struct File : port::Handle
    {
        int iFd;
        bool bDeleteOnClose;
        std::string kPath;
        File(int aiFd) : iFd(aiFd), bDeleteOnClose(false) { iType = port::kFile; }
        ~File()
        {
            if (iFd >= 0)
                close(iFd);
            if (bDeleteOnClose)
                unlink(kPath.c_str());
        }
    };

    File* AsFile(HANDLE h)
    {
        if (!h || h == INVALID_HANDLE_VALUE || ((port::Handle*)h)->iType != port::kFile)
            return 0;
        return (File*)h;
    }

    DWORD Attributes(const struct stat& s, const char* apName)
    {
        DWORD a = S_ISDIR(s.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_ARCHIVE;
        if (!(s.st_mode & S_IWUSR))
            a |= FILE_ATTRIBUTE_READONLY;
        const char* b = strrchr(apName, '/');
        b = b ? b + 1 : apName;
        if (b[0] == '.' && b[1] && strcmp(b, ".."))
            a |= FILE_ATTRIBUTE_HIDDEN;
        return a;
    }
}

HANDLE CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD, LPSECURITY_ATTRIBUTES, DWORD dwCreationDisposition,
                   DWORD dwFlagsAndAttributes, HANDLE)
{
    // Only a non-destructive read open may land in a mod directory. Delete-on-close is destructive even without
    // GENERIC_WRITE, so it must never resolve to a mod-layer file.
    const bool bDeleteOnClose = (dwFlagsAndAttributes & FILE_FLAG_DELETE_ON_CLOSE) != 0;
    bool bRead =
        !(dwDesiredAccess & (GENERIC_WRITE | GENERIC_ALL)) && dwCreationDisposition == OPEN_EXISTING && !bDeleteOnClose;
    const char* p = bRead ? port::ResolveReadPathTemp(lpFileName) : port::ResolvePathTemp(lpFileName);
    int iFlags = (dwDesiredAccess & (GENERIC_WRITE | GENERIC_ALL)) ? ((dwDesiredAccess & (GENERIC_READ | GENERIC_ALL)) ? O_RDWR : O_WRONLY)
                                                                  : O_RDONLY;
    switch (dwCreationDisposition)
    {
    case CREATE_NEW: iFlags |= O_CREAT | O_EXCL; break;
    case CREATE_ALWAYS: iFlags |= O_CREAT | O_TRUNC; break;
    case OPEN_ALWAYS: iFlags |= O_CREAT; break;
    case TRUNCATE_EXISTING: iFlags |= O_TRUNC; break;
    default: break;
    }
    bool bExisted = !access(p, F_OK);
    int fd = open(p, iFlags | O_CLOEXEC, 0644);
    if (fd < 0)
    {
        port::SetErrorFromErrno(errno);
        return INVALID_HANDLE_VALUE;
    }
    struct stat s;
    if (!fstat(fd, &s) && S_ISDIR(s.st_mode) && !(dwFlagsAndAttributes & 0x02000000))   // FILE_FLAG_BACKUP_SEMANTICS
    {
        close(fd);
        SetLastError(ERROR_ACCESS_DENIED);
        return INVALID_HANDLE_VALUE;
    }
    File* f = new File(fd);
    f->kPath = p;
    f->bDeleteOnClose = (dwFlagsAndAttributes & FILE_FLAG_DELETE_ON_CLOSE) != 0;
    if (!bExisted)
        CacheUpdate(p, true);
    // OPEN_ALWAYS and CREATE_ALWAYS report an existing file this way.
    SetLastError(bExisted && (dwCreationDisposition == OPEN_ALWAYS || dwCreationDisposition == CREATE_ALWAYS)
                 ? ERROR_ALREADY_EXISTS : ERROR_SUCCESS);
    return f;
}

BOOL ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD n, LPDWORD lpRead, LPOVERLAPPED)
{
    File* f = AsFile(hFile);
    if (lpRead)
        *lpRead = 0;
    if (!f)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    size_t uiDone = 0;
    while (uiDone < n)
    {
        ssize_t r = read(f->iFd, (char*)lpBuffer + uiDone, n - uiDone);
        if (r < 0)
        {
            if (errno == EINTR)
                continue;
            port::SetErrorFromErrno(errno);
            if (lpRead)
                *lpRead = (DWORD)uiDone;
            return FALSE;
        }
        if (!r)
            break;
        uiDone += (size_t)r;
    }
    if (lpRead)
        *lpRead = (DWORD)uiDone;
    return TRUE;
}

BOOL WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD n, LPDWORD lpWritten, LPOVERLAPPED)
{
    File* f = AsFile(hFile);
    if (lpWritten)
        *lpWritten = 0;
    if (!f)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    size_t uiDone = 0;
    while (uiDone < n)
    {
        ssize_t r = write(f->iFd, (const char*)lpBuffer + uiDone, n - uiDone);
        if (r < 0)
        {
            if (errno == EINTR)
                continue;
            port::SetErrorFromErrno(errno);
            if (lpWritten)
                *lpWritten = (DWORD)uiDone;
            return FALSE;
        }
        uiDone += (size_t)r;
    }
    if (lpWritten)
        *lpWritten = (DWORD)uiDone;
    return TRUE;
}

static int Whence(DWORD m) { return m == FILE_CURRENT ? SEEK_CUR : m == FILE_END ? SEEK_END : SEEK_SET; }

DWORD SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod)
{
    File* f = AsFile(hFile);
    if (!f)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return INVALID_SET_FILE_POINTER;
    }
    off_t o = lpDistanceToMoveHigh ? (off_t)(((ULONGLONG)(DWORD)*lpDistanceToMoveHigh << 32) | (DWORD)lDistanceToMove)
                                   : (off_t)lDistanceToMove;
    off_t r = lseek(f->iFd, o, Whence(dwMoveMethod));
    if (r < 0)
    {
        port::SetErrorFromErrno(errno);
        return INVALID_SET_FILE_POINTER;
    }
    if (lpDistanceToMoveHigh)
        *lpDistanceToMoveHigh = (LONG)((ULONGLONG)r >> 32);
    SetLastError(NO_ERROR);
    return (DWORD)r;
}

BOOL SetFilePointerEx(HANDLE hFile, LARGE_INTEGER liDistanceToMove, PLARGE_INTEGER lpNewFilePointer, DWORD dwMoveMethod)
{
    File* f = AsFile(hFile);
    if (!f)
        return FALSE;
    off_t r = lseek(f->iFd, (off_t)liDistanceToMove.QuadPart, Whence(dwMoveMethod));
    if (r < 0)
    {
        port::SetErrorFromErrno(errno);
        return FALSE;
    }
    if (lpNewFilePointer)
        lpNewFilePointer->QuadPart = r;
    return TRUE;
}

DWORD GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh)
{
    File* f = AsFile(hFile);
    struct stat s;
    if (!f || fstat(f->iFd, &s))
        return INVALID_FILE_SIZE;
    if (lpFileSizeHigh)
        *lpFileSizeHigh = (DWORD)((ULONGLONG)s.st_size >> 32);
    return (DWORD)s.st_size;
}

BOOL GetFileSizeEx(HANDLE hFile, PLARGE_INTEGER lpFileSize)
{
    File* f = AsFile(hFile);
    struct stat s;
    if (!f || fstat(f->iFd, &s))
        return FALSE;
    lpFileSize->QuadPart = s.st_size;
    return TRUE;
}

BOOL SetEndOfFile(HANDLE hFile)
{
    File* f = AsFile(hFile);
    if (!f)
        return FALSE;
    off_t o = lseek(f->iFd, 0, SEEK_CUR);
    return o >= 0 && !ftruncate(f->iFd, o);
}

BOOL FlushFileBuffers(HANDLE hFile)
{
    File* f = AsFile(hFile);
    return f && !fsync(f->iFd);
}

DWORD GetFileType(HANDLE hFile) { return AsFile(hFile) ? FILE_TYPE_DISK : 0; }

BOOL GetFileTime(HANDLE hFile, LPFILETIME c, LPFILETIME a, LPFILETIME w)
{
    File* f = AsFile(hFile);
    struct stat s;
    if (!f || fstat(f->iFd, &s))
        return FALSE;
    if (c)
        port::UnixToFileTime(s.st_mtim.tv_sec, s.st_mtim.tv_nsec, c);
    if (a)
        port::UnixToFileTime(s.st_atim.tv_sec, s.st_atim.tv_nsec, a);
    if (w)
        port::UnixToFileTime(s.st_mtim.tv_sec, s.st_mtim.tv_nsec, w);
    return TRUE;
}

BOOL SetFileTime(HANDLE hFile, const FILETIME*, const FILETIME* a, const FILETIME* w)
{
    File* f = AsFile(hFile);
    if (!f)
        return FALSE;
#ifdef __SWITCH__
    (void)a;
    (void)w;
    return TRUE;   // newlib has no futimens; Horizon keeps its own times
#else
    timespec t[2];
    t[0].tv_nsec = t[1].tv_nsec = UTIME_OMIT;
    if (a)
        port::FileTimeToUnix(a, t[0].tv_sec, t[0].tv_nsec);
    if (w)
        port::FileTimeToUnix(w, t[1].tv_sec, t[1].tv_nsec);
    return !futimens(f->iFd, t);
#endif
}

BOOL GetFileInformationByHandle(HANDLE hFile, LPBY_HANDLE_FILE_INFORMATION p)
{
    File* f = AsFile(hFile);
    struct stat s;
    if (!f || fstat(f->iFd, &s))
        return FALSE;
    memset(p, 0, sizeof(*p));
    p->dwFileAttributes = Attributes(s, f->kPath.c_str());
    port::UnixToFileTime(s.st_mtim.tv_sec, s.st_mtim.tv_nsec, &p->ftCreationTime);
    port::UnixToFileTime(s.st_atim.tv_sec, s.st_atim.tv_nsec, &p->ftLastAccessTime);
    p->ftLastWriteTime = p->ftCreationTime;
    p->dwVolumeSerialNumber = (DWORD)s.st_dev;
    p->nFileSizeHigh = (DWORD)((ULONGLONG)s.st_size >> 32);
    p->nFileSizeLow = (DWORD)s.st_size;
    p->nNumberOfLinks = (DWORD)s.st_nlink;
    p->nFileIndexHigh = (DWORD)((ULONGLONG)s.st_ino >> 32);
    p->nFileIndexLow = (DWORD)s.st_ino;
    return TRUE;
}

DWORD GetFileAttributesA(LPCSTR lpFileName)
{
    const char* p = port::ResolveReadPathTemp(lpFileName);
    struct stat s;
    if (stat(p, &s))
    {
        port::SetErrorFromErrno(errno);
        return INVALID_FILE_ATTRIBUTES;
    }
    return Attributes(s, p);
}

BOOL GetFileAttributesExA(LPCSTR lpFileName, GET_FILEEX_INFO_LEVELS, LPVOID lpFileInformation)
{
    const char* p = port::ResolveReadPathTemp(lpFileName);
    struct stat s;
    if (stat(p, &s))
    {
        port::SetErrorFromErrno(errno);
        return FALSE;
    }
    WIN32_FILE_ATTRIBUTE_DATA* d = (WIN32_FILE_ATTRIBUTE_DATA*)lpFileInformation;
    d->dwFileAttributes = Attributes(s, p);
    port::UnixToFileTime(s.st_mtim.tv_sec, s.st_mtim.tv_nsec, &d->ftCreationTime);
    port::UnixToFileTime(s.st_atim.tv_sec, s.st_atim.tv_nsec, &d->ftLastAccessTime);
    d->ftLastWriteTime = d->ftCreationTime;
    d->nFileSizeHigh = (DWORD)((ULONGLONG)s.st_size >> 32);
    d->nFileSizeLow = (DWORD)s.st_size;
    return TRUE;
}

BOOL SetFileAttributesA(LPCSTR lpFileName, DWORD dwFileAttributes)
{
    const char* p = port::ResolvePathTemp(lpFileName);
    struct stat s;
    if (stat(p, &s))
        return FALSE;
    mode_t m = (dwFileAttributes & FILE_ATTRIBUTE_READONLY) ? (s.st_mode & ~(mode_t)0222) : (s.st_mode | S_IWUSR);
    return !chmod(p, m);
}

// ---------------------------------------------------------------------------------------------------------------
// Find: the folder part is resolved, the last component is a case-insensitive pattern. "." and ".." are listed
// as Windows does.
namespace
{
    struct Find : port::Handle
    {
        std::string kDir;
        std::vector<std::string> kNames;
        std::vector<unsigned char> kTypes;   // d_type of each name
        std::vector<std::string> kDirs;  // folder each name came from, same order as kNames
        size_t uiNext;
        bool bBasic;   // FindExInfoBasic: name and directory flag only, no stat when d_type answers
        Find() : uiNext(0), bBasic(false) { iType = port::kFind; }
    };

    bool FillFind(Find* f, WIN32_FIND_DATAA* d)
    {
        while (f->uiNext < f->kNames.size())
        {
            const unsigned char ucType = f->kTypes[f->uiNext];
            const size_t uiAt = f->uiNext++;
            const std::string& n = f->kNames[uiAt];
            if (f->bBasic && (ucType == DT_DIR || ucType == DT_REG))
            {
                memset(d, 0, sizeof(*d));
                d->dwFileAttributes = ucType == DT_DIR ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_ARCHIVE;
                snprintf(d->cFileName, sizeof(d->cFileName), "%s", n.c_str());
                return true;
            }
            std::string kFull = (f->kDirs.size() == f->kNames.size() ? f->kDirs[uiAt] : f->kDir) + "/" + n;
            struct stat s;
            if (stat(kFull.c_str(), &s))
                continue;
            memset(d, 0, sizeof(*d));
            d->dwFileAttributes = Attributes(s, n.c_str());
            port::UnixToFileTime(s.st_mtim.tv_sec, s.st_mtim.tv_nsec, &d->ftCreationTime);
            port::UnixToFileTime(s.st_atim.tv_sec, s.st_atim.tv_nsec, &d->ftLastAccessTime);
            d->ftLastWriteTime = d->ftCreationTime;
            if (!S_ISDIR(s.st_mode))
            {
                d->nFileSizeHigh = (DWORD)((ULONGLONG)s.st_size >> 32);
                d->nFileSizeLow = (DWORD)s.st_size;
            }
            snprintf(d->cFileName, sizeof(d->cFileName), "%s", n.c_str());
            return true;
        }
        return false;
    }

    // Adds the names of a folder to a listing, keeping the first one seen. False when it cannot be opened.
    bool ListInto(const std::string& akDir, FindList& arList, std::unordered_set<std::string>& arSeen)
    {
        DIR* d = opendir(akDir.c_str());
        if (!d)
            return false;
        while (dirent* e = readdir(d))
        {
            std::string kLow = Lower(e->d_name, strlen(e->d_name));
            if (!arSeen.insert(kLow).second)
                continue;  // a higher priority mod already supplied this name
            arList.kNames.push_back(e->d_name);
            arList.kTypes.push_back(e->d_type);
            arList.kDirs.push_back(akDir);
        }
        closedir(d);
        return true;
    }

    Find* StartFind(const char* apSpec)
    {
        std::string kSpec(apSpec);
        for (char& c : kSpec)
            if (c == '\\')
                c = '/';
        std::string kDir, kPattern;
        SplitParent(kSpec, kDir, kPattern);
        if (kPattern == "*.*")
            kPattern = "*";
        Find* f = new Find;
        f->kDir = kDir.empty() ? std::string(".") : Resolve(kDir.c_str());
        bool bWild = kPattern.find_first_of("*?") != std::string::npos;
        bool bData = UnderData(f->kDir);
        if (bData || UnderLayer(f->kDir))
        {
            // The same canonical key form as the layer cache, so one folder has one listing whatever its casing.
            std::string kFindKey = LowerKey(f->kDir);
            std::lock_guard<std::mutex> kFind(g_kFindLock);
            if (!g_pFindLists)
                g_pFindLists = new std::unordered_map<std::string, FindList>;
            auto it = g_pFindLists->find(kFindKey);
            if (it == g_pFindLists->end())
            {
                FindList kList;
                std::unordered_set<std::string> kSeen;
                // Mod folders come first: a name they supply hides the game's own.
                if (bData)
                    for (size_t i = g_kModLayers.size(); i-- > 0;)
                    {
                        std::string kLayer = LayerFolderAt(f->kDir, i);
                        if (!kLayer.empty())
                            ListInto(kLayer, kList, kSeen);
                    }
                if (!ListInto(f->kDir, kList, kSeen) && kList.kNames.empty())
                {
                    delete f;
                    return 0;
                }
                it = g_pFindLists->emplace(kFindKey, std::move(kList)).first;
            }
            const FindList& l = it->second;
            for (size_t i = 0; i < l.kNames.size(); i++)
                if (bWild ? !fnmatch(kPattern.c_str(), l.kNames[i].c_str(), FNM_CASEFOLD)
                          : !strcasecmp(kPattern.c_str(), l.kNames[i].c_str()))
                {
                    f->kNames.push_back(l.kNames[i]);
                    f->kTypes.push_back(l.kTypes[i]);
                    f->kDirs.push_back(l.kDirs[i]);
                }
            return f;
        }
        DIR* d = opendir(f->kDir.c_str());
        if (!d)
        {
            delete f;
            return 0;
        }
        while (dirent* e = readdir(d))
        {
            if (bWild ? !fnmatch(kPattern.c_str(), e->d_name, FNM_CASEFOLD | FNM_PERIOD * 0)
                      : !strcasecmp(kPattern.c_str(), e->d_name))
            {
                f->kNames.push_back(e->d_name);
                f->kTypes.push_back(e->d_type);
                f->kDirs.push_back(f->kDir);
            }
        }
        closedir(d);
        return f;
    }
}

// FindExInfoBasic leaves size and times zero here (Windows fills them): its one caller, the loose-file listing,
// reads names and the directory flag, and a stat per file is what makes listing Data slow over 9P.
HANDLE FindFirstFileExA(LPCSTR lpFileName, FINDEX_INFO_LEVELS eLevel, LPVOID lpFindFileData, FINDEX_SEARCH_OPS, LPVOID, DWORD)
{
    Find* f = StartFind(lpFileName);
    if (f)
        f->bBasic = eLevel == FindExInfoBasic;
    if (!f || !FillFind(f, (LPWIN32_FIND_DATAA)lpFindFileData))
    {
        delete f;
        SetLastError(ERROR_FILE_NOT_FOUND);
        return INVALID_HANDLE_VALUE;
    }
    return f;
}

HANDLE FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData)
{
    Find* f = StartFind(lpFileName);
    if (!f || !FillFind(f, lpFindFileData))
    {
        delete f;
        SetLastError(ERROR_FILE_NOT_FOUND);
        return INVALID_HANDLE_VALUE;
    }
    return f;
}

BOOL FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData)
{
    if (!hFindFile || hFindFile == INVALID_HANDLE_VALUE || ((port::Handle*)hFindFile)->iType != port::kFind)
        return FALSE;
    if (FillFind((Find*)hFindFile, lpFindFileData))
        return TRUE;
    SetLastError(ERROR_NO_MORE_FILES);
    return FALSE;
}

BOOL FindClose(HANDLE hFindFile)
{
    if (!hFindFile || hFindFile == INVALID_HANDLE_VALUE)
        return FALSE;
    ((port::Handle*)hFindFile)->Release();
    return TRUE;
}

intptr_t _findfirst(const char* filespec, struct _finddata_t* fileinfo)
{
    WIN32_FIND_DATAA d;
    HANDLE h = FindFirstFileA(filespec, &d);
    if (h == INVALID_HANDLE_VALUE)
    {
        errno = ENOENT;
        return -1;
    }
    fileinfo->attrib = d.dwFileAttributes & 0x3F;
    time_t sec;
    long ns;
    port::FileTimeToUnix(&d.ftLastWriteTime, sec, ns);
    fileinfo->time_create = fileinfo->time_access = fileinfo->time_write = sec;
    fileinfo->size = d.nFileSizeLow;
    snprintf(fileinfo->name, sizeof(fileinfo->name), "%s", d.cFileName);
    return (intptr_t)h;
}

int _findnext(intptr_t handle, struct _finddata_t* fileinfo)
{
    WIN32_FIND_DATAA d;
    if (!FindNextFileA((HANDLE)handle, &d))
    {
        errno = ENOENT;
        return -1;
    }
    fileinfo->attrib = d.dwFileAttributes & 0x3F;
    time_t sec;
    long ns;
    port::FileTimeToUnix(&d.ftLastWriteTime, sec, ns);
    fileinfo->time_create = fileinfo->time_access = fileinfo->time_write = sec;
    fileinfo->size = d.nFileSizeLow;
    snprintf(fileinfo->name, sizeof(fileinfo->name), "%s", d.cFileName);
    return 0;
}

int _findclose(intptr_t handle) { return FindClose((HANDLE)handle) ? 0 : -1; }

// ---------------------------------------------------------------------------------------------------------------
// Folders and whole files
BOOL CreateDirectoryA(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES)
{
    const char* p = port::ResolvePathTemp(lpPathName);
    if (mkdir(p, 0755))
    {
        port::SetErrorFromErrno(errno);
        return FALSE;
    }
    CacheUpdate(p, true);
    return TRUE;
}

BOOL RemoveDirectoryA(LPCSTR lpPathName)
{
    const char* p = port::ResolvePathTemp(lpPathName);
    if (rmdir(p))
    {
        port::SetErrorFromErrno(errno);
        return FALSE;
    }
    CacheUpdate(p, false);
    return TRUE;
}

BOOL DeleteFileA(LPCSTR lpFileName)
{
    const char* p = port::ResolvePathTemp(lpFileName);
    if (unlink(p))
    {
        port::SetErrorFromErrno(errno);
        return FALSE;
    }
    CacheUpdate(p, false);
    return TRUE;
}

BOOL CopyFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists)
{
    // Read source through mod overlay (Data files may be mod-provided); never write into a mod folder.
    std::string kFrom = lpExistingFileName ? ResolveRead(lpExistingFileName) : std::string();
    std::string kTo = lpNewFileName ? Resolve(lpNewFileName) : std::string();
    int in = open(kFrom.c_str(), O_RDONLY | O_CLOEXEC);
    if (in < 0)
    {
        port::SetErrorFromErrno(errno);
        return FALSE;
    }
    int out = open(kTo.c_str(), O_WRONLY | O_CREAT | O_CLOEXEC | (bFailIfExists ? O_EXCL : O_TRUNC), 0644);
    if (out < 0)
    {
        port::SetErrorFromErrno(errno);
        close(in);
        return FALSE;
    }
    char acBuf[65536];
    bool bOk = true;
    for (;;)
    {
        ssize_t r = read(in, acBuf, sizeof(acBuf));
        if (r <= 0)
        {
            bOk = r == 0;
            break;
        }
        if (write(out, acBuf, (size_t)r) != r)
        {
            bOk = false;
            break;
        }
    }
    close(in);
    close(out);
    CacheUpdate(kTo.c_str(), true);
    return bOk;
}

BOOL MoveFileExA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, DWORD dwFlags)
{
    std::string kFrom = Resolve(lpExistingFileName), kTo = Resolve(lpNewFileName);
    if (!(dwFlags & MOVEFILE_REPLACE_EXISTING) && !access(kTo.c_str(), F_OK))
    {
        SetLastError(ERROR_ALREADY_EXISTS);
        return FALSE;
    }
#ifdef __SWITCH__
    if ((dwFlags & MOVEFILE_REPLACE_EXISTING) && kFrom != kTo)
        unlink(kTo.c_str());   // Horizon's rename fails onto an existing file; Windows replaces it
#endif
    if (rename(kFrom.c_str(), kTo.c_str()))
    {
        port::SetErrorFromErrno(errno);
        return FALSE;
    }
    CacheUpdate(kFrom.c_str(), false);
    CacheUpdate(kTo.c_str(), true);
    return TRUE;
}

BOOL MoveFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName) { return MoveFileExA(lpExistingFileName, lpNewFileName, 0); }

DWORD GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer)
{
    char acCwd[4096];
    if (!getcwd(acCwd, sizeof(acCwd)))
        return 0;
    DWORD n = (DWORD)strlen(acCwd);
    if (n + 1 > nBufferLength)
        return n + 1;
    memcpy(lpBuffer, acCwd, n + 1);
    return n;
}

BOOL SetCurrentDirectoryA(LPCSTR lpPathName) { return !chdir(port::ResolvePathTemp(lpPathName)); }

DWORD GetFullPathNameA(LPCSTR lpFileName, DWORD nBufferLength, LPSTR lpBuffer, LPSTR* lpFilePart)
{
    std::string p = Resolve(lpFileName);
    if (p.empty() || p[0] != '/')
    {
        char acCwd[4096];
        if (!getcwd(acCwd, sizeof(acCwd)))
            return 0;
        p = std::string(acCwd) + "/" + (p == "." ? std::string() : p);
    }
    DWORD n = (DWORD)p.size();
    if (n + 1 > nBufferLength)
        return n + 1;
    memcpy(lpBuffer, p.c_str(), n + 1);
    if (lpFilePart)
    {
        char* s = strrchr(lpBuffer, '/');
        *lpFilePart = s ? s + 1 : lpBuffer;
    }
    return n;
}

char* _fullpath(char* absPath, const char* relPath, size_t maxLength)
{
    char acBuf[4096];
    if (!GetFullPathNameA(relPath, sizeof(acBuf), acBuf, 0))
        return 0;
    if (!absPath)
        return strdup(acBuf);
    if (strlen(acBuf) + 1 > maxLength)
        return 0;
    strcpy(absPath, acBuf);
    return absPath;
}

DWORD GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer)
{
    const char* t = getenv("TMPDIR");
    std::string p = std::string(t && *t ? t : "/tmp") + "/";
    if (p.size() + 1 > nBufferLength)
        return (DWORD)p.size() + 1;
    memcpy(lpBuffer, p.c_str(), p.size() + 1);
    return (DWORD)p.size();
}

UINT GetTempFileNameA(LPCSTR lpPathName, LPCSTR lpPrefixString, UINT uUnique, LPSTR lpTempFileName)
{
    static std::atomic<unsigned> s_uiNext(1);
    UINT u = uUnique ? uUnique : (UINT)(getpid() * 131 + s_uiNext++) & 0xFFFF;
    sprintf(lpTempFileName, "%s/%.3s%04X.tmp", port::ResolvePathTemp(lpPathName), lpPrefixString, u);
    if (!uUnique)
    {
        int fd = open(lpTempFileName, O_CREAT | O_WRONLY | O_CLOEXEC, 0644);
        if (fd >= 0)
            close(fd);
    }
    return u;
}

DWORD GetModuleFileNameA(HMODULE, LPSTR lpFilename, DWORD nSize)
{
#ifdef __SWITCH__
    // No /proc: the .nro sits in the home folder, which is the working directory.
    char acCwd[1024];
    int n = getcwd(acCwd, sizeof(acCwd)) ? snprintf(lpFilename, nSize, "%s/Oblivion.nro", acCwd) : -1;
    if (n < 0 || (DWORD)n >= nSize)
        return 0;
    return (DWORD)n;
#elif defined(__APPLE__)
    char acRaw[PATH_MAX], acReal[PATH_MAX];
    uint32_t uiSize = sizeof(acRaw);
    if (_NSGetExecutablePath(acRaw, &uiSize) || !realpath(acRaw, acReal) || strlen(acReal) >= nSize)
        return 0;
    strcpy(lpFilename, acReal);
    return (DWORD)strlen(acReal);
#else
    ssize_t n = readlink("/proc/self/exe", lpFilename, nSize ? nSize - 1 : 0);
    if (n < 0)
        return 0;
    lpFilename[n] = 0;
    return (DWORD)n;
#endif
}

BOOL GetDiskFreeSpaceExA(LPCSTR lpDirectoryName, PULARGE_INTEGER lpFree, PULARGE_INTEGER lpTotal, PULARGE_INTEGER lpTotalFree)
{
    struct statvfs s;
    if (statvfs(lpDirectoryName ? port::ResolvePathTemp(lpDirectoryName) : ".", &s))
        return FALSE;
    if (lpFree)
        lpFree->QuadPart = (ULONGLONG)s.f_bavail * s.f_frsize;
    if (lpTotal)
        lpTotal->QuadPart = (ULONGLONG)s.f_blocks * s.f_frsize;
    if (lpTotalFree)
        lpTotalFree->QuadPart = (ULONGLONG)s.f_bfree * s.f_frsize;
    return TRUE;
}

BOOL GetDiskFreeSpaceA(LPCSTR lpRootPathName, LPDWORD lpSectorsPerCluster, LPDWORD lpBytesPerSector,
                       LPDWORD lpNumberOfFreeClusters, LPDWORD lpTotalNumberOfClusters)
{
    struct statvfs s;
    if (statvfs(lpRootPathName ? port::ResolvePathTemp(lpRootPathName) : ".", &s))
        return FALSE;
    if (lpSectorsPerCluster)
        *lpSectorsPerCluster = 1;
    if (lpBytesPerSector)
        *lpBytesPerSector = (DWORD)s.f_frsize;
    ULONGLONG uiFree = s.f_bavail, uiTotal = s.f_blocks;
    if (lpNumberOfFreeClusters)
        *lpNumberOfFreeClusters = (DWORD)(uiFree > 0xFFFFFFFFull ? 0xFFFFFFFFull : uiFree);
    if (lpTotalNumberOfClusters)
        *lpTotalNumberOfClusters = (DWORD)(uiTotal > 0xFFFFFFFFull ? 0xFFFFFFFFull : uiTotal);
    return TRUE;
}

UINT GetDriveTypeA(LPCSTR) { return DRIVE_FIXED; }
DWORD GetLogicalDrives() { return 1u << 2; }
BOOL GetVolumeInformationA(LPCSTR, LPSTR n, DWORD nn, LPDWORD serial, LPDWORD maxlen, LPDWORD flags, LPSTR fs, DWORD fsn)
{
    if (n && nn)
        n[0] = 0;
    if (serial)
        *serial = 0;
    if (maxlen)
        *maxlen = 255;
    if (flags)
        *flags = 0;
    if (fs && fsn)
        snprintf(fs, fsn, "ext4");
    return TRUE;
}

void _splitpath(const char* path, char* drive, char* dir, char* fname, char* ext)
{
    const char* p = path;
    if (drive)
        drive[0] = 0;
    if (p[0] && p[1] == ':')
    {
        if (drive)
        {
            drive[0] = p[0];
            drive[1] = ':';
            drive[2] = 0;
        }
        p += 2;
    }
    const char* pSlash = 0;
    for (const char* q = p; *q; ++q)
        if (*q == '/' || *q == '\\')
            pSlash = q;
    const char* pName = pSlash ? pSlash + 1 : p;
    if (dir)
    {
        size_t n = (size_t)(pName - p);
        memcpy(dir, p, n);
        dir[n] = 0;
    }
    const char* pDot = strrchr(pName, '.');
    if (!pDot)
        pDot = pName + strlen(pName);
    if (fname)
    {
        memcpy(fname, pName, (size_t)(pDot - pName));
        fname[pDot - pName] = 0;
    }
    if (ext)
        strcpy(ext, pDot);
}

void _makepath(char* path, const char* drive, const char* dir, const char* fname, const char* ext)
{
    path[0] = 0;
    if (drive && *drive)
    {
        path[0] = drive[0];
        path[1] = ':';
        path[2] = 0;
    }
    if (dir && *dir)
    {
        strcat(path, dir);
        char c = dir[strlen(dir) - 1];
        if (c != '/' && c != '\\')
            strcat(path, "\\");
    }
    if (fname)
        strcat(path, fname);
    if (ext && *ext)
    {
        if (*ext != '.')
            strcat(path, ".");
        strcat(path, ext);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Shell folders, the first that applies: VIBLIVION_USER_DIR; the folder older builds used ($XDG_DATA_HOME/viblivion,
// macOS Application Support/viblivion), so their saves stay put; the original game's Proton prefix when the binary sits
// in a Steam library that has one (the game's own ini, saves and plugins.txt, as on Windows); else the game folder.
static void MakePath(const std::string& p)
{
    for (size_t i = 1; i <= p.size(); ++i)
        if (i == p.size() || p[i] == '/')
            mkdir(p.substr(0, i).c_str(), 0755);
}

static bool IsDirectory(const std::string& p)
{
    struct stat st;
    return !stat(p.c_str(), &st) && S_ISDIR(st.st_mode);
}

static const char kProtonUser[] = "users/steamuser";   // Proton's account in every prefix

// drive_c of the Proton prefix Steam made for Oblivion (GOTY 22330, GOTY Deluxe 900883) in the library holding the
// binary, preferring one that already has saves; empty when there is none.
static std::string ProtonDriveC(const std::string& akExeDir)
{
    size_t i = akExeDir.find("/steamapps/common/");
    if (i == std::string::npos)
        return std::string();
    std::string kFirst;
    for (const char* pId : {"22330", "900883"})
    {
        std::string kDrive = akExeDir.substr(0, i) + "/steamapps/compatdata/" + pId + "/pfx/drive_c";
        if (!IsDirectory(kDrive))
            continue;
        if (IsDirectory(kDrive + "/" + kProtonUser + "/Documents/My Games/Oblivion"))
            return kDrive;
        if (kFirst.empty())
            kFirst = kDrive;
    }
    return kFirst;
}

HRESULT SHGetFolderPathA(HWND, int csidl, HANDLE, DWORD, LPSTR pszPath)
{
    std::string kBase, kLegacy;
    bool bWine = false;
#ifdef __APPLE__
    if (const char* h = getenv("HOME"))
        kLegacy = std::string(h) + "/Library/Application Support/viblivion";
#else
    if (const char* x = getenv("XDG_DATA_HOME"))
        kLegacy = std::string(x) + "/viblivion";
    else if (const char* h = getenv("HOME"))
        kLegacy = std::string(h) + "/.local/share/viblivion";
#endif
    const char* e = getenv("VIBLIVION_USER_DIR");
    if (!e)
        e = getenv("TES4_USER_DIR");   // the old name
    if (e)
        kBase = e;
    else if (!kLegacy.empty() && IsDirectory(kLegacy))
        kBase = kLegacy;
    else
    {
        char acExe[PATH_MAX];
        std::string kExeDir(acExe, GetModuleFileNameA(0, acExe, sizeof(acExe)));
        kExeDir = kExeDir.substr(0, kExeDir.find_last_of('/'));
        kBase = ProtonDriveC(kExeDir);
        bWine = !kBase.empty();
        if (!bWine)
            kBase = kExeDir;
    }
    if (kBase.empty())
        return E_FAIL;
    switch (csidl & 0xFF)
    {
    case CSIDL_PERSONAL: kBase += bWine ? "/" + std::string(kProtonUser) + "/Documents" : ""; break;
    case CSIDL_LOCAL_APPDATA: kBase += bWine ? "/" + std::string(kProtonUser) + "/AppData/Local" : "/Local"; break;
    case CSIDL_APPDATA: kBase += bWine ? "/" + std::string(kProtonUser) + "/AppData/Roaming" : "/Roaming"; break;
    case CSIDL_COMMON_APPDATA: kBase += bWine ? "/ProgramData" : "/Common"; break;
    default: return E_FAIL;
    }
    MakePath(kBase);
    snprintf(pszPath, MAX_PATH, "%s", kBase.c_str());
    return S_OK;
}

// ---------------------------------------------------------------------------------------------------------------
// INI files: parsed once per file and kept until the file changes; writes go straight to disk.
namespace
{
    struct IniFile
    {
        std::vector<std::string> kLines;
        struct timespec kMtime;
        off_t iSize;
        bool bDirty = false;   // written in memory, not yet saved (FlushIniWrites)
        bool bMemory = false;  // port::SetMemoryIni: never reloaded from the file, never saved
    };
    std::mutex g_kIniLock;
    std::atomic<bool> g_bIniDirty;
    std::unordered_map<std::string, IniFile>* g_pInis;

    // The folder holding the Oblivion.ini the game loaded, with a trailing separator. The list files that override
    // the game's own settings sit beside it: Modlist.ini, Loadorder.ini and Archives.ini.
    std::string g_kUserDir;

    void Trim(std::string& s)
    {
        size_t a = s.find_first_not_of(" \t\r\n");
        size_t b = s.find_last_not_of(" \t\r\n");
        s = a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
    }

    bool IsSection(const std::string& akLine, std::string* apName)
    {
        std::string s = akLine;
        Trim(s);
        if (s.size() < 2 || s[0] != '[')
            return false;
        size_t e = s.find(']');
        if (e == std::string::npos)
            return false;
        if (apName)
        {
            *apName = s.substr(1, e - 1);
            Trim(*apName);
        }
        return true;
    }

    bool IsKey(const std::string& akLine, std::string& akKey, std::string& akValue)
    {
        std::string s = akLine;
        Trim(s);
        // ';' and '#' both start a comment, the rule every list reader here and on Windows follows.
        if (s.empty() || s[0] == ';' || s[0] == '#')
            return false;
        size_t e = s.find('=');
        if (e == std::string::npos)
            return false;
        akKey = s.substr(0, e);
        akValue = s.substr(e + 1);
        Trim(akKey);
        Trim(akValue);
        if (akValue.size() >= 2 && ((akValue[0] == '"' && akValue.back() == '"') || (akValue[0] == '\'' && akValue.back() == '\'')))
            akValue = akValue.substr(1, akValue.size() - 2);
        return true;
    }

    // Caller holds g_kIniLock. abReadLayers takes the file from a mod folder when one holds it; the write path passes
    // false so an edited INI keeps the settings of the file it saves to.
    IniFile* LoadIni(const std::string& akPath, bool abReadLayers = true)
    {
        if (!g_pInis)
            g_pInis = new std::unordered_map<std::string, IniFile>;
        const std::string kFrom = abReadLayers ? ReadFrom(akPath) : akPath;
        struct stat s;
        bool bExists = !stat(kFrom.c_str(), &s);
        auto it = g_pInis->find(akPath);
        if (it != g_pInis->end() && it->second.bMemory)
            return &it->second;
        if (it != g_pInis->end() && it->second.bDirty)
            return &it->second;   // newer than the file
        if (it != g_pInis->end())
        {
            if (!bExists)
            {
                it->second.kLines.clear();
                return &it->second;
            }
            if (s.st_mtim.tv_sec == it->second.kMtime.tv_sec && s.st_mtim.tv_nsec == it->second.kMtime.tv_nsec &&
                s.st_size == it->second.iSize)
                return &it->second;
        }
        IniFile& f = (*g_pInis)[akPath];
        f.kLines.clear();
        f.iSize = -1;
        if (bExists)
        {
            f.kMtime = s.st_mtim;
            f.iSize = s.st_size;
            if (FILE* p = __real_fopen(kFrom.c_str(), "rb"))
            {
                std::string kLine;
                int c;
                while ((c = fgetc(p)) != EOF)
                {
                    if (c == '\n')
                    {
                        if (!kLine.empty() && kLine.back() == '\r')
                            kLine.pop_back();
                        f.kLines.push_back(kLine);
                        kLine.clear();
                    }
                    else
                        kLine += (char)c;
                }
                if (!kLine.empty())
                    f.kLines.push_back(kLine);
                fclose(p);
            }
        }
        return &f;
    }

    bool SaveIni(const std::string& akPath, IniFile* f)
    {
        // Written beside the ini and renamed over it: a game killed mid-save (the HOME menu on the Switch) leaves
        // the old file, not a truncated one.
        const std::string kTemp = akPath + ".tmp";
        FILE* p = __real_fopen(kTemp.c_str(), "wb");
        if (!p)
            return false;
        bool bOk = true;
        for (const std::string& l : f->kLines)
            bOk &= fputs(l.c_str(), p) >= 0 && fputs("\r\n", p) >= 0;
        bOk &= fclose(p) == 0;
        if (!bOk)
        {
            unlink(kTemp.c_str());
            return false;
        }
        if (rename(kTemp.c_str(), akPath.c_str()) != 0)
        {
            unlink(akPath.c_str());   // Horizon's FAT driver does not rename over an existing file
            if (rename(kTemp.c_str(), akPath.c_str()) != 0)
                return false;
        }
        CacheUpdate(akPath.c_str(), true);
        struct stat s;
        if (!stat(akPath.c_str(), &s))
        {
            f->kMtime = s.st_mtim;
            f->iSize = s.st_size;
        }
        return true;
    }

    void FlushAtExit() { port::FlushIniWrites(); }

    // Settings are written a key at a time: mark the file, FlushIniWrites saves it once. Caller holds g_kIniLock.
    BOOL MarkDirty(IniFile* f)
    {
        static bool s_bAtExit;
        if (!s_bAtExit)
        {
            s_bAtExit = true;
            atexit(FlushAtExit);
        }
        f->bDirty = true;
        g_bIniDirty = true;
        return TRUE;
    }

    DWORD CopyOut(const std::string& s, LPSTR d, DWORD n)
    {
        if (!d || !n)
            return 0;
        DWORD c = (DWORD)s.size() < n - 1 ? (DWORD)s.size() : n - 1;
        memcpy(d, s.c_str(), c);
        d[c] = 0;
        return c;
    }

    // A list of names, each zero-terminated, the whole ending in two zeros (truncated as Windows does).
    DWORD CopyList(const std::vector<std::string>& v, LPSTR d, DWORD n)
    {
        if (!d || n < 2)
            return 0;
        DWORD o = 0;
        for (const std::string& s : v)
        {
            if (o + s.size() + 2 > n)
            {
                d[o] = 0;
                if (o + 1 < n)
                    d[o + 1] = 0;
                return n - 2;
            }
            memcpy(d + o, s.c_str(), s.size() + 1);
            o += (DWORD)s.size() + 1;
        }
        d[o] = 0;
        if (!o && n > 1)
            d[1] = 0;
        return o;
    }
}

namespace
{
    // Session ini overrides (port::SetSessionIni): read in place of the file and never written to it.
    std::unordered_map<std::string, std::string>* g_pSessionIni;
    thread_local bool g_bIniFileOnly;  // port::SetIniFileOnly

    std::string SessionKey(LPCSTR apSection, LPCSTR apKey)
    {
        std::string k = std::string(apSection) + '\n' + apKey;
        for (char& c : k)
            c = (char)tolower((unsigned char)c);
        return k;
    }

    // Caller holds g_kIniLock.
    const std::string* SessionValue(LPCSTR apSection, LPCSTR apKey)
    {
        if (!g_pSessionIni || g_bIniFileOnly || !apSection || !apKey)
            return 0;
        auto it = g_pSessionIni->find(SessionKey(apSection, apKey));
        return it != g_pSessionIni->end() ? &it->second : 0;
    }
}

namespace port
{
    void SetSessionIni(const char* apSection, const char* apKey, const char* apValue)
    {
        std::lock_guard<std::mutex> l(g_kIniLock);
        if (!g_pSessionIni)
            g_pSessionIni = new std::unordered_map<std::string, std::string>;
        (*g_pSessionIni)[SessionKey(apSection, apKey)] = apValue;
    }

    void SetMemoryIni(const char* apPath, const char* apSource)
    {
        std::lock_guard<std::mutex> l(g_kIniLock);
        IniFile kSeed = *LoadIni(Resolve(apSource));
        IniFile& f = (*g_pInis)[Resolve(apPath)];
        f.kLines = kSeed.kLines;
        f.iSize = -1;
        f.bDirty = false;
        f.bMemory = true;
    }

    void SetIniFileOnly(bool abOn) { g_bIniFileOnly = abOn; }
}

DWORD GetPrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpDefault, LPSTR lpReturnedString, DWORD nSize,
                               LPCSTR lpFileName)
{
    std::string kPath = Resolve(lpFileName ? lpFileName : "win.ini");
    std::lock_guard<std::mutex> l(g_kIniLock);
    if (const std::string* pSession = SessionValue(lpAppName, lpKeyName))
        return CopyOut(*pSession, lpReturnedString, nSize);
    IniFile* f = LoadIni(kPath);
    std::vector<std::string> kList;
    bool bInSection = false;
    for (const std::string& line : f->kLines)
    {
        std::string kName, kKey, kValue;
        if (IsSection(line, &kName))
        {
            if (!lpAppName)
                kList.push_back(kName);
            bInSection = lpAppName && !strcasecmp(kName.c_str(), lpAppName);
            continue;
        }
        if (!bInSection || !IsKey(line, kKey, kValue))
            continue;
        if (!lpKeyName)
            kList.push_back(kKey);
        else if (!strcasecmp(kKey.c_str(), lpKeyName))
            return CopyOut(kValue, lpReturnedString, nSize);
    }
    if (!lpAppName || !lpKeyName)
        return CopyList(kList, lpReturnedString, nSize);
    std::string kDefault = lpDefault ? lpDefault : "";
    size_t e = kDefault.find_last_not_of(' ');
    kDefault.resize(e == std::string::npos ? 0 : e + 1);
    return CopyOut(kDefault, lpReturnedString, nSize);
}

UINT GetPrivateProfileIntA(LPCSTR lpAppName, LPCSTR lpKeyName, INT nDefault, LPCSTR lpFileName)
{
    char acBuf[64];
    if (!GetPrivateProfileStringA(lpAppName, lpKeyName, "", acBuf, sizeof(acBuf), lpFileName))
        return (UINT)nDefault;
    const char* p = acBuf;
    while (*p == ' ' || *p == '\t')
        ++p;
    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X'))
        return (UINT)strtoul(p + 2, 0, 16);
    if (!isdigit((unsigned char)*p) && *p != '-' && *p != '+')
        return 0;
    return (UINT)strtol(p, 0, 10);
}

DWORD GetPrivateProfileSectionA(LPCSTR lpAppName, LPSTR lpReturnedString, DWORD nSize, LPCSTR lpFileName)
{
    std::string kPath = Resolve(lpFileName);
    std::lock_guard<std::mutex> l(g_kIniLock);
    IniFile* f = LoadIni(kPath);
    std::vector<std::string> kList;
    bool bInSection = false;
    for (const std::string& line : f->kLines)
    {
        std::string kName, kKey, kValue;
        if (IsSection(line, &kName))
        {
            bInSection = !strcasecmp(kName.c_str(), lpAppName);
            continue;
        }
        if (bInSection && IsKey(line, kKey, kValue))
            kList.push_back(kKey + "=" + kValue);
    }
    return CopyList(kList, lpReturnedString, nSize);
}

DWORD GetPrivateProfileSectionNamesA(LPSTR lpszReturnBuffer, DWORD nSize, LPCSTR lpFileName)
{
    return GetPrivateProfileStringA(0, 0, 0, lpszReturnBuffer, nSize, lpFileName);
}

// The reader the list APIs share: one section's entries in line order as strings. ';' and '#' comments, a repeated
// key keeps every value, and with no key the lines that are not assignments are the list. A missing section, a
// missing file and an empty section all give an empty list. Unlike GetPrivateProfileString, which stops at the
// first match, this keeps every line. The order of the file is the order of the list.
std::vector<std::string> SectionList(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpFileName)
{
    std::string kPath = Resolve(lpFileName);
    std::lock_guard<std::mutex> l(g_kIniLock);
    IniFile* pIni = LoadIni(kPath);
    std::vector<std::string> kList;
    bool bInSection = false;
    std::string kName, kKey, kValue;
    for (const std::string& kLine : pIni->kLines)
    {
        if (IsSection(kLine, &kName))
        {
            bInSection = !strcasecmp(kName.c_str(), lpAppName);
            continue;
        }
        if (!bInSection)
            continue;
        if (IsKey(kLine, kKey, kValue))
        {
            if (lpKeyName && !strcasecmp(kKey.c_str(), lpKeyName) && !kValue.empty())
                kList.push_back(kValue);
            continue;
        }
        if (lpKeyName)
            continue;
        std::string kBare = kLine;
        Trim(kBare);
        if (!kBare.empty() && kBare[0] != ';' && kBare[0] != '#')
            kList.push_back(kBare);
    }
    return kList;
}

// The same entries as the double null terminated list GetPrivateProfileSection returns, truncated to nSize.
DWORD GetPrivateProfileListA(LPCSTR lpAppName, LPCSTR lpKeyName, LPSTR lpReturnedString, DWORD nSize, LPCSTR lpFileName)
{
    return CopyList(SectionList(lpAppName, lpKeyName, lpFileName), lpReturnedString, nSize);
}

// The same list as strings, for the port's own use. A section that is missing, or holds nothing, gives an empty list.
// It is the shared reader directly: serializing into a fixed buffer only to split it out again needs a large
// temporary and silently drops the entries that do not fit.
std::vector<std::string> ProfileList(LPCSTR lpAppName, LPCSTR lpKeyName, const std::string& akPath)
{
    return SectionList(lpAppName, lpKeyName, akPath.c_str());
}

namespace port
{
// The full path of a file beside the loaded Oblivion.ini, in the filesystem's own spelling. False unless such a
// file exists, which is what makes every list here optional: no file, no override of the game's settings.
bool UserFilePath(const char* apName, char* acPath, UInt32 auiSize)
{
    if (g_kUserDir.empty() || !apName || !*apName || !acPath || auiSize < 2)
        return false;
    std::string kPath = Resolve((g_kUserDir + apName).c_str());
    struct stat kStat;
    if (stat(kPath.c_str(), &kStat) || !S_ISREG(kStat.st_mode) || kPath.size() >= auiSize)
        return false;
    memcpy(acPath, kPath.c_str(), kPath.size() + 1);
    return true;
}

// One list file's section entries in line order, see GetPrivateProfileListA. Returns the bytes written, so a
// missing file, a missing section and an empty section all read as nothing listed.
UInt32 ReadUserList(const char* apSection, const char* apKey, char* acOut, UInt32 auiSize, const char* apPath)
{
    if (!apSection || !acOut || auiSize < 2 || !apPath)
        return 0;
    return GetPrivateProfileListA(apSection, apKey, acOut, auiSize, apPath);
}

// The mod folders named by [Mods] Mod= lines, in file order, so the last line wins over the earlier ones.
// Read once here: Data is indexed at startup and treated as read-only afterwards, so a change needs a restart.
void SetModList(const char* apIniPath)
{
    // Names without a separator are folders below this root; Resolve keeps its case free.
    const char* pRoot = getenv("VIBLIVION_MODS");
    if (!pRoot || !*pRoot)
        pRoot = "Mods";  // beside Data, in the folder the game runs from
    std::string kIni = Resolve(apIniPath ? apIniPath : "Oblivion.ini");
    size_t uiSlash = kIni.find_last_of('/');
    g_kUserDir = uiSlash == std::string::npos ? "./" : kIni.substr(0, uiSlash + 1);
    // A Modlist.ini beside that file holds the mod list instead of its [Mods] entries: one file for a mod
    // manager to rewrite, and the game's own INI keeps its shape. Neither file is ever written here.
    char acListFile[0x104];
    bool bListFile = UserFilePath("Modlist.ini", acListFile, sizeof(acListFile));
    std::string kListFile = bListFile ? acListFile : kIni;
    std::vector<std::string> kWanted = ProfileList("Mods", "Mod", kListFile);
    PortLog("mods: list from \"%s\"\n", kListFile.c_str());

    std::vector<std::string> kFound;
    for (const std::string& kName : kWanted)
    {
        // Bare name (no separator) is a folder below the mods root. Absolute paths (/, X:\, \\, sdmc:/) are
        // used as-is. Relative paths containing separators are treated as mod-root-relative (portable modlists).
        std::string kDir = kName;
        // The list is written on any platform, so decide after the separators are the ones Resolve uses: an entry
        // spelled "sdmc:\Data\mods\foo" is as absolute as "sdmc:/Data/mods/foo", and Resolve would drop its label.
        for (char& c : kDir)
            if (c == '\\')
                c = '/';
        const bool bAbs = (!kDir.empty() && kDir[0] == '/') || LabelLength(kDir.c_str()) != 0;
        const bool bHasSep = kDir.find('/') != std::string::npos;
        if (!bAbs)
        {
            // "~" expands to home for convenience.
            if (!kDir.empty() && kDir[0] == '~')
            {
                const char* pHome = getenv("HOME");
                if (pHome && *pHome)
                    kDir = std::string(pHome) + kDir.substr(1);
                else
                    kDir = kDir.substr(1);
            }
            else if (!bHasSep)
            {
                kDir = std::string(pRoot) + "/" + kName;
            }
            else
            {
                // Relative subpath (e.g. UI/DarNified): anchor under mod root, not process CWD.
                kDir = std::string(pRoot) + "/" + kDir;
            }
        }
        kDir = Resolve(kDir.c_str());
        struct stat kStat;
        if (stat(kDir.c_str(), &kStat) || !S_ISDIR(kStat.st_mode))
        {
            PortLog("mods: no folder \"%s\" for the mod \"%s\"\n", kDir.c_str(), kName.c_str());
            continue;
        }
        // A repeated name keeps its last place, as on Windows: the later entry is the one that wins, and the
        // layers are read back to front. Keeping the first one would make the two platforms disagree.
        for (size_t j = 0; j < kFound.size(); j++)
        {
            if (!strcasecmp(kFound[j].c_str(), kDir.c_str()))
            {
                kFound.erase(kFound.begin() + j);
                break;
            }
        }
        kFound.push_back(kDir);
    }

    {
        std::unique_lock<std::shared_timed_mutex> l(g_kCacheLock);
        g_kModLayers.swap(kFound);
        if (g_pLayerHits)
            g_pLayerHits->clear();
    }
    {
        // The merged folder listings and the name caches no longer describe the tree.
        std::lock_guard<std::mutex> l(g_kFindLock);
        if (g_pFindLists)
            g_pFindLists->clear();
    }
    if (!g_kModLayers.empty())
        PortLog("mods: %d folder(s) override the game files, the last one wins\n", (int)g_kModLayers.size());
    for (size_t i = 0; i < g_kModLayers.size(); i++)
        PortLog("  %d: %s\n", (int)(i + 1), g_kModLayers[i].c_str());
}

// A mod folder stands in for Data, so a file the layers did not answer with is either in a folder the list does not
// switch on, or where no mod folder is: loose under the mods root. Both are only ever the case after a miss, so the
// scan runs once per name nobody can read, and it reports instead of opening: an unswitched mod is unswitched.
bool FindModFileOutsideLayers(const char* apName, char* acFolder, UInt32 auiSize)
{
    if (!apName || !*apName || !acFolder || auiSize == 0)
        return false;

    // the name relative to the mods root, without a Data prefix and with the separators of this side
    char acRest[0x104];
    size_t uiFrom = (!_strnicmp(apName, "Data\\", 5) || !_strnicmp(apName, "Data/", 5)) ? 5 : 0;
    size_t uiLen = 0;
    for (; apName[uiFrom + uiLen] && uiLen + 1 < sizeof(acRest); ++uiLen)
        acRest[uiLen] = apName[uiFrom + uiLen] == '\\' ? '/' : apName[uiFrom + uiLen];
    acRest[uiLen] = 0;
    if (!*acRest)
        return false;

    const char* pRoot = getenv("VIBLIVION_MODS");
    if (!pRoot || !*pRoot)
        pRoot = "Mods";  // beside Data, in the folder the game runs from
    std::string kRoot = Resolve(pRoot);

    acFolder[0] = 0;
    DIR* pDir = opendir(kRoot.c_str());
    if (!pDir)
        return false;
    bool bLoose = false;
    char acTry[0x400];
    while (dirent* pEntry = readdir(pDir))
    {
        if (pEntry->d_name[0] == '.')
            continue;
        struct stat kStat;
        snprintf(acTry, sizeof(acTry), "%s/%s", kRoot.c_str(), pEntry->d_name);
        if (stat(acTry, &kStat) != 0)
            continue;
        if (S_ISDIR(kStat.st_mode))
        {
            snprintf(acTry, sizeof(acTry), "%s/%s/%s", kRoot.c_str(), pEntry->d_name, acRest);
            if (access(acTry, F_OK) != -1)
            {
                snprintf(acFolder, auiSize, "%s", pEntry->d_name);
                closedir(pDir);
                return true;
            }
        }
        else if (!strcasecmp(pEntry->d_name, acRest))
            bLoose = true;
    }
    closedir(pDir);
    return bLoose;
}

    void FlushIniWrites()
    {
        if (!g_bIniDirty.exchange(false))
            return;
        std::lock_guard<std::mutex> l(g_kIniLock);
        for (auto& kEntry : *g_pInis)
        {
            if (kEntry.second.bMemory)
            {
                kEntry.second.bDirty = false;
                continue;
            }
            if (kEntry.second.bDirty && SaveIni(kEntry.first, &kEntry.second))
                kEntry.second.bDirty = false;
        }
    }
}

BOOL WritePrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpString, LPCSTR lpFileName)
{
    if (!lpAppName)
        return FALSE;
    std::string kPath = Resolve(lpFileName);
    std::lock_guard<std::mutex> l(g_kIniLock);
    if (SessionValue(lpAppName, lpKeyName))
        return TRUE;   // a session override stays out of the file
    IniFile* f = LoadIni(kPath, false);  // edited and saved back: not the mod folder's copy
    std::vector<std::string>& v = f->kLines;
    int iSection = -1, iEnd = (int)v.size();
    for (int i = 0; i < (int)v.size(); ++i)
    {
        std::string kName;
        if (IsSection(v[i], &kName))
        {
            if (iSection >= 0)
            {
                iEnd = i;
                break;
            }
            if (!strcasecmp(kName.c_str(), lpAppName))
                iSection = i;
        }
    }
    if (iSection < 0)
    {
        if (!lpKeyName || !lpString)
            return TRUE;
        v.push_back(std::string("[") + lpAppName + "]");
        v.push_back(std::string(lpKeyName) + "=" + lpString);
        return MarkDirty(f);
    }
    if (!lpKeyName)
    {
        v.erase(v.begin() + iSection, v.begin() + iEnd);
        return MarkDirty(f);
    }
    int iLastKey = iSection;
    for (int i = iSection + 1; i < iEnd; ++i)
    {
        std::string kKey, kValue;
        if (!IsKey(v[i], kKey, kValue))
            continue;
        iLastKey = i;
        if (!strcasecmp(kKey.c_str(), lpKeyName))
        {
            if (lpString)
                v[i] = kKey + "=" + lpString;
            else
                v.erase(v.begin() + i);
            return MarkDirty(f);
        }
    }
    if (!lpString)
        return TRUE;
    v.insert(v.begin() + iLastKey + 1, std::string(lpKeyName) + "=" + lpString);
    return MarkDirty(f);
}

BOOL WritePrivateProfileSectionA(LPCSTR lpAppName, LPCSTR lpString, LPCSTR lpFileName)
{
    WritePrivateProfileStringA(lpAppName, 0, 0, lpFileName);
    for (const char* p = lpString; p && *p; p += strlen(p) + 1)
    {
        std::string kPair(p);
        size_t e = kPair.find('=');
        if (e != std::string::npos)
            WritePrivateProfileStringA(lpAppName, kPair.substr(0, e).c_str(), kPair.substr(e + 1).c_str(), lpFileName);
    }
    return TRUE;
}

extern "C" FILE* __wrap_fopen(const char* apPath, const char* apMode)
{
    FILE* f = port::OpenFile(apPath, apMode);
#ifdef __SWITCH__
    // newlib buffers 1 KB, and every refill is a file-system IPC: Oblivion.esm alone took ~250k of them.
    if (f)
        setvbuf(f, 0, _IOFBF, 64 * 1024);
#endif
    return f;
}

#endif
