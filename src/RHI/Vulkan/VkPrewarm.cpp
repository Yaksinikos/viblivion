// Vulkan RHI backend: pipeline manifest and start-up prewarm.
//
// Every pipeline a draw creates is recorded with its shaders named by content (package shaders by GLSL hash, fixed
// function by generator key) in VkShaderCache/pipelines.manifest. At start-up a thread loads that manifest and the
// shipped one (<exe dir>/VkShaders/pipelines.manifest, seeded from a suite run) and builds each entry as soon as its
// shaders exist, on worker threads, while the engine initialises and the main menu runs. Finished pipelines are
// merged at Present; a draw never waits for the prewarm (a missing pipeline is linked on the spot as before).
#include "RHI/Vulkan/VkDevice.h"
#include "RHI/Vulkan/VkFixedFunction.h"

#include <algorithm>

namespace rhi
{
namespace vk
{

namespace
{
const char kManifestMagic[4] = {'V', 'K', 'P', 'M'};
const uint32_t kManifestVersion = 2;  // 2: PipelineKey::noClip
const size_t kMaxManifestRecords = 16384;
size_t s_uiManifestLoaded, s_uiManifestSaved;

std::string ExeDirectory()
{
    char ac[MAX_PATH];
    DWORD n = GetModuleFileNameA(0, ac, MAX_PATH);
    std::string s(ac, n < MAX_PATH ? n : 0);
    size_t i = s.find_last_of("\\/");
    return i == std::string::npos ? std::string() : s.substr(0, i + 1);
}
}  // namespace

void VulkanDevice::RegisterModule(ShaderModule& m, bool bAdd)
{
    if (!m.module || !m.hash)
        return;
    std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
    auto it = m_kModuleByHash.find(m.hash);
    if (bAdd && it == m_kModuleByHash.end())
        m_kModuleByHash[m.hash] = &m;
    else if (!bAdd && it != m_kModuleByHash.end() && it->second == &m)
        m_kModuleByHash.erase(it);
}

void VulkanDevice::RecordPipeline(const PipelineKey& k, const ShaderModule* vs, const ShaderModule* ps)
{
    PipelineRecord r;
    memset(&r, 0, sizeof(r));
    r.key = k;
    r.key.vs = r.key.ps = VK_NULL_HANDLE;
    r.vsFF = vs->ff;
    r.psFF = ps->ff;
    if (vs->ff)
        memcpy(r.vsKey, vs->ffKey, sizeof(r.vsKey));
    else
        r.vsHash = vs->hash;
    if (ps->ff)
        memcpy(r.psKey, ps->ffKey, sizeof(r.psKey));
    else
        r.psHash = ps->hash;
    uint64_t h = HashBytes(&r, sizeof(r));
    std::lock_guard<std::mutex> kLock(m_kManifestMutex);
    if (m_kManifest.size() < kMaxManifestRecords && m_kManifestSeen.emplace(h, 0).second)
        m_kManifest.push_back(r);
}

void VulkanDevice::LoadManifest(const std::string& kPath, std::vector<PipelineRecord>& kOut)
{
    FILE* f = fopen(kPath.c_str(), "rb");
    if (!f)
        return;
    char acMagic[4];
    uint32_t auiHeader[3];  // version, record size, count
    if (fread(acMagic, 1, 4, f) == 4 && !memcmp(acMagic, kManifestMagic, 4) && fread(auiHeader, 4, 3, f) == 3 &&
        auiHeader[0] == kManifestVersion && auiHeader[1] == sizeof(PipelineRecord) && auiHeader[2] <= kMaxManifestRecords)
    {
        size_t uiOld = kOut.size();
        kOut.resize(uiOld + auiHeader[2]);
        if (fread(kOut.data() + uiOld, sizeof(PipelineRecord), auiHeader[2], f) != auiHeader[2])
            kOut.resize(uiOld);
    }
    fclose(f);
}

void VulkanDevice::SaveManifest()
{
    // Written from a copy: a draw that records a new pipeline must not wait for the file (or a virus scan of it).
    std::vector<PipelineRecord> kCopy;
    {
        std::lock_guard<std::mutex> kLock(m_kManifestMutex);
        if (m_kManifestPath.empty() || m_kManifest.size() == s_uiManifestSaved)
            return;
        kCopy = m_kManifest;
    }
    std::string kTmp = m_kManifestPath + ".tmp";
    FILE* f = fopen(kTmp.c_str(), "wb");
    if (!f)
        return;
    uint32_t auiHeader[3] = {kManifestVersion, (uint32_t)sizeof(PipelineRecord), (uint32_t)kCopy.size()};
    bool bOk = fwrite(kManifestMagic, 1, 4, f) == 4 && fwrite(auiHeader, 4, 3, f) == 3 &&
               fwrite(kCopy.data(), sizeof(PipelineRecord), kCopy.size(), f) == kCopy.size();
    fclose(f);
    if (bOk)
        MoveFileExA(kTmp.c_str(), m_kManifestPath.c_str(), MOVEFILE_REPLACE_EXISTING);
    s_uiManifestSaved = kCopy.size();
    Log("Vulkan: pipeline manifest saved, %zu entries (%zu new)", kCopy.size(), kCopy.size() - s_uiManifestLoaded);
}

VkShaderModule VulkanDevice::ResolveFF(bool bPixel, const uint8_t* pKey)
{
    size_t uiKey = bPixel ? sizeof(FFPSKey) : sizeof(FFVSKey);
    uint64_t h = HashBytes(pKey, uiKey, bPixel ? 0x5053ull : 0x5653ull);
    {
        std::lock_guard<std::recursive_mutex> kLock(m_kFFMutex);
        auto it = m_kFFShaders.find(h);
        if (it != m_kFFShaders.end())
            return it->second.module;
    }
    // Generated and compiled unlocked: the render thread's fixed-function lookups never wait for it.
    ShaderModule kNew;
    std::string kGlsl;
    if (bPixel)
    {
        FFPSKey k;
        memcpy(&k, pKey, uiKey);
        kGlsl = GenerateFFPixelShader(k, kNew.info);
    }
    else
    {
        FFVSKey k;
        memcpy(&k, pKey, uiKey);
        kGlsl = GenerateFFVertexShader(k, kNew.info);
    }
    char acName[40];
    sprintf(acName, "ff%s_%016llx", bPixel ? "ps" : "vs", (unsigned long long)h);
    if (!CompileModule(kGlsl, bPixel, acName, kNew, false))
        return VK_NULL_HANDLE;
    VkShaderModule hModule = kNew.module;
    {
        std::lock_guard<std::recursive_mutex> kLock(m_kFFMutex);
        auto it = m_kFFShaders.find(h);
        if (it != m_kFFShaders.end())
        {
            if (kNew.moduleNoClip)
            {
                {
                    std::lock_guard<std::mutex> kMapLock(m_kModuleMapMutex);
                    m_kNoClipOf.erase(kNew.module);
                    m_kNoClipSrc.erase(kNew.moduleNoClip);
                    m_kNoClipSerial.erase(kNew.moduleNoClip);
                }
                vkDestroyShaderModule(m_hDevice, kNew.moduleNoClip, 0);
            }
            if (bPixel)
            {
                std::lock_guard<std::mutex> kMapLock(m_kModuleMapMutex);
                m_kPsInMask.erase(kNew.module);
            }
            vkDestroyShaderModule(m_hDevice, kNew.module, 0);
            return it->second.module;
        }
        ShaderModule& m = m_kFFShaders[h];
        m.module = kNew.module;
        m.moduleNoClip = kNew.moduleNoClip;
        m.psInMask = kNew.psInMask;
        m.info = kNew.info;
        m.hash = kNew.hash;
        m.ff = 1;
        memcpy(m.ffKey, pKey, uiKey);
    }
    PrecompileShaderLibrary(hModule, bPixel);
    return hModule;
}

VkPipeline VulkanDevice::CreatePrewarmPipeline(const PipelineKey& k)
{
    if (!m_bGPL)
        return CreateMonolithicPipeline(k);
    // The four parts (the vertex input and fragment output libraries are built here) linked with link-time
    // optimisation: the optimised pipeline directly, no fast-link step.
    PipelineKey kVI, kOut;
    memset(&kVI, 0, sizeof(kVI));
    kVI.attribCount = k.attribCount;
    memcpy(kVI.attribs, k.attribs, sizeof(kVI.attribs));
    kVI.bindingMask = k.bindingMask;
    kVI.topology = k.topology;
    memset(&kOut, 0, sizeof(kOut));
    memcpy(kOut.rtFormats, k.rtFormats, sizeof(kOut.rtFormats));
    kOut.dsFormat = k.dsFormat;
    kOut.blendEnable = k.blendEnable;
    kOut.separateAlpha = k.separateAlpha;
    kOut.srcBlend = k.srcBlend;
    kOut.dstBlend = k.dstBlend;
    kOut.blendOp = k.blendOp;
    kOut.srcBlendAlpha = k.srcBlendAlpha;
    kOut.dstBlendAlpha = k.dstBlendAlpha;
    kOut.blendOpAlpha = k.blendOpAlpha;
    memcpy(kOut.writeMask, k.writeMask, sizeof(kOut.writeMask));
    kOut.samples = k.samples;
    PipelineKey kPre, kFrag;
    memset(&kPre, 0, sizeof(kPre));
    kPre.vs = k.vs;
    kPre.fillMode = k.fillMode;
    memset(&kFrag, 0, sizeof(kFrag));
    kFrag.ps = k.ps;
    kFrag.samples = k.samples ? k.samples : 1;
    kFrag.alphaTest = k.alphaTest;   // the draw path keys the fragment library on it too
    VkPipeline ahLibs[4] = {
        GetLibrary(m_kVertexInputLibs, kVI, VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT),
        GetLibrary(m_kPreRasterLibs, kPre, VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT),
        GetLibrary(m_kFragmentLibs, kFrag, VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT),
        GetLibrary(m_kOutputLibs, kOut, VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT)};
    for (VkPipeline h : ahLibs)
        if (!h)
            return VK_NULL_HANDLE;
    VkPipelineLibraryCreateInfoKHR kLibs = {VK_STRUCTURE_TYPE_PIPELINE_LIBRARY_CREATE_INFO_KHR};
    kLibs.libraryCount = 4;
    kLibs.pLibraries = ahLibs;
    VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    kInfo.pNext = &kLibs;
    kInfo.flags = VK_PIPELINE_CREATE_LINK_TIME_OPTIMIZATION_BIT_EXT;
    kInfo.layout = m_hPipelineLayout;
    VkPipeline h = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &h) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    return h;
}

void VulkanDevice::PrewarmMain()
{
    LARGE_INTEGER kFreq, kStart, kNow;
    QueryPerformanceFrequency(&kFreq);
    QueryPerformanceCounter(&kStart);
    std::vector<PipelineRecord> kLoaded;
    LoadManifest(ExeDirectory() + "VkShaders/pipelines.manifest", kLoaded);
    size_t uiShipped = kLoaded.size();
    LoadManifest(m_kManifestPath, kLoaded);
    std::vector<PipelineRecord> kPending;
    {
        std::lock_guard<std::mutex> kLock(m_kManifestMutex);
        for (const PipelineRecord& r : kLoaded)
            if (m_kManifest.size() < kMaxManifestRecords && m_kManifestSeen.emplace(HashBytes(&r, sizeof(r)), 0).second)
            {
                m_kManifest.push_back(r);
                kPending.push_back(r);
            }
        s_uiManifestLoaded = s_uiManifestSaved = m_kManifest.size();
    }
    // Memory: a pipeline costs driver memory, so the prewarm stays well under the in-memory cap.
    size_t uiCap = m_kLimits.maxPipelines ? m_kLimits.maxPipelines * 3 / 4 : kPending.size();
    size_t uiEntries = kPending.size();
    if (kPending.size() > uiCap)
        kPending.resize(uiCap);
    std::atomic<size_t> aBuilt{0}, aFailed{0};
    unsigned uiThreads = std::max(1u, std::min(4u, std::thread::hardware_concurrency() / 2));
    while (!kPending.empty() && !m_bPrewarmStop)
    {
        std::vector<PipelineKey> kReady;
        std::vector<std::pair<CsRef<Unknown>, CsRef<Unknown>>> kReadyOwners;
        std::vector<PipelineRecord> kStill;
        for (const PipelineRecord& r : kPending)
        {
            VkShaderModule hVS = VK_NULL_HANDLE, hPS = VK_NULL_HANDLE;
            CsRef<Unknown> kVSOwner(nullptr), kPSOwner(nullptr);
            if (r.vsFF)
                hVS = ResolveFF(false, r.vsKey);
            if (r.psFF)
                hPS = ResolveFF(true, r.psKey);
            {
                std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
                auto PinModule = [&](uint64_t uiHash, VkShaderModule& hOut, CsRef<Unknown>& kOwner) {
                    auto it = m_kModuleByHash.find(uiHash);
                    if (it == m_kModuleByHash.end() || !it->second->module)
                        return;
                    if (it->second->owner && it->second->ownerTryAddRef && !it->second->ownerTryAddRef(it->second->owner))
                        return;
                    hOut = it->second->module;
                    kOwner.p = it->second->owner;
                };
                if (!r.vsFF)
                    PinModule(r.vsHash, hVS, kVSOwner);
                if (!r.psFF)
                    PinModule(r.psHash, hPS, kPSOwner);
            }
            if (hVS && hPS)
            {
                PipelineKey k = r.key;
                k.vs = hVS;
                if (k.noClip)
                    k.vs = NoClipOf(hVS);
                if (k.noClip == 2 && k.vs)
                {
                    k.vs = TrimmedOf(k.vs, PsInMaskOf(hPS));
                    if (k.vs == NoClipOf(hVS))
                        k.noClip = 1;
                }
                if (!k.vs)
                    continue;   // the variant failed to build: the draw path makes the plain one
                k.ps = hPS;
                kReady.push_back(k);
                kReadyOwners.emplace_back(std::move(kVSOwner), std::move(kPSOwner));
            }
            else
                kStill.push_back(r);
        }
        std::atomic<size_t> aNext{0};
        std::vector<std::thread> kThreads;
        for (unsigned t = 0; t < uiThreads && !kReady.empty(); t++)
            kThreads.emplace_back([&] {
                SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
                for (size_t i; !m_bPrewarmStop && (i = aNext++) < kReady.size();)
                {
                    VkPipeline h = CreatePrewarmPipeline(kReady[i]);
                    if (!h)
                    {
                        aFailed++;
                        continue;
                    }
                    aBuilt++;
                    {
                        std::lock_guard<std::mutex> kLock(m_kPrewarmMutex);
                        m_kPrewarmed.push_back(std::make_pair(kReady[i], h));
                    }
                    SwitchToThread();   // POSIX SetThreadPriority is a no-op; give the render worker a turn
                }
            });
        for (std::thread& t : kThreads)
            t.join();
        kPending.swap(kStill);
        QueryPerformanceCounter(&kNow);
        // Shaders the engine has not created yet (other render paths, later cells) are given three minutes.
        if (kPending.empty() || (kNow.QuadPart - kStart.QuadPart) / kFreq.QuadPart > 180)
            break;
        if (kReady.empty())
            Sleep(250);
    }
    QueryPerformanceCounter(&kNow);
    Log("Vulkan: prewarm: %zu manifest entries (%zu shipped), %zu pipelines built, %zu failed, %zu unresolved, %.0f ms",
        uiEntries, uiShipped, aBuilt.load(), aFailed.load(), kPending.size(),
        (kNow.QuadPart - kStart.QuadPart) * 1000.0 / kFreq.QuadPart);
    // The game exits without tearing the device down, so new manifest entries and the pipeline cache are saved
    // as they come.
    for (int i = 0; !m_bPrewarmStop; i++)
    {
        Sleep(250);
        if (i % 60 == 59)
        {
            size_t uiCount;
            {
                std::lock_guard<std::mutex> kLock(m_kManifestMutex);
                uiCount = m_kManifest.size();
            }
            if (uiCount != s_uiManifestSaved)
            {
                SaveManifest();
                SavePipelineCache();
            }
        }
    }
}

void VulkanDevice::MergePrewarmed()
{
    std::vector<std::pair<PipelineKey, VkPipeline>> kDone;
    {
        std::lock_guard<std::mutex> kLock(m_kPrewarmMutex);
        if (m_kPrewarmed.empty())
            return;
        kDone.swap(m_kPrewarmed);
    }
    VkDevice hDevice = m_hDevice;
    for (auto& d : kDone)
    {
        auto it = m_kPipelines.find(d.first);
        if (it == m_kPipelines.end())
        {
            if (m_kLimits.maxPipelines && m_kPipelines.size() >= m_kLimits.maxPipelines)
                vkDestroyPipeline(m_hDevice, d.second, 0);
            else
                m_kPipelines[d.first] = d.second;
            continue;
        }
        // A draw got there first with a fast-linked pipeline: the optimised one replaces it.
        VkPipeline hOld = it->second;
        it->second = d.second;
        if (m_hLastKeyPipeline == hOld)
            m_hLastKeyPipeline = d.second;
        if (hOld)
            Defer([=]() { vkDestroyPipeline(hDevice, hOld, 0); });
    }
}

static VulkanDevice* s_pPrewarmDevice;   // the device whose prewarm thread the exit hook stops

void VulkanDevice::StartPrewarm()
{
    const char* pCache = getenv("VK_RHI_SHADER_CACHE");
    m_kManifestPath = std::string(pCache && *pCache ? pCache : "VkShaderCache") + "/pipelines.manifest";
    if (const char* p = getenv("VK_RHI_NO_PREWARM"))
        if (*p == '1')
            return;
    s_pPrewarmDevice = this;   // ShutdownForExit stops it
    m_kPrewarm = std::thread([this] { PrewarmMain(); });
}

void VulkanDevice::ExitPrewarm()
{
    m_bPrewarmStop = true;
    if (m_kPrewarm.joinable())
        m_kPrewarm.join();
    s_pPrewarmDevice = 0;
    SaveManifest();
    SavePipelineCache();
}

void VulkanDevice::StopPrewarm()
{
    if (s_pPrewarmDevice == this)
        s_pPrewarmDevice = 0;
    m_bPrewarmStop = true;
    if (m_kPrewarm.joinable())
        m_kPrewarm.join();
    std::lock_guard<std::mutex> kLock(m_kPrewarmMutex);
    for (auto& d : m_kPrewarmed)
        vkDestroyPipeline(m_hDevice, d.second, 0);
    m_kPrewarmed.clear();
}

}  // namespace vk

void ShutdownForExit()
{
    // The game's last release can land on the render worker, which hands the delete to a thread of its own.
    for (int i = 0; i < 500 && vk::g_aDeviceDeletes.load(); i++)
        Sleep(10);
    if (vk::VulkanDevice* pDevice = vk::g_pVkDevice)
        pDevice->AddRef();   // keep alive across ExitPrewarm and worker drain until delete below
    if (vk::s_pPrewarmDevice)
        vk::s_pPrewarmDevice->ExitPrewarm();
    if (vk::VulkanDevice* pDevice = vk::g_pVkDevice)
        delete pDevice;   // frees the GPU objects of what the engine still holds and detaches them
    if (vk::g_pVkInstance)
        vk::g_pVkInstance->DestroyHandles();
    Log("Vulkan: device and instance destroyed for exit");
}
}  // namespace rhi
