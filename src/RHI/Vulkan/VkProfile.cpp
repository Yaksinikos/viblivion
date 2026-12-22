// Vulkan RHI backend: pass events (debug-utils labels), object names and the frame profiler.
//
// [Display] bVkProfile=1 (or VK_RHI_PROFILE=1) writes VkProfile.csv: one row per presented frame with the GPU time of
// each pass category (from timestamp queries around the engine's pass events) and CPU-side counters. Frames that
// created pipelines or compiled shaders on the render thread are logged to RHI.log when their compile time reaches
// 1 ms; the worker's whole frame time is reported separately, not as compile time.
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#ifdef __SWITCH__
#include "Port/Switch/SwitchPort.h"
#elif !defined(_WIN32)
#include <time.h>
#endif

#include "AsyncFile.h"
// VkProfile.csv goes through AsyncFile: an SD write on the worker delayed presents.

namespace rhi
{
namespace vk
{

uint64_t ThreadCpuNs()
{
#ifdef __SWITCH__
    return port::nx::ThreadCpuNs();
#elif defined(_WIN32)
    FILETIME c, e, k, u;
    if (!GetThreadTimes(GetCurrentThread(), &c, &e, &k, &u))
        return 0;
    return ((((uint64_t)k.dwHighDateTime << 32) | k.dwLowDateTime) +
            (((uint64_t)u.dwHighDateTime << 32) | u.dwLowDateTime)) *
           100;
#else
    timespec t;
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t))
        return 0;
    return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
#endif
}

static const char* const kCategoryNames[VulkanDevice::kProfCategories] = {"water", "offscreen", "scene", "post", "other"};

static int CategoryOf(const char* pName)
{
    for (int i = 0; i < VulkanDevice::kProfCategories - 1; i++)
        if (!strcmp(pName, kCategoryNames[i]))
            return i;
    return VulkanDevice::kProfCategories - 1;
}

void VulkanDevice::NameObject(VkObjectType eType, uint64_t uiHandle, const char* pName)
{
    if (!m_bLabels || !vkSetDebugUtilsObjectNameEXT || !uiHandle)
        return;
    VkDebugUtilsObjectNameInfoEXT k = {VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT};
    k.objectType = eType;
    k.objectHandle = uiHandle;
    k.pObjectName = pName;
    vkSetDebugUtilsObjectNameEXT(m_hDevice, &k);
}

void VulkanDevice::ProfInit()
{
    m_bLabels = m_pInstance->m_bDebugUtils && vkCmdBeginDebugUtilsLabelEXT && vkCmdEndDebugUtilsLabelEXT;
    const char* pEnv = getenv("VK_RHI_PROFILE");
    m_bProfile = IsProfilingConfigured() || (pEnv && *pEnv == '1');
    // VK_RHI_PROFILE=2, for timing runs: no per-call timers and no pass events (which end render pass instances), so
    // GPU timestamps only at the frame's start and submit; gpu_ms is the whole frame, its pass columns and the
    // per-call columns read 0.
    m_bFrameLogOnly = !m_bProfile && pEnv && *pEnv == '2';
    if (!m_bProfile && !m_bFrameLogOnly)
        return;
    uint32_t uiCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(m_hPhysical, &uiCount, 0);
    std::vector<VkQueueFamilyProperties> kFamilies(uiCount);
    vkGetPhysicalDeviceQueueFamilyProperties(m_hPhysical, &uiCount, kFamilies.data());
    Log("Vulkan: GPU timestamps: %u valid bits, period %.3f ns", kFamilies[m_uiQueueFamily].timestampValidBits,
        m_kProps.limits.timestampPeriod);
    // Without timestamps the CSV keeps its CPU columns and the GPU ones read 0.
    m_bProfGpu = kFamilies[m_uiQueueFamily].timestampValidBits != 0;
    if (!m_bProfGpu)
        Log("Vulkan: the queue has no timestamps, GPU columns of VkProfile.csv stay 0");
    m_dTimestampPeriod = m_kProps.limits.timestampPeriod;
#ifdef __SWITCH__
    // NVK on Horizon reports 1 ns, but the GM20B timer ticks at 19.2 MHz scaled to a 31.25 MHz base: 625/384 ns a
    // tick (the "GPU timer" log line below checks it each run).
    if (m_dTimestampPeriod == 1.0)
        m_dTimestampPeriod = 625.0 / 384.0;
#endif
    for (SlotProfile& s : m_akSlotProf)
    {
        if (!m_bProfGpu)
            break;
        VkQueryPoolCreateInfo k = {VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
        k.queryType = VK_QUERY_TYPE_TIMESTAMP;
        k.queryCount = kProfQueries;
        VK_CHECK(vkCreateQueryPool(m_hDevice, &k, 0, &s.pool));
    }
    m_pProfAsync = AsyncOpen("VkProfile.csv", "w");
    if (m_pProfAsync)
        AsyncPrintf(m_pProfAsync,
                    "frame,cpu_ms,gpu_ms,gpu_water,gpu_offscreen,gpu_scene,gpu_post,gpu_other,draws,"
                    "pipeline_binds,pipelines_created,pipeline_ms,shaders_compiled,shader_ms,sampler_pushes,"
                    "ubo_binds,upload_kb,submit_ms,present_ms,fence_ms,readbacks,readback_ms,lock_wait_ms,draw_cpu_ms,"
                    "ns_per_draw,state_calls,state_cpu_ms,ns_per_state,deduped_calls,loader_lock_wait_ms,submits,"
                    "staging_flushes,staging_wait_ms,throttle_ms,ring_kb,ring_overflows,const_ms,flush_wait_ms,"
                    "api_frame,main_ms,main_cpu_ms,main_throttle_ms,queue_depth,worker_cpu_ms,worker_idle_ms,"
                    "acquire_ms,worker_busy_pct,present_at_ms,acquired_at_ms,verts\n");
    Log("Vulkan: frame profiler on (VkProfile.csv), %s, GPU columns %s",
        m_bFrameLogOnly ? "light: no pass events or per-call timers" : "full", m_bProfGpu ? "calibrated ms" : "off");
}

void VulkanDevice::ProfShutdown()
{
    for (SlotProfile& s : m_akSlotProf)
        if (s.pool)
            vkDestroyQueryPool(m_hDevice, s.pool, 0);
    AsyncClose(m_pProfAsync);
    m_pProfAsync = 0;
}

void VulkanDevice::ProfCmdBegin(VkCommandBuffer hCmd)
{
    if (m_bLabels)
        for (const std::string& k : m_kEventStack)
        {
            VkDebugUtilsLabelEXT kLabel = {VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT};
            kLabel.pLabelName = k.c_str();
            vkCmdBeginDebugUtilsLabelEXT(hCmd, &kLabel);
        }
    if (!m_bProfGpu)
        return;
    SlotProfile& s = m_akSlotProf[m_uiFrame];
    vkCmdResetQueryPool(hCmd, s.pool, 0, kProfQueries);
    s.used = 0;
    s.pending = false;
    ProfMark(m_iCategory);
}

void VulkanDevice::ProfMark(int iCategory)
{
    if (!m_bProfGpu || !Frame().mainOpen)
        return;
    SlotProfile& s = m_akSlotProf[m_uiFrame];
    if (s.used >= kProfQueries)
        return;
    vkCmdWriteTimestamp2(Frame().main, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, s.pool, s.used);
    s.detail[s.used] = m_ucDetail;
    s.category[s.used++] = (uint8_t)iCategory;
}

void VulkanDevice::ProfEventState()
{
    // The category is the innermost top-level event ("water", "offscreen", "scene", "post"); a deeper event under it
    // is its detail. Events under no top-level one are "other".
    m_iCategory = kProfCategories - 1;
    m_ucDetail = 0;
    for (size_t i = m_kEventStack.size(); i-- > 0;)
    {
        int iCategory = CategoryOf(m_kEventStack[i].c_str());
        if (iCategory == kProfCategories - 1)
            continue;
        m_iCategory = iCategory;
        if (i + 1 < m_kEventStack.size())
        {
            std::string kKey = m_kEventStack[i] + "/" + m_kEventStack.back();
            auto kIt = m_kDetailIds.find(kKey);
            if (kIt != m_kDetailIds.end())
                m_ucDetail = kIt->second;
            else if (m_kDetailNames.size() < 255)
            {
                m_ucDetail = (uint8_t)m_kDetailNames.size();
                m_kDetailIds[kKey] = m_ucDetail;
                m_kDetailNames.push_back(kKey);
                m_kDetailMs.push_back(0.0);
            }
        }
        return;
    }
}

void VulkanDevice::W_BeginEvent(const char* pName)
{
    if (!m_bLabels && !m_bProfile)
        return;
    EndRendering();  // labels and pass boundaries stay outside render pass instances
    m_kEventStack.push_back(pName);
    ProfEventState();
    if (!Frame().mainOpen)
    {
        MainCmd();  // replays the label stack and writes the first timestamp
        return;
    }
    if (m_bLabels)
    {
        VkDebugUtilsLabelEXT kLabel = {VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT};
        kLabel.pLabelName = pName;
        vkCmdBeginDebugUtilsLabelEXT(Frame().main, &kLabel);
    }
    ProfMark(m_iCategory);
}

void VulkanDevice::W_EndEvent()
{
    if ((!m_bLabels && !m_bProfile) || m_kEventStack.empty())
        return;
    EndRendering();
    m_kEventStack.pop_back();
    ProfEventState();
    if (!Frame().mainOpen)
        return;
    if (m_bLabels)
        vkCmdEndDebugUtilsLabelEXT(Frame().main);
    ProfMark(m_iCategory);
}

void VulkanDevice::ProfBeforeSubmit(bool bEndsFrame)
{
    if (m_bLabels)
        for (size_t i = 0; i < m_kEventStack.size(); i++)
            vkCmdEndDebugUtilsLabelEXT(Frame().main);
    if (!m_bProfGpu)
        return;
    ProfMark(255);
    SlotProfile& s = m_akSlotProf[m_uiFrame];
    s.frame = m_uiPresents;
    s.endsFrame = bEndsFrame;
    s.pending = true;
    s.cpuTicks = Ticks();
}

void VulkanDevice::ProfSlotDone(uint32_t uiSlot)
{
    if (!m_bProfGpu)
        return;
    SlotProfile& s = m_akSlotProf[uiSlot];
    if (!s.pending)
        return;
    s.pending = false;
    if (s.used < 2)
        return;
    uint64_t auiTimes[kProfQueries];
    if (vkGetQueryPoolResults(m_hDevice, s.pool, 0, s.used, sizeof(auiTimes), auiTimes, sizeof(uint64_t),
                              VK_QUERY_RESULT_64_BIT) != VK_SUCCESS)
        return;
    // The timer's real rate: GPU ticks at the frame's start against the CPU clock at its submit, over the whole run.
    // Submit-to-start latency varies by a frame at most, so the error falls with the span (under 0.1% after 30 s).
    if (!m_uiTimerGpu0)
    {
        m_uiTimerGpu0 = auiTimes[0];
        m_iTimerCpu0 = m_iTimerLog = s.cpuTicks;
    }
    else
    {
        LARGE_INTEGER kFreq;
        QueryPerformanceFrequency(&kFreq);
        if (s.cpuTicks - m_iTimerLog > 30 * kFreq.QuadPart && auiTimes[0] > m_uiTimerGpu0)
        {
            m_iTimerLog = s.cpuTicks;
            double fCpuNs = (double)(s.cpuTicks - m_iTimerCpu0) * 1e9 / (double)kFreq.QuadPart;
            double fNsPerTick = fCpuNs / (double)(auiTimes[0] - m_uiTimerGpu0);
            Log("Vulkan: GPU timer %.4f ns per tick over %.0f s (timestampPeriod %.4f)", fNsPerTick, fCpuNs * 1e-9,
                m_dTimestampPeriod);
        }
    }
    FrameRow& r = m_kProfRows[s.frame];
    for (uint32_t i = 0; i + 1 < s.used; i++)
    {
        double ms = (double)(auiTimes[i + 1] - auiTimes[i]) * m_dTimestampPeriod * 1e-6;
        if (s.category[i] < kProfCategories)
            r.gpu[s.category[i]] += ms;
        r.gpuTotal += ms;
        if (s.detail[i] && s.category[i] < kProfCategories)
            m_kDetailMs[s.detail[i]] += ms;
    }
    if (s.endsFrame && ++m_uiDetailFrames >= 120)
    {
        std::vector<std::pair<double, size_t>> kOrder;
        for (size_t i = 1; i < m_kDetailMs.size(); i++)
            if (m_kDetailMs[i] > 0.0)
                kOrder.push_back({m_kDetailMs[i], i});
        std::sort(kOrder.begin(), kOrder.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        if (!kOrder.empty())
        {
            std::string kLine;
            char ac[96];
            for (size_t i = 0; i < kOrder.size() && i < 24; i++)
            {
                snprintf(ac, sizeof(ac), "%s%s %.2f", i ? ", " : "", m_kDetailNames[kOrder[i].second].c_str(),
                         kOrder[i].first / m_uiDetailFrames);
                kLine += ac;
            }
            Log("Vulkan: GPU detail, ms a frame over %u frames: %s", m_uiDetailFrames, kLine.c_str());
        }
        std::fill(m_kDetailMs.begin(), m_kDetailMs.end(), 0.0);
        m_uiDetailFrames = 0;
    }
    if (s.endsFrame && r.haveCpu)
    {
        ProfWriteRow(s.frame, r);
        m_kProfRows.erase(s.frame);
    }
}

void VulkanDevice::ProfFrameEnd(int64_t iCpuFrameTicks)
{
    LARGE_INTEGER kFreq;
    QueryPerformanceFrequency(&kFreq);
    double fMs = 1000.0 / (double)kFreq.QuadPart;
    m_kProf.cpuFrameTicks = iCpuFrameTicks;
    m_kProf.lockWaitTicks = m_kMutex.m_iWaitTicks;
    m_kProf.loaderWaitTicks = m_aLoaderLockWaitTicks.exchange(0);
    m_kProf.stagingWaitTicks = m_aStagingWaitTicks.exchange(0);
    m_kProf.throttleTicks = m_aThrottleTicks.exchange(0);
    m_kProf.stagingFlushes = m_aStagingFlushes.exchange(0);
    m_kProf.shaderTicks += m_aProfShaderTicks.exchange(0);
    m_kProf.shadersCompiled += m_aProfShadersCompiled.exchange(0);
    m_kMutex.m_iWaitTicks = 0;
    // The worker's half of the handshake: time waiting for the stream and CPU time since the last present.
    m_kProf.workerIdleTicks = m_iWorkerIdleTicks;
    m_iWorkerIdleTicks = 0;
    uint64_t uiCpu = ThreadCpuNs();
    m_kProf.workerCpuNs = m_uiWorkerCpuNs && uiCpu > m_uiWorkerCpuNs ? uiCpu - m_uiWorkerCpuNs : 0;
    m_uiWorkerCpuNs = uiCpu;
    if (iCpuFrameTicks)
    {
        g_aStatWorkerWall += iCpuFrameTicks;
        g_aStatWorkerIdle += m_kProf.workerIdleTicks;
        g_aStatWorkerCpuNs += m_kProf.workerCpuNs;
        g_aStatAcquire += m_kProf.acquireTicks;
    }
    double fCompileMs = (m_kProf.pipelineTicks + m_kProf.shaderTicks) * fMs;
    if (fCompileMs >= 1.0)
    {
        static int s_iLogged;
        if (s_iLogged++ < 200)
            Log("Vulkan: render-thread compile in frame %llu: %u pipelines (%.2f ms), %u shaders (%.2f ms), "
                "worker frame %.2f ms",
                (unsigned long long)m_uiPresents, m_kProf.pipelinesCreated, m_kProf.pipelineTicks * fMs,
                m_kProf.shadersCompiled, m_kProf.shaderTicks * fMs, iCpuFrameTicks * fMs);
    }
    if (m_bProfile || m_bFrameLogOnly)
    {
        FrameRow& r = m_kProfRows[m_uiPresents];
        r.cpu = m_kProf;
        r.haveCpu = true;
        if (!m_bProfGpu)
        {
            ProfWriteRow(m_uiPresents, r);
            m_kProfRows.erase(m_uiPresents);
        }
        // Rows whose GPU half never arrives (a dropped submit) would pile up: keep the map small.
        if (m_kProfRows.size() > 64)
            m_kProfRows.erase(m_kProfRows.begin());
    }
    m_kProf = ProfCounters();
}

void VulkanDevice::ProfWriteRow(uint64_t uiFrame, FrameRow& r)
{
    if (m_bProfGpu)
    {
        g_aStatGpuUs += (int64_t)(r.gpuTotal * 1000.0);
        g_aStatGpuFrames++;
    }
    if (!m_pProfAsync)
        return;
    LARGE_INTEGER kFreq;
    QueryPerformanceFrequency(&kFreq);
    double fMs = 1000.0 / (double)kFreq.QuadPart;
    const ProfCounters& c = r.cpu;
    AsyncPrintf(
        m_pProfAsync,
        "%llu,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%u,%u,%u,%.3f,%u,%.3f,%u,%u,%llu,%.3f,%.3f,%.3f,%u,%.3f,%.3f,%.3f,%."
        "0f,%u,%.3f,%.0f,%u,%.3f,%u,%u,%.3f,%.3f,%llu,%u,%.3f,%.3f,%llu,%.3f,%.3f,%.3f,%u,%.3f,%.3f,%.3f,%.0f"
        ",%.3f,%.3f,%llu"
        "\n",
        (unsigned long long)uiFrame, c.cpuFrameTicks * fMs, r.gpuTotal, r.gpu[0], r.gpu[1], r.gpu[2], r.gpu[3],
        r.gpu[4], c.draws, c.pipelineBinds, c.pipelinesCreated, c.pipelineTicks * fMs, c.shadersCompiled,
        c.shaderTicks * fMs, c.samplerPushes, c.uboBinds, (unsigned long long)(c.uploadBytes >> 10),
        c.submitTicks * fMs, c.presentTicks * fMs, c.fenceTicks * fMs, c.readbacks, c.readbackTicks * fMs,
        c.lockWaitTicks * fMs, c.drawTicks * fMs, c.draws ? c.drawTicks * fMs * 1e6 / c.draws : 0.0, c.stateCalls,
        c.stateTicks * fMs, c.stateCalls ? c.stateTicks * fMs * 1e6 / c.stateCalls : 0.0, c.dedupedCalls,
        c.loaderWaitTicks * fMs, c.submits, c.stagingFlushes, c.stagingWaitTicks * fMs, c.throttleTicks * fMs,
        (unsigned long long)(c.ringBytes >> 10), c.ringOverflows, c.constTicks * fMs, c.flushWaitTicks * fMs,
        (unsigned long long)c.apiFrame, c.mainFrameTicks * fMs, c.mainCpuNs * 1e-6, c.mainThrottleTicks * fMs,
        c.queueDepth, c.workerCpuNs * 1e-6, c.workerIdleTicks * fMs, c.acquireTicks * fMs,
        c.cpuFrameTicks ? 100.0 * (double)c.workerCpuNs * 1e-6 / (c.cpuFrameTicks * fMs) : 0.0, c.presentAt * fMs,
        c.acquiredAt * fMs,  // QPC clock, as FPSPhases.csv's t_ms and the harness marks
        (unsigned long long)c.verts);
}

}  // namespace vk
}  // namespace rhi
