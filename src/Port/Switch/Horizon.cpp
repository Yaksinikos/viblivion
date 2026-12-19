// libnx side of the Switch port (see SwitchPort.h): start-up checks, the SD card home, logging, thread placement and
// stacks, memory statistics, CPU boost and the dock state.
#ifdef __SWITCH__

#include "Port/Switch/SwitchPort.h"
#include "FpsUnlockRepack.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>   // before malloc.h, whose calloc lacks stdlib's exception specification
#include <string.h>
#include <switch.h>
#include <zlib.h>
#include <sys/socket.h>
#include <poll.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <malloc.h>
#include <pthread.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
#include <string>
#include <mutex>

extern "C" char* fake_heap_start;
extern "C" char* fake_heap_end;

namespace
{
    // The user's Oblivion folder: Data, Oblivion.ini, plugins.txt and Saves. Nothing of the game ships in the .nro.
    const char kHome[] = "sdmc:/switch/oblivion";

    int g_iNxlink = -1;
    std::atomic<unsigned long long> g_uiPeak{0};
    std::atomic<unsigned> g_uiNextCore{0};
    bool g_bDocked;
    bool g_bDockChanged;   // read and cleared by TakeDockChange on the main thread
    unsigned long long g_uiLastMemLog;
}

extern "C" void userAppInit(void)
{
    // Album (applet) mode leaves homebrew a few hundred MB; the game needs title takeover (~3.2 GB).
    AppletType eType = appletGetAppletType();
    if (eType != AppletType_Application && eType != AppletType_SystemApplication)
    {
        ErrorApplicationConfig kError;
        if (R_SUCCEEDED(errorApplicationCreate(&kError, "Oblivion needs the full memory of title mode.",
                "Started from the album, homebrew gets only a few hundred MB, too little for Oblivion.\n\n"
                "Start it through an installed game instead: hold R while launching any game, then pick "
                "Oblivion in the homebrew menu.")))
            errorApplicationShow(&kError);
        exit(1);
    }
    // HOME > Close ends appletMainLoop instead of killing the process, so the game can quit cleanly.
    appletLockExit();
    romfsInit();
    if (__nxlink_host.s_addr && R_SUCCEEDED(socketInitializeDefault()))
    {
        g_iNxlink = nxlinkStdio();
        if (g_iNxlink < 0)
            socketExit();
    }
    mkdir(kHome, 0777);
    chdir(kHome);
    if (g_iNxlink < 0)
    {
        // Unbuffered: a process that dies takes its stdio buffers with it.
        // open, not fopen: the link wraps fopen into the engine's path resolver, which static init has not set up yet.
        int fd = open("viblivion.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0)
        {
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);
            close(fd);
            setvbuf(stdout, 0, _IONBF, 0);
            setvbuf(stderr, 0, _IONBF, 0);
        }
    }
    // Shell folders fall back here if the ini asks for My Games (SHGetFolderPathA in FilesPosix.cpp).
    setenv("VIBLIVION_USER_DIR", "/switch/oblivion", 0);
    g_bDocked = port::nx::IsDocked();
    port::nx::HeapStats s = port::nx::GetHeapStats();
    fprintf(stderr, "Switch: %s, heap %llu MB, home %s\n", g_bDocked ? "docked" : "handheld", s.uiTotal >> 20, kHome);
}

// Sampling profiler (SWITCH_PROFILE=1, or 2 to start paused): each ms pauses every registered thread in turn (the main
// thread, the RHI worker), lock-free. SwitchProfile.bin: a header, then per sample one tag word (thread slot in the low
// byte, sample time in us above it) and kProfDepth module-relative return addresses. toolchain/tools/switch_profile.py
// reads it.
namespace
{
const unsigned kProfSamples = 3u << 15, kProfDepth = 40;  // pc, lr, then frame-pointer return addresses
const unsigned kProfWords = kProfDepth + 1;
const unsigned kProfThreads = 4;
struct ProfThread
{
    Handle hThread;
    unsigned long long uiStackLo, uiStackHi;
    char acName[16];
};
ProfThread g_akProfThread[kProfThreads];
std::atomic<unsigned> g_uiProfThreads{0};
unsigned long long* g_puiProf;  // kProfWords per sample
std::atomic<unsigned> g_uiProfCount{0};
std::atomic<bool> g_bProfStop{false};
std::atomic<bool> g_bProfGate{true};  // the harness "Profile 0|1" command limits sampling to a scene
Thread g_kProfThread;
bool g_bProfOn;
unsigned long long g_uiProfStartTick;

// Pauses one thread and walks its frame-pointer chain; false if it could not be sampled.
bool ProfSampleThread(unsigned auiSlot, unsigned long long* apOut)
{
    const ProfThread& rThread = g_akProfThread[auiSlot];
    if (rThread.hThread == INVALID_HANDLE || R_FAILED(svcSetThreadActivity(rThread.hThread, ThreadActivity_Paused)))
        return false;
    ThreadContext k;
    bool bOk = R_SUCCEEDED(svcGetThreadContext3(&k, rThread.hThread));
    if (bOk)
    {
        unsigned long long uiUs = armTicksToNs(armGetSystemTick() - g_uiProfStartTick) / 1000ull;
        apOut[0] = (unsigned long long)auiSlot | (uiUs << 8);
        unsigned long long* p = apOut + 1;
        p[0] = k.pc.x;
        p[1] = k.lr;
        unsigned d = 2;
        unsigned long long fp = k.fp;
        while (d < kProfDepth && fp >= rThread.uiStackLo && fp + 16 <= rThread.uiStackHi && !(fp & 7))
        {
            const unsigned long long* pFrame = (const unsigned long long*)fp;
            unsigned long long uiNext = pFrame[0];
            p[d++] = pFrame[1];
            if (uiNext <= fp)
                break;
            fp = uiNext;
        }
        for (; d < kProfDepth; d++)
            p[d] = 0;
    }
    svcSetThreadActivity(rThread.hThread, ThreadActivity_Runnable);
    return bOk;
}

    void ProfThreadMain(void*)
    {
        while (!g_bProfStop.load())
        {
            svcSleepThread(1000000);
            if (!g_bProfGate.load())
                continue;
            unsigned uiThreads = g_uiProfThreads.load();
            for (unsigned i = 0; i < uiThreads; i++)
            {
                unsigned n = g_uiProfCount.load();
                if (n >= kProfSamples)
                    break;
                if (ProfSampleThread(i, g_puiProf + (size_t)n * kProfWords))
                    g_uiProfCount = n + 1;
            }
        }
    }

    // Placement of the calling thread, with bShowStats: the core it runs on now, its allowed cores and priority.
    void LogThreadPlacement(const char* apName)
    {
        if (!FpsUnlock::QShowStats())
            return;
        s32 iPrefer = 0, iPrio = 0;
        u64 uiMask = 0;
        svcGetThreadCoreMask(&iPrefer, &uiMask, CUR_THREAD_HANDLE);
        svcGetThreadPriority(&iPrio, CUR_THREAD_HANDLE);
        u64 uiId = 0;
        svcGetThreadId(&uiId, CUR_THREAD_HANDLE);
        fprintf(stderr, "Switch: thread %s (id %llu) on core %d, ideal core %d, allowed mask %#llx, priority %d\n",
                apName, (unsigned long long)uiId, (int)svcGetCurrentProcessorNumber(), (int)iPrefer,
                (unsigned long long)uiMask, (int)iPrio);
    }
}

namespace port
{
namespace nx
{
    void ProfilerGate(bool abOn)
    {
        g_bProfGate = abOn;
        if (g_bProfOn)
            fprintf(stderr, "Switch: profiler %s at %u samples, %.1f s (switch_profile.py --from/--to)\n",
                    abOn ? "sampling" : "paused", g_uiProfCount.load(),
                    armTicksToNs(armGetSystemTick() - g_uiProfStartTick) * 1e-9);
    }

    // The calling thread to the cores in the mask (from apEnv, else auiDefault); 0 or 7 leaves it on every core.
    void PinThread(const char* apName, const char* apEnv, unsigned long auiDefault)
    {
        const char* pEnv = getenv(apEnv);
        unsigned long uiMask = (pEnv ? strtoul(pEnv, 0, 0) : auiDefault) & 7;
        if (!uiMask || uiMask == 7)
            return;
        s32 iIdeal = (uiMask & 2) ? 1 : (uiMask & 4) ? 2 : 0;
        Result r = svcSetThreadCoreMask(CUR_THREAD_HANDLE, iIdeal, uiMask);
        fprintf(stderr, "Switch: %s core mask %#lx, ideal core %d (%s)\n", apName, uiMask, (int)iIdeal,
                R_SUCCEEDED(r) ? "set" : "failed");
        LogThreadPlacement(apName);
    }

    void PinRhiWorker() { PinThread("rhi worker", "VIBLIVION_SWITCH_RHI_MASK", 6); }

    // From the thread itself: logs its placement and, with SWITCH_PROFILE=1 or 2, adds it to the sampler.
    void ProfilerAddThread(const char* apName)
    {
        LogThreadPlacement(apName);
        const char* pEnv = getenv("SWITCH_PROFILE");
        if (!pEnv || (*pEnv != '1' && *pEnv != '2'))
            return;
        unsigned i = g_uiProfThreads.load();
        if (i >= kProfThreads)
            return;
        ProfThread& rThread = g_akProfThread[i];
        rThread.hThread = threadGetCurHandle();  // libnx's handle: a thread that ends first calls ProfilerDropThread
        MemoryInfo kStack;
        u32 uiPage;
        int iLocal;
        svcQueryMemory(&kStack, &uiPage, (u64)&iLocal);  // the thread's stack bounds the frame walk
        rThread.uiStackLo = kStack.addr;
        rThread.uiStackHi = kStack.addr + kStack.size;
        strncpy(rThread.acName, apName, sizeof(rThread.acName) - 1);
        rThread.acName[sizeof(rThread.acName) - 1] = 0;
        g_uiProfThreads = i + 1;  // published after the slot is filled
    }

    // From a registered thread about to end: the sampler stops touching its handle.
    void ProfilerDropThread()
    {
        Handle hSelf = threadGetCurHandle();
        for (unsigned i = 0; i < g_uiProfThreads.load(); i++)
            if (g_akProfThread[i].hThread == hSelf)
                g_akProfThread[i].hThread = INVALID_HANDLE;
    }

    void ProfilerStart()
    {
        {
            MemoryInfo kText;
            u32 uiPage;
            svcQueryMemory(&kText, &uiPage, (u64)(void*)&ProfilerStart);
            fprintf(stderr, "Switch: code at %#llx (crash report addresses minus this, for addr2line)\n", (unsigned long long)kText.addr);
            u64 uiCores = 0;
            svcGetInfo(&uiCores, InfoType_CoreMask, CUR_PROCESS_HANDLE, 0);
            fprintf(stderr, "Switch: process core mask %#llx\n", (unsigned long long)uiCores);
        }
        const char* p = getenv("SWITCH_PROFILE");
        if (!p || (*p != '1' && *p != '2') || g_bProfOn)
        {
            LogThreadPlacement("main");
            return;
        }
        g_puiProf = (unsigned long long*)malloc((size_t)kProfSamples * kProfWords * sizeof(unsigned long long));
        g_uiProfStartTick = armGetSystemTick();
        ProfilerAddThread("main");
        if (!g_puiProf
            || R_FAILED(threadCreate(&g_kProfThread, ProfThreadMain, 0, 0, 0x10000, 0x2B, 2))
            || R_FAILED(threadStart(&g_kProfThread)))
        {
            fprintf(stderr, "Switch: profiler failed to start\n");
            return;
        }
        g_bProfOn = true;
        g_bProfGate = *p != '2';  // SWITCH_PROFILE=2: paused until the harness "Profile 1"
        fprintf(stderr, "Switch: sampling profiler on%s\n", g_bProfGate.load() ? "" : ", paused");
    }

    void ProfilerDump()
    {
        if (!g_bProfOn)
            return;
        unsigned n = g_uiProfCount.load();
        // the module base: start of the executable region holding this code (the ELF is linked at 0)
        MemoryInfo kMem;
        u32 uiPage;
        svcQueryMemory(&kMem, &uiPage, (u64)(void*)&ProfilerDump);
        // open, not fopen: the link wraps fopen into the engine's path resolver, which may be torn down by now
        int fd = open("sdmc:/switch/oblivion/SwitchProfile.bin", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0)
            return;
        // "SWPROF2\0", samples, depth, base, thread count, then a 16-byte name per thread; then the samples raw
        unsigned long long auiHeader[5] = {0x0032464F52505753ull, n, kProfDepth, kMem.addr, g_uiProfThreads.load()};
        write(fd, auiHeader, sizeof(auiHeader));
        for (unsigned i = 0; i < auiHeader[4]; i++)
            write(fd, g_akProfThread[i].acName, sizeof(g_akProfThread[i].acName));
        write(fd, g_puiProf, (size_t)n * kProfWords * sizeof(unsigned long long));
        close(fd);
        fprintf(stderr, "Switch: profile written, %u samples\n", n);
    }

    // Stops the sampler and writes the profile; once. The game quits through TerminateProcess, which skips atexit.
    void ProfilerFinish()
    {
        if (!g_bProfOn)
            return;
        g_bProfStop = true;
        threadWaitForExit(&g_kProfThread);
        threadClose(&g_kProfThread);
        ProfilerDump();
        g_bProfOn = false;
    }

    // CPU time the calling thread has run, in ns (the kernel's tick count, all cores).
    unsigned long long ThreadCpuNs()
    {
        u64 uiTicks = 0;
        svcGetInfo(&uiTicks,
                   hosversionAtLeast(13, 0, 0) ? InfoType_ThreadTickCount : InfoType_ThreadTickCountDeprecated,
                   CUR_THREAD_HANDLE, (u64)-1);
        return armTicksToNs(uiTicks);
    }
}
}

namespace port
{
namespace nx
{
    // GPU clock (Switch:iHandheldGpuMHz handheld, SWITCH_GPU_MHZ any mode): re-applied each second, restored at exit.
    u32 g_uiGpuHzBefore, g_uiGpuHzWanted;
    bool g_bGpuHandheldOnly, g_bClkrst;
    bool g_bCpuBoost;   // SetCpuBoost
    u32 g_uiCpuHzBefore, g_uiCpuHzWanted;   // SetCpuClock or SWITCH_CPU_MHZ, re-applied with the GPU's

    void SetCpuClock(unsigned auiMHz)
    {
        g_uiCpuHzWanted = auiMHz * 1000000u;
        fprintf(stderr, "Switch: CPU clock %u MHz\n", auiMHz);
        GpuClockOverride();
    }

    void SetGpuClock(unsigned auiMHz, bool abHandheldOnly)
    {
        g_uiGpuHzWanted = auiMHz * 1000000u;
        g_bGpuHandheldOnly = abHandheldOnly;
        fprintf(stderr, "Switch: GPU clock %u MHz%s\n", auiMHz, abHandheldOnly ? " in handheld" : "");
        GpuClockOverride();
    }

    void GpuClockOverride()
    {
        if (!g_uiCpuHzWanted)
            if (const char* p = getenv("SWITCH_CPU_MHZ"))
                g_uiCpuHzWanted = (u32)atoi(p) * 1000000u;
        if (!g_uiGpuHzWanted)
        {
            const char* p = getenv("SWITCH_GPU_MHZ");
            if (p && atoi(p))
                g_uiGpuHzWanted = (u32)atoi(p) * 1000000u;
        }
        if (!g_uiGpuHzWanted && !g_uiCpuHzWanted)
            return;
        if (!g_bClkrst)
        {
            if (!hosversionAtLeast(8, 0, 0) || R_FAILED(clkrstInitialize()))
                return;
            g_bClkrst = true;
        }
        if (g_bCpuBoost)
            return;   // the loading boost pairs its CPU clock with a low GPU clock, within the power budget
        ClkrstSession k;
        if (g_uiCpuHzWanted && R_SUCCEEDED(clkrstOpenSession(&k, PcvModuleId_CpuBus, 3)))
        {
            u32 uiCpu = 0;
            clkrstGetClockRate(&k, &uiCpu);
            if (!g_uiCpuHzBefore)
                g_uiCpuHzBefore = uiCpu;
            if (uiCpu != g_uiCpuHzWanted)
                clkrstSetClockRate(&k, g_uiCpuHzWanted);
            clkrstCloseSession(&k);
        }
        if (!g_uiGpuHzWanted || (g_bGpuHandheldOnly && IsDocked()))
            return;   // docked: the system's own GPU clock
        if (R_FAILED(clkrstOpenSession(&k, PcvModuleId_GPU, 3)))
            return;
        u32 uiNow = 0;
        clkrstGetClockRate(&k, &uiNow);
        if (!g_uiGpuHzBefore)
            g_uiGpuHzBefore = uiNow;
        if (uiNow != g_uiGpuHzWanted)
            clkrstSetClockRate(&k, g_uiGpuHzWanted);
        clkrstCloseSession(&k);
    }

    // Memory clock for testing: SWITCH_EMC_MHZ, from SWITCH_EMC_AFTER seconds into the run (an A/B in one run).
    u32 g_uiEmcHzBefore, g_uiEmcHzWanted;
    unsigned long long g_uiEmcAfterNs;

    void EmcClockOverride()
    {
        if (!g_uiEmcHzWanted)
        {
            const char* p = getenv("SWITCH_EMC_MHZ");
            if (!p || !atoi(p))
                return;
            g_uiEmcHzWanted = (u32)atoi(p) * 1000000u;
            const char* pAfter = getenv("SWITCH_EMC_AFTER");
            g_uiEmcAfterNs = armTicksToNs(armGetSystemTick()) + (pAfter ? (unsigned long long)atoi(pAfter) : 0) * 1000000000ull;
            fprintf(stderr, "Switch: memory clock %u MHz after %s s\n", g_uiEmcHzWanted / 1000000, pAfter ? pAfter : "0");
        }
        unsigned long long uiNowNs = armTicksToNs(armGetSystemTick());
        if (uiNowNs < g_uiEmcAfterNs || g_bCpuBoost)
            return;
        // SWITCH_EMC_TOGGLE=n: alternate with the original clock every n seconds, so drift in the scene lands on both.
        static const char* s_pToggle = getenv("SWITCH_EMC_TOGGLE");
        u32 uiWant = g_uiEmcHzWanted;
        if (s_pToggle && atoi(s_pToggle) > 0 && g_uiEmcHzBefore
            && ((uiNowNs - g_uiEmcAfterNs) / 1000000000ull / (unsigned long long)atoi(s_pToggle)) % 2)
            uiWant = g_uiEmcHzBefore;
        if (!g_bClkrst)
        {
            if (!hosversionAtLeast(8, 0, 0) || R_FAILED(clkrstInitialize()))
                return;
            g_bClkrst = true;
        }
        ClkrstSession k;
        if (R_FAILED(clkrstOpenSession(&k, PcvModuleId_EMC, 3)))
            return;
        u32 uiNow = 0;
        clkrstGetClockRate(&k, &uiNow);
        if (!g_uiEmcHzBefore)
            g_uiEmcHzBefore = uiNow;
        if (uiNow != uiWant)
        {
            fprintf(stderr, "stats: memory clock %u -> %u MHz\n", uiNow / 1000000, uiWant / 1000000);
            clkrstSetClockRate(&k, uiWant);
        }
        clkrstCloseSession(&k);
    }

    void GpuClockRestore()
    {
        if (g_uiCpuHzBefore && g_bClkrst)
        {
            ClkrstSession k;
            if (R_SUCCEEDED(clkrstOpenSession(&k, PcvModuleId_CpuBus, 3)))
            {
                clkrstSetClockRate(&k, g_uiCpuHzBefore);
                clkrstCloseSession(&k);
            }
            g_uiCpuHzBefore = g_uiCpuHzWanted = 0;
        }
        if (g_uiEmcHzBefore && g_bClkrst)
        {
            ClkrstSession k;
            if (R_SUCCEEDED(clkrstOpenSession(&k, PcvModuleId_EMC, 3)))
            {
                clkrstSetClockRate(&k, g_uiEmcHzBefore);
                clkrstCloseSession(&k);
            }
            g_uiEmcHzBefore = g_uiEmcHzWanted = 0;
        }
        if (!g_uiGpuHzBefore || !g_bClkrst || (g_bGpuHandheldOnly && IsDocked()))
            return;
        ClkrstSession k;
        if (R_SUCCEEDED(clkrstOpenSession(&k, PcvModuleId_GPU, 3)))
        {
            clkrstSetClockRate(&k, g_uiGpuHzBefore);
            clkrstCloseSession(&k);
        }
        g_uiGpuHzBefore = g_uiGpuHzWanted = 0;
    }
}
}

extern "C" void userAppExit(void)
{
    port::nx::ProfilerFinish();
    port::nx::GpuClockRestore();
    port::nx::SetCpuBoost(false);
    port::nx::CloseClockServices();
    appletUnlockExit();
    romfsExit();
    if (g_iNxlink >= 0)
        socketExit();
}

// Every thread (the engine's, SDL's, OpenAL's, the driver's) gets a usable stack and a core of its own: libnx starts
// them on the main thread's core 0 otherwise, which leaves cores 1 and 2 idle.
extern "C" int __real_pthread_create(pthread_t*, const pthread_attr_t*, void* (*)(void*), void*);

namespace
{
    struct ThreadStart
    {
        void* (*pfnStart)(void*);
        void* pArg;
        int iCore;
    };

    std::atomic<unsigned> g_uiThreadsStarted{0};

    void* ThreadTrampoline(void* p)
    {
        ThreadStart k = *(ThreadStart*)p;
        free(p);
        svcSetThreadCoreMask(CUR_THREAD_HANDLE, k.iCore, 0x7);
        // Which thread went where: the entry point as a module offset, for addr2line against the ELF.
        MemoryInfo kText;
        u32 uiPage;
        svcQueryMemory(&kText, &uiPage, (u64)(void*)&ThreadTrampoline);
        char acName[48];
        snprintf(acName, sizeof(acName), "#%u entry +%#llx", g_uiThreadsStarted++,
                 (unsigned long long)((u64)(void*)k.pfnStart - kText.addr));
        LogThreadPlacement(acName);
        return k.pfnStart(k.pArg);
    }
}

extern "C" int __wrap_pthread_create(pthread_t* pThread, const pthread_attr_t* pAttr, void* (*pfnStart)(void*),
                                     void* pArg)
{
    pthread_attr_t kAttr;
    if (pAttr)
        kAttr = *pAttr;
    else
        pthread_attr_init(&kAttr);
    size_t uiStack = 0;
    if (pthread_attr_getstacksize(&kAttr, &uiStack) || uiStack < (1u << 20))
        pthread_attr_setstacksize(&kAttr, 1u << 20);
    ThreadStart* p = (ThreadStart*)malloc(sizeof(ThreadStart));
    if (!p)
        return EAGAIN;
    p->pfnStart = pfnStart;
    p->pArg = pArg;
    p->iCore = 1 + (int)(g_uiNextCore++ % 2);
    int r = __real_pthread_create(pThread, &kAttr, ThreadTrampoline, p);
    if (r)
        free(p);
    return r;
}

namespace port
{
namespace nx
{
    HeapStats GetHeapStats()
    {
        // The heap's top (sbrk) as the used figure: mallinfo walks every free chunk, tens of ms once fragmented.
        HeapStats s;
        s.uiTotal = (unsigned long long)(fake_heap_end - fake_heap_start);
        s.uiUsed = (unsigned long long)((char*)sbrk(0) - fake_heap_start);
        unsigned long long uiPeak = g_uiPeak.load();
        while (s.uiUsed > uiPeak && !g_uiPeak.compare_exchange_weak(uiPeak, s.uiUsed))
            ;
        s.uiPeak = s.uiUsed > uiPeak ? s.uiUsed : uiPeak;
        return s;
    }

    void LogMemory(const char* apTag)
    {
        HeapStats s = GetHeapStats();
        fprintf(stderr, "%s: heap used %llu MB, peak %llu MB, total %llu MB\n", apTag, s.uiUsed >> 20, s.uiPeak >> 20,
                s.uiTotal >> 20);
    }

    unsigned long long CurrentThreadId()
    {
        u64 uiId = 0;
        svcGetThreadId(&uiId, CUR_THREAD_HANDLE);
        return uiId;
    }

    // The overlay's sessions stay open while it runs; CloseStatsServices ends them, since the loader keeps the process.
    bool s_bStatsInit, s_bClkInit, s_bClk, s_bTsInit, s_bTs, s_bPsm;
    ClkrstSession s_kCpu, s_kGpu, s_kEmc;
    bool s_abClkOpen[3];
    TsSession s_kTs;

    // The clock, temperature and battery queries are service calls (3-5 ms a second on the main thread): a thread
    // polls them once a second and StatsLine prints the last values.
    pthread_t s_kStatsThread;
    bool s_bStatsThread;
    std::atomic<bool> s_bStatsStop;
    std::atomic<u32> s_uiStatCpu, s_uiStatGpu, s_uiStatEmc, s_uiStatBattery;
    std::atomic<int> s_iStatTempC10;  // tenths of a degree
    std::atomic<bool> s_bStatClk, s_bStatTemp, s_bStatBattery;

    void* StatsPoll(void*)
    {
        while (!s_bStatsStop)
        {
            u32 c = 0, g = 0, e = 0;
            if (s_bClk && R_SUCCEEDED(clkrstGetClockRate(&s_kCpu, &c)) &&
                R_SUCCEEDED(clkrstGetClockRate(&s_kGpu, &g)) && R_SUCCEEDED(clkrstGetClockRate(&s_kEmc, &e)))
            {
                s_uiStatCpu = c;
                s_uiStatGpu = g;
                s_uiStatEmc = e;
                s_bStatClk = true;
            }
            float t = 0;
            if (s_bTs && R_SUCCEEDED(tsSessionGetTemperature(&s_kTs, &t)))
            {
                s_iStatTempC10 = (int)(t * 10.0f);
                s_bStatTemp = true;
            }
            u32 p = 0;
            if (s_bPsm && R_SUCCEEDED(psmGetBatteryChargePercentage(&p)))
            {
                s_uiStatBattery = p;
                s_bStatBattery = true;
            }
            for (int i = 0; i < 10 && !s_bStatsStop; i++)
                svcSleepThread(100000000ull);
        }
        return 0;
    }

    void CloseStatsServices()
    {
        if (s_bStatsThread)
        {
            s_bStatsStop = true;
            pthread_join(s_kStatsThread, 0);
            s_bStatsThread = false;
        }
        ClkrstSession* akSession[3] = {&s_kCpu, &s_kGpu, &s_kEmc};
        for (int i = 0; i < 3; i++)
            if (s_abClkOpen[i])
                clkrstCloseSession(akSession[i]);
        if (s_bClkInit)
            clkrstExit();
        if (s_bTs)
            tsSessionClose(&s_kTs);
        if (s_bTsInit)
            tsExit();
        if (s_bPsm)
            psmExit();
        s_bStatsInit = s_bClkInit = s_bClk = s_bTsInit = s_bTs = s_bPsm = false;
        s_abClkOpen[0] = s_abClkOpen[1] = s_abClkOpen[2] = false;
    }

    void CloseClockServices()
    {
        CloseStatsServices();
        if (g_bClkrst)
            clkrstExit();
        g_bClkrst = false;
    }

    void StatsLine(char* apBuf, unsigned long auiSize)
    {
        if (!s_bStatsInit)
        {
            s_bStatsInit = true;
            s_bClkInit = hosversionAtLeast(8, 0, 0) && R_SUCCEEDED(clkrstInitialize());
            if (s_bClkInit)
            {
                s_abClkOpen[0] = R_SUCCEEDED(clkrstOpenSession(&s_kCpu, PcvModuleId_CpuBus, 3));
                s_abClkOpen[1] = R_SUCCEEDED(clkrstOpenSession(&s_kGpu, PcvModuleId_GPU, 3));
                s_abClkOpen[2] = R_SUCCEEDED(clkrstOpenSession(&s_kEmc, PcvModuleId_EMC, 3));
                s_bClk = s_abClkOpen[0] && s_abClkOpen[1] && s_abClkOpen[2];
            }
            s_bTsInit = hosversionAtLeast(10, 0, 0) && R_SUCCEEDED(tsInitialize());
            if (s_bTsInit)
                s_bTs = R_SUCCEEDED(tsOpenSession(&s_kTs, TsDeviceCode_LocationInternal));
            s_bPsm = R_SUCCEEDED(psmInitialize());
            s_bStatsStop = false;
            s_bStatsThread = (s_bClk || s_bTs || s_bPsm) && !pthread_create(&s_kStatsThread, 0, StatsPoll, 0);
        }
        HeapStats h = GetHeapStats();
        int n = snprintf(apBuf, auiSize, "heap %llu/%llu MB", h.uiUsed >> 20, h.uiTotal >> 20);
        static u64 s_uiLastTick, s_uiLastBusy;
        u64 uiBusy = 0;
        svcGetInfo(&uiBusy, hosversionAtLeast(13, 0, 0) ? InfoType_ThreadTickCount : InfoType_ThreadTickCountDeprecated,
            CUR_THREAD_HANDLE, (u64)-1);
        u64 uiTick = armGetSystemTick();
        if (s_uiLastTick && uiTick > s_uiLastTick && n > 0 && (unsigned long)n < auiSize)
            n += snprintf(apBuf + n, auiSize - n, "  main thread %llu%%",
                (unsigned long long)((uiBusy - s_uiLastBusy) * 100 / (uiTick - s_uiLastTick)));
        s_uiLastTick = uiTick;
        s_uiLastBusy = uiBusy;
        if (s_bStatClk && n > 0 && (unsigned long)n < auiSize)
            n += snprintf(apBuf + n, auiSize - n, "  cpu %u gpu %u mem %u MHz", (u32)s_uiStatCpu / 1000000,
                          (u32)s_uiStatGpu / 1000000, (u32)s_uiStatEmc / 1000000);
        if (s_bStatTemp && n > 0 && (unsigned long)n < auiSize)
            n += snprintf(apBuf + n, auiSize - n, "  soc %.0fC", s_iStatTempC10 / 10.0f);
        if (s_bStatBattery && n > 0 && (unsigned long)n < auiSize)
            snprintf(apBuf + n, auiSize - n, "  battery %u%%", (u32)s_uiStatBattery);
    }

    bool IsDocked() { return appletGetOperationMode() == AppletOperationMode_Console; }

    bool TakeDockChange(bool& abDocked)
    {
        abDocked = g_bDocked;
        if (!g_bDockChanged || DockForced())
            return false;
        g_bDockChanged = false;
        return true;
    }

    void SetCpuBoost(bool abOn)
    {
        g_bCpuBoost = abOn;
        appletSetCpuBoostMode(abOn ? ApmCpuBoostMode_FastLoad : ApmCpuBoostMode_Normal);
    }

    void* DefaultWindow() { return nwindowGetDefault(); }

    bool IsInFocus() { return appletGetFocusState() == AppletFocusState_InFocus; }

    void ClaimDefaultWindow()
    {
        NWindow* nw = nwindowGetDefault();
        fprintf(stderr, "Switch: NWindow %ux%u, slots 0x%llx, connected %d\n", nw->width, nw->height,
            (unsigned long long)nw->slots_configured, nw->is_connected);
        if (nw->slots_configured)
        {
            Result rc = nwindowReleaseBuffers(nw);
            fprintf(stderr, "Switch: released NWindow buffers: 0x%x\n", rc);
        }
    }

    void ShowError(const char* apTitle, const char* apText)
    {
        ErrorApplicationConfig kError;
        if (R_SUCCEEDED(errorApplicationCreate(&kError, apTitle, apText)))
            errorApplicationShow(&kError);
    }

    void Tick()
    {
        unsigned long long uiNow = armTicksToNs(armGetSystemTick()) / 1000000000ull;
        static unsigned long long s_uiLastDump;
        if (g_bProfOn && uiNow >= s_uiLastDump + 30)   // a run killed before its exit still leaves a profile
        {
            if (s_uiLastDump)
                ProfilerDump();
            s_uiLastDump = uiNow;
        }
        static unsigned long long s_uiLastClock;
        if ((g_uiGpuHzWanted || g_uiCpuHzWanted || getenv("SWITCH_EMC_MHZ")) && uiNow != s_uiLastClock)
        {
            s_uiLastClock = uiNow;
            GpuClockOverride();
            EmcClockOverride();
        }
        if (uiNow >= g_uiLastMemLog + 30)
        {
            g_uiLastMemLog = uiNow;
            LogMemory("Switch");
        }
        bool bDocked = IsDocked();
        if (bDocked != g_bDocked)
        {
            // The game swaps the graphics profile (TakeDockChange); until then the compositor scales the image.
            g_bDocked = bDocked;
            g_bDockChanged = true;
            fprintf(stderr, "Switch: now %s\n", bDocked ? "docked" : "handheld");
        }
    }
}
}

#endif
