// Backend selection, logging and the screenshot request shared by all RHI backends.
#include "RHI/RHI.h"
#ifdef __SWITCH__
#include "Port/Switch/SwitchPort.h"
#endif

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace rhi
{

static CRITICAL_SECTION* LogLock()
{
    static CRITICAL_SECTION s_kLock;
    static LONG s_lInit;
    if (InterlockedCompareExchange(&s_lInit, 1, 0) == 0)
    {
        InitializeCriticalSection(&s_kLock);
        InterlockedExchange(&s_lInit, 2);
    }
    while (s_lInit != 2)
        Sleep(0);
    return &s_kLock;
}

void Log(const char* pFormat, ...)
{
    char acLine[2048];
    va_list kArgs;
    va_start(kArgs, pFormat);
    _vsnprintf(acLine, sizeof(acLine) - 2, pFormat, kArgs);
    va_end(kArgs);
    acLine[sizeof(acLine) - 2] = 0;
    size_t uiLen = strlen(acLine);
    if (!uiLen || acLine[uiLen - 1] != '\n')
    {
        acLine[uiLen++] = '\n';
        acLine[uiLen] = 0;
    }
#ifdef __SWITCH__
    // Async: a flush here can stall the render thread 50 ms on SD.
    port::nx::LogWrite(port::nx::LOG_RHI, acLine, uiLen);
#else
    // Flushed per line so a crash keeps every line.
    EnterCriticalSection(LogLock());
    static FILE* s_pFile;
    static bool s_bFirst = true;
    if (!s_pFile)
    {
        s_pFile = fopen("RHI.log", s_bFirst ? "w" : "a");
        s_bFirst = false;
    }
    if (s_pFile)
    {
        fputs(acLine, s_pFile);
        fflush(s_pFile);
    }
    LeaveCriticalSection(LogLock());
#endif
    OutputDebugStringA(acLine);
}

Instance* CreateInstance(Backend eBackend)
{
    StartProfilerForCurrentThread();
    Instance* pInstance = 0;
    (void)eBackend;
#if defined(VIBLIVION_DEKO3D)
    pInstance = CreateDeko3dInstance();
    Log("RHI: deko3d backend %s", pInstance ? "created" : "FAILED");
#else
    pInstance = CreateVulkanInstance();
    Log("RHI: Vulkan backend %s", pInstance ? "created" : "FAILED");
#endif
    return pInstance;
}

#if defined(VIBLIVION_DEKO3D)
// The Vulkan backend defines these; deko3d builds don't compile it.
namespace dk
{
FrameStats TakeFrameStats();
void GetFrameTotals(uint64_t& auiPresents, double& afGpuWaitMs);
void ShutdownForExit();
}  // namespace dk

FrameStats TakeFrameStats() { return dk::TakeFrameStats(); }

void GetFrameTotals(uint64_t& auiPresents, double& afGpuWaitMs) { dk::GetFrameTotals(auiPresents, afGpuWaitMs); }

void ShutdownForExit() { dk::ShutdownForExit(); }

uint32_t g_uiStageGen;
#endif

Device* g_pActiveDevice;

static char s_acScreenshot[MAX_PATH];
static volatile LONG s_lScreenshotPending;

void RequestScreenshot(const char* pPath)
{
    EnterCriticalSection(LogLock());
    strncpy(s_acScreenshot, pPath, sizeof(s_acScreenshot) - 1);
    s_acScreenshot[sizeof(s_acScreenshot) - 1] = 0;
    InterlockedExchange(&s_lScreenshotPending, 1);
    LeaveCriticalSection(LogLock());
}

const char* TakeScreenshotRequest()
{
    static char s_acTaken[MAX_PATH];
    if (!s_lScreenshotPending)
        return 0;
    EnterCriticalSection(LogLock());
    strcpy(s_acTaken, s_acScreenshot);
    InterlockedExchange(&s_lScreenshotPending, 0);
    LeaveCriticalSection(LogLock());
    return s_acTaken;
}

static volatile LONG s_lVSync = -1, s_lVSyncSerial;

void SetVSync(int aiVSync)
{
    if (InterlockedExchange(&s_lVSync, aiVSync) != aiVSync)
        InterlockedIncrement(&s_lVSyncSerial);
}

int GetVSync(uint32_t* apuiSerial)
{
    if (apuiSerial)
        *apuiSerial = (uint32_t)s_lVSyncSerial;
    return (int)s_lVSync;
}

static volatile LONG s_lAnisotropy, s_lBackBufferFormat;

void SetBackBufferFormat(DWORD auiFormat)
{
    InterlockedExchange(&s_lBackBufferFormat, (LONG)auiFormat);
}

DWORD GetBackBufferFormat()
{
    return (DWORD)s_lBackBufferFormat;
}

void SetAnisotropy(int aiSamples)
{
    InterlockedExchange(&s_lAnisotropy, aiSamples);
}

int GetAnisotropy()
{
    return (int)s_lAnisotropy;
}

}  // namespace rhi
