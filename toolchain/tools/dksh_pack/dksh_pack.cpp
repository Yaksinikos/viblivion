// Builds the deko3d shader pack (romfs:/dksh.pack) with uam.
//   dksh_pack --uam <uam exe> --out <dksh.pack> [--shaders <Data/Shaders dir>] [--manifest <pipelines.manifest>]...
//             [--glsl <dir of .vert/.frag GLSL>]... [--check <misses dir>]... [--jobs N] [--keep-temp]
// Exit code 1 if uam rejected any shader; the others are still packed.
#include "BSShader/LandFuseShader.h"
#include "RHI/Deko3d/DkFsrGlsl.h"
#include "RHI/Deko3d/DkGlsl.h"
#include "RHI/Deko3d/DkShaderPack.h"
#include "RHI/Vulkan/DxsoTranslator.h"
#include "RHI/Vulkan/VkFixedFunction.h"
#include "RHI/Vulkan/VkFsrGlsl.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <sstream>
#include <thread>
#include <vector>

#ifndef _WIN32
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;
using namespace rhi;

namespace
{

// VKPM manifest (PipelineRecord, VkDevice.h); v1 and v2 share these fields.
const uint32_t kManifestMinVersion = 1, kManifestMaxVersion = 2;
const size_t kRecVsFF = 16, kRecPsFF = 17, kRecVsKey = 24, kRecPsKey = 88, kRecMinSize = 216;

struct Job
{
    std::string kGlsl;
    bool bPixel = false;
    std::string kName;
    std::vector<uint8_t> kDksh;
    std::string kLog;
    bool bOk = false;
};

bool ReadFile(const fs::path& p, std::string& kOut)
{
    std::ifstream f(p, std::ios::binary);
    if (!f)
        return false;
    std::ostringstream ss;
    ss << f.rdbuf();
    kOut = ss.str();
    return true;
}

std::string Hex(uint64_t u)
{
    char ac[17];
    snprintf(ac, sizeof(ac), "%016llx", (unsigned long long)u);
    return ac;
}

// -1 if it could not start.
int RunProcess(const std::vector<std::string>& kArgs, const fs::path& kLog)
{
#ifdef _WIN32
    std::wstring kCmd;
    for (const std::string& a : kArgs)
    {
        if (!kCmd.empty())
            kCmd += L' ';
        kCmd += L'"' + fs::path(a).wstring() + L'"';  // our args hold no quotes
    }
    SECURITY_ATTRIBUTES sa = {sizeof(sa), nullptr, TRUE};
    HANDLE hLog = CreateFileW(kLog.wstring().c_str(), GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hLog == INVALID_HANDLE_VALUE)
        return -1;
    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = hLog;
    si.hStdError = hLog;
    PROCESS_INFORMATION pi = {};
    BOOL bOk = CreateProcessW(nullptr, &kCmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(hLog);
    if (!bOk)
        return -1;
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD dwCode = 1;
    GetExitCodeProcess(pi.hProcess, &dwCode);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return (int)dwCode;
#else
    std::vector<char*> kArgv;
    for (const std::string& a : kArgs)
        kArgv.push_back(const_cast<char*>(a.c_str()));
    kArgv.push_back(nullptr);
    int iLog = open(kLog.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (iLog < 0)
        return -1;
    pid_t pid = fork();
    if (pid == 0)
    {
        dup2(iLog, 1);
        dup2(iLog, 2);
        execv(kArgv[0], kArgv.data());
        _exit(127);
    }
    close(iLog);
    if (pid < 0)
        return -1;
    int iStatus = 0;
    while (waitpid(pid, &iStatus, 0) < 0)
        if (errno != EINTR)
            return -1;
    return WIFEXITED(iStatus) ? WEXITSTATUS(iStatus) : -1;
#endif
}

struct Collector
{
    std::map<uint64_t, Job> kJobs;
    uint32_t uiInputs = 0, uiTranslateFailed = 0;

    void Add(const std::string& kVkGlsl, bool bPixel, const std::string& kName)
    {
        uiInputs++;
        std::string kGlsl = dk::RewriteForUam(kVkGlsl);
        uint64_t uiKey = dk::ShaderKey(kGlsl, bPixel);
        auto it = kJobs.find(uiKey);
        if (it != kJobs.end())
        {
            if (it->second.kGlsl != kGlsl || it->second.bPixel != bPixel)
                fprintf(stderr, "dksh_pack: key collision %s (%s, %s)\n", Hex(uiKey).c_str(), it->second.kName.c_str(),
                        kName.c_str());
            return;
        }
        Job& j = kJobs[uiKey];
        j.kGlsl = std::move(kGlsl);
        j.bPixel = bPixel;
        j.kName = kName;
    }
};

bool AddDxso(Collector& c, const uint32_t* pCode, size_t uiWords, const std::string& kName)
{
    std::string kGlsl, kErr;
    vk::DxsoOptions kOpt;
    kOpt.flatSelects = true;  // must match DDevice::TranslateProgram
    vk::DxsoShaderInfo kInfo;
    size_t uiLen = vk::DxsoLength(pCode, uiWords);
    if (!uiLen || !vk::TranslateDxso(pCode, uiLen, kOpt, kGlsl, kInfo, kErr))
    {
        c.uiTranslateFailed++;
        fprintf(stderr, "dksh_pack: translate failed: %s: %s\n", kName.c_str(), kErr.c_str());
        return false;
    }
    c.Add(kGlsl, kInfo.isPixel, kName);
    return true;
}

// The LandFuseShader forms seen across all packages.
struct LandFuseForms
{
    std::set<bool> kLightSat;                  // Retail
    std::set<std::vector<UInt32>> kPointBody;  // RetailPoint
};

uint32_t AddPackages(Collector& c, const fs::path& kDir, LandFuseForms& kLand)
{
    uint32_t uiCount = 0;
    std::error_code ec;
    std::vector<fs::path> kFiles;
    for (const auto& e : fs::directory_iterator(kDir, ec))
    {
        std::string kFile = e.path().filename().string();
        if (kFile.rfind("shaderpackage", 0) == 0 && e.path().extension() == ".sdp")
            kFiles.push_back(e.path());
    }
    std::sort(kFiles.begin(), kFiles.end());
    for (const fs::path& p : kFiles)
    {
        std::string kData;
        uint32_t auiHdr[3];
        if (!ReadFile(p, kData) || kData.size() < sizeof(auiHdr))
            continue;
        memcpy(auiHdr, kData.data(), sizeof(auiHdr));
        if (auiHdr[0] != 0x64 || auiHdr[2] > kData.size() - sizeof(auiHdr))
            continue;
        const char* pData = kData.data() + sizeof(auiHdr);
        size_t uiOff = 0, uiSize = auiHdr[2];
        for (uint32_t i = 0; i < auiHdr[1] && uiOff + 0x104 <= uiSize; i++)
        {
            uint32_t uiCode;
            memcpy(&uiCode, pData + uiOff + 0x100, 4);
            if (uiOff + 0x104 + uiCode > uiSize || uiCode < 8 || uiCode % 4)
                break;
            std::string kName = p.filename().string() + ":" + std::string(pData + uiOff, strnlen(pData + uiOff, 0x100));
            std::vector<uint32_t> kCode(uiCode / 4);
            memcpy(kCode.data(), pData + uiOff + 0x104, uiCode);
            uiOff += 0x104 + uiCode;
            uint32_t uiType = kCode[0] >> 16;
            if (uiType != 0xFFFE && uiType != 0xFFFF)
                continue;
            // LandFuse matches by form, not name
            bool bLightSat;
            std::vector<UInt32> kBody;
            const UInt32 uiWords = (UInt32)kCode.size();
            if (LandFuseShader::Retail(kCode.data(), uiWords, bLightSat) && kLand.kLightSat.insert(bLightSat).second)
                printf("dksh_pack: LandFuse layer shader %s (light term %s)\n", kName.c_str(),
                       bLightSat ? "clamped" : "unclamped");
            if (LandFuseShader::RetailPoint(kCode.data(), uiWords, kBody) && kLand.kPointBody.insert(kBody).second)
                printf("dksh_pack: LandFuse point layer shader %s\n", kName.c_str());
            if (AddDxso(c, kCode.data(), kCode.size(), kName))
                uiCount++;
        }
    }
    return uiCount;
}

// All 247 sets of 2+ layers: a missing land texture leaves gaps.
uint32_t AddLandFuse(Collector& c, const LandFuseForms& kLand)
{
    uint32_t uiCount = 0;
    for (UInt32 uiLayers = 3; uiLayers < 256; uiLayers++)
    {
        if (!(uiLayers & (uiLayers - 1)))
            continue;  // one layer: drawn as retail draws it
        for (int iSat = 0; iSat < 2; iSat++)
        {
            for (bool bLightSat : kLand.kLightSat)
                for (int iAlpha = 0; iAlpha < 2; iAlpha++)
                {
                    std::vector<UInt32> k = LandFuseShader::Build(uiLayers, iSat != 0, iAlpha != 0, bLightSat);
                    uiCount += AddDxso(c, k.data(), k.size(), "landfuse_" + std::to_string(uiLayers));
                }
            for (const std::vector<UInt32>& kBody : kLand.kPointBody)
            {
                std::vector<UInt32> k = LandFuseShader::BuildPoint(kBody, uiLayers, iSat != 0);
                uiCount += AddDxso(c, k.data(), k.size(), "landfuse_point_" + std::to_string(uiLayers));
            }
        }
    }
    return uiCount;
}

bool AddManifest(Collector& c, const fs::path& p, uint32_t& uiFF)
{
    std::string kData;
    if (!ReadFile(p, kData) || kData.size() < 16 || memcmp(kData.data(), "VKPM", 4))
        return false;
    uint32_t auiHdr[3];  // version, record size, count
    memcpy(auiHdr, kData.data() + 4, sizeof(auiHdr));
    if (auiHdr[0] < kManifestMinVersion || auiHdr[0] > kManifestMaxVersion || auiHdr[1] < kRecMinSize ||
        (uint64_t)auiHdr[1] * auiHdr[2] > kData.size() - 16)
        return false;
    std::set<std::string> kSeen;  // FF keys, stage-tagged
    for (uint32_t i = 0; i < auiHdr[2]; i++)
    {
        const char* r = kData.data() + 16 + (size_t)i * auiHdr[1];
        if (r[kRecVsFF] && kSeen.insert("v" + std::string(r + kRecVsKey, sizeof(vk::FFVSKey))).second)
        {
            vk::FFVSKey k;
            memcpy(k.data, r + kRecVsKey, sizeof(k.data));
            vk::DxsoShaderInfo kInfo;
            c.Add(vk::GenerateFFVertexShader(k, kInfo), false, p.filename().string() + ":ffvs" + std::to_string(i));
            uiFF++;
        }
        if (r[kRecPsFF] && kSeen.insert("p" + std::string(r + kRecPsKey, sizeof(vk::FFPSKey))).second)
        {
            vk::FFPSKey k;
            memcpy(k.data, r + kRecPsKey, sizeof(k.data));
            vk::DxsoShaderInfo kInfo;
            c.Add(vk::GenerateFFPixelShader(k, kInfo), true, p.filename().string() + ":ffps" + std::to_string(i));
            uiFF++;
        }
    }
    return true;
}

uint32_t AddGlslDir(Collector& c, const fs::path& kDir)
{
    uint32_t uiCount = 0;
    std::error_code ec;
    std::vector<fs::path> kFiles;
    for (const auto& e : fs::directory_iterator(kDir, ec))
        if (e.path().extension() == ".vert" || e.path().extension() == ".frag")
            kFiles.push_back(e.path());
    std::sort(kFiles.begin(), kFiles.end());
    for (const fs::path& p : kFiles)
    {
        std::string kText;
        if (!ReadFile(p, kText))
            continue;
        c.Add(kText, p.extension() == ".frag", p.filename().string());
        uiCount++;
    }
    return uiCount;
}

// --check: which misses (files named by key) the sources cover.
void CheckMisses(const Collector& c, const fs::path& kDir)
{
    std::error_code ec;
    std::vector<std::string> kMissing;
    uint32_t uiFiles = 0;
    for (const auto& e : fs::directory_iterator(kDir, ec))
    {
        if (e.path().extension() != ".vert" && e.path().extension() != ".frag")
            continue;
        uiFiles++;
        if (!c.kJobs.count(strtoull(e.path().stem().string().c_str(), nullptr, 16)))
            kMissing.push_back(e.path().filename().string());
    }
    std::sort(kMissing.begin(), kMissing.end());
    printf("dksh_pack: check %s: %zu of %u covered\n", kDir.string().c_str(), uiFiles - kMissing.size(), uiFiles);
    for (const std::string& k : kMissing)
        printf("dksh_pack:   not covered: %s\n", k.c_str());
}

bool RunUam(Job& j, const std::string& kUam, const fs::path& kSrc, const fs::path& kBase, std::string& kBlob)
{
    fs::path kOut = kBase, kLog = kBase;
    kOut += ".dksh";
    kLog += ".log";
    int iCode = RunProcess({kUam, "-s", j.bPixel ? "frag" : "vert", "-o", kOut.string(), kSrc.string()}, kLog);
    ReadFile(kLog, j.kLog);
    if (iCode != 0 || !ReadFile(kOut, kBlob))
    {
        if (iCode == -1)
            j.kLog = "cannot run " + kUam;
        return false;
    }
    // DKSH: magic, header_sz, control_sz, code_sz, programs_off, num_programs
    uint32_t auiHdr[6];
    if (kBlob.size() < sizeof(auiHdr) || kBlob.size() > dk::kPackMaxBlobBytes)
    {
        j.kLog += "bad DKSH size";
        return false;
    }
    memcpy(auiHdr, kBlob.data(), sizeof(auiHdr));
    if (auiHdr[0] != 0x48534B44 || (uint64_t)auiHdr[2] + auiHdr[3] != kBlob.size() || auiHdr[5] < 1)
    {
        j.kLog += "bad DKSH header";
        return false;
    }
    return true;
}

// uam output varies run to run (pointer-keyed sets), but each is valid.
void Compile(Job& j, uint64_t uiKey, const std::string& kUam, const fs::path& kTemp)
{
    fs::path kSrc = kTemp / (Hex(uiKey) + (j.bPixel ? ".frag" : ".vert"));
    {
        std::ofstream f(kSrc, std::ios::binary);
        f << j.kGlsl;
        if (!f)
        {
            j.kLog = "cannot write " + kSrc.string();
            return;
        }
    }
    std::string kBlob;
    if (!RunUam(j, kUam, kSrc, kTemp / (Hex(uiKey) + "_0"), kBlob))
        return;
    j.kDksh.assign(kBlob.begin(), kBlob.end());
    j.bOk = true;
}

bool WritePack(const fs::path& p, const std::map<uint64_t, Job>& kJobs, uint64_t& uiBytes)
{
    std::vector<std::pair<uint64_t, const Job*>> kOk;
    for (const auto& kv : kJobs)
        if (kv.second.bOk)
            kOk.emplace_back(kv.first, &kv.second);
    if (kOk.size() > dk::kPackMaxEntries)
    {
        fprintf(stderr, "dksh_pack: %zu shaders, the pack holds at most %u\n", kOk.size(), dk::kPackMaxEntries);
        return false;
    }
    dk::DkPackHeader h = {};
    memcpy(h.acMagic, dk::kPackMagic, 4);
    h.uiVersion = dk::kPackVersion;
    h.uiCount = (uint32_t)kOk.size();
    std::vector<dk::DkPackEntry> kIndex(kOk.size());
    uint64_t uiOff = sizeof(h) + kIndex.size() * sizeof(dk::DkPackEntry);
    for (size_t i = 0; i < kOk.size(); i++)
    {
        uiOff = (uiOff + 15) & ~15ull;
        kIndex[i].uiKey = kOk[i].first;
        kIndex[i].uiOffset = (uint32_t)uiOff;
        kIndex[i].uiSize = (uint32_t)kOk[i].second->kDksh.size();
        uiOff += kIndex[i].uiSize;
    }
    if (uiOff > 0xFFFFFFFFull)
        return false;
    fs::path kTmp = p;
    kTmp += ".tmp";
    {
        std::ofstream f(kTmp, std::ios::binary);
        f.write((const char*)&h, sizeof(h));
        f.write((const char*)kIndex.data(), kIndex.size() * sizeof(dk::DkPackEntry));
        uint64_t uiPos = sizeof(h) + kIndex.size() * sizeof(dk::DkPackEntry);
        static const char acZero[16] = {};
        for (size_t i = 0; i < kOk.size(); i++)
        {
            f.write(acZero, kIndex[i].uiOffset - uiPos);
            f.write((const char*)kOk[i].second->kDksh.data(), kIndex[i].uiSize);
            uiPos = kIndex[i].uiOffset + kIndex[i].uiSize;
        }
        if (!f)
            return false;
    }
    std::error_code ec;
    fs::rename(kTmp, p, ec);
    if (ec)
        return false;
    uiBytes = uiOff;
    return true;
}

int Usage()
{
    fprintf(stderr,
            "usage: dksh_pack --uam <uam exe> --out <dksh.pack> [--shaders <Data/Shaders dir>]\n"
            "                 [--manifest <pipelines.manifest>]... [--glsl <dir>]... [--check <dir>]... [--jobs N]\n"
            "                 [--keep-temp]\n");
    return 2;
}

}  // namespace

int main(int argc, char** argv)
{
    std::string kUam, kOut;
    std::vector<std::string> kShaders, kManifests, kGlslDirs, kCheckDirs;
    unsigned uiJobs = std::max(1u, std::thread::hardware_concurrency());
    bool bKeepTemp = false;
    for (int i = 1; i < argc; i++)
    {
        std::string a = argv[i];
        bool bHasValue = i + 1 < argc;
        if (a == "--uam" && bHasValue)
            kUam = argv[++i];
        else if (a == "--out" && bHasValue)
            kOut = argv[++i];
        else if (a == "--shaders" && bHasValue)
            kShaders.push_back(argv[++i]);
        else if (a == "--manifest" && bHasValue)
            kManifests.push_back(argv[++i]);
        else if (a == "--glsl" && bHasValue)
            kGlslDirs.push_back(argv[++i]);
        else if (a == "--check" && bHasValue)
            kCheckDirs.push_back(argv[++i]);
        else if (a == "--jobs" && bHasValue)
            uiJobs = std::max(1, atoi(argv[++i]));
        else if (a == "--keep-temp")
            bKeepTemp = true;
        else
            return Usage();
    }
    if (kUam.empty() || kOut.empty())
        return Usage();
    if (!fs::exists(kUam))
    {
        fprintf(stderr, "dksh_pack: no uam at %s\n", kUam.c_str());
        return 1;
    }

    auto t0 = std::chrono::steady_clock::now();
    Collector c;
    uint32_t uiPkg = 0, uiFF = 0, uiGlsl = 0;
    LandFuseForms kLand;
    for (const std::string& d : kShaders)
        uiPkg += AddPackages(c, d, kLand);
    size_t uiBefore = c.kJobs.size();
    uint32_t uiLand = AddLandFuse(c, kLand);
    printf("dksh_pack: LandFuse: %u shaders, %zu new\n", uiLand, c.kJobs.size() - uiBefore);
    for (vk::FsrShader e : {vk::FSR_VS, vk::FSR_EASU, vk::FSR_RCAS})
        c.Add(vk::FsrGlsl(e, true), e != vk::FSR_VS, "fsr" + std::to_string((int)e));
    c.Add(dk::FsrFastGlsl(), true, "fsr_fast");
    c.Add(dk::GammaPixelGlsl(), true, "gamma");
    c.Add(dk::BlitPixelGlsl(), true, "blit");
    for (const std::string& m : kManifests)
        if (!AddManifest(c, m, uiFF))
            fprintf(stderr, "dksh_pack: skipped %s (missing or not a VKPM v%u-%u manifest)\n", m.c_str(),
                    kManifestMinVersion, kManifestMaxVersion);
    for (const std::string& d : kGlslDirs)
        uiGlsl += AddGlslDir(c, d);
    for (const std::string& d : kCheckDirs)
        CheckMisses(c, d);

    std::error_code ec;
    fs::path kTemp = fs::temp_directory_path(ec) /
                     ("dksh_pack_" + Hex((uint64_t)std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(kTemp, ec);
    if (ec)
    {
        fprintf(stderr, "dksh_pack: cannot create %s\n", kTemp.string().c_str());
        return 1;
    }

    std::vector<std::pair<uint64_t, Job*>> kList;
    for (auto& kv : c.kJobs)
        kList.emplace_back(kv.first, &kv.second);
    std::atomic<size_t> aNext{0};
    std::vector<std::thread> kThreads;
    for (unsigned t = 0; t < uiJobs; t++)
        kThreads.emplace_back([&] {
            for (size_t i; (i = aNext++) < kList.size();)
                Compile(*kList[i].second, kList[i].first, kUam, kTemp);
        });
    for (std::thread& t : kThreads)
        t.join();

    uint32_t uiFailed = 0, uiShown = 0;
    for (const auto& kv : c.kJobs)
    {
        if (!kv.second.bOk)
        {
            uiFailed++;
            if (uiShown++ < 20)
                fprintf(stderr, "dksh_pack: uam failed: %s (%s)\n%s\n", kv.second.kName.c_str(), Hex(kv.first).c_str(),
                        kv.second.kLog.substr(0, 2000).c_str());
        }
    }
    uint64_t uiBytes = 0;
    bool bWritten = WritePack(kOut, c.kJobs, uiBytes);
    if (!bKeepTemp)
        fs::remove_all(kTemp, ec);
    double fSec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    printf("dksh_pack: %u package shaders, %u fixed-function, %u GLSL files -> %zu unique, %zu compiled, %u failed, "
           "%u untranslatable; %s %llu bytes (%.1f s, %u jobs)%s\n",
           uiPkg, uiFF, uiGlsl, c.kJobs.size(), c.kJobs.size() - uiFailed, uiFailed, c.uiTranslateFailed, kOut.c_str(),
           (unsigned long long)uiBytes, fSec, uiJobs, bKeepTemp ? (" temp " + kTemp.string()).c_str() : "");
    if (!bWritten)
    {
        fprintf(stderr, "dksh_pack: cannot write %s\n", kOut.c_str());
        return 1;
    }
    return uiFailed ? 1 : 0;
}
