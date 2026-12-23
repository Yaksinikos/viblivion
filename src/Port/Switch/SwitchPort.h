// Nintendo Switch services for the POSIX shim, platform layer and renderer. Horizon.cpp implements them on
// libnx without Win32Compat.h (libnx's Thread, Mutex and Event clash with the engine's names); SwitchIni.cpp is the
// engine side. Plain types only, so both can include this.
#ifndef PORT_SWITCHPORT_H
#define PORT_SWITCHPORT_H

#ifdef __SWITCH__

namespace port
{
namespace nx
{
    // Malloc heap (newlib over the application heap libnx maps at start); peak since start.
    struct HeapStats
    {
        unsigned long long uiTotal, uiUsed, uiPeak;
    };
    HeapStats GetHeapStats();
    // Writes "<tag>: heap used/peak/total MB" to the log.
    void LogMemory(const char* apTag);
    // Above the pthread default 59 (main 44), so loaders can't take its slices.
    void RaiseThreadPriority(const char* apName, int aiPriority);
    // Written by a background thread; a stalled card drops lines after 0.5 s.
    enum LogFile
    {
        LOG_RHI = 1,
        LOG_HARNESS = 2,
    };
    void LogWrite(LogFile aeFile, const char* apText, unsigned long auiSize);
    // The calling thread drops lines rather than wait for room.
    void LogNeverWait();
    // Writes pending log lines now, waiting up to 2 s.
    void FlushLog();

    unsigned long long CurrentThreadId();
    // Docked (TV) rather than handheld.
    bool IsDocked();
    // FastLoad boost: CPU at 1785 MHz, GPU at its minimum. For loading only.
    void SetCpuBoost(bool abOn);
    // libnx's default NWindow*, for dkSwapchainMaker.
    void* DefaultWindow();
    // Frees the buffers SDL's EGL surface set; call before the swapchain.
    void ClaimDefaultWindow();
    // The application has the foreground (not suspended behind the HOME menu or an applet).
    bool IsInFocus();
    // Stats overlay line: heap, main-thread load since the last call, clocks, SoC temperature, battery.
    void StatsLine(char* apBuf, unsigned long auiSize);
    // At exit: the clock, temperature and battery sessions; the loader keeps the process, so nothing else closes them.
    void CloseClockServices();
    // Sampling profiler when SWITCH_PROFILE=1, paused until ProfilerGate with 2 (from the main thread, after the
    // overrides); logs the core mask always.
    void ProfilerStart();
    void ProfilerGate(bool abOn);   // pauses or resumes sampling
    void ProfilerDump();
    void ProfilerFinish();
    // From a thread itself: logs its core and priority and, when profiling, samples it alongside the main thread.
    void ProfilerAddThread(const char* apName);
    void ProfilerDropThread();  // from a registered thread before it ends
    // CPU time the calling thread has run, in ns.
    unsigned long long ThreadCpuNs();
    // GPU clock: SetGpuClock from the ini (handheld only) or SWITCH_GPU_MHZ; Tick re-applies it, exit restores it.
    void SetGpuClock(unsigned auiMHz, bool abHandheldOnly);
    void SetCpuClock(unsigned auiMHz);   // re-applied each second; the loading boost takes over while it runs
    void GpuClockOverride();
    void GpuClockRestore();
    // Error applet with one button (MessageBoxA has no SDL dialog on Horizon).
    void ShowError(const char* apTitle, const char* apText);
    // Once a frame: memory log (bShowStats, every 30 s) and dock changes.
    void Tick();

    // The dock state changed since the last call (Tick notes it); false while SWITCH_FORCE_DOCKED holds the profile.
    bool TakeDockChange(bool& abDocked);

    // Engine side (SwitchIni.cpp): creates Oblivion.ini from Oblivion_default.ini and the preset; newer presets merge.
    // abFresh: Oblivion.ini for this run as a first start would create it, in memory; the file is not read or written.
    void PrepareIni(bool abFresh = false);
    // Per launch: profile, size and GPU clock for the dock state (SWITCH_FORCE_DOCKED=1 forces docked).
    void ApplyDockProfile();
    // Test runs (nxlink argument VIBLIVION_SWITCH_PRESET_RUN=1): the handheld preset's values for this run only,
    // whatever Oblivion.ini holds; later +Section:Key=value arguments still win. Nothing is written.
    void SessionPreset();
    // Moves a profile into the ini's main sections and sets the automatic size; false if already active.
    bool SwapProfile(bool abDocked);
    // The profile's keys as "Section:Key", the automatic iSize included.
    unsigned long ProfileKeyCount();
    const char* ProfileKey(unsigned long auiIndex);
    bool DockForced();
}
}

#endif
#endif
