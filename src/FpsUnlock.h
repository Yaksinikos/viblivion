// Frame cap and optional framerate unlock with fixed-step, interpolated physics.
//
// INI keys (defaults shown):
//   [Display] iMaxFPS=0                frame cap; 0 = uncapped (vsync via iPresentInterval still applies)
//   [Display] iRefreshRate=0           fullscreen refresh rate in Hz; 0 = driver default
//   [HAVOK]   bPhysicsInterpolation=1  whole fMaxTime steps + render interpolation (needs iUpdateType=0)
//   [General] bFPSLog=0                frame/physics stats to FPSUnlock.log every 2 s
//
// Test harness (toolchain\tools\harness.py; leave unset for normal play):
//   [General] sHarnessLoadSave=        save to load from the main menu (no .ess)
//   [General] fHarnessLoadDelay=1.5    seconds after the main menu opens before loading
//   [General] fHarnessQuitAfter=0      quit this many seconds after reaching the world (or the menu, with no save)
//   [General] bHarnessAlwaysActive=0   keep running while the window is inactive
//   [General] fHarnessTurnRate=0       turn the player at this many deg/s
//   [General] fHarnessMoveSpeed=0      glide forward at this many units/s over the terrain (fast horse ~500)
//   [General] bHarnessGodMode=0        tgm once in the world
//   [General] iHarnessCellTest=0       TES::TestAllCells(n) once in the world (3 = every cell, one per frame)
//   [General] sHarnessTour=            ';'-separated cells to coc through, then quit
//   [General] fHarnessTourDwell=15     seconds per tour stop
//   [General] fHarnessGameHour=-1      GameHour set on each arrival; < 0 leaves it
//   [General] sHarnessConsole=         "seconds:command;..." console commands run in world (RunScriptFile <path> too)
//   [General] bHarnessConsoleLog=0     console output to Harness.log
//   [General] bFPSLogFrames=0          every frame time to FPSFrames.csv
//   [General] bProfilePhases=0         main-loop phase times to FPSPhases.csv
//   [General] sHarnessPadScript=       virtual pad steps (FpsUnlock.cpp); the focus after each goes to Harness.log
#ifndef FPSUNLOCK_H
#define FPSUNLOCK_H

#ifdef VIBLIVION
namespace FpsUnlock
{
    // Main::OnIdle, before the frame timer sample: waits out the iMaxFPS period.
    void LimitFrame();
}

#include "Types.h"
#include <stdarg.h>

#include "FpsUnlockRepack.h"

namespace FpsUnlock
{
    // WinMain: 1 ms timer resolution, so Sleep(1) sleeps 1 ms.
    void Init();
    // After INI load and bhkWorld::iUpdateType: picks the physics mode.
    void ApplyPhysicsSettings();
    // Main::OnIdle, after the frame's physics steps are planned.
    void FrameStats(float afGameDelta, UInt32 auiPhysicsSteps);
    // Renderer::Init: iRefreshRate if the display has it at this resolution, else 0 (driver default).
    UInt32 QRefreshRate(UInt32 auiWidth, UInt32 auiHeight);
    // Main::OnIdle: drives the test harness.
    void HarnessTick();
    bool QAlwaysActive();
    // Harness runs: answer each modal message box with its first button (logged to Harness.log).
    bool QHarnessAutoAnswer(const char* apText);
    // Interface::PrintLine: with bHarnessConsoleLog, console lines go to Harness.log (the console is hidden).
    void HarnessConsoleLine(const char* apFormat, va_list aArgs);
    // Main::OnIdle phase boundary 0..8 (0 = frame start, 8 = after Swap) for FPSPhases.csv.
    void ProfMark(int aiMark);
    // Draw submission (FinishAccumulating) time, for the stats' "submit" figure; nested calls count once.
    void SubmitTime(bool abBegin);
    // Splits the "ai" phase: 0 marks the start, then after 1 animations, 2 audio, 3 scripts, 4 process lists, 5 player.
    void AiMark(int aiPart);
    // On-screen stats (Display:bShowStats, pad L + R + Minus), drawn once a frame from DisplayDebugText.
    void DrawStats();
    // Set while DrawStats prints, so its lines show without the debug text (tdt).
    extern bool bStatsPrinting;
    // The kill switches (FpsUnlockRepack.h) by name; false for an unknown one.
    bool SetOpt(const char* apName, bool abOn);
    // The image-space world target's size for a back buffer size at a scale (0: iSceneScale or adaptive resolution's).
    void SceneTargetSize(UInt32& auiWidth, UInt32& auiHeight, int aiScale = 0);
    // A scene scale within 50-100% (0 or out of range above: 100).
    int ClampSceneScale(int aiScale);
    // Frees the spare pooled scene target of a scale no longer used.
    void FreeSceneTarget(int aiScale);
    // The world target is not the back buffer's size (the multisampled back buffer path is then skipped).
    bool QSceneScaled();
    // Audio events, logged to Harness.log at the harness quit to compare audio backends.
    enum AudioEvent
    {
        AUDIO_CREATED, AUDIO_LOAD_FAILED, AUDIO_PLAYED, AUDIO_PLAY_FAILED, AUDIO_VOICE, AUDIO_MUSIC_OPENED,
        AUDIO_MUSIC_FAILED, AUDIO_EVENTS
    };
    void CountAudio(AudioEvent aeEvent);
    // Main-thread sections inside a frame (FPSSections.csv, written for frames that used any): SubMark(SUB_START)
    // starts timing, SubMark(i) charges the time since the previous mark to section i; SubCount counts events.
    enum
    {
        SUB_START = -1,
        SUB_GRID_POSTPROCESS = 0,  // UpdateCurrentGridCell: finished background cell loads
        SUB_GRID_DETACH,           // grid recentre: cells leaving the grid, Havok removals
        SUB_GRID_DISTANT,          // distant grid recentre
        SUB_GRID_LOADCELL,         // GridArrayLoad: cell data and land of cells entering the grid
        SUB_GRID_ATTACH,           // GridArrayLoad: reference 3D attached
        SUB_GRID_HAVOK,            // batched Havok adds
        SUB_GRID_QUEST,            // water and quest target update
        SUB_GRID_TEXTURES,         // CleanUpUnusedTextures
        SUB_GRID_WATER,            // water LOD and heights
        SUB_GRID_LODTERRAIN,       // UpdateLODTerrain
        SUB_GRID_CELLDATA,         // LoadGridCell: TESWorldSpace::LoadCell
        SUB_GRID_LAND,             // LoadGridCell: land mesh
        SUB_GRID_PATHGRID,         // LoadGridCell: path grid
        SUB_GRID_EXTWATER,         // CheckForExteriorWater
        SUB_COUNT
    };
    enum
    {
        SUBC_CELL_SYNC = 0,  // cells entering the grid whose data was not loaded yet
        SUBC_CELL_ATTACH,    // cells entering the grid
        SUBC_COUNTERS
    };
    void SubMark(int aiSection);
    void SubCount(int aiCounter);
#ifdef VIBLIVION_SDL
    // Main::OnIdle after the frame is drawn: a screenshot file the pad script asked for, once; else 0.
    const char* QHarnessShot();
#endif
}

#endif
#endif
