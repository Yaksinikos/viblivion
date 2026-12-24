// VIBLIVION: mod-overlay-aware directory listing for Data asset paths. Mod folders are listed before Data and a
// name supplied by a later mod hides the same name in an earlier mod or in Data (case-insensitive on Windows).
// A build without overlay listing (Windows until #147) forwards to the plain Win32 and CRT calls, which is what the
// call sites' retail #else branch uses.
#ifndef PORT_FINDOVERLAY_H
#define PORT_FINDOVERLAY_H
#ifdef VIBLIVION

// A header declares the types it uses: on POSIX they come from the Win32 shims, elsewhere from the platform.
#ifdef _WIN32
#include <windows.h>    // HANDLE, WIN32_FIND_DATAA, LPWIN32_FIND_DATAA
#include <stdint.h>     // intptr_t
#include <io.h>         // struct _finddata64i32_t
#else
#include "Port/Win32Compat.h"  // HANDLE, WIN32_FIND_DATAA, intptr_t and _finddata64i32_t from the POSIX shims
#endif

namespace port
{
    // Drop-in replacements for the Win32/CRT find calls at Data asset listing sites. Each FindFirst/FindNext needs
    // its matching FindClose from here. A search outside Data and its mod folders is listed without an overlay.
#ifdef _WIN32
inline HANDLE FindFirstFileModA(const char* apFileName, LPWIN32_FIND_DATAA apFindFileData)
{
    return FindFirstFileA(apFileName, apFindFileData);
}
inline BOOL FindNextFileModA(HANDLE aFindFile, LPWIN32_FIND_DATAA apFindFileData)
{
    return FindNextFileA(aFindFile, apFindFileData);
}
inline BOOL FindCloseMod(HANDLE aFindFile) { return FindClose(aFindFile); }
inline intptr_t FindFirstFileModI64(const char* apFilespec, struct _finddata64i32_t* apFileinfo)
{
    return _findfirst64i32(apFilespec, apFileinfo);
}
inline int FindNextFileModI64(intptr_t aHandle, struct _finddata64i32_t* apFileinfo)
{
    return _findnext64i32(aHandle, apFileinfo);
}
inline int FindCloseModI64(intptr_t aHandle) { return _findclose(aHandle); }
#else
HANDLE FindFirstFileModA(const char* apFileName, LPWIN32_FIND_DATAA apFindFileData);
BOOL FindNextFileModA(HANDLE aFindFile, LPWIN32_FIND_DATAA apFindFileData);
BOOL FindCloseMod(HANDLE aFindFile);
intptr_t FindFirstFileModI64(const char* apFilespec, struct _finddata64i32_t* apFileinfo);
int FindNextFileModI64(intptr_t aHandle, struct _finddata64i32_t* apFileinfo);
int FindCloseModI64(intptr_t aHandle);
#endif
}  // namespace port

#endif  // VIBLIVION
#endif  // PORT_FINDOVERLAY_H
