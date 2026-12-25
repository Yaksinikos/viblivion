// deko3d backend: VIBLIVION_DK_GPUTIME (README), bottom-of-pipe timestamps.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkDevice.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <chrono>
#include <map>
#include <mutex>
#include <utility>
#include <vector>

namespace rhi
{
namespace dk
{

namespace
{

const uint32_t kFrames = 8;      // more than iRHIQueueDepth's 7
const uint32_t kMarks = 2048;
const uint32_t kMaxPairs = 4096;
const double kTicksPerNs = 0.6144; // Switch GPU timer: 614.4 MHz
const double kSlowUs = 300.0;
const uint32_t kSlowKept = 4096;
const uint32_t kSlowListed = 64;
const char* const kEventNames[6] = {"barrier", "target bind", "clear", "copy", "list start (after a kickoff)",
                                    "nothing"};
const uint32_t kPasses = 256;
const uint32_t kWindow = 2048;
const uint32_t kReportSize = 16; // 64-bit value, then the 64-bit timestamp

struct Mark
{
    uint64_t draws;
    uint16_t pass;
    uint16_t draw;
    uint8_t kind;
};

struct DrawInfo
{
    uint64_t vs, ps;  // bytecode hashes as in the trace; 0 fixed function
    uint32_t prims;
    uint8_t flags;    // 1 blend, 2 alpha test, 4 depth test, 8 depth write
    uint8_t zfunc;
    struct
    {
        uint32_t fmt;
        uint16_t w, h;
    } tex[4];
    uint16_t index;
    uint8_t events;
    uint8_t kicks, uploads;
};

struct SlowDraw
{
    uint32_t frame;
    uint16_t index, frameDraws, pass;
    uint8_t events, kicks, uploads;
    float us, sinceListUs;
    uint64_t vs, ps;
};

struct PairStat
{
    uint64_t ticks = 0, maxTicks = 0, prims = 0;
    uint32_t draws = 0;
    DrawInfo worst = {};
};

int64_t GpuNowNs()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

// Overlay: every frame in the sum, the newest 256 for the p95.
std::mutex g_kStatMutex;
float g_afStatMs[256];
uint32_t g_uiStatCount = 0;
double g_fStatSumMs = 0;

const char* FmtName(uint32_t f)
{
    switch (f)
    {
        case 0: return "none";
        case 20: return "R8G8B8";
        case 21: return "A8R8G8B8";
        case 22: return "X8R8G8B8";
        case 23: return "R5G6B5";
        case 31: return "A2B10G10R10";
        case 32: return "A8B8G8R8";
        case 34: return "G16R16";
        case 36: return "A16B16G16R16";
        case 71: return "D32";
        case 75: return "D24S8";
        case 77: return "D24X8";
        case 80: return "D16";
        case 111: return "R16F";
        case 112: return "G16R16F";
        case 113: return "A16B16G16R16F";
        case 114: return "R32F";
        case 115: return "G32R32F";
        case 116: return "A32B32G32R32F";
        default: return nullptr;
    }
}

}  // namespace

struct DDevice::GpuTime
{
    DkMemBlock hBlock = nullptr;
    const volatile uint8_t* cpu = nullptr;
    DkGpuAddr gpu = DK_GPU_ADDR_INVALID;
    struct Frame
    {
        uint64_t serial = 0;
        int64_t cpuNs = 0;
        uint32_t marks = 0, infos = 0;
        bool pending = false, overflow = false, capture = false;
        Mark mark[kMarks];
        std::vector<DrawInfo> info;
    };
    Frame frames[kFrames];
    uint32_t cur = 0;
    uint16_t pass = 0;
    struct Pass
    {
        uint32_t imageId, sub, width, height, fmt, depthFmt;
        const char* name;  // static string; null for a render target pass
        uint64_t ticks, draws, binds;
    };
    Pass passes[kPasses];
    uint32_t passCount = 1;  // 0: before the first bind
    // Checks the timer rate once against the CPU clock.
    uint64_t calTicks = 0;
    int64_t calNs = 0;
    bool calLogged = false;
    double ticksPerNs = kTicksPerNs;
    bool drawMode = false;
    int64_t firstNs = 0, captureStartNs = 0;
    uint32_t captureFrames = 0, captureStarted = 0, captureDone = 0, capCounted = 0;
    std::map<std::pair<uint64_t, uint64_t>, PairStat> pairs;
    uint64_t capBusy = 0, capDraws = 0, capDrawTicks = 0, capPrims = 0;
    uint64_t stateTicks[4] = {}, stateDraws[4] = {};  // by blend and alpha test
    uint64_t slowDraws = 0, slowFrames = 0, slowMaxFrame = 0, lastSlowTs = 0;
    uint64_t evSlow[6] = {}, evAll[6] = {};  // by GPU_EV_* bit; [5] none
    uint64_t kickSlow[4] = {}, kickAll[4] = {};  // earlier kickoffs: 0, 1, 2, 3+
    uint64_t upSlow = 0, upAll = 0;
    uint64_t posSlow[10] = {};  // tenth of the frame's draws
    std::vector<uint16_t> slowIndex;
    std::vector<uint32_t> slowGapUs;  // one slow draw's end to the next's
    std::vector<SlowDraw> slowList;
    uint64_t counted = 0, dropped = 0, busyTicks = 0, spanTicks = 0, presentTicks = 0;
    uint32_t window[kWindow];
    uint32_t windowCount = 0;
    uint64_t windowSpan = 0, windowPresent = 0, windowFrames = 0;
};

void DDevice::GpuTimeInit()
{
    const char* p = getenv("VIBLIVION_DK_GPUTIME");
    if (!p || !atoi(p))
        return;
    float fStart = 0.0f;
    unsigned uiFrames = 0;
    bool bDraws = atoi(p) == 2;
    if (bDraws)
        sscanf(p, "2:%f:%u", &fStart, &uiFrames);
    const uint32_t uiBytes = kFrames * kMarks * kReportSize;
    DkMemBlockMaker kMaker;
    dkMemBlockMakerDefaults(&kMaker, m_hDevice, (uiBytes + DK_MEMBLOCK_ALIGNMENT - 1) & ~(DK_MEMBLOCK_ALIGNMENT - 1));
    kMaker.flags = DkMemBlockFlags_CpuUncached | DkMemBlockFlags_GpuCached;
    DkMemBlock hBlock = dkMemBlockCreate(&kMaker);
    if (!hBlock)
    {
        Log("deko3d: GPU time: no memory for timestamps");
        return;
    }
    GpuTime* g = new GpuTime;
    g->hBlock = hBlock;
    g->cpu = (const volatile uint8_t*)dkMemBlockGetCpuAddr(hBlock);
    g->gpu = dkMemBlockGetGpuAddr(hBlock);
    memset(&g->passes[0], 0, sizeof(g->passes[0]));
    g->passes[0].name = "(before the first bind)";
    if (bDraws)
    {
        g->drawMode = true;
        g->captureStartNs = (int64_t)(fStart * 1e9f);
        g->captureFrames = uiFrames ? uiFrames : 30;
        for (GpuTime::Frame& f : g->frames)
            f.info.resize(kMarks);
    }
    m_pGpuTime = g;
    Log("deko3d: GPU time on: timestamps at list starts and ends and render target changes, %u frames of %u marks",
        kFrames, kMarks);
    if (bDraws)
        Log("deko3d: GPU time: every draw of %u frames from %.1f s after the first present", g->captureFrames, fStart);
    GpuMark(GPU_LIST_START);  // the list BeginMain opened
}

void DDevice::GpuTimeShutdown()
{
    GpuTime* g = m_pGpuTime;
    if (!g)
        return;
    GpuTimeCollect(true);
    if (g->drawMode && g->captureDone && g->captureDone < g->captureFrames)
        GpuDrawReport();  // the run ended inside the capture
    std::string kOut;
    GpuTimeReport(kOut);
    Log("%s", kOut.c_str());
    m_pGpuTime = nullptr;
    dkMemBlockDestroy(g->hBlock);
    delete g;
}

void DDevice::GpuMark(GpuMarkKind eKind, const char* pName)
{
    GpuTime& g = *m_pGpuTime;
    GpuTime::Frame& f = g.frames[g.cur];
    if (eKind == GPU_PASS)
    {
        m_uiGpuEvents |= GPU_EV_BIND;
        GpuTime::Pass k = {};
        k.name = pName;
        if (!pName)
        {
            DSurface* pRT = m_apRT[0];
            if (pRT && pRT->m_pStorage->hasImage)
            {
                const TexStorage& t = *pRT->m_pStorage;
                k.imageId = t.imageId;
                k.sub = pRT->m_uiSub;
                k.width = t.LevelWidth(pRT->m_uiSub % t.levels);
                k.height = t.LevelHeight(pRT->m_uiSub % t.levels);
                k.fmt = (uint32_t)t.d3dFormat;
                if (pRT == m_pBackBuffer)
                    k.name = "back buffer";
            }
            if (m_pDS && m_pDS->m_pStorage->hasImage)
            {
                k.depthFmt = (uint32_t)m_pDS->m_pStorage->d3dFormat;
                if (!k.width)
                {
                    k.width = m_pDS->m_pStorage->width;
                    k.height = m_pDS->m_pStorage->height;
                }
            }
        }
        uint32_t i = 1;
        for (; i < g.passCount; i++)
        {
            const GpuTime::Pass& e = g.passes[i];
            if (e.name == k.name && e.imageId == k.imageId && e.sub == k.sub && e.width == k.width &&
                e.height == k.height && e.fmt == k.fmt && e.depthFmt == k.depthFmt)
                break;
        }
        if (i == g.passCount)
        {
            if (g.passCount < kPasses)
                g.passes[g.passCount++] = k;
            else
                i = kPasses - 1;
        }
        g.pass = (uint16_t)i;
    }
    if (f.marks >= kMarks)
    {
        f.overflow = true;
        return;
    }
    Mark& m = f.mark[f.marks];
    m.draws = m_uiDraws;
    m.pass = g.pass;
    m.draw = 0xFFFF;
    m.kind = (uint8_t)eKind;
    dkCmdBufReportCounter(m_kMain.cmd, DkCounter_Timestamp, g.gpu + ((uint64_t)g.cur * kMarks + f.marks) * kReportSize);
    f.marks++;
}

// The new list's start mark sits in the old frame, unread.
void DDevice::GpuTimeFrameEnd(uint64_t uiFrameSerial)
{
    GpuTime& g = *m_pGpuTime;
    GpuTime::Frame& f = g.frames[g.cur];
    f.serial = uiFrameSerial;
    f.cpuNs = GpuNowNs();
    f.pending = true;
    if (!g.firstNs)
        g.firstNs = f.cpuNs;
    GpuTimeCollect(false);
    g.cur = (g.cur + 1) % kFrames;
    GpuTime::Frame& n = g.frames[g.cur];
    if (n.pending)
    {
        m_kTimeline.Wait(n.serial);  // only if over kFrames frames are queued
        GpuTimeCollect(false);
    }
    n.marks = n.infos = 0;
    n.overflow = false;
    n.capture = g.drawMode && g.captureStarted < g.captureFrames && GpuNowNs() - g.firstNs >= g.captureStartNs;
    g.captureStarted += n.capture;
    m_bGpuDrawMarks = n.capture;
    GpuMark(GPU_LIST_START);
}

static uint32_t PrimCount(D3DPRIMITIVETYPE e, uint32_t n)
{
    switch (e)
    {
        case D3DPT_POINTLIST: return n;
        case D3DPT_LINELIST: return n / 2;
        case D3DPT_LINESTRIP: return n ? n - 1 : 0;
        case D3DPT_TRIANGLELIST: return n / 3;
        default: return n > 2 ? n - 2 : 0;
    }
}

static uint64_t ProgramHash(ShaderProgram* p)
{
    if (!p)
        return 0;
    if (!p->traceHash)
        p->traceHash = HashBytes(p->code.data(), p->code.size() * 4);
    return p->traceHash;
}

void DDevice::GpuMarkDraw(D3DPRIMITIVETYPE eType, uint32_t uiCount)
{
    GpuTime& g = *m_pGpuTime;
    GpuTime::Frame& f = g.frames[g.cur];
    if (f.marks >= kMarks || f.infos >= kMarks)
    {
        f.overflow = true;
        return;
    }
    DrawInfo& d = f.info[f.infos];
    d.vs = ProgramHash(m_pVS ? &m_pVS->m_kProg : nullptr);
    d.ps = ProgramHash(m_pPS ? &m_pPS->m_kProg : nullptr);
    d.prims = PrimCount(eType, uiCount);
    const DWORD* rs = m_adwRS;
    bool bZ = rs[D3DRS_ZENABLE] != D3DZB_FALSE && m_pDS;
    d.flags = (rs[D3DRS_ALPHABLENDENABLE] ? 1 : 0) | (rs[D3DRS_ALPHATESTENABLE] ? 2 : 0) | (bZ ? 4 : 0) |
              (bZ && rs[D3DRS_ZWRITEENABLE] ? 8 : 0);
    d.zfunc = (uint8_t)rs[D3DRS_ZFUNC];
    for (uint32_t i = 0; i < 4; i++)
    {
        TexStorage* t = StorageOf(m_apTextures[i]);
        d.tex[i].fmt = t ? (uint32_t)t->d3dFormat : 0;
        d.tex[i].w = t ? (uint16_t)t->width : 0;
        d.tex[i].h = t ? (uint16_t)t->height : 0;
    }
    d.index = (uint16_t)std::min<uint32_t>(m_uiFrameDraws, 0xFFFF);
    d.events = m_uiGpuEvents;
    d.kicks = (uint8_t)std::min<uint32_t>(KickTotal() - m_uiFrameKicks0, 255);
    d.uploads = (uint8_t)std::min<uint32_t>(UploadTotal() - m_uiFrameUploads0, 255);
    GpuMark(GPU_DRAW);
    if (f.overflow)
        return;
    f.mark[f.marks - 1].draw = (uint16_t)f.infos++;
}

void DDevice::GpuTimeCollect(bool bWait)
{
    GpuTime& g = *m_pGpuTime;
    // Oldest first: the frames complete in order.
    for (uint32_t k = 1; k <= kFrames; k++)
    {
        uint32_t uiSlot = (g.cur + k) % kFrames;
        GpuTime::Frame& f = g.frames[uiSlot];
        if (!f.pending)
            continue;
        if (bWait)
            m_kTimeline.Wait(f.serial);
        else if (!m_kTimeline.IsDone(f.serial))
            break;
        f.pending = false;
        if (f.overflow || f.marks < 2)
        {
            g.dropped++;
            g.lastSlowTs = 0;  // no gap across a frame without timestamps
            if (f.capture && ++g.captureDone == g.captureFrames)
                GpuDrawReport();
            continue;
        }
        const volatile uint8_t* pBase = g.cpu + (size_t)uiSlot * kMarks * kReportSize + 8;
        uint64_t uiBusy = 0, uiPresent = 0, uiPrev = *(const volatile uint64_t*)pBase, uiLastEnd = uiPrev;
        uint64_t uiListStart = uiPrev;
        uint32_t uiSlowInFrame = 0;
        const uint64_t uiSlowTicks = (uint64_t)(kSlowUs * 1e3 * g.ticksPerNs);
        const uint64_t uiFirst = uiPrev;
        for (uint32_t i = 1; i < f.marks; i++)
        {
            uint64_t uiTs = *(const volatile uint64_t*)(pBase + (size_t)i * kReportSize);
            const Mark& a = f.mark[i - 1];
            const Mark& b = f.mark[i];
            if (a.kind != GPU_LIST_END)
            {
                uint64_t d = uiTs > uiPrev ? uiTs - uiPrev : 0;
                if (b.kind == GPU_DRAW && f.capture)
                {
                    const DrawInfo& di = f.info[b.draw];
                    auto it = g.pairs.find({di.vs, di.ps});
                    if (it == g.pairs.end())
                        it = g.pairs.size() < kMaxPairs
                                 ? g.pairs.emplace(std::make_pair(di.vs, di.ps), PairStat()).first
                                 : g.pairs.emplace(std::make_pair(~0ull, ~0ull), PairStat()).first;
                    PairStat& ps = it->second;
                    ps.ticks += d;
                    ps.draws++;
                    ps.prims += di.prims;
                    if (d >= ps.maxTicks)
                    {
                        ps.maxTicks = d;
                        ps.worst = di;
                    }
                    g.capDraws++;
                    g.capDrawTicks += d;
                    g.capPrims += di.prims;
                    g.stateTicks[di.flags & 3] += d;
                    g.stateDraws[di.flags & 3]++;
                    const bool bSlow = d >= uiSlowTicks;
                    for (int e = 0; e < 5; e++)
                        if ((di.events >> e) & 1)
                        {
                            g.evAll[e]++;
                            g.evSlow[e] += bSlow;
                        }
                    g.evAll[5] += !di.events;
                    g.kickAll[std::min<uint32_t>(di.kicks, 3)]++;
                    g.upAll += di.uploads;
                    if (bSlow)
                    {
                        uiSlowInFrame++;
                        g.slowDraws++;
                        g.evSlow[5] += !di.events;
                        g.kickSlow[std::min<uint32_t>(di.kicks, 3)]++;
                        g.upSlow += di.uploads;
                        g.posSlow[std::min<uint32_t>(di.index * 10 / std::max<uint32_t>(f.infos, 1), 9)]++;
                        if (g.slowIndex.size() < kSlowKept)
                            g.slowIndex.push_back(di.index);
                        if (g.lastSlowTs && g.slowGapUs.size() < kSlowKept)
                            g.slowGapUs.push_back((uint32_t)((uiTs - g.lastSlowTs) / g.ticksPerNs / 1e3));
                        g.lastSlowTs = uiTs;
                        if (g.slowList.size() < kSlowListed)
                            g.slowList.push_back({g.captureDone, di.index,
                                                  (uint16_t)std::min<uint32_t>(f.infos, 0xFFFF), a.pass, di.events,
                                                  di.kicks, di.uploads, (float)(d / g.ticksPerNs / 1e3),
                                                  (float)((uiPrev - uiListStart) / g.ticksPerNs / 1e3), di.vs, di.ps});
                    }
                }
                GpuTime::Pass& p = g.passes[a.pass];
                p.ticks += d;
                p.draws += b.draws - a.draws;
                uiBusy += d;
                if (p.name && !strncmp(p.name, "present", 7))
                    uiPresent += d;
            }
            if (b.kind == GPU_PASS)
                g.passes[b.pass].binds++;
            if (b.kind == GPU_LIST_END)
                uiLastEnd = uiTs;
            if (b.kind == GPU_LIST_START)
                uiListStart = uiTs;
            uiPrev = uiTs;
        }
        g.counted++;
        g.busyTicks += uiBusy;
        g.presentTicks += uiPresent;
        uint64_t uiSpan = uiLastEnd > uiFirst ? uiLastEnd - uiFirst : 0;
        g.spanTicks += uiSpan;
        if (g.windowCount < kWindow)
            g.window[g.windowCount++] = (uint32_t)std::min<uint64_t>(uiBusy, 0xFFFFFFFFu);
        g.windowSpan += uiSpan;
        g.windowPresent += uiPresent;
        g.windowFrames++;
        if (!g.calLogged)
        {
            if (g.counted == 60)
            {
                g.calTicks = uiLastEnd;
                g.calNs = f.cpuNs;
            }
            else if (g.counted > 60 && f.cpuNs - g.calNs >= 3000000000ll && uiLastEnd > g.calTicks)
            {
                // Frame ends trail Present by a frame or two: a few percent off.
                double r = (double)(uiLastEnd - g.calTicks) / (double)(f.cpuNs - g.calNs);
                Log("deko3d: GPU time: timer %.1f MHz measured, %.1f used", r * 1000.0, g.ticksPerNs * 1000.0);
                g.calLogged = true;
            }
        }
        if (f.capture)
        {
            g.capBusy += uiBusy;
            g.capCounted++;
            g.slowFrames += uiSlowInFrame != 0;
            g.slowMaxFrame = std::max<uint64_t>(g.slowMaxFrame, uiSlowInFrame);
            if (++g.captureDone == g.captureFrames)
                GpuDrawReport();
        }
        {
            float fMs = (float)(uiBusy / g.ticksPerNs / 1e6);
            std::lock_guard<std::mutex> kLock(g_kStatMutex);
            g_afStatMs[g_uiStatCount++ % (sizeof(g_afStatMs) / sizeof(g_afStatMs[0]))] = fMs;
            g_fStatSumMs += fMs;
        }
    }
}

// One string: each Log opens RHI.log.
void DDevice::GpuTimeReport(std::string& kOut)
{
    GpuTime& g = *m_pGpuTime;
    char ac[256];
    const double fMs = 1.0 / (g.ticksPerNs * 1e6);
    if (g.windowCount)
    {
        std::sort(g.window, g.window + g.windowCount);
        double fSum = 0;
        for (uint32_t i = 0; i < g.windowCount; i++)
            fSum += g.window[i];
        snprintf(ac, sizeof(ac),
                 "deko3d: GPU time, last %llu frames: busy avg %.2f p95 %.2f max %.2f ms, span %.2f ms, present "
                 "path %.2f ms\n",
                 (unsigned long long)g.windowFrames, fSum / g.windowCount * fMs,
                 g.window[std::min(g.windowCount - 1, g.windowCount * 95 / 100)] * fMs,
                 g.window[g.windowCount - 1] * fMs, (double)g.windowSpan / g.windowFrames * fMs,
                 (double)g.windowPresent / g.windowFrames * fMs);
        kOut += ac;
    }
    g.windowCount = 0;
    g.windowSpan = g.windowPresent = g.windowFrames = 0;
    if (!g.counted)
        return;
    const double fN = (double)g.counted;
    snprintf(ac, sizeof(ac),
             "deko3d: GPU time, run: %llu frames (%llu not counted), busy %.2f ms, span %.2f ms, present path %.2f ms; "
             "top passes per frame:",
             (unsigned long long)g.counted, (unsigned long long)g.dropped, g.busyTicks / fN * fMs,
             g.spanTicks / fN * fMs, g.presentTicks / fN * fMs);
    kOut += ac;
    uint32_t auiOrder[kPasses];
    for (uint32_t i = 0; i < g.passCount; i++)
        auiOrder[i] = i;
    std::sort(auiOrder, auiOrder + g.passCount,
              [&g](uint32_t a, uint32_t b) { return g.passes[a].ticks > g.passes[b].ticks; });
    for (uint32_t i = 0; i < std::min(g.passCount, 10u); i++)
    {
        const GpuTime::Pass& p = g.passes[auiOrder[i]];
        if (!p.ticks)
            break;
        char acRT[96];
        const char* pFmt = FmtName(p.fmt);
        const char* pDepth = FmtName(p.depthFmt);
        char acFmt[16], acDepth[16];
        if (!pFmt)
            snprintf(acFmt, sizeof(acFmt), "fmt %u", p.fmt);
        if (!pDepth)
            snprintf(acDepth, sizeof(acDepth), "fmt %u", p.depthFmt);
        if (p.name && !p.width)
            snprintf(acRT, sizeof(acRT), "%s", p.name);
        else
            snprintf(acRT, sizeof(acRT), "%s%s%s %ux%u, depth %s", p.name ? p.name : "", p.name ? " " : "",
                     p.imageId ? (pFmt ? pFmt : acFmt) : "no color", p.width, p.height, pDepth ? pDepth : acDepth);
        char acId[24] = "";
        if (p.imageId)
            snprintf(acId, sizeof(acId), " #%u", p.imageId);
        if (p.sub)
            snprintf(acId + strlen(acId), sizeof(acId) - strlen(acId), " sub %u", p.sub);
        snprintf(ac, sizeof(ac), "\n  %2u. %6.3f ms %4.1f%%  %6.1f draws  %4.1f binds  %s%s", i + 1, p.ticks / fN * fMs,
                 g.busyTicks ? 100.0 * p.ticks / g.busyTicks : 0.0, p.draws / fN, p.binds / fN, acRT, acId);
        kOut += ac;
    }
}

static void TexDesc(char* p, size_t n, uint32_t uiFmt, uint32_t w, uint32_t h)
{
    if (!uiFmt)
    {
        snprintf(p, n, "-");
        return;
    }
    const char* pFmt = FmtName(uiFmt);
    char acFmt[16];
    if (!pFmt)
    {
        if (uiFmt > 0xFFFF)
            snprintf(acFmt, sizeof(acFmt), "%c%c%c%c", (char)(uiFmt & 0xFF), (char)((uiFmt >> 8) & 0xFF),
                     (char)((uiFmt >> 16) & 0xFF), (char)(uiFmt >> 24));
        else
            snprintf(acFmt, sizeof(acFmt), "fmt %u", uiFmt);
        pFmt = acFmt;
    }
    snprintf(p, n, "%s %ux%u", pFmt, w, h);
}

// 10 lines a Log call: its line limit is 2 KB.
void DDevice::GpuDrawReport()
{
    GpuTime& g = *m_pGpuTime;
    const double fN = g.capCounted ? (double)g.capCounted : 1.0;
    const double fMs = 1.0 / (g.ticksPerNs * 1e6), fUs = 1.0 / (g.ticksPerNs * 1e3);
    std::vector<std::pair<std::pair<uint64_t, uint64_t>, const PairStat*>> kRows;
    kRows.reserve(g.pairs.size());
    for (const auto& kv : g.pairs)
        kRows.push_back({kv.first, &kv.second});
    std::sort(kRows.begin(), kRows.end(),
              [](const auto& a, const auto& b) { return a.second->ticks > b.second->ticks; });
    double afShare[4] = {};
    const uint32_t auiTop[4] = {1, 5, 10, 30};
    uint64_t uiCum = 0;
    for (size_t i = 0; i < kRows.size(); i++)
    {
        uiCum += kRows[i].second->ticks;
        for (int k = 0; k < 4; k++)
            if (i + 1 == auiTop[k] || (i + 1 == kRows.size() && i + 1 < auiTop[k]))
                afShare[k] = g.capDrawTicks ? 100.0 * uiCum / g.capDrawTicks : 0.0;
    }
    std::string kHead;
    char ac[512];
    snprintf(ac, sizeof(ac),
             "deko3d: GPU time per draw (relative: a timestamp after every draw slows the GPU), %u frames (%u more "
             "dropped: over %u marks): busy %.2f ms, draws %.2f ms in %.0f draws, %.0f prims per frame; %zu shader "
             "pairs, top "
             "1/5/10/30 %.0f/%.0f/%.0f/%.0f%%",
             g.capCounted, g.captureDone - g.capCounted, kMarks, g.capBusy / fN * fMs, g.capDrawTicks / fN * fMs,
             g.capDraws / fN, g.capPrims / fN, kRows.size(), afShare[0], afShare[1], afShare[2], afShare[3]);
    kHead += ac;
    static const char* const kState[4] = {"opaque", "alpha test", "blend", "blend + alpha test"};
    kHead += "\ndeko3d: per frame by state:";
    for (int k = 0; k < 4; k++)
    {
        snprintf(ac, sizeof(ac), " %s %.2f ms in %.0f draws%s", kState[k], g.stateTicks[k] / fN * fMs,
                 g.stateDraws[k] / fN, k < 3 ? "," : "");
        kHead += ac;
    }
    Log("%s", kHead.c_str());
    FILE* pFile = fopen("sdmc:/switch/oblivion/DkGpuDraws.txt", "w");
    if (pFile)
        fprintf(pFile,
                "%s\n\nrank ms/frame %% draws/frame prims/frame avg_us max_us vs ps state zfunc t0 t1 t2 t3 "
                "(state and textures of the slowest draw)\n",
                kHead.c_str());
    std::string kChunk;
    for (size_t i = 0; i < kRows.size(); i++)
    {
        const PairStat& p = *kRows[i].second;
        char acT[4][32];
        for (int t = 0; t < 4; t++)
            TexDesc(acT[t], sizeof(acT[t]), p.worst.tex[t].fmt, p.worst.tex[t].w, p.worst.tex[t].h);
        const char* pState = kState[p.worst.flags & 3];
        snprintf(ac, sizeof(ac),
                 "%3zu. %6.3f ms %4.1f%%  %5.1f draws %7.0f prims  avg %6.1f max %7.1f us  vs %016llx ps %016llx  %s, "
                 "z %s%s func %u  t0 %s  t1 %s  t2 %s  t3 %s",
                 i + 1, p.ticks / fN * fMs, g.capDrawTicks ? 100.0 * p.ticks / g.capDrawTicks : 0.0, p.draws / fN,
                 p.prims / fN, p.draws ? p.ticks * fUs / p.draws : 0.0, p.maxTicks * fUs,
                 (unsigned long long)kRows[i].first.first, (unsigned long long)kRows[i].first.second, pState,
                 (p.worst.flags & 4) ? "test" : "off", (p.worst.flags & 8) ? "+write" : "", p.worst.zfunc, acT[0],
                 acT[1], acT[2], acT[3]);
        if (pFile)
            fprintf(pFile, "%s\n", ac);
        if (i < 30)
        {
            kChunk += kChunk.empty() ? "deko3d: draws " : "\n  ";
            kChunk += ac;
            if (i % 10 == 9 || i + 1 == std::min<size_t>(kRows.size(), 30))
            {
                Log("%s", kChunk.c_str());
                kChunk.clear();
            }
        }
    }
    GpuSlowReport(pFile);
    if (pFile)
        fclose(pFile);
    Log("deko3d: GPU time per draw: %s", pFile ? "every pair in sdmc:/switch/oblivion/DkGpuDraws.txt" : "no file");
    m_bGpuDrawMarks = false;
}

// A regular gap (16.7 ms, say) points at another GPU client.
void DDevice::GpuSlowReport(FILE* pFile)
{
    GpuTime& g = *m_pGpuTime;
    const double fN = g.capCounted ? (double)g.capCounted : 1.0;
    const double fSlow = g.slowDraws ? (double)g.slowDraws : 1.0, fAll = g.capDraws ? (double)g.capDraws : 1.0;
    std::string k;
    char ac[640];
    std::vector<uint16_t> kIdx = g.slowIndex;
    std::sort(kIdx.begin(), kIdx.end());
    snprintf(ac, sizeof(ac),
             "deko3d: draws over %.0f us: %.2f per frame (in %llu of %u frames, at most %llu in one), median draw "
             "index %u of %.0f; by tenth of the frame:",
             kSlowUs, g.slowDraws / fN, (unsigned long long)g.slowFrames, g.capCounted,
             (unsigned long long)g.slowMaxFrame, kIdx.empty() ? 0u : (unsigned)kIdx[kIdx.size() / 2], g.capDraws / fN);
    k += ac;
    for (int i = 0; i < 10; i++)
    {
        snprintf(ac, sizeof(ac), " %llu", (unsigned long long)g.posSlow[i]);
        k += ac;
    }
    k += "\ndeko3d: since the previous draw, slow vs all draws:";
    int iTop = 0;
    for (int e = 0; e < 6; e++)
    {
        if (g.evSlow[e] > g.evSlow[iTop])
            iTop = e;
        snprintf(ac, sizeof(ac), "%s %s %.0f%% vs %.1f%%", e ? "," : "", kEventNames[e], 100.0 * g.evSlow[e] / fSlow,
                 100.0 * g.evAll[e] / fAll);
        k += ac;
    }
    snprintf(ac, sizeof(ac),
             "; most common: %s\ndeko3d: kickoffs earlier in the frame 0/1/2/3+: slow %.0f/%.0f/%.0f/%.0f%%, all "
             "%.0f/%.0f/%.0f/%.0f%%; upload batches earlier: slow %.2f, all %.2f",
             g.slowDraws ? kEventNames[iTop] : "-", 100.0 * g.kickSlow[0] / fSlow, 100.0 * g.kickSlow[1] / fSlow,
             100.0 * g.kickSlow[2] / fSlow, 100.0 * g.kickSlow[3] / fSlow, 100.0 * g.kickAll[0] / fAll,
             100.0 * g.kickAll[1] / fAll, 100.0 * g.kickAll[2] / fAll, 100.0 * g.kickAll[3] / fAll, g.upSlow / fSlow,
             g.upAll / fAll);
    k += ac;
    if (!g.slowGapUs.empty())
    {
        std::vector<uint32_t> kGap = g.slowGapUs;
        std::sort(kGap.begin(), kGap.end());
        uint32_t uiVsync = 0;
        for (uint32_t us : g.slowGapUs)
        {
            const double r = fmod(us / 16666.7, 1.0);
            uiVsync += r < 0.03 || r > 0.97;
        }
        const size_t n = kGap.size();
        snprintf(ac, sizeof(ac),
                 "\ndeko3d: GPU timer from one slow draw to the next: p10 %.2f median %.2f p90 %.2f ms; within 0.5 ms "
                 "of a multiple of 16.67 ms: %.0f%% (%.0f%% if random)",
                 kGap[n / 10] / 1e3, kGap[n / 2] / 1e3, kGap[n * 9 / 10] / 1e3, 100.0 * uiVsync / n, 6.0);
        k += ac;
    }
    Log("%s", k.c_str());
    if (!pFile)
        return;
    fprintf(pFile, "\n%s\n\nslow draws: frame index/draws pass us since_list_start_us kicks uploads events vs ps\n",
            k.c_str());
    for (const SlowDraw& s : g.slowList)
    {
        std::string kEv;
        for (int e = 0; e < 5; e++)
            if ((s.events >> e) & 1)
                kEv += std::string(kEv.empty() ? "" : "+") + kEventNames[e];
        const GpuTime::Pass& p = g.passes[s.pass];
        fprintf(pFile,
                "%3u %4u/%-4u pass %u (%s %ux%u) %7.1f us %8.1f us  kicks %u uploads %u  %s  vs %016llx ps %016llx\n",
                s.frame, s.index, s.frameDraws, s.pass,
                p.name           ? p.name
                : FmtName(p.fmt) ? FmtName(p.fmt)
                                 : "?",
                p.width, p.height, s.us, s.sinceListUs, s.kicks, s.uploads, kEv.empty() ? "nothing" : kEv.c_str(),
                (unsigned long long)s.vs, (unsigned long long)s.ps);
    }
}

void TakeGpuTimeStats(double& fSumMs, double& fP95Ms, uint32_t& uiFrames)
{
    std::lock_guard<std::mutex> kLock(g_kStatMutex);
    fSumMs = g_fStatSumMs;
    uiFrames = g_uiStatCount;
    fP95Ms = 0;
    const uint32_t n = std::min<uint32_t>(g_uiStatCount, sizeof(g_afStatMs) / sizeof(g_afStatMs[0]));
    if (n)
    {
        std::sort(g_afStatMs, g_afStatMs + n);
        fP95Ms = g_afStatMs[std::min(n - 1, n * 95 / 100)];
    }
    g_uiStatCount = 0;
    g_fStatSumMs = 0;
}

}  // namespace dk
}  // namespace rhi

#endif
