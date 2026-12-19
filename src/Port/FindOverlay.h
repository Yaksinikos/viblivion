// VIBLIVION: mod-overlay-aware directory listing for Data asset paths. Mod folders are listed before Data and a
// name supplied by a later mod hides the same name in an earlier mod or in Data (case-insensitive on Windows).
#ifndef PORT_FINDOVERLAY_H
#define PORT_FINDOVERLAY_H
#ifdef VIBLIVION

#if defined(_WIN32)
#include <windows.h>
#include <io.h>  // _finddata64i32_t: without it the declarations below would declare that tag inside namespace port
#include <stdint.h>  // intptr_t, which the CRT form of the find handle is typed as
#else
#include "Port/Win32Compat.h"  // HANDLE, WIN32_FIND_DATAA and _finddata64i32_t from the POSIX shims
#endif

namespace port
{
    // Drop-in replacements for the Win32/CRT find calls at Data asset listing sites. Each FindFirst/FindNext needs
    // its matching FindClose from here. A search outside Data and its mod folders is listed without an overlay.
    HANDLE FindFirstFileModA(const char* apFileName, LPWIN32_FIND_DATAA apFindFileData);
    BOOL FindNextFileModA(HANDLE aFindFile, LPWIN32_FIND_DATAA apFindFileData);
    BOOL FindCloseMod(HANDLE aFindFile);
    intptr_t FindFirstFileModI64(const char* apFilespec, struct _finddata64i32_t* apFileinfo);
    int FindNextFileModI64(intptr_t aHandle, struct _finddata64i32_t* apFileinfo);
    int FindCloseModI64(intptr_t aHandle);
}  // namespace port

#endif  // VIBLIVION
#endif  // PORT_FINDOVERLAY_H
