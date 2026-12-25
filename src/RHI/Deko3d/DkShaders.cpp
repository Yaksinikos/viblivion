// deko3d backend: shader binaries. Code is freed only at Shutdown: deko3d cannot
// reuse code address space. Every dkQueueFlush invalidates the shader cache.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkShaders.h"

#include "RHI/Deko3d/DkShaderPack.h"
#include "RHI/RHI.h"

#ifdef VIBLIVION_UAM
#include <pthread.h>
#include <uam_switch.h>
#endif

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <algorithm>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace rhi
{
namespace dk
{

namespace
{

const uint32_t kCodeBlockBytes = 2u << 20;
const uint32_t kMaxCodeBlocks = 16;     // 32 MB; the game's packages need about 5
const size_t kMaxEntries = 1u << 15;
const uint32_t kDkshMagic = 0x48534B44;
// Bump when the compiler's output changes: ScanCache deletes other suffixes.
const char* const kCacheSuffix = ".nd2.dksh";

// From deko3d source/dksh.h; only the fields read here.
struct DkshHeader
{
    uint32_t uiMagic, uiHeaderSize, uiControlSize, uiCodeSize, uiProgramsOffset, uiNumPrograms;
};
const uint32_t kDkshProgramHeaderSize = 64;
const uint32_t kDkshProgramVertex = 0, kDkshProgramFragment = 1;

enum Source
{
    SOURCE_NONE,
    SOURCE_PACK,
    SOURCE_CACHE,
    SOURCE_COMPILED,
};

std::string KeyHex(uint64_t uiKey)
{
    char ac[17];
    snprintf(ac, sizeof(ac), "%016llx", (unsigned long long)uiKey);
    return ac;
}

bool ValidDksh(const std::vector<uint8_t>& kBlob, bool bPixel)
{
    DkshHeader h;
    if (kBlob.size() < sizeof(h))
        return false;
    memcpy(&h, kBlob.data(), sizeof(h));
    if (h.uiMagic != kDkshMagic || h.uiNumPrograms < 1 || h.uiControlSize % DK_SHADER_CODE_ALIGNMENT ||
        h.uiCodeSize % DK_SHADER_CODE_ALIGNMENT || h.uiCodeSize == 0 ||
        (uint64_t)h.uiControlSize + h.uiCodeSize != kBlob.size() ||
        (uint64_t)h.uiProgramsOffset + kDkshProgramHeaderSize > h.uiControlSize)
        return false;
    uint32_t uiType;
    memcpy(&uiType, kBlob.data() + h.uiProgramsOffset, 4);
    return uiType == (bPixel ? kDkshProgramFragment : kDkshProgramVertex);
}

bool ReadWhole(FILE* f, std::vector<uint8_t>& kOut)
{
    if (fseek(f, 0, SEEK_END) != 0)
        return false;
    long iSize = ftell(f);
    if (iSize <= 0 || (unsigned long)iSize > kPackMaxBlobBytes || fseek(f, 0, SEEK_SET) != 0)
        return false;
    kOut.resize((size_t)iSize);
    return fread(kOut.data(), 1, kOut.size(), f) == kOut.size();
}

bool MakeDirs(const std::string& kDir)
{
    for (size_t i = 1; i <= kDir.size(); i++)
        if (i == kDir.size() || kDir[i] == '/')
        {
            std::string kPart = kDir.substr(0, i);
            if (!kPart.empty() && kPart.back() != ':')
                mkdir(kPart.c_str(), 0777);
        }
    struct stat st;
    return stat(kDir.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

bool WriteFileAtomic(const std::string& kPath, const void* pData, size_t uiSize)
{
    std::string kTmp = kPath + ".tmp";
    FILE* f = fopen(kTmp.c_str(), "wb");
    if (!f)
        return false;
    bool bOk = fwrite(pData, 1, uiSize, f) == uiSize;
    bOk = fclose(f) == 0 && bOk;
    if (bOk)
    {
        remove(kPath.c_str());
        bOk = rename(kTmp.c_str(), kPath.c_str()) == 0;
    }
    if (!bOk)
        remove(kTmp.c_str());
    return bOk;
}

#ifdef VIBLIVION_UAM
// uam's GLSL front end recurses; callers' stacks may be small.
const size_t kUamStackBytes = 2u << 20;

struct UamJob
{
    const std::string* pGlsl;
    int iStage;
    void* pDksh;
    size_t uiSize;
    char* pLog;
    int iResult;
};

void* UamThread(void* pArg)
{
    UamJob& j = *(UamJob*)pArg;
    j.iResult = uam_compile_dksh(j.pGlsl->c_str(), j.iStage, &j.pDksh, &j.uiSize, &j.pLog);
    return nullptr;
}
#endif

// VIBLIVION_DK_SCHED=2: serial code, 6-cycle stalls, every barrier waited.
void PatchSched(uint8_t* pCode, const std::vector<uint8_t>& kBlob)
{
    DkshHeader h;
    memcpy(&h, kBlob.data(), sizeof(h));
    std::vector<uint32_t> kStarts, kEnds;
    for (uint32_t p = 0; p < h.uiNumPrograms; p++)
    {
        uint32_t w[8];
        const uint32_t uiOff = h.uiProgramsOffset + p * kDkshProgramHeaderSize;
        if (uiOff + kDkshProgramHeaderSize > h.uiControlSize)
            break;
        memcpy(w, kBlob.data() + uiOff, sizeof(w));
        const bool bGraphics = w[0] != 5;  // compute has no 0x50-byte header
        kStarts.push_back(w[1] + (bGraphics ? 0x50 : 0));
        kEnds.push_back(w[1]);
        if (w[4])
            kEnds.push_back(w[3]);
        if (w[0] == kDkshProgramVertex && w[6])
        {
            kStarts.push_back(w[6] + 0x50);
            kEnds.push_back(w[6]);
        }
    }
    for (uint32_t uiStart : kStarts)
    {
        uint32_t uiEnd = h.uiCodeSize;
        for (uint32_t e : kEnds)
            if (e > uiStart && e < uiEnd)
                uiEnd = e;
        for (uint32_t o = uiStart; o + 32 <= uiEnd; o += 32)
        {
            uint64_t q;
            memcpy(&q, pCode + o, 8);
            for (int i = 0; i < 3; i++)
            {
                uint64_t f = (q >> (21 * i)) & 0x1FFFFF;
                f = (f & ~0xFull) | std::max<uint64_t>(f & 0xF, 6) | (0x3Full << 11);  // stall, wait mask
                q = (q & ~(0x1FFFFFull << (21 * i))) | (f << (21 * i));
            }
            memcpy(pCode + o, &q, 8);
        }
    }
}

}  // namespace

struct ShaderLibrary::Impl
{
    DkDevice hDevice = nullptr;

    // Everything below except the pack file.
    std::mutex kMutex;
    std::condition_variable kLoaded;
    struct Entry
    {
        const DkShader* pShader;
        bool bPending;
    };
    std::unordered_map<uint64_t, Entry> kEntries;
    std::deque<DkShader> kShaders;  // stable addresses
    std::vector<DkMemBlock> kBlocks;
    uint32_t uiBlockUsed = 0;
    bool bCodeFullLogged = false, bEntriesFullLogged = false, bCacheFullLogged = false;
    bool bSchedPatch = false;
    ShaderLibraryStats kStats = {};
    uint64_t uiCacheBytes = 0, uiCacheLimit = 0;
    std::string kCacheDir, kMissDir;
    bool bCacheDirMade = false, bMissDirMade = false;

    std::mutex kPackMutex;
    FILE* pPack = nullptr;
    std::vector<DkPackEntry> kIndex;

    void OpenPack(const char* pPath);
    void ScanCache();
    bool ReadPack(uint64_t uiKey, std::vector<uint8_t>& kOut);
    bool ReadCache(uint64_t uiKey, bool bPixel, std::vector<uint8_t>& kOut);
    bool Compile(const std::string& kGlsl, uint64_t uiKey, bool bPixel, const char* pName, std::vector<uint8_t>& kOut);
    void SaveToCache(uint64_t uiKey, const std::vector<uint8_t>& kBlob);
    void WriteMiss(const std::string& kGlsl, uint64_t uiKey, bool bPixel, const char* pName);
    const DkShader* Install(const std::vector<uint8_t>& kBlob, const char* pName);  // kMutex held
};

void ShaderLibrary::Impl::OpenPack(const char* pPath)
{
    if (!pPath || !*pPath)
        return;
    FILE* f = fopen(pPath, "rb");
    if (!f)
    {
        Log("deko3d shaders: no pack at %s", pPath);
        return;
    }
    setvbuf(f, nullptr, _IONBF, 0);  // whole-blob reads: a buffer only adds a copy
    DkPackHeader h;
    long iFileSize = -1;
    if (fseek(f, 0, SEEK_END) == 0)
        iFileSize = ftell(f);
    bool bOk = iFileSize > (long)sizeof(h) && fseek(f, 0, SEEK_SET) == 0 && fread(&h, sizeof(h), 1, f) == 1 &&
               !memcmp(h.acMagic, kPackMagic, 4) && h.uiVersion == kPackVersion && h.uiCount <= kPackMaxEntries;
    if (bOk)
    {
        kIndex.resize(h.uiCount);
        bOk = fread(kIndex.data(), sizeof(DkPackEntry), h.uiCount, f) == h.uiCount;
        for (uint32_t i = 0; bOk && i < h.uiCount; i++)
        {
            const DkPackEntry& e = kIndex[i];
            bOk = (i == 0 || kIndex[i - 1].uiKey < e.uiKey) && e.uiSize > 0 && e.uiSize <= kPackMaxBlobBytes &&
                  (uint64_t)e.uiOffset + e.uiSize <= (uint64_t)iFileSize;
        }
    }
    if (!bOk)
    {
        Log("deko3d shaders: %s is not a v%u shader pack, ignored", pPath, kPackVersion);
        kIndex.clear();
        kIndex.shrink_to_fit();
        fclose(f);
        return;
    }
    pPack = f;
    Log("deko3d shaders: pack %s, %u shaders", pPath, h.uiCount);
}

void ShaderLibrary::Impl::ScanCache()
{
    DIR* d = kCacheDir.empty() ? nullptr : opendir(kCacheDir.c_str());
    if (!d)
        return;
    uint32_t uiFiles = 0, uiStale = 0;
    const size_t uiSuffix = strlen(kCacheSuffix);
    while (dirent* e = readdir(d))
    {
        size_t uiLen = strlen(e->d_name);
        if (uiLen < 5 || strcmp(e->d_name + uiLen - 5, ".dksh"))
            continue;
        std::string kPath = kCacheDir + "/" + e->d_name;
        if (uiLen < uiSuffix || strcmp(e->d_name + uiLen - uiSuffix, kCacheSuffix))
        {
            uiStale += remove(kPath.c_str()) == 0;
            continue;
        }
        struct stat st;
        if (stat(kPath.c_str(), &st) == 0)
        {
            uiCacheBytes += (uint64_t)st.st_size;
            uiFiles++;
        }
    }
    closedir(d);
    Log("deko3d shaders: SD cache %s, %u shaders, %llu KB of %llu, %u stale removed", kCacheDir.c_str(), uiFiles,
        (unsigned long long)(uiCacheBytes >> 10), (unsigned long long)(uiCacheLimit >> 10), uiStale);
}

bool ShaderLibrary::Impl::ReadPack(uint64_t uiKey, std::vector<uint8_t>& kOut)
{
    auto it = std::lower_bound(kIndex.begin(), kIndex.end(), uiKey,
                               [](const DkPackEntry& e, uint64_t k) { return e.uiKey < k; });
    if (it == kIndex.end() || it->uiKey != uiKey)
        return false;
    kOut.resize(it->uiSize);
    std::lock_guard<std::mutex> kLock(kPackMutex);
    return fseek(pPack, (long)it->uiOffset, SEEK_SET) == 0 && fread(kOut.data(), 1, kOut.size(), pPack) == kOut.size();
}

bool ShaderLibrary::Impl::ReadCache(uint64_t uiKey, bool bPixel, std::vector<uint8_t>& kOut)
{
    if (kCacheDir.empty())
        return false;
    std::string kPath = kCacheDir + "/" + KeyHex(uiKey) + kCacheSuffix;
    FILE* f = fopen(kPath.c_str(), "rb");
    if (!f)
        return false;
    bool bOk = ReadWhole(f, kOut);
    fclose(f);
    if (bOk && ValidDksh(kOut, bPixel))
        return true;
    Log("deko3d shaders: removed bad cache file %s", kPath.c_str());
    std::lock_guard<std::mutex> kLock(kMutex);
    struct stat st;
    if (stat(kPath.c_str(), &st) == 0)
        uiCacheBytes -= std::min<uint64_t>(uiCacheBytes, (uint64_t)st.st_size);
    remove(kPath.c_str());
    return false;
}

bool ShaderLibrary::Impl::Compile(const std::string& kGlsl, uint64_t uiKey, bool bPixel, const char* pName,
                                  std::vector<uint8_t>& kOut)
{
#ifdef VIBLIVION_UAM
    UamJob j = {&kGlsl, bPixel ? UAM_STAGE_FRAGMENT : UAM_STAGE_VERTEX, nullptr, 0, nullptr, UAM_ERR_ARGS};
    pthread_attr_t kAttr;
    pthread_t hThread;
    pthread_attr_init(&kAttr);
    pthread_attr_setstacksize(&kAttr, kUamStackBytes);
    bool bStarted = pthread_create(&hThread, &kAttr, UamThread, &j) == 0;
    pthread_attr_destroy(&kAttr);
    if (!bStarted)
    {
        Log("deko3d shaders: no thread for the compiler");
        return false;
    }
    pthread_join(hThread, nullptr);
    bool bOk = j.iResult == UAM_OK && j.pDksh;
    if (bOk)
    {
        kOut.assign((const uint8_t*)j.pDksh, (const uint8_t*)j.pDksh + j.uiSize);
        bOk = ValidDksh(kOut, bPixel);
    }
    if (!bOk)
    {
        std::string kLog = j.pLog ? j.pLog : "";
        size_t uiEol = kLog.find('\n');
        Log("deko3d shaders: uam failed on %s (%s): %s", pName ? pName : "?", KeyHex(uiKey).c_str(),
            kLog.substr(0, std::min<size_t>(uiEol, 300)).c_str());
    }
    uam_free(j.pDksh);
    uam_free(j.pLog);
    return bOk;
#else
    (void)kGlsl, (void)uiKey, (void)bPixel, (void)pName, (void)kOut;
    return false;
#endif
}

void ShaderLibrary::Impl::SaveToCache(uint64_t uiKey, const std::vector<uint8_t>& kBlob)
{
    if (kCacheDir.empty())
        return;
    {
        std::lock_guard<std::mutex> kLock(kMutex);
        if (uiCacheBytes + kBlob.size() > uiCacheLimit)
        {
            if (!bCacheFullLogged)
                Log("deko3d shaders: SD cache full (%llu KB), compiled shaders are no longer saved",
                    (unsigned long long)(uiCacheLimit >> 10));
            bCacheFullLogged = true;
            return;
        }
        uiCacheBytes += kBlob.size();
        if (!bCacheDirMade)
            bCacheDirMade = MakeDirs(kCacheDir);
    }
    if (!WriteFileAtomic(kCacheDir + "/" + KeyHex(uiKey) + kCacheSuffix, kBlob.data(), kBlob.size()))
    {
        std::lock_guard<std::mutex> kLock(kMutex);
        uiCacheBytes -= kBlob.size();
    }
}

void ShaderLibrary::Impl::WriteMiss(const std::string& kGlsl, uint64_t uiKey, bool bPixel, const char* pName)
{
    std::string kPath;
    if (!kMissDir.empty())
    {
        {
            std::lock_guard<std::mutex> kLock(kMutex);
            if (!bMissDirMade)
                bMissDirMade = MakeDirs(kMissDir);
        }
        kPath = kMissDir + "/" + KeyHex(uiKey) + (bPixel ? ".frag" : ".vert");
        struct stat st;
        if (stat(kPath.c_str(), &st) != 0 && !WriteFileAtomic(kPath, kGlsl.data(), kGlsl.size()))
            kPath = "(not written)";
    }
    Log("deko3d shaders: no binary for %s %s (%s), draws skipped; GLSL %s", bPixel ? "pixel" : "vertex",
        pName ? pName : "?", KeyHex(uiKey).c_str(), kPath.empty() ? "not kept" : kPath.c_str());
}

const DkShader* ShaderLibrary::Impl::Install(const std::vector<uint8_t>& kBlob, const char* pName)
{
    DkshHeader h;
    memcpy(&h, kBlob.data(), sizeof(h));
    const uint32_t uiUsable = kCodeBlockBytes - DK_SHADER_CODE_UNUSABLE_SIZE;
    if (h.uiCodeSize > uiUsable)
    {
        Log("deko3d shaders: %s has %u bytes of code, more than a block", pName ? pName : "?", h.uiCodeSize);
        return nullptr;
    }
    if (kBlocks.empty() || uiBlockUsed + h.uiCodeSize > uiUsable)
    {
        if (kBlocks.size() >= kMaxCodeBlocks)
        {
            if (!bCodeFullLogged)
                Log("deko3d shaders: code memory full (%u MB), further shaders draw nothing",
                    (kMaxCodeBlocks * kCodeBlockBytes) >> 20);
            bCodeFullLogged = true;
            return nullptr;
        }
        DkMemBlockMaker kMaker;
        dkMemBlockMakerDefaults(&kMaker, hDevice, kCodeBlockBytes);
        kMaker.flags = DkMemBlockFlags_CpuUncached | DkMemBlockFlags_GpuCached | DkMemBlockFlags_Code;
        DkMemBlock hBlock = dkMemBlockCreate(&kMaker);
        if (!hBlock)
        {
            Log("deko3d shaders: cannot allocate a %u KB code block", kCodeBlockBytes >> 10);
            return nullptr;
        }
        kBlocks.push_back(hBlock);
        uiBlockUsed = 0;
        Log("deko3d shaders: code block %u of %u", (uint32_t)kBlocks.size(), kMaxCodeBlocks);
    }
    DkMemBlock hBlock = kBlocks.back();
    memcpy((uint8_t*)dkMemBlockGetCpuAddr(hBlock) + uiBlockUsed, kBlob.data() + h.uiControlSize, h.uiCodeSize);
    if (bSchedPatch)
        PatchSched((uint8_t*)dkMemBlockGetCpuAddr(hBlock) + uiBlockUsed, kBlob);
    DkShaderMaker kMaker;
    dkShaderMakerDefaults(&kMaker, hBlock, uiBlockUsed);
    kMaker.control = kBlob.data();  // read during initialize only
    kShaders.emplace_back();
    dkShaderInitialize(&kShaders.back(), &kMaker);
    uiBlockUsed += h.uiCodeSize;
    kStats.uiCodeBytes += h.uiCodeSize;
    return &kShaders.back();
}

bool ShaderLibrary::Init(DkDevice hDevice, const char* pPackPath, const char* pCacheDir, const char* pMissDir,
                         uint64_t uiCacheLimitBytes, std::string& kError)
{
    Shutdown();
    if (!hDevice)
    {
        kError = "no device";
        return false;
    }
    Impl* p = new Impl;
    p->hDevice = hDevice;
    p->kCacheDir = pCacheDir ? pCacheDir : "";
    p->kMissDir = pMissDir ? pMissDir : "";
    if (const char* pSched = getenv("VIBLIVION_DK_SCHED"))
    {
        p->bSchedPatch = atoi(pSched) == 2;
        Log("deko3d shaders: VIBLIVION_DK_SCHED=%s, %s", pSched, p->bSchedPatch ? "code runs fully serial" : "ignored");
    }
    p->uiCacheLimit = uiCacheLimitBytes;
    p->OpenPack(pPackPath);
    p->ScanCache();
    m_pImpl = p;
    return true;
}

void ShaderLibrary::Shutdown()
{
    Impl* p = m_pImpl;
    if (!p)
        return;
    m_pImpl = nullptr;
    // The caller has finished with the device's work and stopped calling Get.
    for (DkMemBlock hBlock : p->kBlocks)
        dkMemBlockDestroy(hBlock);
    if (p->pPack)
        fclose(p->pPack);
    delete p;
}

const DkShader* ShaderLibrary::Get(const std::string& kVkGlsl, bool bPixel, const char* pName)
{
    Impl* p = m_pImpl;
    if (!p)
        return nullptr;
    std::string kGlsl = RewriteForUam(kVkGlsl);
    uint64_t uiKey = ShaderKey(kGlsl, bPixel);
    {
        std::unique_lock<std::mutex> kLock(p->kMutex);
        for (;;)
        {
            auto it = p->kEntries.find(uiKey);
            if (it == p->kEntries.end())
                break;
            if (!it->second.bPending)
                return it->second.pShader;
            p->kLoaded.wait(kLock);
        }
        if (p->kEntries.size() >= kMaxEntries)
        {
            if (!p->bEntriesFullLogged)
                Log("deko3d shaders: %u shaders known, further ones draw nothing", (uint32_t)kMaxEntries);
            p->bEntriesFullLogged = true;
            return nullptr;
        }
        p->kEntries[uiKey] = {nullptr, true};
    }

    std::vector<uint8_t> kBlob;
    Source eSource = SOURCE_NONE;
    if (p->pPack && p->ReadPack(uiKey, kBlob))
    {
        if (ValidDksh(kBlob, bPixel))
            eSource = SOURCE_PACK;
        else
            Log("deko3d shaders: bad pack entry %s", KeyHex(uiKey).c_str());
    }
    if (eSource == SOURCE_NONE && p->ReadCache(uiKey, bPixel, kBlob))
        eSource = SOURCE_CACHE;
    if (eSource == SOURCE_NONE && p->Compile(kGlsl, uiKey, bPixel, pName, kBlob))
    {
        eSource = SOURCE_COMPILED;
        p->SaveToCache(uiKey, kBlob);
    }
    if (eSource == SOURCE_NONE)
        p->WriteMiss(kGlsl, uiKey, bPixel, pName);

    std::lock_guard<std::mutex> kLock(p->kMutex);
    const DkShader* pShader = eSource != SOURCE_NONE ? p->Install(kBlob, pName) : nullptr;
    if (!pShader)
        p->kStats.uiMisses++;
    else if (eSource == SOURCE_PACK)
        p->kStats.uiPack++;
    else if (eSource == SOURCE_CACHE)
        p->kStats.uiCache++;
    else
        p->kStats.uiCompiled++;
    p->kEntries[uiKey] = {pShader, false};
    p->kLoaded.notify_all();
    return pShader;
}

ShaderLibraryStats ShaderLibrary::GetStats()
{
    Impl* p = m_pImpl;
    if (!p)
        return ShaderLibraryStats();
    std::lock_guard<std::mutex> kLock(p->kMutex);
    return p->kStats;
}

}  // namespace dk
}  // namespace rhi

#endif
