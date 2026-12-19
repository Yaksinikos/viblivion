// POSIX entry point: indexes Data and runs WinMain with the command line joined as Windows passes it.
#ifndef _WIN32

#include "AsyncFile.h"
#include "Port/Win32Compat.h"
#include "Port/Platform.h"
#include "RHI/RHI.h"
#include "Port/Switch/SwitchPort.h"
#include <string>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
void ExitTrace(const char* apText);   // Main.cpp

int WinMain(HINSTANCE hInInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow);

int main(int argc, char** argv)
{
#ifndef __SWITCH__
    // Started from Finder or a file manager the working folder is home: use the executable's if it holds Data.
    struct stat kStat;
    char acExe[4096];
    if (stat("Data", &kStat) && GetModuleFileNameA(0, acExe, sizeof(acExe)))
    {
        if (char* p = strrchr(acExe, '/'))
        {
            *p = 0;
            if (!stat((std::string(acExe) + "/Data").c_str(), &kStat))
                chdir(acExe);
        }
    }
#endif
    std::string kCmd;
    for (int i = 1; i < argc; ++i)
    {
        if (i > 1)
            kCmd += ' ';
        kCmd += argv[i];
    }
#ifdef __SWITCH__
    bool bFreshIni = false;   // VIBLIVION_SWITCH_FRESH_INI=1: benchmark on the settings a first start creates
    for (int i = 1; i < argc; ++i)
        bFreshIni |= !strcmp(argv[i], "VIBLIVION_SWITCH_FRESH_INI=1");
    port::nx::PrepareIni(bFreshIni);   // userAppInit (Horizon.cpp) already moved to the SD card home
    // nxlink arguments for testing without the SD card: NAME=value sets the environment, Section:Key=value the ini.
    // +Section:Key=value applies for this run only; %20 in a value is a space, %22 a quote.
    for (int i = 1; i < argc; ++i)
        if (!strcmp(argv[i], "VIBLIVION_SWITCH_PRESET_RUN=1"))
            port::nx::SessionPreset();
    for (int i = 1; i < argc; ++i)
    {
        std::string kArg = argv[i];
        bool bSession = !kArg.empty() && kArg[0] == '+';
        if (bSession)
            kArg.erase(0, 1);
        for (size_t p; (p = kArg.find("%20")) != std::string::npos;)
            kArg.replace(p, 3, " ");
        for (size_t p; (p = kArg.find("%22")) != std::string::npos;)
            kArg.replace(p, 3, "\"");
        size_t uiEq = kArg.find('=');
        if (uiEq == std::string::npos || !uiEq)
            continue;
        size_t uiColon = kArg.find(':');
        if (uiColon != std::string::npos && uiColon < uiEq && bSession)
            port::SetSessionIni(kArg.substr(0, uiColon).c_str(), kArg.substr(uiColon + 1, uiEq - uiColon - 1).c_str(),
                kArg.substr(uiEq + 1).c_str());
        else if (uiColon != std::string::npos && uiColon < uiEq)
            WritePrivateProfileStringA(kArg.substr(0, uiColon).c_str(), kArg.substr(uiColon + 1, uiEq - uiColon - 1).c_str(),
                kArg.substr(uiEq + 1).c_str(), "Oblivion.ini");
        else
            setenv(kArg.substr(0, uiEq).c_str(), kArg.substr(uiEq + 1).c_str(), 1);
        fprintf(stderr, "Switch: override %s%s\n", kArg.c_str(), bSession ? " (this run)" : "");
    }
    port::nx::ApplyDockProfile();
    port::nx::ProfilerStart();
    port::nx::GpuClockOverride();
#endif
    port::IndexDataFolder();
    int iResult = WinMain(0, 0, &kCmd[0], 1);
#ifdef __SWITCH__
    ExitTrace("WinMain returned");
#endif
    AsyncShutdown();
    port::ShutdownThreads();
    rhi::ShutdownForExit();
#ifdef __SWITCH__
    ExitTrace("threads and renderer down");
#endif
    port::ShutdownPlatform();
#ifdef __SWITCH__
    ExitTrace("platform down");
#endif
    return iResult;
}

#endif
