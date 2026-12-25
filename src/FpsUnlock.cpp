// See FpsUnlock.h.
#ifdef VIBLIVION
#include "FpsUnlock.h"
#include "Repro.h"
#include "AsyncFile.h"
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include <stdarg.h>

// ---- AsyncFile (AsyncFile.h) ----------------------------------------------------------------------------------------

struct AsyncFile
{
    FILE* pFile;
    std::string kPending;  // s_kAsyncMutex
    std::chrono::steady_clock::time_point kFirst;  // s_kAsyncMutex; oldest pending text
    bool bBusy = false;  // s_kAsyncMutex; the writer is using pFile outside the lock
};

// Switch: 64 KB or 4 s chunks; small SD writes wear the card.
static bool AsyncDue(const AsyncFile* apFile, std::chrono::steady_clock::time_point akNow)
{
#ifdef __SWITCH__
    return apFile->kPending.size() >= (64u << 10) || akNow - apFile->kFirst >= std::chrono::seconds(4);
#else
    (void)apFile;
    (void)akNow;
    return true;
#endif
}

static std::mutex s_kAsyncMutex;
static std::condition_variable s_kAsyncCv;
static std::condition_variable s_kAsyncIdleCv;  // a file's bBusy cleared
static std::vector<AsyncFile*> s_kAsyncFiles;  // s_kAsyncMutex
static std::thread* s_pAsyncThread;
static bool s_bAsyncStop;

// Takes each file's pending text under the lock and writes it outside, every 250 ms.
static void AsyncWriterMain()
{
    std::string kOut;
    std::unique_lock<std::mutex> kLock(s_kAsyncMutex);
    while (!s_bAsyncStop)
    {
        s_kAsyncCv.wait_for(kLock, std::chrono::milliseconds(250));
        auto kNow = std::chrono::steady_clock::now();
        for (size_t i = 0; i < s_kAsyncFiles.size(); i++)
        {
            AsyncFile* f = s_kAsyncFiles[i];
            if (f->kPending.empty() || !AsyncDue(f, kNow))
                continue;
            kOut.swap(f->kPending);
            f->bBusy = true;  // AsyncClose waits for this before it closes and deletes f
            kLock.unlock();
            fwrite(kOut.data(), 1, kOut.size(), f->pFile);
            fflush(f->pFile);
            kOut.clear();
            kLock.lock();
            f->bBusy = false;
            s_kAsyncIdleCv.notify_all();
        }
    }
}

void AsyncShutdown()
{
    {
        std::lock_guard<std::mutex> kLock(s_kAsyncMutex);
        s_bAsyncStop = true;
    }
    s_kAsyncCv.notify_one();
    if (s_pAsyncThread)
    {
        s_pAsyncThread->join();
        delete s_pAsyncThread;
        s_pAsyncThread = 0;
    }
    std::lock_guard<std::mutex> kLock(s_kAsyncMutex);
    for (AsyncFile* f : s_kAsyncFiles)
    {
        fwrite(f->kPending.data(), 1, f->kPending.size(), f->pFile);
        f->kPending.clear();
        fflush(f->pFile);
    }
}

AsyncFile* AsyncOpen(const char* apPath, const char* apMode)
{
    FILE* p = fopen(apPath, apMode);
    if (!p)
        return 0;
    AsyncFile* f = new AsyncFile;
    f->pFile = p;
    std::lock_guard<std::mutex> kLock(s_kAsyncMutex);
    s_kAsyncFiles.push_back(f);
    if (!s_pAsyncThread && !s_bAsyncStop)
    {
        s_pAsyncThread = new std::thread(AsyncWriterMain);
    }
    return f;
}

void AsyncWrite(AsyncFile* apFile, const char* apData, size_t auiSize)
{
    if (!apFile)
        return;
    std::lock_guard<std::mutex> kLock(s_kAsyncMutex);
    // after the writer stopped (exit), or 4 MB behind: write through, in order
    if (s_bAsyncStop || apFile->kPending.size() + auiSize > (4u << 20))
    {
        fwrite(apFile->kPending.data(), 1, apFile->kPending.size(), apFile->pFile);
        apFile->kPending.clear();
        fwrite(apData, 1, auiSize, apFile->pFile);
    }
    else
    {
        if (apFile->kPending.empty())
            apFile->kFirst = std::chrono::steady_clock::now();
        apFile->kPending.append(apData, auiSize);
    }
}

void AsyncPrintf(AsyncFile* apFile, const char* apFormat, ...)
{
    char ac[2048];
    va_list kArgs;
    va_start(kArgs, apFormat);
    int n = vsnprintf(ac, sizeof(ac), apFormat, kArgs);
    va_end(kArgs);
    if (n > 0)
        AsyncWrite(apFile, ac, (size_t)n < sizeof(ac) ? (size_t)n : sizeof(ac) - 1);
}

void AsyncClose(AsyncFile* apFile)
{
    if (!apFile)
        return;
    std::unique_lock<std::mutex> kLock(s_kAsyncMutex);
    s_kAsyncIdleCv.wait(kLock, [apFile] { return !apFile->bBusy; });
    for (size_t i = 0; i < s_kAsyncFiles.size(); i++)
        if (s_kAsyncFiles[i] == apFile)
        {
            s_kAsyncFiles.erase(s_kAsyncFiles.begin() + i);
            break;
        }
    fwrite(apFile->kPending.data(), 1, apFile->kPending.size(), apFile->pFile);
    fclose(apFile->pFile);
    delete apFile;
}
#include "TESShared/Settings/XINISetting.h"
#include <windows.h>
#include <intrin.h>

SettingT<INISettingCollection> iMaxFPS("iMaxFPS:Display", 0);

static LARGE_INTEGER s_kFreq;

static LONGLONG Now()
{
    LARGE_INTEGER k;
    QueryPerformanceCounter(&k);
    return k.QuadPart;
}

#include <algorithm>
#ifdef __SWITCH__
#include "Port/Switch/SwitchPort.h"
#endif
#include "BSShader/BSShaderManager.h"
#include "BSHavok/bhkWorld.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/TESConditionItem.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/TES.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/BSTimer.h"
#include "Oblivion/Interface/FaderManager.h"
#include "RenderThread.h"
#include "BSHavok/bhkCharacterController.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "TESShared/Settings/Setting.h"
#include "TESShared/Renderer.h"
#include "RHI/RHI.h"
#include "BSShader/BSTextureManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptCompiler.h"
namespace ScreenShot { void TakeScreenShot(const char* apFilename); }
#include <psapi.h>
#include <malloc.h>
#include <mmsystem.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "Port/Platform.h"

SettingT<INISettingCollection> bPhysicsInterpolation("bPhysicsInterpolation:HAVOK", true);
SettingT<INISettingCollection> bFPSLog("bFPSLog:General", false);
SettingT<INISettingCollection> iRefreshRateSetting("iRefreshRate:Display", 0);
SettingT<INISettingCollection> sHarnessLoadSave("sHarnessLoadSave:General", "");
SettingT<INISettingCollection> fHarnessQuitAfter("fHarnessQuitAfter:General", 0.0f);
SettingT<INISettingCollection> bHarnessAlwaysActive("bHarnessAlwaysActive:General", false);
SettingT<INISettingCollection> fHarnessTurnRate("fHarnessTurnRate:General", 0.0f);
SettingT<INISettingCollection> fHarnessLoadDelay("fHarnessLoadDelay:General", 1.5f);
SettingT<INISettingCollection> bFPSLogFrames("bFPSLogFrames:General", false);
SettingT<INISettingCollection> bProfilePhases("bProfilePhases:General", false);
SettingT<INISettingCollection> fHarnessMoveSpeed("fHarnessMoveSpeed:General", 0.0f);
SettingT<INISettingCollection> iHarnessCellTest("iHarnessCellTest:General", 0);
SettingT<INISettingCollection> bHarnessGodMode("bHarnessGodMode:General", false);
SettingT<INISettingCollection> sHarnessTour("sHarnessTour:General", "");
SettingT<INISettingCollection> fHarnessTourDwell("fHarnessTourDwell:General", 15.0f);
// Switch: the sampling profiler runs only at this tour stop (1 = the first sHarnessTour entry); 0 samples the whole run.
SettingT<INISettingCollection> iHarnessProfileStop("iHarnessProfileStop:General", 0);
SettingT<INISettingCollection> fHarnessGameHour("fHarnessGameHour:General", -1.0f);
#ifdef VIBLIVION_SDL
SettingT<INISettingCollection> bHarnessPadTest("bHarnessPadTest:General", false);
#endif
// Screenshot times (s, comma-separated) after the harness is running; iHarnessShotMethod 0 = game .bmp, 1 = RHI .png.
SettingT<INISettingCollection> sHarnessShots("sHarnessShots:General", "");
// "seconds:command;..." console commands run in world, e.g. "10:ShowRaceMenu" (menus and features without input).
// Harness-only commands: NextStop (later commands wait for the next tour stop), Shot <name>, Turn <deg>, OpenInventory,
// OpenVideoMenu, ScrollVideoMenu <rows>, WindowMode <0|1>, LogDisplay, CloseMenus, Bloom <0|1>, Mark <label>, Heading
// <deg>, Face <x> <y>, RunScriptFile/Each/Loop <path>, LogPlayerStats, TestCondition <func>, DumpObseCommands <path>,
// Repro <file> (Repro.h).
SettingT<INISettingCollection> sHarnessConsole("sHarnessConsole:General", "");
static ScriptCompiler* s_pHarnessCompiler;
SettingT<INISettingCollection> iHarnessShotMethod("iHarnessShotMethod:General", 0);
#ifdef VIBLIVION_SDL
// Virtual pad steps once running, ';' separated: a button (A B X Y LB RB LT RT LS RS START BACK UP DOWN LEFT RIGHT,
// optional *N; A+B presses two), wait:S, hold:BUTTON:S, stick:L|R:X:Y:S (-1..1, Y up), shot:NAME, log, quit; for setup con:LINE (a
// console line), activate:actor|container|door[:locked] (the nearest in the player's cell) and key:DIK.
SettingT<INISettingCollection> sHarnessPadScript("sHarnessPadScript:General", "");
#include "Oblivion/Interface/GamepadUI.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESScript.h"
#endif

// GameHour (global 0x38) = fHarnessGameHour when >= 0, so runs share a time of day.
static void HarnessSetHour()
{
    if (fHarnessGameHour.uValue.f < 0.0f)
        return;
    TESGlobal* pHour = (TESGlobal*)TESForm::GetFormByNumericID(0x38);
    if (pHour)
        pHour->SetValue(fHarnessGameHour.uValue.f);
}

extern SettingT<GameSettingCollection> fVanityModeAutoDelay;  // AIFormulas.cpp
static int s_iTourStops;  // tour stops begun, for the NextStop console command
static int s_bHarnessInWorld;     // 0 = not in the world, else the tour stop (1 = where the save loads)

void FpsUnlock::Init()
{
    timeBeginPeriod(1);
    QueryPerformanceFrequency(&s_kFreq);
    // VIBLIVION_OPT=Name=0,Name=1: the kill switches, before anything loads
    if (const char* pOpts = getenv("VIBLIVION_OPT"))
    {
        char acOpts[256];
        strncpy(acOpts, pOpts, sizeof(acOpts) - 1);
        acOpts[sizeof(acOpts) - 1] = 0;
        for (char* pTok = strtok(acOpts, ","); pTok; pTok = strtok(0, ","))
            if (char* pEq = strchr(pTok, '='))
            {
                *pEq = 0;
                bool bSet = SetOpt(pTok, atoi(pEq + 1) != 0);
                fprintf(stderr, "opt %s %d: %s\n", pTok, atoi(pEq + 1), bSet ? "set" : "unknown");
            }
    }
}

void FpsUnlock::ApplyPhysicsSettings()
{
    bhkWorld::bFixedStepInterp = bhkWorld::QUpdateType() == 0 && bPhysicsInterpolation.uValue.b;
}

UInt32 FpsUnlock::QRefreshRate(UInt32 auiWidth, UInt32 auiHeight)
{
    UInt32 uiwanted = iRefreshRateSetting.uValue.u;
    if (!uiwanted)
        return 0;
#ifdef VIBLIVION_SDL
    return port::HasDisplayMode(auiWidth, auiHeight, uiwanted) ? uiwanted : 0;
#else
    DEVMODEA kmode;
    memset(&kmode, 0, sizeof(kmode));
    kmode.dmSize = sizeof(kmode);
    for (DWORD i = 0; EnumDisplaySettingsA(0, i, &kmode); i++)
    {
        if (kmode.dmPelsWidth == auiWidth && kmode.dmPelsHeight == auiHeight && kmode.dmDisplayFrequency == uiwanted)
            return uiwanted;
    }
    return 0;
#endif
}

void FpsUnlock::LimitFrame()
{
    static LONGLONG s_iNext;
    UInt32 uiFps = iMaxFPS.uValue.u;
    if (!uiFps && !Renderer::QPresentInterval() && Tile::GetMenuByClass(Interface::eMainMenu) && !Tile::GetMenuByClass(Interface::eLoadingMenu))
        uiFps = 120;
    if (!uiFps || uiFps > 1000)
    {
        s_iNext = 0;
        return;
    }
    if (!s_kFreq.QuadPart && !QueryPerformanceFrequency(&s_kFreq))
        return;
    LONGLONG iPeriod = s_kFreq.QuadPart / uiFps;
    LONGLONG inow = Now();
    // First frame or over a period behind (load, hitch): restart the schedule rather than catch up.
    if (!s_iNext || inow - s_iNext > iPeriod)
    {
        s_iNext = inow + iPeriod;
        return;
    }
    for (;;)
    {
        LONGLONG iremain = s_iNext - Now();
        if (iremain <= 0)
            break;
        double fms = (double)iremain * 1000.0 / (double)s_kFreq.QuadPart;
        if (fms > 2.0)
            Sleep((DWORD)(fms - 1.5));  // coarse wait, leaves ~1.5 ms for the spin
        else
            _mm_pause();
    }
    s_iNext += iPeriod;
}

void FpsUnlock::FrameStats(float afGameDelta, UInt32 auiPhysicsSteps)
{
    static LONGLONG s_iWindowStart, s_iLast;
    static UInt32 s_uiFrames, s_uiSteps;
    static double s_fGameTime, s_fMaxFrameMs;
    static AsyncFile* s_pLog;
    static AsyncFile* s_pFrames;
    static LONGLONG s_iFirst, s_iPrevF;
    if (bFPSLogFrames.uValue.b && s_kFreq.QuadPart)
    {
        LONGLONG inowF = Now();
        if (!s_pFrames)
        {
            s_pFrames = AsyncOpen("FPSFrames.csv", "w");
            AsyncPrintf(s_pFrames, "t_ms,frame_ms,in_world\n");
            s_iFirst = inowF;
        }
        else if (s_iPrevF)
            AsyncPrintf(s_pFrames, "%.3f,%.4f,%d\n", (double)(inowF - s_iFirst) * 1000.0 / (double)s_kFreq.QuadPart,
                        (double)(inowF - s_iPrevF) * 1000.0 / (double)s_kFreq.QuadPart, (int)s_bHarnessInWorld);
        s_iPrevF = inowF;
    }
    if (!bFPSLog.uValue.b || !s_kFreq.QuadPart)
        return;
    LONGLONG inow = Now();
    if (!s_iWindowStart)
    {
        s_iWindowStart = s_iLast = inow;
        return;
    }
    double fframeMs = (double)(inow - s_iLast) * 1000.0 / (double)s_kFreq.QuadPart;
    s_iLast = inow;
    if (fframeMs > s_fMaxFrameMs)
        s_fMaxFrameMs = fframeMs;
    s_uiFrames++;
    s_uiSteps += auiPhysicsSteps;
    s_fGameTime += afGameDelta;
    double freal = (double)(inow - s_iWindowStart) / (double)s_kFreq.QuadPart;
    if (freal < 2.0)
        return;
    if (!s_pLog)
        s_pLog = AsyncOpen("FPSUnlock.log", "w");
    if (s_pLog)
    {
        PROCESS_MEMORY_COUNTERS_EX kMem = {sizeof(kMem)};
        GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&kMem, sizeof(kMem));
        AsyncPrintf(s_pLog,
                    "fps %7.1f | avg %6.2f ms max %7.2f ms | physics %6.1f steps/s (step %.4f s, interp %d) | "
                    "game/real time %.3f"
                    " | mem %u MB private, %u MB peak working set\n",
                    s_uiFrames / freal, freal * 1000.0 / s_uiFrames, s_fMaxFrameMs, s_uiSteps / freal,
                    bhkWorld::QFixedStep(), (int)bhkWorld::bFixedStepInterp, s_fGameTime / freal,
                    (unsigned)(kMem.PrivateUsage >> 20), (unsigned)(kMem.PeakWorkingSetSize >> 20));
    }
    s_iWindowStart = inow;
    s_uiFrames = s_uiSteps = 0;
    s_fGameTime = s_fMaxFrameMs = 0.0;
}

// ---- test harness ---------------------------------------------------------------------------------------------

// Written at once, not through AsyncFile: the QA shim starts its input script when it reads "in world" here.
// Switch: via the log writer; an open and close per line stalls on SD.
static void HarnessLog(const char* apMessage)
{
#ifdef __SWITCH__
    char acLine[0x480];
    double fTime = (double)Now() / (double)s_kFreq.QuadPart;
    int n = snprintf(acLine, sizeof(acLine), "%.3f %s\n", fTime, apMessage);
    if (n >= (int)sizeof(acLine))
    {
        std::string kLong(n + 1, 0);
        snprintf(&kLong[0], kLong.size(), "%.3f %s\n", fTime, apMessage);
        port::nx::LogWrite(port::nx::LOG_HARNESS, kLong.data(), (unsigned long)n);
    }
    else if (n > 0)
        port::nx::LogWrite(port::nx::LOG_HARNESS, acLine, (unsigned long)n);
#else
    FILE* pLog = fopen("Harness.log", "a");
    if (pLog)
    {
        fprintf(pLog, "%.3f %s\n", (double)Now() / (double)s_kFreq.QuadPart, apMessage);
        fclose(pLog);
    }
#endif
}

SettingT<INISettingCollection> bHarnessConsoleLog("bHarnessConsoleLog:General", false);

void FpsUnlock::HarnessConsoleLine(const char* apFormat, va_list aArgs)
{
    if (!bHarnessConsoleLog.uValue.b)
        return;
    char acLine[0x400] = "con: ";
    _vsnprintf(acLine + 5, sizeof(acLine) - 6, apFormat, aArgs);
    acLine[sizeof(acLine) - 1] = 0;
    HarnessLog(acLine);
}

// RunScriptFile keeps each script for later ones to call and runs the last once; RunScriptEach runs each on compile.
static Script* s_pLoopScript;          // RunScriptLoop: run every frame with its own locals
static ScriptLocals* s_pLoopLocals;

static void HarnessRunScriptFile(const char* apPath, bool abEach = false, bool abLoop = false)
{
    FILE* pFile = fopen(apPath, "rb");
    if (!pFile)
    {
        HarnessLog("RunScriptFile: cannot open file");
        return;
    }
    fseek(pFile, 0, SEEK_END);
    long iSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    char* pRaw = new char[iSize + 1];
    pRaw[fread(pRaw, 1, iSize, pFile)] = 0;
    fclose(pFile);
    // the compiler ends lines at CR
    char* pText = new char[2 * iSize + 1];
    char* pOut = pText;
    for (const char* p = pRaw; *p; p++)
    {
        if (*p == '\n' && (p == pRaw || p[-1] != '\r'))
            *pOut++ = '\r';
        *pOut++ = *p;
    }
    *pOut = 0;
    delete[] pRaw;

    if (!s_pHarnessCompiler)
        s_pHarnessCompiler = new ScriptCompiler;
    Script* pLast = 0;
    for (char* pChunk = pText; pChunk && *pChunk;)
    {
        char* pEnd = strstr(pChunk, "\n;;");
        if (pEnd)
            *pEnd = 0;
        Script* pScript = new Script;
        pScript->SetText(pChunk);
        char acMsg[160];
        if (s_pHarnessCompiler->CompileText(pScript) && pScript->GetHeader()->dataSize)
        {
            const char* pName = pChunk + strspn(pChunk, " \t\r\n");
            char acName[64] = {};
            if (!_strnicmp(pName, "scn ", 4) || !_strnicmp(pName, "scriptname ", 11))
                sscanf(strchr(pName, ' '), " %63s", acName);
            if (acName[0])
                TESForm::allFormsByEditorID.SetAt(_strdup(acName), pScript);
            _snprintf(acMsg, sizeof(acMsg) - 1, "RunScriptFile: compiled %s (%u bytes)", acName, pScript->GetHeader()->dataSize);
            pLast = pScript;
        }
        else if (abEach)
        {
            const char* pName = pChunk + strspn(pChunk, " \t\r\n");
            char acName[64] = {};
            sscanf(pName, "%*s %63s", acName);
            _snprintf(acMsg, sizeof(acMsg) - 1, "RunScriptEach: compile failed %s", acName);
            pLast = 0;
        }
        else
        {
            _snprintf(acMsg, sizeof(acMsg) - 1, "RunScriptFile: compile failed");
            pEnd = 0;
            pLast = 0;   // don't run an earlier script in its place
        }
        acMsg[sizeof(acMsg) - 1] = 0;
        if (!abEach || !pLast)
            HarnessLog(acMsg);
        if (abEach && pLast)
        {
            pLast->Run(pPlayer, 0, 0, false);
            pLast = 0;
        }
        pChunk = pEnd ? pEnd + 3 : 0;
    }
    delete[] pText;
    if (pLast && abLoop)
    {
        s_pLoopScript = pLast;
        s_pLoopLocals = pLast->CloneLocals();
    }
    else if (pLast)
        pLast->Run(pPlayer, 0, 0, false);
}

static volatile LONG s_aiAudio[FpsUnlock::AUDIO_EVENTS];

void FpsUnlock::CountAudio(AudioEvent aeEvent)
{
    InterlockedIncrement(&s_aiAudio[aeEvent]);
}

// Quits as the window's close button does; the window's handler sets Main::bQuitGame.
static void HarnessQuit()
{
    char acAudio[200];
#ifdef VIBLIVION_SDL
    UInt32 uiBackendErrors = port::AudioErrorCount();
#else
    UInt32 uiBackendErrors = 0;
#endif
    sprintf(acAudio, "audio created %d loadfail %d played %d playfail %d voices %d music %d musicfail %d backenderr %u",
        (int)s_aiAudio[FpsUnlock::AUDIO_CREATED], (int)s_aiAudio[FpsUnlock::AUDIO_LOAD_FAILED], (int)s_aiAudio[FpsUnlock::AUDIO_PLAYED],
        (int)s_aiAudio[FpsUnlock::AUDIO_PLAY_FAILED], (int)s_aiAudio[FpsUnlock::AUDIO_VOICE], (int)s_aiAudio[FpsUnlock::AUDIO_MUSIC_OPENED],
        (int)s_aiAudio[FpsUnlock::AUDIO_MUSIC_FAILED], uiBackendErrors);
    HarnessLog(acAudio);
#ifdef VIBLIVION_SDL
    double fAvg, fMax;
    UInt32 uiCalls;
    port::PumpStats(fAvg, fMax, uiCalls);
    char acMsg[128];
    sprintf(acMsg, "pump avg %.1f us max %.1f us calls %u", fAvg, fMax, uiCalls);
    HarnessLog(acMsg);
    port::RequestQuit();
#else
    PostMessageA((HWND)appMain->GetWindow(), WM_CLOSE, 0, 0);  // WM_DESTROY sets Main::bQuitGame
#endif
}

static LONGLONG s_aiSub[FpsUnlock::SUB_COUNT], s_iSubLast;
static UInt32 s_auiSubCount[FpsUnlock::SUBC_COUNTERS];
static bool s_bSubUsed;

void FpsUnlock::SubMark(int aiSection)
{
    if (!bProfilePhases.uValue.b || !s_kFreq.QuadPart)
        return;
    LONGLONG inow = Now();
    if (aiSection >= 0 && aiSection < SUB_COUNT && s_iSubLast)
        s_aiSub[aiSection] += inow - s_iSubLast;
    s_iSubLast = inow;
    s_bSubUsed = true;
}

void FpsUnlock::SubCount(int aiCounter)
{
    if (aiCounter >= 0 && aiCounter < SUBC_COUNTERS)
        s_auiSubCount[aiCounter]++;
}

static void WriteSections(LONGLONG aiFrameEnd)
{
    static AsyncFile* s_pFile;
    if (!s_bSubUsed)
        return;
    s_bSubUsed = false;
    if (!s_pFile)
    {
        s_pFile = AsyncOpen("FPSSections.csv", "w");
        if (!s_pFile)
            return;
        AsyncPrintf(s_pFile, "%s",
                    "t_ms,postprocess,detach,distant,loadcell,attach,havok,quest,textures,water,lodterrain,celldata,"
                    "land,pathgrid,extwater,cells_sync,cells_attach\n");
    }
    double fscale = 1000.0 / (double)s_kFreq.QuadPart;
    char ac[1024];
    int n = snprintf(ac, sizeof(ac), "%.3f", (double)aiFrameEnd * fscale);
    for (int i = 0; i < FpsUnlock::SUB_COUNT && n < (int)sizeof(ac); i++)
        n += snprintf(ac + n, sizeof(ac) - n, ",%.3f", (double)s_aiSub[i] * fscale);
    for (int i = 0; i < FpsUnlock::SUBC_COUNTERS && n < (int)sizeof(ac); i++)
        n += snprintf(ac + n, sizeof(ac) - n, ",%u", s_auiSubCount[i]);
    if (n < (int)sizeof(ac) - 1)
        ac[n++] = '\n';
    AsyncWrite(s_pFile, ac, (size_t)(n < (int)sizeof(ac) ? n : (int)sizeof(ac) - 1));
    memset(s_aiSub, 0, sizeof(s_aiSub));
    memset(s_auiSubCount, 0, sizeof(s_auiSubCount));
    s_iSubLast = 0;
}

SettingT<INISettingCollection> bShowStats("bShowStats:Display", false);
// Stats go to the log only: the on-screen text rebuilds UI nodes each second, which skews scene-graph studies.
SettingT<INISettingCollection> bStatsLogOnly("bStatsLogOnly:Display", false);
bool FpsUnlock::QShowStats() { return bShowStats.uValue.b; }
bool FpsUnlock::bOptRenderThread = true;
bool FpsUnlock::bOptLandFuse = true;
bool FpsUnlock::bOptLandFuseAlpha = true;
bool FpsUnlock::bOptLandFusePoint = true;
bool FpsUnlock::bOptPassCache = true;
bool FpsUnlock::bOptSndPf = true;
bool FpsUnlock::bOptFaceMut = true;
static struct
{
    const char* pName;
    bool* pFlag;
} s_akOpts[] = {
    {"RenderThread", &FpsUnlock::bOptRenderThread}, {"LandFuse", &FpsUnlock::bOptLandFuse},
    {"LandFuseA", &FpsUnlock::bOptLandFuseAlpha},   {"LandFuseP", &FpsUnlock::bOptLandFusePoint},
    {"PassCache", &FpsUnlock::bOptPassCache},       {"SndPf", &FpsUnlock::bOptSndPf},
    {"FaceMut", &FpsUnlock::bOptFaceMut},
};
bool FpsUnlock::SetOpt(const char* apName, bool abOn)
{
    for (auto& k : s_akOpts)
        if (!_stricmp(k.pName, apName))
        {
            *k.pFlag = abOn;
            return true;
        }
    return false;
}
static LONGLONG s_aiStatPhase[8];
static UInt32 s_uiStatFrames;
static LONGLONG s_iSubmit, s_iSubmitStart;   // draw submission, main thread
static LONGLONG s_iSubmitFrame;  // this frame's, for FPSPhases.csv
static UInt32 s_uiSubmitViews;
static int s_iSubmitDepth;
static LONGLONG s_aiAiPart[6], s_iAiLast;   // "ai" phase parts since the phase began

void FpsUnlock::AiMark(int aiPart)
{
    if (!bShowStats.uValue.b || !s_kFreq.QuadPart || aiPart < 0 || aiPart > 5)
        return;
    LONGLONG i = Now();
    if (aiPart > 0 && s_iAiLast)
        s_aiAiPart[aiPart] += i - s_iAiLast;
    s_iAiLast = i;
}

void FpsUnlock::SubmitTime(bool abBegin)
{
    if (!bShowStats.uValue.b || !s_kFreq.QuadPart)
        return;
    if (abBegin)
    {
        if (s_iSubmitDepth++ == 0)
        {
            s_iSubmitStart = Now();
            s_uiSubmitViews++;
        }
    }
    else if (s_iSubmitDepth > 0 && --s_iSubmitDepth == 0)
    {
        LONGLONG i = Now() - s_iSubmitStart;
        s_iSubmit += i;
        s_iSubmitFrame += i;
    }
}

void FpsUnlock::ProfMark(int aiMark)
{
    static LONGLONG s_aiMarks[9];
    static AsyncFile* s_pPhases;
    if ((!bProfilePhases.uValue.b && !bShowStats.uValue.b) || !s_kFreq.QuadPart || aiMark < 0 || aiMark > 8)
        return;
    s_aiMarks[aiMark] = Now();
    if (aiMark != 8 || !s_aiMarks[0])
        return;
    if (bShowStats.uValue.b)
    {
        for (int i = 1; i <= 8; i++)
        {
            LONGLONG iprev = s_aiMarks[i - 1] ? s_aiMarks[i - 1] : s_aiMarks[0];
            LONGLONG icur = s_aiMarks[i] ? s_aiMarks[i] : iprev;
            s_aiStatPhase[i - 1] += icur - iprev;
        }
        s_uiStatFrames++;
    }
    if (!bProfilePhases.uValue.b)
    {
        for (int i = 0; i <= 8; i++)
            s_aiMarks[i] = 0;
        return;
    }
    if (!s_pPhases)
    {
        s_pPhases = AsyncOpen("FPSPhases.csv", "w");
        if (!s_pPhases)
            return;
        AsyncPrintf(s_pPhases, "t_ms,in_world,io,pre,ai,trees,grid,anim,ui,render,submit\n");
    }
    double fscale = 1000.0 / (double)s_kFreq.QuadPart;
    char ac[512];
    int n = snprintf(ac, sizeof(ac), "%.3f,%d", (double)s_aiMarks[8] * fscale, (int)s_bHarnessInWorld);
    for (int i = 1; i <= 8; i++)
    {
        // start mark skipped this frame (early return): count from the previous mark
        LONGLONG iprev = s_aiMarks[i - 1] ? s_aiMarks[i - 1] : s_aiMarks[0];
        LONGLONG icur = s_aiMarks[i] ? s_aiMarks[i] : iprev;
        n += snprintf(ac + n, sizeof(ac) - n, ",%.3f", (double)(icur - iprev) * fscale);
    }
    n += snprintf(ac + n, sizeof(ac) - n, ",%.3f\n",
                  (double)s_iSubmitFrame * fscale);  // inside render; 0 without bShowStats
    AsyncWrite(s_pPhases, ac, (size_t)(n < (int)sizeof(ac) ? n : (int)sizeof(ac) - 1));
    s_iSubmitFrame = 0;
    WriteSections(s_aiMarks[8]);
    for (int i = 0; i <= 8; i++)
        s_aiMarks[i] = 0;
}

extern SettingT<INISettingCollection> iSceneScale;   // BSTextureManager.cpp
extern int g_iSceneScaleDynamic;

// Adaptive resolution (GPU-bound) and LOD fade (CPU-bound, ini only) only lower the user's values, never write them.
SettingT<INISettingCollection> bAdaptiveResolution("bAdaptiveResolution:Display",
#ifdef __SWITCH__
    true);
#else
    false);
#endif
SettingT<INISettingCollection> fAdaptiveTargetFPS("fAdaptiveTargetFPS:Display", 0.0f);   // 0: iMaxFPS, else 60
SettingT<INISettingCollection> iAdaptiveMinScale("iAdaptiveMinScale:Display", 60);

int FpsUnlock::ClampSceneScale(int aiScale)
{
    // 100 at most: the image-space chain assumes a scene no larger than the screen.
    return aiScale <= 0 || aiScale > 100 ? 100 : aiScale < 50 ? 50 : aiScale;
}

static int SceneScale()
{
    return FpsUnlock::ClampSceneScale(g_iSceneScaleDynamic ? g_iSceneScaleDynamic : iSceneScale.uValue.i);
}

void FpsUnlock::SceneTargetSize(UInt32& auiWidth, UInt32& auiHeight, int aiScale)
{
    int iScale = aiScale ? ClampSceneScale(aiScale) : SceneScale();
    if (iScale == 100)
        return;
    auiWidth = (auiWidth * iScale / 100 + 7) & ~7u;
    auiHeight = (auiHeight * iScale / 100 + 7) & ~7u;
}

bool FpsUnlock::QSceneScaled()
{
    return SceneScale() != 100;
}

void FpsUnlock::FreeSceneTarget(int aiScale)
{
    NiRenderTargetGroup* pGroup = NiRenderer::GetRenderer() ? NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup() : 0;
    if (!pGroup || !BSShaderManager::pTextureManager || ClampSceneScale(aiScale) == 100)
        return;   // at 100% the pool's screen-sized targets are shared
    UInt32 uiW = pGroup->GetWidth(0), uiH = pGroup->GetHeight(0);
    SceneTargetSize(uiW, uiH, aiScale);
    BSShaderManager::pTextureManager->FreeUnusedSized(uiW, uiH);
}

// Once a second, from the frame and GPU wait times since the last check.
static void UpdateAdaptive()
{
    static LONGLONG s_iStart;
    static uint64_t s_uiPresents;
    static double s_fGpuWait;
    static int s_iCalm;
    bool bScaling = bAdaptiveResolution.uValue.b;
    if (!bScaling && g_iSceneScaleDynamic)
    {
        RenderThreadTouch(RT_TOUCH_GENERAL);  // the render thread reads the scale and uses the pool this trims
        int iOld = g_iSceneScaleDynamic;
        g_iSceneScaleDynamic = 0;
        FpsUnlock::FreeSceneTarget(iOld);
    }
    if (!bScaling || !s_kFreq.QuadPart)
    {
        s_iStart = 0;
        return;
    }
    LONGLONG iNow = Now();
    if (!s_iStart)
    {
        s_iStart = iNow;
        rhi::GetFrameTotals(s_uiPresents, s_fGpuWait);
        return;
    }
    double fSpanMs = (double)(iNow - s_iStart) * 1000.0 / (double)s_kFreq.QuadPart;
    if (fSpanMs < 1000.0)
        return;
    uint64_t uiPresents;
    double fGpuWait;
    rhi::GetFrameTotals(uiPresents, fGpuWait);
    uint64_t n = uiPresents - s_uiPresents;
    double fFrameMs = n ? fSpanMs / (double)n : fSpanMs;
    double fWaitMs = n ? (fGpuWait - s_fGpuWait) / (double)n : 0.0;
    s_iStart = iNow;
    s_uiPresents = uiPresents;
    s_fGpuWait = fGpuWait;
    float fFps = fAdaptiveTargetFPS.uValue.f > 0.0f ? fAdaptiveTargetFPS.uValue.f : iMaxFPS.uValue.u ? (float)iMaxFPS.uValue.u : 60.0f;
    float fTarget = 1000.0f / fFps + 0.3f;   // a frame that just makes its interval is not over
    bool bOver = fFrameMs > fTarget * 1.04f;
    bool bGpuBound = fWaitMs > 2.0;
    if (bScaling)
    {
        // GPU-bound: 5% smaller per second; 5% larger after two seconds of an idle GPU (CPU-bound or fast); the user's scale is the ceiling.
        int iUser = FpsUnlock::ClampSceneScale(iSceneScale.uValue.i);
        int iScale = g_iSceneScaleDynamic ? g_iSceneScaleDynamic : iUser;
        int iNew = iScale;
        if (bOver && bGpuBound)
        {
            iNew = iScale - 5;
            s_iCalm = 0;
        }
        else if (fWaitMs < 0.5 && ++s_iCalm >= 2)
        {
            iNew = iScale + 5;
            s_iCalm = 0;
        }
        else if (fWaitMs >= 0.5)
            s_iCalm = 0;
        int iMin = FpsUnlock::ClampSceneScale(iAdaptiveMinScale.uValue.i);
        iNew = iNew < iMin ? iMin : iNew > iUser ? iUser : iNew;
        if (iNew != iScale)
        {
            // Not the setting, so the ini keeps the user's value; the old size's spare target is freed.
            RenderThreadTouch(RT_TOUCH_GENERAL);  // the render thread reads the scale and uses the pool
            g_iSceneScaleDynamic = iNew;
            FpsUnlock::FreeSceneTarget(iScale);
        }
    }
}

void FpsUnlock::DrawStats()
{
    UpdateAdaptive();
    enum
    {
        kLines = 5
    };
    static char s_aacLine[kLines][160];
    static bool s_bShown;
    static LONGLONG s_iLast, s_iWindow;
    static UInt32 s_uiFrames;
    static double s_fMaxMs;
    static float s_afMs[512];   // this window's frame times, for the percentiles
#ifdef VIBLIVION_SDL
    static bool s_bCombo;
    port::XPadState kPad;
    bool bCombo = port::InputPollXPad(0, kPad) && (kPad.usButtons & 0x0320) == 0x0320;   // LB, RB, Back
    if (bCombo && !s_bCombo)
        bShowStats.uValue.b = !bShowStats.uValue.b;
    s_bCombo = bCombo;
#endif
    if (!s_kFreq.QuadPart)
        return;
    LONGLONG iNow = Now();
    double fScale = 1000.0 / (double)s_kFreq.QuadPart;
    if (s_iLast)
    {
        double fMs = (double)(iNow - s_iLast) * fScale;
        if (fMs > s_fMaxMs)
            s_fMaxMs = fMs;
        if (s_uiFrames < sizeof(s_afMs) / sizeof(s_afMs[0]))
            s_afMs[s_uiFrames] = (float)fMs;
        s_iWindow += iNow - s_iLast;
        s_uiFrames++;
    }
    s_iLast = iNow;
    if (!bShowStats.uValue.b)
    {
        if (s_bShown)
        {
            bStatsPrinting = true;
            for (int i = 0; i < kLines; i++)
                Interface::Print("", 24.0f, 40.0f + 24.0f * i, 1, -1);
            bStatsPrinting = false;
            s_bShown = false;
        }
        s_iWindow = 0;
        s_uiFrames = 0;
        s_fMaxMs = 0;
        return;
    }
    if (!s_bShown || (double)s_iWindow * fScale >= 1000.0)
    {
        if (!s_bShown)
        {
            memset(s_aiStatPhase, 0, sizeof(s_aiStatPhase));
            s_uiStatFrames = 0;
            rhi::TakeFrameStats();
            strcpy(s_aacLine[0], "stats: measuring");
            for (int i = 1; i < kLines; i++)
                s_aacLine[i][0] = 0;
        }
        else
        {
            double fAvg = s_uiFrames ? (double)s_iWindow * fScale / s_uiFrames : 0.0;
            // p95/p99 and frames over one 60 Hz interval (missed vsyncs) catch stutter the average hides
            UInt32 uiN = s_uiFrames < sizeof(s_afMs) / sizeof(s_afMs[0]) ? s_uiFrames : sizeof(s_afMs) / sizeof(s_afMs[0]);
            std::sort(s_afMs, s_afMs + uiN);
            UInt32 uiMissed = 0;
            for (UInt32 i = 0; i < uiN; i++)
                uiMissed += s_afMs[i] > 17.5f;
            float fP95 = uiN ? s_afMs[(uiN * 95) / 100 < uiN ? (uiN * 95) / 100 : uiN - 1] : 0.0f;
            float fP99 = uiN ? s_afMs[(uiN * 99) / 100 < uiN ? (uiN * 99) / 100 : uiN - 1] : 0.0f;
            sprintf(s_aacLine[0], "%.0f fps  %.1f ms  worst %.1f ms  p95 %.1f  p99 %.1f  missed %u", fAvg > 0 ? 1000.0 / fAvg : 0.0, fAvg,
                s_fMaxMs, fP95, fP99, uiMissed);
            if (bAdaptiveResolution.uValue.b)
                sprintf(s_aacLine[0] + strlen(s_aacLine[0]), "  resolution %d%%", SceneScale());
            double af[8] = {};
            for (int i = 0; i < 8; i++)
                af[i] = s_uiStatFrames ? (double)s_aiStatPhase[i] * fScale / s_uiStatFrames : 0.0;
            double fSubmit = s_uiStatFrames ? (double)s_iSubmit * fScale / s_uiStatFrames : 0.0;
            double fViews = s_uiStatFrames ? (double)s_uiSubmitViews / s_uiStatFrames : 0.0;
            sprintf(s_aacLine[1],
                    "cpu ms  io %.1f  pre %.1f  ai %.1f  trees %.1f  grid %.1f  anim %.1f  ui %.1f  render %.2f  "
                    "submit %.2f in %.1f views",
                    af[0], af[1], af[2], af[3], af[4], af[5], af[6], af[7], fSubmit, fViews);
            s_iSubmit = 0;
            s_uiSubmitViews = 0;
            if (s_bHarnessInWorld && s_uiStatFrames)
            {
                double f = fScale / s_uiStatFrames;
                fprintf(stderr, "stats: ai split  animations %.1f  audio %.1f  scripts %.1f  process lists %.1f  player %.1f\n",
                    s_aiAiPart[1] * f, s_aiAiPart[2] * f, s_aiAiPart[3] * f, s_aiAiPart[4] * f, s_aiAiPart[5] * f);
            }
            memset(s_aiAiPart, 0, sizeof(s_aiAiPart));
            rhi::FrameStats k = rhi::TakeFrameStats();
            double fN = k.uiFrames ? (double)k.uiFrames : 1.0;
            int n = sprintf(s_aacLine[2], "gpu wait %.1f ms  present %.1f ms  %u draws  %u pipelines  vram %llu MB",
                k.fFenceMs / fN, k.fPresentMs / fN, (UInt32)(k.uiDraws / fN), k.uiPipelines,
                (unsigned long long)(k.uiDeviceBytes >> 20));
            n += sprintf(s_aacLine[2] + n, "  %u passes  %u transitions", (UInt32)(k.uiPasses / fN),
                (UInt32)(k.uiTransitions / fN));
            if (k.uiGpuFrames)
                n += sprintf(s_aacLine[2] + n, "  gpu busy %.1f ms", k.fGpuMs / k.uiGpuFrames);
            if (k.fGpuP95Ms > 0)
                sprintf(s_aacLine[2] + n, " p95 %.1f", k.fGpuP95Ms);
            // who waits on whom: the worker's frame split into waiting for the stream, acquiring and the rest, its
            // CPU time (less than busy when another thread shares its core); the main thread blocked at iRHIQueueDepth
            sprintf(s_aacLine[4],
                    "threads ms  worker %.1f: idle %.1f acquire %.1f busy %.1f cpu %.2f  main cpu %.2f throttle %.1f  "
                    "queued %.2f",
                    k.fWorkerWallMs / fN, k.fWorkerIdleMs / fN, k.fAcquireMs / fN,
                    (k.fWorkerWallMs - k.fWorkerIdleMs - k.fAcquireMs) / fN, k.fWorkerCpuMs / fN, k.fMainCpuMs / fN,
                    k.fMainThrottleMs / fN, k.uiQueueDepthSum / fN);
#ifdef VIBLIVION_SDL
            port::SystemStatsLine(s_aacLine[3], sizeof(s_aacLine[3]));
#endif
            if (s_bHarnessInWorld ||
                bStatsLogOnly.uValue.b)  // benchmark and log-only runs report over the console (nxlink)
            {
                // one write: each stderr write is a socket call over nxlink (~1 ms on the Switch)
                std::string kOut;
                for (int i = 0; i < kLines; i++)
                {
                    kOut += "stats: ";
                    kOut += s_aacLine[i];
                    kOut += '\n';
                }
                fwrite(kOut.data(), 1, kOut.size(), stderr);
            }
        }
        memset(s_aiStatPhase, 0, sizeof(s_aiStatPhase));
        s_uiStatFrames = 0;
        s_iWindow = 0;
        s_uiFrames = 0;
        s_fMaxMs = 0;
        s_bShown = true;
    }
    if (bStatsLogOnly.uValue.b)
        return;
    bStatsPrinting = true;
    for (int i = 0; i < kLines; i++)
        Interface::Print(s_aacLine[i], 24.0f, 40.0f + 24.0f * i, 1, -1);
    bStatsPrinting = false;
}

bool FpsUnlock::bStatsPrinting;

// sHarnessConsole as written in the ini: the game reads string settings into 256 bytes
static char s_acHarnessConsole[0x8000];
static const char* HarnessConsoleText()
{
    static bool s_bRead;   // once: an empty setting would otherwise go back to the ini (a file stat) every frame
    if (!s_bRead)
    {
        s_bRead = true;
        GetPrivateProfileStringA("General", "sHarnessConsole", "", s_acHarnessConsole, sizeof(s_acHarnessConsole),
            SettingT<INISettingCollection>::stCollection.pSettingFile);
        if (!s_acHarnessConsole[0])
            strncpy(s_acHarnessConsole, sHarnessConsole.uValue.str ? sHarnessConsole.uValue.str : "", sizeof(s_acHarnessConsole) - 1);
    }
    return s_acHarnessConsole;
}

static void HarnessLogPos()
{
    if (!pPlayer)
        return;
    NiPoint3 kpos = pPlayer->GetLocationOnReference();
    TESObjectCELL* pcell = pPlayer->GetParentCell();
    char acMsg[200];
    _snprintf(acMsg, sizeof(acMsg) - 1, "player at %.0f %.0f %.0f (cell %d,%d) heading %.0f", kpos.x, kpos.y, kpos.z,
        (int)floorf(kpos.x / 4096.0f), (int)floorf(kpos.y / 4096.0f), pPlayer->GetHeading() * 57.29578f);
    acMsg[sizeof(acMsg) - 1] = 0;
    HarnessLog(acMsg);
}

bool FpsUnlock::QAlwaysActive()
{
    return bHarnessAlwaysActive.uValue.b;
}

#ifdef VIBLIVION_SDL
static char s_acHarnessShot[80];
static bool s_bHarnessShotPending;

const char* FpsUnlock::QHarnessShot()
{
    if (!s_bHarnessShotPending)
        return 0;
    s_bHarnessShotPending = false;
    return s_acHarnessShot;
}

// SDL_GameControllerButton values.
static const struct { const char* pName; int iButton; } s_akPadNames[] = {
    { "A", 0 }, { "B", 1 }, { "X", 2 }, { "Y", 3 }, { "BACK", 4 }, { "START", 6 }, { "LS", 7 }, { "RS", 8 },
    { "LB", 9 }, { "RB", 10 }, { "UP", 11 }, { "DOWN", 12 }, { "LEFT", 13 }, { "RIGHT", 14 } };

// The triggers are axes; -1 for a name that is neither.
static int PadButton(const char* apName, bool& abTrigger)
{
    abTrigger = !_stricmp(apName, "LT") || !_stricmp(apName, "RT");
    if (abTrigger)
        return !_stricmp(apName, "LT") ? 4 : 5;   // SDL_CONTROLLER_AXIS_TRIGGERLEFT/RIGHT
    for (UInt32 i = 0; i < sizeof(s_akPadNames) / sizeof(s_akPadNames[0]); i++)
    {
        if (!_stricmp(apName, s_akPadNames[i].pName))
            return s_akPadNames[i].iButton;
    }
    return -1;
}

static void PadSet(int aiButton, bool abTrigger, bool abDown)
{
    if (abTrigger)
        port::InputVirtualPadAxis(aiButton, abDown ? 32767 : -32768);
    else
        port::InputVirtualPadButton(aiButton, abDown);
}

// One pass over a chord's scan codes: 0 modifiers down, 1 other keys typed, 2 other keys held for a poll, 3 modifiers
// up. Modifiers go through the key buffer as typed, so the menus see them (InterfaceManager::iModifierKeys).
static void HarnessChord(const char* apKeys, int aiPass)
{
    const char* part = apKeys;
    while (part && *part)
    {
        char* end = nullptr;
        unsigned long scan = strtoul(part, &end, 16);
        if (end == part || scan > 255)
            break;
        const bool modifier =
            scan == 0x1D || scan == 0x9D || scan == 0x2A || scan == 0x36 || scan == 0x38 || scan == 0xB8;
        if (modifier && (aiPass == 0 || aiPass == 3))
            port::InputVirtualKeyEvent((UInt8)scan, aiPass == 0);
        else if (!modifier && (aiPass == 1 || aiPass == 2))
            port::InputVirtualKey((UInt8)scan, aiPass == 1);
        if (*end != '+')
            break;
        part = end + 1;
    }
}

static void HarnessQuit();

// Runs sHarnessPadScript, one step at a time; each press is held 0.1 s and given 0.4 s to settle before the focus
// is logged.
static void HarnessPadScript(LONGLONG aiNow)
{
    static const char* s_pNext;
    static LONGLONG s_iUntil;
    static int s_iButton = -1, s_iButton2 = -1, s_iRepeat;   // s_iButton2: the second of A+B
    static bool s_bTrigger, s_bTrigger2, s_bReleased, s_bStarted;
    static char s_acStep[64];
    static int s_aiStick[2] = { -1, -1 };
    static char s_acFileScript[16384];   // @FILE: the steps from a file (INI values are short)
    static int s_iMouseStage, s_iMouseDown;  // a modified click: modifiers down, then the button, then modifiers up
    static char s_acMouseKeys[32];
    const char* pScript = sHarnessPadScript.uValue.str;
    if (!pScript || !*pScript)
        return;
    if (*pScript == '@')
    {
        if (!s_acFileScript[0])
        {
            FILE* pFile = fopen(pScript + 1, "rb");
            size_t uiRead = pFile ? fread(s_acFileScript, 1, sizeof(s_acFileScript) - 1, pFile) : 0;
            s_acFileScript[uiRead] = 0;
            for (size_t i = 0; i < uiRead; i++)
            {
                if (s_acFileScript[i] == '\r' || s_acFileScript[i] == '\n')
                    s_acFileScript[i] = ';';
            }
            if (pFile)
                fclose(pFile);
        }
        pScript = s_acFileScript;
    }
    double fFreq = (double)s_kFreq.QuadPart;
    if (!s_bStarted)
    {
        s_bStarted = true;
        s_pNext = pScript;
        port::InputVirtualPadButton(0, false);   // attach now; SDL needs a frame or two to report it
        s_iUntil = aiNow + (LONGLONG)(1.0 * fFreq);
        HarnessLog("pad script: start");
        return;
    }
    if (aiNow < s_iUntil)
        return;
    if (s_iMouseStage)
    {
        if (s_iMouseStage == 1)
        {
            port::InputVirtualMouseLeft(s_iMouseDown != 0);
            HarnessChord(s_acMouseKeys, 2);
        }
        else
            HarnessChord(s_acMouseKeys, 3);
        s_iMouseStage = s_iMouseStage == 1 ? 2 : 0;
        s_iUntil = aiNow + (LONGLONG)(0.15 * fFreq);
        return;
    }
    char acMsg[300], acFocus[200];
    if (s_iButton >= 0 && !s_bReleased)   // the press is done: let go, then settle
    {
        PadSet(s_iButton, s_bTrigger, false);
        if (s_iButton2 >= 0)
            PadSet(s_iButton2, s_bTrigger2, false);
        s_bReleased = true;
        s_iUntil = aiNow + (LONGLONG)(0.4 * fFreq);
        return;
    }
    if (s_aiStick[0] >= 0)   // a stick push ends
    {
        port::InputVirtualPadAxis(s_aiStick[0], 0);
        port::InputVirtualPadAxis(s_aiStick[1], 0);
        s_aiStick[0] = s_aiStick[1] = -1;
        s_iUntil = aiNow + (LONGLONG)(0.4 * fFreq);
        return;
    }
    if (s_iButton >= 0)   // a press settled
    {
        GamepadUI::Describe(acFocus, sizeof(acFocus));
        _snprintf(acMsg, sizeof(acMsg) - 1, "pad %s: %s", s_acStep, acFocus);
        acMsg[sizeof(acMsg) - 1] = 0;
        HarnessLog(acMsg);
        if (--s_iRepeat > 0)
        {
            PadSet(s_iButton, s_bTrigger, true);
            if (s_iButton2 >= 0)
                PadSet(s_iButton2, s_bTrigger2, true);
            s_bReleased = false;
            s_iUntil = aiNow + (LONGLONG)(0.1 * fFreq);
            return;
        }
        s_iButton = -1;
    }
    while (s_pNext && (*s_pNext == ';' || *s_pNext == ' '))
        ++s_pNext;
    if (!s_pNext || !*s_pNext)
    {
        if (s_pNext)
            HarnessLog("pad script: done");
        s_pNext = 0;
        return;
    }
    size_t n = strcspn(s_pNext, ";");
    if (n >= sizeof(s_acStep))
        n = sizeof(s_acStep) - 1;
    memcpy(s_acStep, s_pNext, n);
    s_acStep[n] = 0;
    s_pNext += n;
    char acName[64];
    strcpy(acName, s_acStep);
    char* pArg = strchr(acName, ':');
    if (pArg)
        *pArg++ = 0;
    if (!_stricmp(acName, "wait"))
    {
        s_iUntil = aiNow + (LONGLONG)(atof(pArg ? pArg : "1") * fFreq);
        return;
    }
    if (!_stricmp(acName, "log"))
    {
        GamepadUI::Describe(acFocus, sizeof(acFocus));
        _snprintf(acMsg, sizeof(acMsg) - 1, "pad log: %s", acFocus);
        acMsg[sizeof(acMsg) - 1] = 0;
        HarnessLog(acMsg);
        return;
    }
    if (!_stricmp(acName, "shot"))
    {
        _snprintf(s_acHarnessShot, sizeof(s_acHarnessShot) - 1, "Pad_%s.bmp", pArg ? pArg : "shot");
        s_bHarnessShotPending = true;
        _snprintf(acMsg, sizeof(acMsg) - 1, "pad shot: %s", s_acHarnessShot);
        acMsg[sizeof(acMsg) - 1] = 0;
        HarnessLog(acMsg);
        s_iUntil = aiNow + (LONGLONG)(0.3 * fFreq);
        return;
    }
    if (!_stricmp(acName, "cursor") && pArg)   // cursor:X:Y puts the menu cursor there (0..1 of the screen)
    {
        float fX = 0.5f, fY = 0.5f;
        sscanf(pArg, "%f:%f", &fX, &fY);
        InterfaceManager::Instance(false, true)->SetCursorPos(fX, fY);
        s_iUntil = aiNow + (LONGLONG)(0.5 * fFreq);
        return;
    }
    if ((!_stricmp(acName, "down") || !_stricmp(acName, "up")) && pArg)   // down:BTN holds it until up:BTN
    {
        bool bTrigger;
        int iButton = PadButton(pArg, bTrigger);
        if (iButton >= 0)
            PadSet(iButton, bTrigger, !_stricmp(acName, "down"));
        s_iUntil = aiNow + (LONGLONG)(0.2 * fFreq);
        return;
    }
    if (!_stricmp(acName, "mouse") && pArg)  // mouse:down; cursor:X:Y; mouse:up+2a+1d (Shift-Ctrl-click)
    {
        char* keys = strchr(pArg, '+');
        if (keys)
            *keys++ = 0;
        if (keys)
        {
            strncpy(s_acMouseKeys, keys, sizeof(s_acMouseKeys) - 1);
            s_iMouseDown = !_stricmp(pArg, "down");
            s_iMouseStage = 1;
            HarnessChord(s_acMouseKeys, 0);
        }
        else
            port::InputVirtualMouseLeft(!_stricmp(pArg, "down"));
        s_iUntil = aiNow + (LONGLONG)(0.15 * fFreq);
        return;
    }
    if ((!_stricmp(acName, "keyhold") || !_stricmp(acName, "keyrelease")) && pArg)  // keyhold:2a ... keyrelease:2a
    {
        port::InputVirtualKeyHold((UInt8)strtoul(pArg, 0, 16), !_stricmp(acName, "keyhold"));
        s_iUntil = aiNow + (LONGLONG)(0.2 * fFreq);
        return;
    }
    if (!_stricmp(acName, "key") && pArg)   // key:DIK (hex): a key press, which hands the menus back to the keyboard
    {
        // key:1d+44 types Ctrl+F10: Ctrl down, F10, Ctrl up.
        if (strchr(pArg, '+'))
        {
            HarnessChord(pArg, 0);
            HarnessChord(pArg, 1);
            HarnessChord(pArg, 3);
        }
        else
            port::InputVirtualKey((UInt8)strtoul(pArg, 0, 16), true);
        s_iUntil = aiNow + (LONGLONG)(0.5 * fFreq);
        s_iButton = -1;
        GamepadUI::Describe(acFocus, sizeof(acFocus));
        _snprintf(acMsg, sizeof(acMsg) - 1, "pad key %s (before): %s", pArg, acFocus);
        acMsg[sizeof(acMsg) - 1] = 0;
        HarnessLog(acMsg);
        return;
    }
    if (!_stricmp(acName, "con") && pArg)   // con:LINE runs a console line (test setup)
    {
        Script kScript;
        kScript.SetTemporary();
        kScript.SetText(pArg);
        kScript.CompileAndRun(MenuConsole::Instance(true)->QConsoleCompiler(), SYSTEM_WINDOW_COMPILER, 0);
        _snprintf(acMsg, sizeof(acMsg) - 1, "pad con: %s", pArg);
        acMsg[sizeof(acMsg) - 1] = 0;
        HarnessLog(acMsg);
        s_iUntil = aiNow + (LONGLONG)(1.0 * fFreq);
        return;
    }
    if (!_stricmp(acName, "activate") && pArg)   // activate:actor|container|door[:locked], the nearest in the player's cell
    {
        char* pLocked = strchr(pArg, ':');
        if (pLocked)
            *pLocked++ = 0;
        TESObjectCELL* pCell = pPlayer->GetParentCell();
        TESObjectREFR* pBest = 0;
        float fBest = 0.0f;
        NiPoint3 kFrom = pPlayer->GetLocationOnReference();
        for (BSSimpleList<TESObjectREFR*>* pNode = pCell ? pCell->GetRefList() : 0; pNode; pNode = pNode->m_pkNext)
        {
            TESObjectREFR* pRef = pNode->m_item;
            if (!pRef || pRef == pPlayer || !pRef->GetObjectReference())
                continue;
            UInt32 uiType = pRef->GetObjectReference()->GetFormType();
            bool bMatch = !_stricmp(pArg, "actor") ? pRef->IsActor()
                : !_stricmp(pArg, "container") ? uiType == CONT_ID : uiType == DOOR_ID;
            if (!bMatch)
                continue;
            NiPoint3 kAt = pRef->GetLocationOnReference();
            float fDist = (kAt.x - kFrom.x) * (kAt.x - kFrom.x) + (kAt.y - kFrom.y) * (kAt.y - kFrom.y);
            if (!pBest || fDist < fBest)
            {
                pBest = pRef;
                fBest = fDist;
            }
        }
        if (pBest && pLocked)   // :locked, an easy lock first (the lock pick menu)
        {
            REFR_LOCK* pLock = pBest->GetLock();
            if (!pLock)
                pLock = pBest->AddLock();
            pLock->cBaseLevel = 10;
            pLock->cFlags |= 1;
            pBest->AddLockChange();
        }
        if (pBest)
            pBest->Activate(pPlayer, false, 0, 0);
        _snprintf(acMsg, sizeof(acMsg) - 1, "pad activate %s: %s", pArg, pBest ? "done" : "none found");
        acMsg[sizeof(acMsg) - 1] = 0;
        HarnessLog(acMsg);
        s_iUntil = aiNow + (LONGLONG)(1.5 * fFreq);
        return;
    }
    if (!_stricmp(acName, "quit"))
    {
        HarnessLog("pad script: quit");
        HarnessQuit();
        s_pNext = 0;
        return;
    }
    if (!_stricmp(acName, "stick") && pArg)   // stick:L|R:x:y:seconds
    {
        bool bRight = toupper(*pArg) == 'R';
        float fX = 0.0f, fY = 0.0f, fSecs = 0.5f;
        const char* p = strchr(pArg, ':');
        if (p)
            sscanf(p + 1, "%f:%f:%f", &fX, &fY, &fSecs);
        s_aiStick[0] = bRight ? 2 : 0;
        s_aiStick[1] = bRight ? 3 : 1;
        port::InputVirtualPadAxis(s_aiStick[0], (SInt16)(fX * 32767.0f));
        port::InputVirtualPadAxis(s_aiStick[1], (SInt16)(-fY * 32767.0f));   // SDL's Y grows down
        s_iUntil = aiNow + (LONGLONG)(fSecs * fFreq);
        GamepadUI::Describe(acFocus, sizeof(acFocus));
        _snprintf(acMsg, sizeof(acMsg) - 1, "pad %s: start %s", s_acStep, acFocus);
        acMsg[sizeof(acMsg) - 1] = 0;
        HarnessLog(acMsg);
        return;
    }
    float fHold = 0.1f;
    if (!_stricmp(acName, "hold") && pArg)   // hold:BUTTON:seconds
    {
        char* pSecs = strchr(pArg, ':');
        if (pSecs)
        {
            *pSecs++ = 0;
            fHold = (float)atof(pSecs);
        }
        memmove(acName, pArg, strlen(pArg) + 1);
    }
    s_iRepeat = 1;
    char* pStar = strchr(acName, '*');
    if (pStar)
    {
        *pStar = 0;
        s_iRepeat = atoi(pStar + 1);
        if (s_iRepeat < 1)
            s_iRepeat = 1;
    }
    s_iButton2 = -1;
    char* pPlus = strchr(acName, '+');
    if (pPlus)
    {
        *pPlus = 0;
        s_iButton2 = PadButton(pPlus + 1, s_bTrigger2);
    }
    s_iButton = PadButton(acName, s_bTrigger);
    if (s_iButton < 0)
    {
        _snprintf(acMsg, sizeof(acMsg) - 1, "pad script: unknown step '%s'", s_acStep);
        acMsg[sizeof(acMsg) - 1] = 0;
        HarnessLog(acMsg);
        return;
    }
    PadSet(s_iButton, s_bTrigger, true);
    if (s_iButton2 >= 0)
        PadSet(s_iButton2, s_bTrigger2, true);
    s_bReleased = false;
    s_iUntil = aiNow + (LONGLONG)(fHold * fFreq);
}
#endif

bool FpsUnlock::QHarnessAutoAnswer(const char* apText)
{
#ifdef VIBLIVION_SDL
    if (sHarnessPadScript.uValue.str && *sHarnessPadScript.uValue.str)
        return false;   // the pad script answers them
#endif
    const char* pSave = sHarnessLoadSave.uValue.str;
    if (!((pSave && *pSave) || fHarnessQuitAfter.uValue.f > 0.0f || fHarnessTurnRate.uValue.f != 0.0f))
        return false;
    char acMsg[400];
    _snprintf(acMsg, sizeof(acMsg) - 1, "modal auto-answered (first button): %s", apText ? apText : "");
    acMsg[sizeof(acMsg) - 1] = 0;
    HarnessLog(acMsg);
    return true;
}

void FpsUnlock::HarnessTick()
{
    enum { WAIT_MENU, WAIT_WORLD, RUNNING, TOUR_WAIT, DONE };
    static int s_iState = WAIT_MENU;
    static LONGLONG s_iMark, s_iLastTurn, s_iTourStart;
    static const char* s_pTourNext;          // next stop in sHarnessTour
    static char s_acTourCell[128];
    static bool s_bTourSawLoad;
    static TESObjectCELL* s_pTourFromCell;
    const char* pSave = sHarnessLoadSave.uValue.str;
    bool bHasSave = pSave && *pSave;
    bool bTour = sHarnessTour.uValue.str && *sHarnessTour.uValue.str;
    if ((!bHasSave && fHarnessQuitAfter.uValue.f <= 0.0f && fHarnessTurnRate.uValue.f == 0.0f
            && fHarnessMoveSpeed.uValue.f == 0.0f && !iHarnessCellTest.uValue.i) || s_iState == DONE
        || !s_kFreq.QuadPart)
        return;
    LONGLONG inow = Now();
    double fsince = s_iMark ? (double)(inow - s_iMark) / (double)s_kFreq.QuadPart : 0.0;
    switch (s_iState)
    {
    case WAIT_MENU:
        if (!Tile::GetMenuByClass(Interface::eMainMenu))
            return;
        if (!s_iMark)
        {
            s_iMark = inow;
            HarnessLog("main menu up");
            return;
        }
        if (fsince < fHarnessLoadDelay.uValue.f)   // let the menu and startup loader tasks finish
            return;
        if (bHasSave)
        {
            char acMsg[300];
            bool bok = pSaveLoadGame->LoadGame(0, pSave, false);
            _snprintf(acMsg, sizeof(acMsg) - 1, "load '%s': %s", pSave, bok ? "started" : "FAILED");
            acMsg[sizeof(acMsg) - 1] = 0;
            HarnessLog(acMsg);
            if (bok)
                MainMenu::Close();
            s_iState = bok ? WAIT_WORLD : RUNNING;
        }
        else
            s_iState = RUNNING;
        s_iMark = inow;
        return;
    case WAIT_WORLD:
        if (pSaveLoadGame->GetLoading() || Interface::GetMenuMode() || !pPlayer || !pPlayer->GetParentCell())
        {
            if (fsince > 300.0)
            {
                HarnessLog("timed out waiting for the world");
                HarnessQuit();
                s_iState = DONE;
            }
            return;
        }
        HarnessLog("in world");
        HarnessLogPos();
        if (bHarnessGodMode.uValue.b)
        {
            bGodMode = true;   // console tgm: benchmark runs must not die
            HarnessLog("god mode on");
        }
        s_bHarnessInWorld = 1;
        HarnessSetHour();
        s_pTourNext = bTour ? sHarnessTour.uValue.str : 0;
        if (iHarnessCellTest.uValue.i > 0)
        {
            HarnessLog("TestAllCells started");
            tes->TestAllCells(iHarnessCellTest.uValue.i, 0);
        }
        s_iState = RUNNING;
        s_iMark = inow;
#ifdef __SWITCH__
        if (iHarnessProfileStop.uValue.i > 0)
            port::nx::ProfilerGate(false);
#endif
        return;
    case RUNNING:
        {
            if (s_pLoopScript)
                s_pLoopScript->Run(pPlayer, s_pLoopLocals, 0, false);
            static int s_iConsoleDone;
            int iCmd = 0;
            for (const char* p = HarnessConsoleText(); p && *p; iCmd++)
            {
                const char* pColon = strchr(p, ':');
                size_t n = strcspn(p, ";");
                if (iCmd == s_iConsoleDone && pColon && pColon < p + n && fsince >= atof(p))
                {
                    char acCmd[200];
                    size_t uiLen = (size_t)(p + n - pColon - 1) < sizeof(acCmd) - 1 ? (size_t)(p + n - pColon - 1) : sizeof(acCmd) - 1;
                    memcpy(acCmd, pColon + 1, uiLen);
                    acCmd[uiLen] = 0;
                    InterfaceManager* pIM = InterfaceManager::Instance(false, true);
                    if (!_stricmp(acCmd, "NextStop"))  // the commands after it wait for the next tour stop
                    {
                        static int s_iWaitStop = -1;
                        if (s_iWaitStop < 0)
                            s_iWaitStop = s_iTourStops;
                        if (s_iTourStops == s_iWaitStop)
                            break;
                        s_iWaitStop = -1;
                    }
                    else if (!_stricmp(acCmd, "OpenInventory"))  // no console command for it: the Tab key path
                    {
                        if (pIM && !Interface::GetMenuMode())
                        {
                            pIM->GetMenusRoot()->Set(0x1771, 1002.0f);
                            pPlayer->EnteringMenuMode();
                            pIM->AddToEnterStack(1);
                            Interface::ShowMenus();
                        }
                    }
                    else if (!_strnicmp(acCmd, "Heading ", 8) && pPlayer)
                    {
                        pPlayer->SetHeading((float)atof(acCmd + 8) * 0.017453292f);
                        HarnessLogPos();
                    }
                    else if (!_strnicmp(acCmd, "Turn ", 5) && pPlayer)  // relative to the current heading
                    {
                        pPlayer->SetHeading(pPlayer->GetHeading() + (float)atof(acCmd + 5) * 0.017453292f);
                        HarnessLogPos();
                    }
                    else if (!_strnicmp(acCmd, "Face ", 5) && pPlayer)
                    {
                        float fX = 0.0f, fY = 0.0f;
                        sscanf(acCmd + 5, "%f %f", &fX, &fY);
                        NiPoint3 kPos = pPlayer->GetLocationOnReference();
                        pPlayer->SetHeading(atan2f(fX - kPos.x, fY - kPos.y));
                        HarnessLogPos();
                    }
                    else if (!_strnicmp(acCmd, "FirstPerson ", 12) && pPlayer)  // FirstPerson 1: the first person view
                        pPlayer->SetFirstPerson(atoi(acCmd + 12) != 0);
#ifdef __SWITCH__
                    else if (!_strnicmp(acCmd, "Profile ", 8))   // limits the sampling profiler to part of a run
                        port::nx::ProfilerGate(atoi(acCmd + 8) != 0);
#endif
                    else if (!_strnicmp(acCmd, "Shot ", 5))  // the frame as HarnessShot_<name>.png (RHI capture)
                    {
                        char acPath[80];
                        _snprintf(acPath, sizeof(acPath) - 1, "HarnessShot_%s.png", acCmd + 5);
                        acPath[sizeof(acPath) - 1] = 0;
                        RenderThreadTouch(RT_TOUCH_GENERAL);  // the frame still drawing would take it
                        rhi::RequestScreenshot(acPath);
                    }
                    else if (!_strnicmp(acCmd, "Opt ", 4))  // A/B tests: "Opt <name> <0|1>", the kill switches
                    {
                        char acName[32] = {};
                        int iOn = 1;
                        sscanf(acCmd + 4, "%31s %d", acName, &iOn);
                        fprintf(stderr, "stats: opt %s %d (%s)\n", acName, iOn,
                                SetOpt(acName, iOn != 0) ? "ok" : "unknown");
                        fprintf(stderr, "stats: mark %s%d at %.3f\n", acName, iOn,
                                (double)Now() * 1000.0 / (double)s_kFreq.QuadPart);
                    }
                    else if (!_strnicmp(acCmd, "Mark ", 5))   // A/B tests: labels the stats that follow
                        fprintf(stderr, "stats: mark %s at %.3f\n", acCmd + 5,
                                (double)Now() * 1000.0 / (double)s_kFreq.QuadPart);  // QPC ms, as VkProfile.csv
                    else if (!_strnicmp(acCmd, "Bloom ", 6))   // A/B tests: the blur shader on or off, mid-run
                    {
                        BSShaderManager::bBlurShader = atoi(acCmd + 6) != 0 && !BSShaderManager::bHDR;
                        fprintf(stderr, "stats: bloom %d\n", (int)BSShaderManager::bBlurShader);
                    }
                    else if (!_stricmp(acCmd, "OpenVideoMenu"))
                    {
                        if (VideoMenu::Create())
                            VideoMenu::Show();
                    }
                    else if (!_strnicmp(acCmd, "ScrollVideoMenu ", 16))
                        VideoMenu::HarnessScroll(atoi(acCmd + 16));
                    else if (!_strnicmp(acCmd, "WindowMode ", 11))
                        Renderer::HarnessWindowMode(atoi(acCmd + 11) != 0);
                    else if (!_stricmp(acCmd, "LogDisplay"))
                    {
                        char acDisplay[200];
                        Renderer::HarnessDescribeDisplay(acDisplay, sizeof(acDisplay));
                        HarnessLog(acDisplay);
                    }
                    else if (!_stricmp(acCmd, "CloseMenus"))
                    {
                        if (Interface::GetMenuMode())
                            Interface::EmergencyCloseAllMenusAndBreakStuff();
                    }
                    else if (!_strnicmp(acCmd, "RunScriptFile ", 14))
                        HarnessRunScriptFile(acCmd + 14);
                    else if (!_strnicmp(acCmd, "RunScriptEach ", 14))
                        HarnessRunScriptFile(acCmd + 14, true);
                    else if (!_strnicmp(acCmd, "RunScriptLoop ", 14))
                        HarnessRunScriptFile(acCmd + 14, false, true);
                    else if (Repro::ConsoleCommand(acCmd))
                        ;
                    else if (!_stricmp(acCmd, "LogPlayerStats"))
                    {
                        char acStats[160];
                        _snprintf(acStats, sizeof(acStats) - 1, "player: run speed %.2f walk %.2f magic effectiveness %.3f",
                            pPlayer->GetRunSpeed(), pPlayer->GetWalkSpeed(), pPlayer->GetMagicEffectivenessModifier(false, 0.0f));
                        acStats[sizeof(acStats) - 1] = 0;
                        HarnessLog(acStats);
                    }
#ifdef VIBLIVION_OBSE
                    else if (!_strnicmp(acCmd, "TestCondition ", 14))
                    {
                        // a condition item on the named function, evaluated on the player as the game does
                        SCRIPT_FUNCTION* pFunc = OBSEHooks::GetFunctionByName(acCmd + 14);
                        char acRes[160];
                        if (pFunc)
                        {
                            TESConditionItem kItem;
                            kItem.SetConditionFunction(pFunc->eOutput);
                            double fValue = -1.0;
                            bool bHas = pFunc->pConditionFunction != 0;
                            if (bHas)
                                pFunc->pConditionFunction(pPlayer, 0, 0, fValue);
                            bool bDisposition = false;
                            bool bTrue = kItem.IsTrue(pPlayer, pPlayer, bDisposition);
                            _snprintf(acRes, sizeof(acRes) - 1, "condition %s: opcode %04X index %u eval %d value %g IsTrue(==0) %d",
                                acCmd + 14, pFunc->eOutput, kItem.GetConditionFunction(), bHas, fValue, bTrue);
                        }
                        else
                            _snprintf(acRes, sizeof(acRes) - 1, "condition %s: no such function", acCmd + 14);
                        acRes[sizeof(acRes) - 1] = 0;
                        HarnessLog(acRes);
                    }
#endif
#ifdef VIBLIVION_OBSE
                    else if (!_strnicmp(acCmd, "DumpObseCommands ", 17))
                        OBSEHooks::DumpCommands(acCmd + 17);
#endif
                    else
                    {
                        if (!s_pHarnessCompiler)
                            s_pHarnessCompiler = new ScriptCompiler;
                        Script kScript;
                        kScript.SetTemporary();
                        kScript.SetText(acCmd);
                        kScript.CompileAndRun(s_pHarnessCompiler, SYSTEM_WINDOW_COMPILER, 0);
                    }
                    char acMsg[240];
                    _snprintf(acMsg, sizeof(acMsg) - 1, "console: %s", acCmd);
                    acMsg[sizeof(acMsg) - 1] = 0;
                    HarnessLog(acMsg);
                    s_iConsoleDone++;
                    break;
                }
                p += n;
                if (*p)
                    p++;
            }
            static int s_iShotsDone;
            const char* pShots = sHarnessShots.uValue.str;
            int iShot = 0;
            for (const char* p = pShots; p && *p; iShot++)
            {
                double fAt = atof(p);
                if (iShot == s_iShotsDone && fsince >= fAt)
                {
                    char acPath[64];
                    bool bRHI = iHarnessShotMethod.uValue.i == 1;
                    _snprintf(acPath, sizeof(acPath) - 1, "HarnessShot_%g.%s", fAt, bRHI ? "png" : "bmp");
                    acPath[sizeof(acPath) - 1] = 0;
                    if (bRHI)
                    {
                        RenderThreadTouch(RT_TOUCH_GENERAL);  // the frame still drawing would take it
                        rhi::RequestScreenshot(acPath);
                    }
                    else
                        ScreenShot::TakeScreenShot(acPath);
                    char acMsg[100];
                    _snprintf(acMsg, sizeof(acMsg) - 1, "screenshot %s", acPath);
                    acMsg[sizeof(acMsg) - 1] = 0;
                    HarnessLog(acMsg);
                    s_iShotsDone++;
                    break;
                }
                p = strchr(p, ',');
                if (p)
                    p++;
            }
        }
            if (s_bHarnessInWorld)  // the idle camera orbit (auto vanity) moves the view on fixed-pose A/B runs
            {
                *fVanityModeAutoDelay.GetFloatPtr() = 1e9f;
            }
        if (s_bHarnessInWorld && fHarnessTurnRate.uValue.f != 0.0f && !Interface::GetMenuMode())
        {
            if (s_iLastTurn)
            {
                float fdt = (float)((double)(inow - s_iLastTurn) / (double)s_kFreq.QuadPart);
                pPlayer->SetHeading(pPlayer->GetHeading() + fHarnessTurnRate.uValue.f * 0.017453292f * fdt);
            }
            s_iLastTurn = inow;
        }
#ifdef VIBLIVION_SDL
        // Attaches a virtual game controller mid-game and reads it back through Controls.
        if (s_bHarnessInWorld && bHarnessPadTest.uValue.b)
        {
            static int s_iPadStep;
            if (s_iPadStep == 0 && fsince > 2.0)
            {
                HarnessLog(port::InputTestVirtualPad() ? "pad test: attached" : "pad test: attach failed");
                s_iPadStep = 1;
            }
            else if (s_iPadStep == 1 && fsince > 4.0)
            {
                Controls* pControls = appMain->GetControls();
                char acMsg[200];
                SInt32 iPads = pControls->GetJoystickCount();
                sprintf(acMsg, "pad test: pads %d buttons %d hats %d A %d LB %d X %d Y %d Z %d Rx %d hat 0x%X", iPads,
                    iPads ? pControls->GetButtonCount(0) : 0, iPads ? pControls->GetHatCount(0) : 0,
                    iPads ? pControls->GetJoystickButton(0, 0, 0) : 0, iPads ? pControls->GetJoystickButton(0, 4, 0) : 0,
                    iPads ? pControls->GetJoystickAxis(0, 1) : 0, iPads ? pControls->GetJoystickAxis(0, 2) : 0,
                    iPads ? pControls->GetJoystickAxis(0, 3) : 0, iPads ? pControls->GetJoystickAxis(0, 4) : 0,
                    iPads ? (UInt32)pControls->GetJoystickHat(0, 0) : 0);
                HarnessLog(acMsg);
                s_iPadStep = 2;
            }
        }
#endif
#ifdef VIBLIVION_SDL
        HarnessPadScript(inow);
#endif
        if (s_bHarnessInWorld && fHarnessMoveSpeed.uValue.f != 0.0f && !Interface::GetMenuMode())
        {
            static LONGLONG s_iLastMove;
            if (s_iLastMove)
            {
                float fdt = (float)((double)(inow - s_iLastMove) / (double)s_kFreq.QuadPart);
                if (fdt > 0.1f)
                    fdt = 0.1f;   // don't jump across a hitch
                float fheading = pPlayer->GetHeading();
                NiPoint3 kpos = pPlayer->GetLocationOnReference();
                kpos.x += sinf(fheading) * fHarnessMoveSpeed.uValue.f * fdt;
                kpos.y += cosf(fheading) * fHarnessMoveSpeed.uValue.f * fdt;
                float fground;
                if (tes->GetLandHeight(kpos, fground))
                    kpos.z = fground + 20.0f;
                pPlayer->SetLocationOnReference(kpos);
                bhkCharacterController* pcontroller = pPlayer->GetCharController();
                if (pcontroller)
                    pcontroller->SetPosition(kpos);  // the controller owns the position
            }
            s_iLastMove = inow;
        }
        if (bTour && fsince >= fHarnessTourDwell.uValue.f)
        {
            // next stop, or quit after the last one
            while (s_pTourNext && (*s_pTourNext == ';' || *s_pTourNext == ' '))
                ++s_pTourNext;
            if (!s_pTourNext || !*s_pTourNext)
            {
                HarnessLogPos();
                HEAP_SUMMARY kHeap = {sizeof(kHeap)};   // walks the heap (~70 ms): once, at quit
                HeapSummary((HANDLE)_get_heap_handle(), 0, &kHeap);
                char acHeap[64];
                _snprintf(acHeap, sizeof(acHeap) - 1, "game heap %u MB", (unsigned)(kHeap.cbAllocated >> 20));
                acHeap[sizeof(acHeap) - 1] = 0;
                HarnessLog(acHeap);
                HarnessLog("tour done; quit");
                HarnessQuit();
                s_iState = DONE;
                return;
            }
            size_t n = strcspn(s_pTourNext, ";");
            if (n >= sizeof(s_acTourCell))
                n = sizeof(s_acTourCell) - 1;
            memcpy(s_acTourCell, s_pTourNext, n);
            s_acTourCell[n] = 0;
            s_pTourNext += n;
            char acMsg[200];
            _snprintf(acMsg, sizeof(acMsg) - 1, "tour '%s': coc", s_acTourCell);
            acMsg[sizeof(acMsg) - 1] = 0;
            HarnessLog(acMsg);
            fprintf(stderr, "stats: mark %s\n", s_acTourCell);   // per-stop figures over the console
#ifdef __SWITCH__
            static int s_iTourStop;
            if (iHarnessProfileStop.uValue.i > 0)
                port::nx::ProfilerGate(++s_iTourStop == iHarnessProfileStop.uValue.i);
#endif

            s_bHarnessInWorld = 0;
            s_iTourStops++;
            s_bTourSawLoad = false;
            s_pTourFromCell = pPlayer->GetParentCell();
            s_iTourStart = inow;
            s_iState = TOUR_WAIT;
            pPlayer->CenterOnCell(s_acTourCell, 0);
            return;
        }
        if (!bTour && fHarnessQuitAfter.uValue.f > 0.0f && fsince >= fHarnessQuitAfter.uValue.f)
        {
            HarnessLogPos();
            HarnessLog("quit");
            HarnessQuit();
            s_iState = DONE;
        }
        return;
    case TOUR_WAIT:
    {
        double fload = (double)(inow - s_iTourStart) / (double)s_kFreq.QuadPart;
        bool bbusy = pSaveLoadGame->GetLoading() || Interface::GetMenuMode() || !pPlayer->GetParentCell();
        if (bbusy)
            s_bTourSawLoad = true;
        char acMsg[200];
        if (bbusy || (!s_bTourSawLoad && pPlayer->GetParentCell() == s_pTourFromCell && fload < 3.0))
        {
            static bool s_bStallLogged;
            if (fload > 30.0 && !s_bStallLogged)
            {
                s_bStallLogged = true;   // intermittent stuck coc: record what is still open
                char acStall[200];
                _snprintf(acStall, sizeof(acStall) - 1, "tour stall: menumode %d type %d loadingmenu %d mainmenu %d savegame-loading %d cell %p",
                    (int)Interface::GetMenuMode(), (int)Interface::GetMenuModeType(),
                    Tile::GetMenuByClass(Interface::eLoadingMenu) != 0, Tile::GetMenuByClass(Interface::eMainMenu) != 0,
                    (int)pSaveLoadGame->GetLoading(), (void*)pPlayer->GetParentCell());
                acStall[sizeof(acStall) - 1] = 0;
                HarnessLog(acStall);
                for (int f = 0; f < 3; ++f)
                {
                    _snprintf(acStall, sizeof(acStall) - 1, "tour stall: fader %d root %d fadingin %d alpha %.3f speed %.3f",
                        f, FaderData[f].pRoot != 0, (int)FaderData[f].bFadingIn, FaderData[f].fAlpha, FaderData[f].fFadeSpeed);
                    acStall[sizeof(acStall) - 1] = 0;
                    HarnessLog(acStall);
                }
                _snprintf(acStall, sizeof(acStall) - 1, "tour stall: appTimer enabled %d delta %.6f",
                    (int)appTimer.QEnabled(), appTimer.GetSeconds());
                acStall[sizeof(acStall) - 1] = 0;
                HarnessLog(acStall);
            }
            if (fload > 300.0)
            {
                HarnessLog("tour: timed out loading");
                HarnessQuit();
                s_iState = DONE;
            }
            return;
        }
        static int s_iStop = 1;
        ++s_iStop;
        if (!s_bTourSawLoad && pPlayer->GetParentCell() == s_pTourFromCell)
            _snprintf(acMsg, sizeof(acMsg) - 1, "tour '%s': NOT FOUND (stop %d)", s_acTourCell, s_iStop);
        else
            _snprintf(acMsg, sizeof(acMsg) - 1, "tour '%s': loaded in %.3f s (stop %d)", s_acTourCell, fload, s_iStop);
        acMsg[sizeof(acMsg) - 1] = 0;
        s_bHarnessInWorld = s_iStop;
        HarnessSetHour();
        HarnessLog(acMsg);
        HarnessLogPos();
        s_iLastTurn = 0;
        s_iState = RUNNING;
        s_iMark = inow;
        return;
    }
    }
}

#endif
