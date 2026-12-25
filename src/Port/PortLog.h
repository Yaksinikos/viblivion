// Port diagnostics, keeping platform calls out of game code.
#ifndef PORT_PORTLOG_H
#define PORT_PORTLOG_H

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);

// Where a copy of the log goes: VIBLIVION_PORT_LOG (or its legacy name TES4_PORT_LOG) is 1 for the default file
// name, an unset or empty value or 0 for no file, and any other value is the path to write.
inline const char* PortLogFileName()
{
    const char* pValue = getenv("VIBLIVION_PORT_LOG");
    if (!pValue || !*pValue)
        pValue = getenv("TES4_PORT_LOG");
    if (!pValue || !*pValue)
        return 0;
    if (pValue[1] != 0)
        return pValue;
    return pValue[0] == '0' ? 0 : "PortLog.txt";
}

// Opened on the first line and kept open, in the folder the game runs from like Warnings.txt. Unbuffered: these
// lines report a setup that may be broken enough to end the run without a clean exit.
inline FILE* OpenPortLogFile()
{
    const char* pName = PortLogFileName();
    if (!pName)
        return 0;
    FILE* pFile = fopen(pName, "a");  // append, as the README promises: a crash run's log survives the retry
    if (pFile)
        setvbuf(pFile, 0, _IONBF, 0);
    return pFile;
}
#endif

// printf to the debugger (Windows) or stderr.
inline void PortLog(const char* apFormat, ...)
{
    char acBuffer[1024];
    va_list args;
    va_start(args, apFormat);
    vsnprintf(acBuffer, sizeof(acBuffer), apFormat, args);
    va_end(args);
#ifdef _WIN32
    OutputDebugStringA(acBuffer);
    static FILE* const s_pFile = OpenPortLogFile();
    if (s_pFile)
        fputs(acBuffer, s_pFile);
#else
    fputs(acBuffer, stderr);
#endif
}

#endif
