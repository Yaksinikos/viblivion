// The Win32 subset the engine uses, on POSIX. Force-included on non-Windows builds (CMakeLists.txt) and reached
// through the system header names in Port/Posix/include (windows.h, io.h, ...). Types keep their Windows widths
// (DWORD and LONG are 32-bit on LP64 too); functions are in Port/Posix/*.cpp. Windows builds never see this file.
#ifndef PORT_WIN32COMPAT_H
#define PORT_WIN32COMPAT_H

#ifndef _WIN32

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <wchar.h>
#include <math.h>
#include <float.h>
#include <limits.h>
#include <errno.h>
#include <alloca.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <time.h>
#include <xmmintrin.h>
#include <emmintrin.h>
// MSVC's rand range: the game scales rand() by 32767 throughout; rand and srand are the CRT's (Win32Posix.cpp).
#undef RAND_MAX
#define RAND_MAX 0x7FFF
#ifdef __cplusplus
#include <new>
#include <type_traits>
#endif

#ifdef __cplusplus
namespace port
{
    // Path for the host file system: backslashes to slashes, each component matched case-insensitively
    // against what exists (an index of Data is built at startup). Returns a thread-local buffer.
    const char* ResolvePathTemp(const char* apPath);
    // As ResolvePathTemp, but a mod folder holding the file answers instead of the Data folder. Only for reads:
    // a mod folder never takes the game's own files, so anything that writes keeps ResolvePathTemp.
    const char* ResolveReadPathTemp(const char* apPath);
    // As above into the caller's buffer; false if it does not fit.
    bool ResolvePath(const char* apPath, char* apOut, size_t auiSize);
    int MakeDirectory(const char* apPath);
    // Marks the Data folder below the working directory as read-only for the lookup cache (call once at startup).
    void IndexDataFolder();
    FILE* OpenFile(const char* apPath, const char* apMode);
}
// fopen resolves the path like every other file call.
#ifdef __APPLE__
#include <fstream>   // libc++ calls fopen inline here; parse it before the macro
#endif
#define fopen(p, m) port::OpenFile((p), (m))
#endif


// ---------------------------------------------------------------------------------------------------------------
// Compiler keywords
#define __cdecl
#define __stdcall
#define __fastcall
#define __thiscall
#define __clrcall
#define __w64
#define __ptr64
#define __unaligned
#define _cdecl
#define _stdcall
#define cdecl
#define WINAPI
#define WINAPIV
#define APIENTRY
#define CALLBACK
#define PASCAL
#define FAR
#define NEAR
#define far
#define near
#define CONST const
#define VOID void
#define IN
#define OUT
#define OPTIONAL
#define UNALIGNED
#define RESTRICTED_POINTER
#define DECLSPEC_NOINLINE __attribute__((noinline))
#define DECLSPEC_ALIGN(x) __attribute__((aligned(x)))
#define DECLSPEC_NOVTABLE
#define DECLSPEC_SELECTANY __attribute__((weak))
#define DECLSPEC_IMPORT
#define DECLSPEC_EXPORT
#define __forceinline inline __attribute__((always_inline))
#define __inline inline
#define _inline inline
#define __int8 char
#define __int16 short
#define __int32 int
#define __int64 long long
#define __assume(x) ((void)0)
#define __noop(...) ((void)0)
#define __debugbreak() __builtin_debugtrap()
#define DebugBreak() __builtin_debugtrap()
#define _alloca __builtin_alloca
#define _CRT_ALIGN(x) __attribute__((aligned(x)))
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
#define UNREFERENCED_PARAMETER(p) ((void)(p))
#define __FUNCSIG__ __PRETTY_FUNCTION__
#define __FUNCDNAME__ __func__

// __declspec(x) -> PORT_DECLSPEC_x
#define __declspec(x) PORT_DECLSPEC_##x
#define PORT_DECLSPEC_align(n) __attribute__((aligned(n)))
#define PORT_DECLSPEC_thread __thread
#define PORT_DECLSPEC_noinline __attribute__((noinline))
#define PORT_DECLSPEC_noreturn __attribute__((noreturn))
#define PORT_DECLSPEC_naked __attribute__((naked))
#define PORT_DECLSPEC_novtable
#define PORT_DECLSPEC_nothrow
#define PORT_DECLSPEC_dllimport
#define PORT_DECLSPEC_dllexport __attribute__((visibility("default")))
#define PORT_DECLSPEC_selectany __attribute__((weak))
#define PORT_DECLSPEC_restrict
#define PORT_DECLSPEC_noalias
#define PORT_DECLSPEC_deprecated(...) __attribute__((deprecated))
#define PORT_DECLSPEC_uuid(x)
#define PORT_DECLSPEC_property(...)
#define PORT_DECLSPEC_empty_bases

// Structured exception handling: the guarded block always runs; handlers never do. Not with C++ exceptions on
// (the RHI) under libstdc++, which uses __try itself there.
#if !defined(__cpp_exceptions) || defined(_LIBCPP_VERSION)
#define __try if (1)
#define __except(x) else if (0)
#define __finally
#define __leave
#endif
#define EXCEPTION_EXECUTE_HANDLER 1

#ifdef __cplusplus
// winnt.h: bitwise operators for a flags enum.
#define DEFINE_ENUM_FLAG_OPERATORS(E)                                                                              \
    inline E operator|(E a, E b) { return E((std::underlying_type<E>::type)a | (std::underlying_type<E>::type)b); } \
    inline E& operator|=(E& a, E b) { return a = a | b; }                                                          \
    inline E operator&(E a, E b) { return E((std::underlying_type<E>::type)a & (std::underlying_type<E>::type)b); } \
    inline E& operator&=(E& a, E b) { return a = a & b; }                                                          \
    inline E operator~(E a) { return E(~(std::underlying_type<E>::type)a); }                                       \
    inline E operator^(E a, E b) { return E((std::underlying_type<E>::type)a ^ (std::underlying_type<E>::type)b); } \
    inline E& operator^=(E& a, E b) { return a = a ^ b; }
#endif
#define EXCEPTION_CONTINUE_SEARCH 0
#define GetExceptionCode() 0

// ---------------------------------------------------------------------------------------------------------------
// Types (Windows widths)
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned char UCHAR;
typedef unsigned char BOOLEAN;
typedef char CHAR;
typedef char CCHAR;
typedef signed char INT8;
typedef unsigned char UINT8;
typedef short SHORT;
typedef short INT16;
typedef unsigned short USHORT;
typedef unsigned short WORD;
typedef unsigned short UINT16;
typedef unsigned short ATOM;
typedef int INT;
typedef int INT32;
typedef int LONG;
typedef int LONG32;
typedef unsigned int UINT;
typedef unsigned int UINT32;
typedef unsigned int ULONG;
typedef unsigned int ULONG32;
typedef unsigned int DWORD;
typedef unsigned int DWORD32;
typedef long long LONGLONG;
typedef long long INT64;
typedef long long LONG64;
typedef unsigned long long ULONGLONG;
typedef unsigned long long UINT64;
typedef unsigned long long ULONG64;
typedef unsigned long long DWORD64;
typedef unsigned long long QWORD;
typedef intptr_t INT_PTR;
typedef intptr_t LONG_PTR;
typedef intptr_t SSIZE_T;
typedef uintptr_t UINT_PTR;
typedef uintptr_t ULONG_PTR;
typedef uintptr_t DWORD_PTR;
typedef uintptr_t SIZE_T;
typedef float FLOAT;
typedef double DOUBLE;
typedef wchar_t WCHAR;
typedef char TCHAR;
typedef unsigned char TBYTE;
typedef int HRESULT;
typedef LONG_PTR LRESULT;
typedef UINT_PTR WPARAM;
typedef LONG_PTR LPARAM;
typedef DWORD LCID;
typedef DWORD COLORREF;
typedef void* PVOID;
typedef void* LPVOID;
typedef const void* LPCVOID;
typedef BOOL* LPBOOL;
typedef BOOL* PBOOL;
typedef BYTE* LPBYTE;
typedef BYTE* PBYTE;
typedef WORD* LPWORD;
typedef WORD* PWORD;
typedef DWORD* LPDWORD;
typedef DWORD* PDWORD;
typedef LONG* LPLONG;
typedef LONG* PLONG;
typedef ULONG* PULONG;
typedef UINT* PUINT;
typedef UINT* LPUINT;
typedef INT* LPINT;
typedef INT* PINT;
typedef float* PFLOAT;
typedef SIZE_T* PSIZE_T;
typedef ULONG_PTR* PULONG_PTR;
typedef DWORD_PTR* PDWORD_PTR;
typedef LONGLONG* PLONGLONG;
typedef ULONGLONG* PULONGLONG;
typedef char* LPSTR;
typedef char* PSTR;
typedef char* NPSTR;
typedef char* PCHAR;
typedef const char* LPCSTR;
typedef const char* PCSTR;
typedef char* LPTSTR;
typedef char* PTSTR;
typedef const char* LPCTSTR;
typedef const char* PCTSTR;
typedef WCHAR* LPWSTR;
typedef WCHAR* PWSTR;
typedef WCHAR* PWCHAR;
typedef const WCHAR* LPCWSTR;
typedef const WCHAR* PCWSTR;
typedef void* HANDLE;
typedef HANDLE* PHANDLE;
typedef HANDLE* LPHANDLE;
typedef void* HGLOBAL;
typedef void* HLOCAL;
typedef void* HRSRC;
typedef void* HMMIO;
typedef void* FARPROC;
typedef int (*PROC)();
typedef void* HWAVEOUT;
typedef DWORD ACCESS_MASK;
typedef DWORD MMRESULT;
typedef DWORD FOURCC;
typedef char* HPSTR;
typedef long HFILE_;   // never stored in game structs
#define DECLARE_PORT_HANDLE(name) struct name##__; typedef struct name##__* name
DECLARE_PORT_HANDLE(HWND);
DECLARE_PORT_HANDLE(HINSTANCE);
DECLARE_PORT_HANDLE(HMONITOR);
DECLARE_PORT_HANDLE(HDC);
DECLARE_PORT_HANDLE(HGLRC);
DECLARE_PORT_HANDLE(HICON);
DECLARE_PORT_HANDLE(HBRUSH);
DECLARE_PORT_HANDLE(HKEY);
DECLARE_PORT_HANDLE(HMENU);
DECLARE_PORT_HANDLE(HFONT);
DECLARE_PORT_HANDLE(HBITMAP);
DECLARE_PORT_HANDLE(HPEN);
DECLARE_PORT_HANDLE(HRGN);
DECLARE_PORT_HANDLE(HPALETTE);
DECLARE_PORT_HANDLE(HTASK);
DECLARE_PORT_HANDLE(HKL);
typedef HICON HCURSOR;
typedef void* HGDIOBJ;
typedef HINSTANCE HMODULE;
typedef HKEY* PHKEY;
typedef int HFILE;
#define HFILE_ERROR ((HFILE)-1)

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef NULL
#define NULL 0
#endif
#define MAX_PATH 260
#define _MAX_PATH 260
#define _MAX_DRIVE 3
#define _MAX_DIR 256
#define _MAX_FNAME 256
#define _MAX_EXT 256
#define INFINITE 0xFFFFFFFFu
#define INVALID_HANDLE_VALUE ((HANDLE)(LONG_PTR)-1)
#define INVALID_FILE_SIZE ((DWORD)0xFFFFFFFF)
#define INVALID_SET_FILE_POINTER ((DWORD)-1)
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)

#define MAKEWORD(a, b) ((WORD)(((BYTE)((DWORD_PTR)(a) & 0xff)) | ((WORD)((BYTE)((DWORD_PTR)(b) & 0xff))) << 8))
#define MAKELONG(a, b) ((LONG)(((WORD)((DWORD_PTR)(a) & 0xffff)) | ((DWORD)((WORD)((DWORD_PTR)(b) & 0xffff))) << 16))
#define LOWORD(l) ((WORD)((DWORD_PTR)(l) & 0xffff))
#define HIWORD(l) ((WORD)((DWORD_PTR)(l) >> 16))
#define LOBYTE(w) ((BYTE)((DWORD_PTR)(w) & 0xff))
#define HIBYTE(w) ((BYTE)((DWORD_PTR)(w) >> 8))
#define MAKEFOURCC(a, b, c, d) ((DWORD)(BYTE)(a) | ((DWORD)(BYTE)(b) << 8) | ((DWORD)(BYTE)(c) << 16) | ((DWORD)(BYTE)(d) << 24))
#define mmioFOURCC MAKEFOURCC
#define RGB(r, g, b) ((COLORREF)(((BYTE)(r) | ((WORD)((BYTE)(g)) << 8)) | (((DWORD)(BYTE)(b)) << 16)))
#define __min(a, b) (((a) < (b)) ? (a) : (b))
#define __max(a, b) (((a) > (b)) ? (a) : (b))

#define S_OK ((HRESULT)0)
#define S_FALSE ((HRESULT)1)
#define E_FAIL ((HRESULT)0x80004005)
#define E_NOTIMPL ((HRESULT)0x80004001)
#define E_NOINTERFACE ((HRESULT)0x80004002)
#define E_POINTER ((HRESULT)0x80004003)
#define E_ABORT ((HRESULT)0x80004004)
#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_INVALIDARG ((HRESULT)0x80070057)
#define E_PENDING ((HRESULT)0x8000000A)
#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#define FAILED(hr) (((HRESULT)(hr)) < 0)
#define MAKE_HRESULT(sev, fac, code) ((HRESULT)(((unsigned int)(sev) << 31) | ((unsigned int)(fac) << 16) | ((unsigned int)(code))))
#define HRESULT_FROM_WIN32(x) ((HRESULT)(x) <= 0 ? ((HRESULT)(x)) : ((HRESULT)(((x) & 0x0000FFFF) | (7 << 16) | 0x80000000)))

typedef union _LARGE_INTEGER
{
    struct { DWORD LowPart; LONG HighPart; };
    struct { DWORD LowPart; LONG HighPart; } u;
    LONGLONG QuadPart;
} LARGE_INTEGER, *PLARGE_INTEGER;
typedef union _ULARGE_INTEGER
{
    struct { DWORD LowPart; DWORD HighPart; };
    struct { DWORD LowPart; DWORD HighPart; } u;
    ULONGLONG QuadPart;
} ULARGE_INTEGER, *PULARGE_INTEGER;

typedef struct _FILETIME { DWORD dwLowDateTime, dwHighDateTime; } FILETIME, *PFILETIME, *LPFILETIME;
typedef struct _SYSTEMTIME
{
    WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
} SYSTEMTIME, *PSYSTEMTIME, *LPSYSTEMTIME;
typedef struct tagRECT { LONG left, top, right, bottom; } RECT, *PRECT, *LPRECT;
typedef const RECT* LPCRECT;
typedef struct _RGNDATA RGNDATA;   // only passed by pointer (rhi::Device::Present)
typedef struct tagPOINT { LONG x, y; } POINT, *PPOINT, *LPPOINT;
typedef struct tagSIZE { LONG cx, cy; } SIZE, *PSIZE, *LPSIZE;
typedef struct tagPALETTEENTRY { BYTE peRed, peGreen, peBlue, peFlags; } PALETTEENTRY, *LPPALETTEENTRY;
typedef struct tagRGBQUAD { BYTE rgbBlue, rgbGreen, rgbRed, rgbReserved; } RGBQUAD;
typedef struct tagMSG { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; } MSG, *LPMSG;

typedef struct _GUID
{
    unsigned int Data1;
    unsigned short Data2, Data3;
    unsigned char Data4[8];
} GUID, IID, CLSID, *LPGUID, *LPIID, *LPCLSID;
typedef const GUID* LPCGUID;
#ifdef __cplusplus
typedef const GUID& REFGUID;
typedef const IID& REFIID;
typedef const CLSID& REFCLSID;
inline bool IsEqualGUID(REFGUID a, REFGUID b) { return !memcmp(&a, &b, sizeof(GUID)); }
inline bool operator==(REFGUID a, REFGUID b) { return IsEqualGUID(a, b); }
inline bool operator!=(REFGUID a, REFGUID b) { return !IsEqualGUID(a, b); }
#define IsEqualIID(a, b) IsEqualGUID(a, b)
#define IsEqualCLSID(a, b) IsEqualGUID(a, b)
#define DEFINE_GUID(name, l, w1, w2, b1, b2, b3, b4, b5, b6, b7, b8) \
    extern "C" const GUID __attribute__((weak)) name = {l, w1, w2, {b1, b2, b3, b4, b5, b6, b7, b8}}
#endif

typedef struct _SECURITY_ATTRIBUTES { DWORD nLength; LPVOID lpSecurityDescriptor; BOOL bInheritHandle; }
    SECURITY_ATTRIBUTES, *PSECURITY_ATTRIBUTES, *LPSECURITY_ATTRIBUTES;
typedef struct _OVERLAPPED { ULONG_PTR Internal, InternalHigh; DWORD Offset, OffsetHigh; HANDLE hEvent; }
    OVERLAPPED, *LPOVERLAPPED;

// ---------------------------------------------------------------------------------------------------------------
// Errors
#define ERROR_SUCCESS 0
#define NO_ERROR 0
#define ERROR_FILE_NOT_FOUND 2
#define ERROR_PATH_NOT_FOUND 3
#define ERROR_ACCESS_DENIED 5
#define ERROR_INVALID_HANDLE 6
#define ERROR_NOT_ENOUGH_MEMORY 8
#define ERROR_NO_MORE_FILES 18
#define ERROR_HANDLE_EOF 38
#define ERROR_FILE_EXISTS 80
#define ERROR_INVALID_PARAMETER 87
#define ERROR_DISK_FULL 112
#define ERROR_INSUFFICIENT_BUFFER 122
#define ERROR_ALREADY_EXISTS 183
#define ERROR_NO_MORE_ITEMS 259
#define ERROR_IO_PENDING 997
#define WAIT_OBJECT_0 0u
#define WAIT_ABANDONED 0x80u
#define WAIT_TIMEOUT 258u
#define WAIT_FAILED 0xFFFFFFFFu
#define STILL_ACTIVE 259
#define MAXIMUM_WAIT_OBJECTS 64

DWORD GetLastError();
void SetLastError(DWORD auiError);
DWORD FormatMessageA(DWORD dwFlags, LPCVOID lpSource, DWORD dwMessageId, DWORD dwLanguageId, LPSTR lpBuffer,
                     DWORD nSize, va_list* Arguments);
#define FORMAT_MESSAGE_ALLOCATE_BUFFER 0x100
#define FORMAT_MESSAGE_IGNORE_INSERTS 0x200
#define FORMAT_MESSAGE_FROM_STRING 0x400
#define FORMAT_MESSAGE_FROM_SYSTEM 0x1000
#define LANG_NEUTRAL 0
#define SUBLANG_DEFAULT 1
#define MAKELANGID(p, s) ((((WORD)(s)) << 10) | (WORD)(p))
HLOCAL LocalFree(HLOCAL hMem);
HLOCAL LocalAlloc(UINT uFlags, SIZE_T uBytes);
#define LMEM_FIXED 0
#define LPTR 0x40
HGLOBAL GlobalAlloc(UINT uFlags, SIZE_T dwBytes);
HGLOBAL GlobalFree(HGLOBAL hMem);
LPVOID GlobalLock(HGLOBAL hMem);
BOOL GlobalUnlock(HGLOBAL hMem);
#define GMEM_FIXED 0
#define GMEM_MOVEABLE 2
#define GMEM_ZEROINIT 0x40
#define GPTR 0x40

// ---------------------------------------------------------------------------------------------------------------
// Interlocked (full barriers, as on Windows)
#ifdef __cplusplus
inline LONG InterlockedIncrement(volatile LONG* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedDecrement(volatile LONG* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchange(volatile LONG* p, LONG v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchangeAdd(volatile LONG* p, LONG v) { return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedAdd(volatile LONG* p, LONG v) { return __atomic_add_fetch(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedOr(volatile LONG* p, LONG v) { return __atomic_fetch_or(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedAnd(volatile LONG* p, LONG v) { return __atomic_fetch_and(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedXor(volatile LONG* p, LONG v) { return __atomic_fetch_xor(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedCompareExchange(volatile LONG* p, LONG v, LONG c)
{
    __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    return c;
}
inline LONGLONG InterlockedIncrement64(volatile LONGLONG* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedDecrement64(volatile LONGLONG* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedExchange64(volatile LONGLONG* p, LONGLONG v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedExchangeAdd64(volatile LONGLONG* p, LONGLONG v) { return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedAdd64(volatile LONGLONG* p, LONGLONG v) { return __atomic_add_fetch(p, v, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedCompareExchange64(volatile LONGLONG* p, LONGLONG v, LONGLONG c)
{
    __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    return c;
}
inline PVOID InterlockedExchangePointer(PVOID volatile* p, PVOID v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
inline PVOID InterlockedCompareExchangePointer(PVOID volatile* p, PVOID v, PVOID c)
{
    __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    return c;
}
// The engine passes UInt32*/SInt32* (int-based) as LONG*; these keep that working for unsigned counters.
inline LONG InterlockedIncrement(volatile unsigned int* p) { return (LONG)__atomic_add_fetch(p, 1u, __ATOMIC_SEQ_CST); }
inline LONG InterlockedDecrement(volatile unsigned int* p) { return (LONG)__atomic_sub_fetch(p, 1u, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchange(volatile unsigned int* p, LONG v) { return (LONG)__atomic_exchange_n(p, (unsigned int)v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchangeAdd(volatile unsigned int* p, LONG v) { return (LONG)__atomic_fetch_add(p, (unsigned int)v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedCompareExchange(volatile unsigned int* p, LONG v, LONG c)
{
    unsigned int e = (unsigned int)c;
    __atomic_compare_exchange_n(p, &e, (unsigned int)v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    return (LONG)e;
}
#define InterlockedCompareExchangeAcquire InterlockedCompareExchange
#define InterlockedCompareExchangeRelease InterlockedCompareExchange
#define _InterlockedIncrement InterlockedIncrement
#define _InterlockedDecrement InterlockedDecrement
#define _InterlockedExchange InterlockedExchange
#define _InterlockedExchangeAdd InterlockedExchangeAdd
#define _InterlockedCompareExchange InterlockedCompareExchange
#define _InterlockedCompareExchange64 InterlockedCompareExchange64
#define _InterlockedExchangePointer InterlockedExchangePointer
#define _InterlockedCompareExchangePointer InterlockedCompareExchangePointer
#define _InterlockedOr InterlockedOr
#define _InterlockedAnd InterlockedAnd
#endif
#define MemoryBarrier() __atomic_thread_fence(__ATOMIC_SEQ_CST)
#define _ReadWriteBarrier() __atomic_signal_fence(__ATOMIC_SEQ_CST)
#define _ReadBarrier() __atomic_signal_fence(__ATOMIC_SEQ_CST)
#define _WriteBarrier() __atomic_signal_fence(__ATOMIC_SEQ_CST)
#define YieldProcessor() _mm_pause()

// ---------------------------------------------------------------------------------------------------------------
// Timing
DWORD GetTickCount();
ULONGLONG GetTickCount64();
DWORD timeGetTime();
MMRESULT timeBeginPeriod(UINT uPeriod);
MMRESULT timeEndPeriod(UINT uPeriod);
#define TIMERR_NOERROR 0
BOOL QueryPerformanceCounter(LARGE_INTEGER* lpPerformanceCount);
BOOL QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency);
void Sleep(DWORD dwMilliseconds);
DWORD SleepEx(DWORD dwMilliseconds, BOOL bAlertable);
void GetLocalTime(LPSYSTEMTIME lpSystemTime);
void GetSystemTime(LPSYSTEMTIME lpSystemTime);
void GetSystemTimeAsFileTime(LPFILETIME lpFileTime);
BOOL FileTimeToSystemTime(const FILETIME* lpFileTime, LPSYSTEMTIME lpSystemTime);
BOOL SystemTimeToFileTime(const SYSTEMTIME* lpSystemTime, LPFILETIME lpFileTime);
BOOL FileTimeToLocalFileTime(const FILETIME* lpFileTime, LPFILETIME lpLocalFileTime);
BOOL LocalFileTimeToFileTime(const FILETIME* lpLocalFileTime, LPFILETIME lpFileTime);
BOOL SystemTimeToTzSpecificLocalTime(const void* lpTimeZone, const SYSTEMTIME* lpUniversalTime, LPSYSTEMTIME lpLocalTime);
LONG CompareFileTime(const FILETIME* lpFileTime1, const FILETIME* lpFileTime2);

// ---------------------------------------------------------------------------------------------------------------
// Threads and synchronisation. HANDLEs are Port objects (thread, event, semaphore, mutex, file, find).
typedef DWORD (*LPTHREAD_START_ROUTINE)(LPVOID lpThreadParameter);
typedef LPTHREAD_START_ROUTINE PTHREAD_START_ROUTINE;
#define CREATE_SUSPENDED 0x4
#define STACK_SIZE_PARAM_IS_A_RESERVATION 0x10000
#define THREAD_PRIORITY_LOWEST (-2)
#define THREAD_PRIORITY_BELOW_NORMAL (-1)
#define THREAD_PRIORITY_NORMAL 0
#define THREAD_PRIORITY_ABOVE_NORMAL 1
#define THREAD_PRIORITY_HIGHEST 2
#define THREAD_PRIORITY_TIME_CRITICAL 15
#define THREAD_PRIORITY_IDLE (-15)
#define THREAD_PRIORITY_ERROR_RETURN 0x7fffffff
HANDLE CreateThread(LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress,
                    LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId);
DWORD ResumeThread(HANDLE hThread);
DWORD SuspendThread(HANDLE hThread);
void ExitThread(DWORD dwExitCode) __attribute__((noreturn));
BOOL TerminateThread(HANDLE hThread, DWORD dwExitCode);
BOOL GetExitCodeThread(HANDLE hThread, LPDWORD lpExitCode);
DWORD GetCurrentThreadId();
HANDLE GetCurrentThread();
DWORD GetThreadId(HANDLE hThread);
HANDLE GetCurrentProcess();
DWORD GetCurrentProcessId();
BOOL SetThreadPriority(HANDLE hThread, int nPriority);
int GetThreadPriority(HANDLE hThread);
DWORD_PTR SetThreadAffinityMask(HANDLE hThread, DWORD_PTR dwThreadAffinityMask);
DWORD SetThreadIdealProcessor(HANDLE hThread, DWORD dwIdealProcessor);
BOOL SetPriorityClass(HANDLE hProcess, DWORD dwPriorityClass);
BOOL SwitchToThread();
BOOL CloseHandle(HANDLE hObject);
BOOL DuplicateHandle(HANDLE, HANDLE hSource, HANDLE, LPHANDLE lpTarget, DWORD, BOOL, DWORD);
#define DUPLICATE_SAME_ACCESS 2
DWORD WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
DWORD WaitForSingleObjectEx(HANDLE hHandle, DWORD dwMilliseconds, BOOL bAlertable);
DWORD WaitForMultipleObjects(DWORD nCount, const HANDLE* lpHandles, BOOL bWaitAll, DWORD dwMilliseconds);
HANDLE CreateEventA(LPSECURITY_ATTRIBUTES lpEventAttributes, BOOL bManualReset, BOOL bInitialState, LPCSTR lpName);
BOOL SetEvent(HANDLE hEvent);
BOOL ResetEvent(HANDLE hEvent);
BOOL PulseEvent(HANDLE hEvent);
HANDLE CreateSemaphoreA(LPSECURITY_ATTRIBUTES lpSemaphoreAttributes, LONG lInitialCount, LONG lMaximumCount, LPCSTR lpName);
BOOL ReleaseSemaphore(HANDLE hSemaphore, LONG lReleaseCount, LPLONG lpPreviousCount);
HANDLE CreateMutexA(LPSECURITY_ATTRIBUTES lpMutexAttributes, BOOL bInitialOwner, LPCSTR lpName);
BOOL ReleaseMutex(HANDLE hMutex);
#define CreateEvent CreateEventA
#define CreateSemaphore CreateSemaphoreA
#define CreateMutex CreateMutexA

// Same size and fields as the Windows x64 struct (game structs embed it); LockSemaphore holds the mutex.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    LONG LockCount;
    LONG RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    ULONG_PTR SpinCount;
} CRITICAL_SECTION, RTL_CRITICAL_SECTION, *LPCRITICAL_SECTION, *PCRITICAL_SECTION;
void InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
BOOL InitializeCriticalSectionAndSpinCount(LPCRITICAL_SECTION lpCriticalSection, DWORD dwSpinCount);
BOOL InitializeCriticalSectionEx(LPCRITICAL_SECTION lpCriticalSection, DWORD dwSpinCount, DWORD Flags);
DWORD SetCriticalSectionSpinCount(LPCRITICAL_SECTION lpCriticalSection, DWORD dwSpinCount);
void DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
BOOL TryEnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);

#define TLS_OUT_OF_INDEXES ((DWORD)0xFFFFFFFF)
DWORD TlsAlloc();
BOOL TlsFree(DWORD dwTlsIndex);
LPVOID TlsGetValue(DWORD dwTlsIndex);
BOOL TlsSetValue(DWORD dwTlsIndex, LPVOID lpTlsValue);

typedef struct _SYSTEM_INFO
{
    union { DWORD dwOemId; struct { WORD wProcessorArchitecture; WORD wReserved; }; };
    DWORD dwPageSize;
    LPVOID lpMinimumApplicationAddress, lpMaximumApplicationAddress;
    DWORD_PTR dwActiveProcessorMask;
    DWORD dwNumberOfProcessors, dwProcessorType, dwAllocationGranularity;
    WORD wProcessorLevel, wProcessorRevision;
} SYSTEM_INFO, *LPSYSTEM_INFO;
void GetSystemInfo(LPSYSTEM_INFO lpSystemInfo);
#define GetNativeSystemInfo GetSystemInfo
BOOL IsProcessorFeaturePresent(DWORD ProcessorFeature);
#define PF_XMMI_INSTRUCTIONS_AVAILABLE 6
#define PF_XMMI64_INSTRUCTIONS_AVAILABLE 10

// ---------------------------------------------------------------------------------------------------------------
// Memory
#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
#define MEM_DECOMMIT 0x4000
#define MEM_RELEASE 0x8000
#define MEM_FREE 0x10000
#define MEM_PRIVATE 0x20000
#define MEM_RESET 0x80000
#define MEM_TOP_DOWN 0x100000
#define MEM_LARGE_PAGES 0x20000000
#define PAGE_NOACCESS 0x01
#define PAGE_READONLY 0x02
#define PAGE_READWRITE 0x04
#define PAGE_EXECUTE 0x10
#define PAGE_EXECUTE_READ 0x20
#define PAGE_EXECUTE_READWRITE 0x40
#define PAGE_GUARD 0x100
#define PAGE_NOCACHE 0x200
typedef struct _MEMORY_BASIC_INFORMATION
{
    PVOID BaseAddress, AllocationBase;
    DWORD AllocationProtect;
    WORD PartitionId;
    SIZE_T RegionSize;
    DWORD State, Protect, Type;
} MEMORY_BASIC_INFORMATION, *PMEMORY_BASIC_INFORMATION;
LPVOID VirtualAlloc(LPVOID lpAddress, SIZE_T dwSize, DWORD flAllocationType, DWORD flProtect);
BOOL VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType);
BOOL VirtualProtect(LPVOID lpAddress, SIZE_T dwSize, DWORD flNewProtect, PDWORD lpflOldProtect);
SIZE_T VirtualQuery(LPCVOID lpAddress, PMEMORY_BASIC_INFORMATION lpBuffer, SIZE_T dwLength);
#define HEAP_ZERO_MEMORY 0x8
#define HEAP_NO_SERIALIZE 0x1
#define HEAP_GENERATE_EXCEPTIONS 0x4
HANDLE GetProcessHeap();
HANDLE HeapCreate(DWORD flOptions, SIZE_T dwInitialSize, SIZE_T dwMaximumSize);
BOOL HeapDestroy(HANDLE hHeap);
LPVOID HeapAlloc(HANDLE hHeap, DWORD dwFlags, SIZE_T dwBytes);
LPVOID HeapReAlloc(HANDLE hHeap, DWORD dwFlags, LPVOID lpMem, SIZE_T dwBytes);
BOOL HeapFree(HANDLE hHeap, DWORD dwFlags, LPVOID lpMem);
SIZE_T HeapSize(HANDLE hHeap, DWORD dwFlags, LPCVOID lpMem);
BOOL HeapValidate(HANDLE hHeap, DWORD dwFlags, LPCVOID lpMem);
SIZE_T HeapCompact(HANDLE hHeap, DWORD dwFlags);
typedef struct _MEMORYSTATUS
{
    DWORD dwLength, dwMemoryLoad;
    SIZE_T dwTotalPhys, dwAvailPhys, dwTotalPageFile, dwAvailPageFile, dwTotalVirtual, dwAvailVirtual;
} MEMORYSTATUS, *LPMEMORYSTATUS;
void GlobalMemoryStatus(LPMEMORYSTATUS lpBuffer);
size_t _msize(void* p);
void* _aligned_malloc(size_t size, size_t alignment);
void* _aligned_realloc(void* p, size_t size, size_t alignment);
void _aligned_free(void* p);
#define ZeroMemory(p, n) memset((p), 0, (n))
#define RtlZeroMemory(p, n) memset((p), 0, (n))
#define SecureZeroMemory(p, n) memset((p), 0, (n))
#define FillMemory(p, n, v) memset((p), (v), (n))
#define CopyMemory(d, s, n) memcpy((d), (s), (n))
#define RtlCopyMemory(d, s, n) memcpy((d), (s), (n))
#define MoveMemory(d, s, n) memmove((d), (s), (n))
#define RtlMoveMemory(d, s, n) memmove((d), (s), (n))

// ---------------------------------------------------------------------------------------------------------------
// Files. Every path goes through port::ResolvePath: backslashes become slashes and names match regardless of case.
#define GENERIC_READ 0x80000000u
#define GENERIC_WRITE 0x40000000u
#define GENERIC_EXECUTE 0x20000000u
#define GENERIC_ALL 0x10000000u
#define FILE_SHARE_READ 0x1
#define FILE_SHARE_WRITE 0x2
#define FILE_SHARE_DELETE 0x4
#define CREATE_NEW 1
#define CREATE_ALWAYS 2
#define OPEN_EXISTING 3
#define OPEN_ALWAYS 4
#define TRUNCATE_EXISTING 5
#define FILE_ATTRIBUTE_READONLY 0x1
#define FILE_ATTRIBUTE_HIDDEN 0x2
#define FILE_ATTRIBUTE_SYSTEM 0x4
#define FILE_ATTRIBUTE_DIRECTORY 0x10
#define FILE_ATTRIBUTE_ARCHIVE 0x20
#define FILE_ATTRIBUTE_NORMAL 0x80
#define FILE_ATTRIBUTE_TEMPORARY 0x100
#define FILE_FLAG_WRITE_THROUGH 0x80000000u
#define FILE_FLAG_OVERLAPPED 0x40000000u
#define FILE_FLAG_NO_BUFFERING 0x20000000u
#define FILE_FLAG_RANDOM_ACCESS 0x10000000u
#define FILE_FLAG_SEQUENTIAL_SCAN 0x08000000u
#define FILE_FLAG_DELETE_ON_CLOSE 0x04000000u
#define FILE_BEGIN 0
#define FILE_CURRENT 1
#define FILE_END 2
#define FILE_TYPE_DISK 1
#define DRIVE_UNKNOWN 0
#define DRIVE_NO_ROOT_DIR 1
#define DRIVE_REMOVABLE 2
#define DRIVE_FIXED 3
#define DRIVE_REMOTE 4
#define DRIVE_CDROM 5
#define DRIVE_RAMDISK 6
typedef struct _WIN32_FIND_DATAA
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
    DWORD nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
    CHAR cFileName[MAX_PATH];
    CHAR cAlternateFileName[14];
} WIN32_FIND_DATAA, WIN32_FIND_DATA, *PWIN32_FIND_DATAA, *LPWIN32_FIND_DATAA, *LPWIN32_FIND_DATA;
typedef struct _WIN32_FILE_ATTRIBUTE_DATA
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
    DWORD nFileSizeHigh, nFileSizeLow;
} WIN32_FILE_ATTRIBUTE_DATA, *LPWIN32_FILE_ATTRIBUTE_DATA;
typedef enum _GET_FILEEX_INFO_LEVELS { GetFileExInfoStandard } GET_FILEEX_INFO_LEVELS;
typedef struct _BY_HANDLE_FILE_INFORMATION
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
    DWORD dwVolumeSerialNumber, nFileSizeHigh, nFileSizeLow, nNumberOfLinks, nFileIndexHigh, nFileIndexLow;
} BY_HANDLE_FILE_INFORMATION, *LPBY_HANDLE_FILE_INFORMATION;
HANDLE CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes,
                   DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
BOOL ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, LPOVERLAPPED lpOverlapped);
BOOL WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten,
               LPOVERLAPPED lpOverlapped);
DWORD SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod);
BOOL SetFilePointerEx(HANDLE hFile, LARGE_INTEGER liDistanceToMove, PLARGE_INTEGER lpNewFilePointer, DWORD dwMoveMethod);
DWORD GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh);
BOOL GetFileSizeEx(HANDLE hFile, PLARGE_INTEGER lpFileSize);
BOOL SetEndOfFile(HANDLE hFile);
BOOL FlushFileBuffers(HANDLE hFile);
DWORD GetFileType(HANDLE hFile);
BOOL GetFileTime(HANDLE hFile, LPFILETIME lpCreationTime, LPFILETIME lpLastAccessTime, LPFILETIME lpLastWriteTime);
BOOL SetFileTime(HANDLE hFile, const FILETIME* lpCreationTime, const FILETIME* lpLastAccessTime, const FILETIME* lpLastWriteTime);
BOOL GetFileInformationByHandle(HANDLE hFile, LPBY_HANDLE_FILE_INFORMATION lpFileInformation);
DWORD GetFileAttributesA(LPCSTR lpFileName);
BOOL GetFileAttributesExA(LPCSTR lpFileName, GET_FILEEX_INFO_LEVELS fInfoLevelId, LPVOID lpFileInformation);
BOOL SetFileAttributesA(LPCSTR lpFileName, DWORD dwFileAttributes);
HANDLE FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData);
BOOL FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData);
BOOL FindClose(HANDLE hFindFile);
BOOL CreateDirectoryA(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES lpSecurityAttributes);
BOOL RemoveDirectoryA(LPCSTR lpPathName);
BOOL DeleteFileA(LPCSTR lpFileName);
BOOL CopyFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists);
BOOL MoveFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName);
BOOL MoveFileExA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, DWORD dwFlags);
#define MOVEFILE_REPLACE_EXISTING 1
#define MOVEFILE_COPY_ALLOWED 2
#define MOVEFILE_WRITE_THROUGH 8
DWORD GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer);
BOOL SetCurrentDirectoryA(LPCSTR lpPathName);
DWORD GetFullPathNameA(LPCSTR lpFileName, DWORD nBufferLength, LPSTR lpBuffer, LPSTR* lpFilePart);
DWORD GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer);
UINT GetTempFileNameA(LPCSTR lpPathName, LPCSTR lpPrefixString, UINT uUnique, LPSTR lpTempFileName);
DWORD GetModuleFileNameA(HMODULE hModule, LPSTR lpFilename, DWORD nSize);
HMODULE GetModuleHandleA(LPCSTR lpModuleName);
HMODULE LoadLibraryA(LPCSTR lpLibFileName);
FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName);
BOOL FreeLibrary(HMODULE hLibModule);
BOOL GetDiskFreeSpaceExA(LPCSTR lpDirectoryName, PULARGE_INTEGER lpFreeBytesAvailableToCaller,
                         PULARGE_INTEGER lpTotalNumberOfBytes, PULARGE_INTEGER lpTotalNumberOfFreeBytes);
BOOL GetDiskFreeSpaceA(LPCSTR lpRootPathName, LPDWORD lpSectorsPerCluster, LPDWORD lpBytesPerSector,
                       LPDWORD lpNumberOfFreeClusters, LPDWORD lpTotalNumberOfClusters);
UINT GetDriveTypeA(LPCSTR lpRootPathName);
DWORD GetLogicalDrives();
BOOL GetVolumeInformationA(LPCSTR, LPSTR, DWORD, LPDWORD, LPDWORD, LPDWORD, LPSTR, DWORD);
#define CreateFile CreateFileA
#define GetFileAttributes GetFileAttributesA
#define GetFileAttributesEx GetFileAttributesExA
#define SetFileAttributes SetFileAttributesA
#define FindFirstFile FindFirstFileA
#define FindNextFile FindNextFileA
#define CreateDirectory CreateDirectoryA
#define RemoveDirectory RemoveDirectoryA
#define DeleteFile DeleteFileA
#define CopyFile CopyFileA
#define MoveFile MoveFileA
#define GetCurrentDirectory GetCurrentDirectoryA
#define SetCurrentDirectory SetCurrentDirectoryA
#define GetFullPathName GetFullPathNameA
#define GetModuleFileName GetModuleFileNameA
#define GetModuleHandle GetModuleHandleA
#define LoadLibrary LoadLibraryA
#define GetDiskFreeSpaceEx GetDiskFreeSpaceExA
#define GetDriveType GetDriveTypeA
#define GetTempPath GetTempPathA

// INI files (Windows semantics: case-insensitive sections and keys, write in place).
DWORD GetPrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpDefault, LPSTR lpReturnedString, DWORD nSize,
                               LPCSTR lpFileName);
UINT GetPrivateProfileIntA(LPCSTR lpAppName, LPCSTR lpKeyName, INT nDefault, LPCSTR lpFileName);
BOOL WritePrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpString, LPCSTR lpFileName);
DWORD GetPrivateProfileSectionA(LPCSTR lpAppName, LPSTR lpReturnedString, DWORD nSize, LPCSTR lpFileName);
DWORD GetPrivateProfileSectionNamesA(LPSTR lpszReturnBuffer, DWORD nSize, LPCSTR lpFileName);
BOOL WritePrivateProfileSectionA(LPCSTR lpAppName, LPCSTR lpString, LPCSTR lpFileName);
#define GetPrivateProfileString GetPrivateProfileStringA
#define GetPrivateProfileInt GetPrivateProfileIntA
#define WritePrivateProfileString WritePrivateProfileStringA
#define GetPrivateProfileSection GetPrivateProfileSectionA

// Registry: nothing is stored; reads fail so callers take their defaults.
#define HKEY_CLASSES_ROOT ((HKEY)(ULONG_PTR)0x80000000)
#define HKEY_CURRENT_USER ((HKEY)(ULONG_PTR)0x80000001)
#define HKEY_LOCAL_MACHINE ((HKEY)(ULONG_PTR)0x80000002)
#define HKEY_USERS ((HKEY)(ULONG_PTR)0x80000003)
#define KEY_QUERY_VALUE 0x1
#define KEY_SET_VALUE 0x2
#define KEY_READ 0x20019
#define KEY_WRITE 0x20006
#define KEY_ALL_ACCESS 0xF003F
#define KEY_WOW64_32KEY 0x200
#define REG_SZ 1
#define REG_BINARY 3
#define REG_DWORD 4
#define REG_OPTION_NON_VOLATILE 0
typedef DWORD REGSAM;
LONG RegOpenKeyExA(HKEY hKey, LPCSTR lpSubKey, DWORD ulOptions, REGSAM samDesired, PHKEY phkResult);
LONG RegCreateKeyExA(HKEY hKey, LPCSTR lpSubKey, DWORD Reserved, LPSTR lpClass, DWORD dwOptions, REGSAM samDesired,
                     LPSECURITY_ATTRIBUTES lpSecurityAttributes, PHKEY phkResult, LPDWORD lpdwDisposition);
LONG RegQueryValueExA(HKEY hKey, LPCSTR lpValueName, LPDWORD lpReserved, LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData);
LONG RegSetValueExA(HKEY hKey, LPCSTR lpValueName, DWORD Reserved, DWORD dwType, const BYTE* lpData, DWORD cbData);
LONG RegCloseKey(HKEY hKey);
#define RegOpenKeyEx RegOpenKeyExA
#define RegCreateKeyEx RegCreateKeyExA
#define RegQueryValueEx RegQueryValueExA
#define RegSetValueEx RegSetValueExA

// Shell folders: the XDG data folder stands in for Documents and Local AppData (see Port/Posix/Files.cpp).
#define CSIDL_PERSONAL 0x0005
#define CSIDL_MYDOCUMENTS 0x0005
#define CSIDL_APPDATA 0x001a
#define CSIDL_LOCAL_APPDATA 0x001c
#define CSIDL_COMMON_APPDATA 0x0023
#define CSIDL_FLAG_CREATE 0x8000
#define SHGFP_TYPE_CURRENT 0
HRESULT SHGetFolderPathA(HWND hwnd, int csidl, HANDLE hToken, DWORD dwFlags, LPSTR pszPath);
#define SHGetFolderPath SHGetFolderPathA

// ---------------------------------------------------------------------------------------------------------------
// Process, UI and strings
void ExitProcess(UINT uExitCode) __attribute__((noreturn));
BOOL TerminateProcess(HANDLE hProcess, UINT uExitCode);
void OutputDebugStringA(LPCSTR lpOutputString);
#define OutputDebugString OutputDebugStringA
BOOL IsDebuggerPresent();
int MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
#define MessageBox MessageBoxA
#define MB_OK 0x0
#define MB_OKCANCEL 0x1
#define MB_ABORTRETRYIGNORE 0x2
#define MB_YESNOCANCEL 0x3
#define MB_YESNO 0x4
#define MB_RETRYCANCEL 0x5
#define MB_ICONHAND 0x10
#define MB_ICONERROR 0x10
#define MB_ICONSTOP 0x10
#define MB_ICONQUESTION 0x20
#define MB_ICONEXCLAMATION 0x30
#define MB_ICONWARNING 0x30
#define MB_ICONASTERISK 0x40
#define MB_ICONINFORMATION 0x40
#define MB_TOPMOST 0x40000
#define MB_SETFOREGROUND 0x10000
#define MB_SYSTEMMODAL 0x1000
#define MB_TASKMODAL 0x2000
#define IDOK 1
#define IDCANCEL 2
#define IDABORT 3
#define IDRETRY 4
#define IDIGNORE 5
#define IDYES 6
#define IDNO 7
BOOL GetUserNameA(LPSTR lpBuffer, LPDWORD pcbBuffer);
BOOL GetComputerNameA(LPSTR lpBuffer, LPDWORD nSize);
#define GetUserName GetUserNameA
#define CP_ACP 0
#define CP_OEMCP 1
#define CP_UTF8 65001
#define MB_PRECOMPOSED 0x1
int MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr, int cbMultiByte, LPWSTR lpWideCharStr,
                        int cchWideChar);
int WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWSTR lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr,
                        int cbMultiByte, LPCSTR lpDefaultChar, LPBOOL lpUsedDefaultChar);
LPSTR CharLowerA(LPSTR lpsz);
LPSTR CharUpperA(LPSTR lpsz);
int lstrlenA(LPCSTR lpString);
LPSTR lstrcpyA(LPSTR lpString1, LPCSTR lpString2);
LPSTR lstrcatA(LPSTR lpString1, LPCSTR lpString2);
int lstrcmpiA(LPCSTR lpString1, LPCSTR lpString2);
int lstrcmpA(LPCSTR lpString1, LPCSTR lpString2);
#define lstrlen lstrlenA
#define lstrcpy lstrcpyA
#define lstrcat lstrcatA
#define lstrcmpi lstrcmpiA
#define lstrcmp lstrcmpA
#define wsprintfA sprintf
#define wsprintf sprintf
#define wvsprintfA vsprintf

// Windowing leftovers outside the SDL path: no OS windows exist besides SDL's.
HWND GetActiveWindow();
HWND GetForegroundWindow();
HWND GetDesktopWindow();
HWND FindWindowA(LPCSTR lpClassName, LPCSTR lpWindowName);
BOOL SetForegroundWindow(HWND hWnd);
int ShowCursor(BOOL bShow);
BOOL GetCursorPos(LPPOINT lpPoint);
BOOL SetCursorPos(int X, int Y);
BOOL ClipCursor(const RECT* lpRect);
BOOL ShowWindow(HWND hWnd, int nCmdShow);
BOOL IsIconic(HWND hWnd);
BOOL IsWindow(HWND hWnd);
BOOL GetClientRect(HWND hWnd, LPRECT lpRect);
BOOL GetWindowRect(HWND hWnd, LPRECT lpRect);
BOOL PostMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
BOOL SwapMouseButton(BOOL fSwap);
UINT GetDoubleClickTime();
int GetSystemMetrics(int nIndex);
int GetKeyNameTextA(LONG lParam, LPSTR lpString, int cchSize);   // Port/SDL/InputSDL.cpp
SHORT GetAsyncKeyState(int vKey);
SHORT GetKeyState(int vKey);
#define PostMessage PostMessageA
#define FindWindow FindWindowA
#define SW_HIDE 0
#define SW_SHOWNORMAL 1
#define SW_SHOW 5
#define SW_MINIMIZE 6
#define SW_RESTORE 9
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define SM_SWAPBUTTON 23
#define WM_NULL 0x0000
#define WM_CREATE 0x0001
#define WM_DESTROY 0x0002
#define WM_MOVE 0x0003
#define WM_SIZE 0x0005
#define WM_ACTIVATE 0x0006
#define WM_SETFOCUS 0x0007
#define WM_KILLFOCUS 0x0008
#define WM_PAINT 0x000F
#define WM_CLOSE 0x0010
#define WM_QUIT 0x0012
#define WM_ERASEBKGND 0x0014
#define WM_ACTIVATEAPP 0x001C
#define WM_SETCURSOR 0x0020
#define WM_WINDOWPOSCHANGED 0x0047
#define WM_NCHITTEST 0x0084
#define WM_NCACTIVATE 0x0086
#define WM_KEYDOWN 0x0100
#define WM_KEYUP 0x0101
#define WM_CHAR 0x0102
#define WM_SYSKEYDOWN 0x0104
#define WM_SYSKEYUP 0x0105
#define WM_SYSCOMMAND 0x0112
#define WM_MOUSEMOVE 0x0200
#define WM_USER 0x0400
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_ESCAPE 0x1B
#define VK_LSHIFT 0xA0
#define VK_RSHIFT 0xA1
#define VK_CAPITAL 0x14
#define VK_NUMLOCK 0x90
#define VK_SCROLL 0x91

// ---------------------------------------------------------------------------------------------------------------
// C runtime names
#define _stricmp strcasecmp
#define stricmp strcasecmp
#define _strcmpi strcasecmp
#define strcmpi strcasecmp
#define _strnicmp strncasecmp
#define strtok_s strtok_r
#define strnicmp strncasecmp
#define _mbsicmp(a, b) strcasecmp((const char*)(a), (const char*)(b))
#define _mbsnbicmp(a, b, n) strncasecmp((const char*)(a), (const char*)(b), (n))
#define _wcsicmp wcscasecmp
#define _wcsnicmp wcsncasecmp
#define _strdup strdup
#define _snprintf snprintf
#define _vsnprintf vsnprintf
#define _vsnwprintf vswprintf
#define _snwprintf swprintf
#define _vscprintf(f, a) vsnprintf(0, 0, (f), (a))
#define _strtoi64 strtoll
#define _strtoui64 strtoull
#define _atoi64 atoll
#define _wtoi(s) ((int)wcstol((s), 0, 10))
#define _isnan isnan
#define _finite isfinite
#define _copysign copysign
#define _hypot hypot
#define _hypotf hypotf
#define _chgsign(x) (-(x))
#define _fileno fileno
#define _getcwd getcwd
#define _chdir(p) chdir(port::ResolvePathTemp(p))
#define _rmdir(p) rmdir(port::ResolvePathTemp(p))
#define _unlink(p) unlink(port::ResolvePathTemp(p))
#define _mkdir(p) port::MakeDirectory(p)
// Existence checks, file sizes and plain reads take a mod folder's file when there is one, because port::OpenFile
// opens from there too: a check that stayed on the Data folder would deny a file the open then finds. Anything that
// may create or write keeps the plain path, so a mod folder never takes the game's own files.
#ifdef __cplusplus
namespace port
{
    inline const char* PathFor(const char* apPath, bool abWrites)
    {
        return abWrites ? ResolvePathTemp(apPath) : ResolveReadPathTemp(apPath);
    }
    inline int AccessFile(const char* apPath, int aiMode)
    {
        return access(PathFor(apPath, (aiMode & 2) != 0), aiMode);  // 2 is the only mode asking about writing
    }
    inline int OpenFileFD(const char* apPath, int aiFlags, int aiMode = 0666)
    {
        const bool bWrites = (aiFlags & (O_WRONLY | O_RDWR | O_CREAT | O_TRUNC | O_APPEND)) != 0;
        return open(PathFor(apPath, bWrites), aiFlags, aiMode);
    }
}  // namespace port
#endif
#define _access(p, m) port::AccessFile((p), (m))
#define _getpid getpid
#define _close close
#define _read read
#define _write write
#define _lseek lseek
#define _tell(fd) lseek((fd), 0, SEEK_CUR)
#define _O_RDONLY O_RDONLY
#define _O_WRONLY O_WRONLY
#define _O_RDWR O_RDWR
#define _O_CREAT O_CREAT
#define _O_TRUNC O_TRUNC
#define _O_EXCL O_EXCL
#define _O_APPEND O_APPEND
#define _O_BINARY 0
#define _O_TEXT 0
#define O_BINARY 0
#define O_TEXT 0
#define _S_IREAD S_IRUSR
#define _S_IWRITE S_IWUSR
#define _S_IFDIR S_IFDIR
#define _S_IFREG S_IFREG
#ifdef __cplusplus
struct _stat : public stat {};
inline int _stat(const char* p, struct _stat* s) { return stat(port::ResolveReadPathTemp(p), s); }
#endif
#define _stat32 _stat
#define _stat64 _stat
#define _stat64i32 _stat
#define _stati64 _stat
#define _fstat fstat
#define _fstat64 fstat
#define _fstati64 fstat
#define _ftelli64 ftello
#define _fseeki64 fseeko
#define _MAX_ENV 32767
#define _TRUNCATE ((size_t)-1)
#define _CRT_SECURE_NO_DEPRECATE
#define _set_printf_count_output(x) 0
#define _controlfp(n, m) 0u
#define _control87(n, m) 0u
#define _clearfp() 0u
#define _statusfp() 0u
#define _fpreset() ((void)0)
#define _MCW_PC 0x00030000
#define _PC_24 0x00020000
#define _PC_53 0x00010000
#define _PC_64 0x00000000
#define _MCW_EM 0x0008001f
#define _MCW_RC 0x00000300
#define _RC_NEAR 0x00000000
#define _EM_INVALID 0x00000010
#define _EM_DENORMAL 0x00080000
#define _EM_ZERODIVIDE 0x00000008
#define _EM_OVERFLOW 0x00000004
#define _EM_UNDERFLOW 0x00000002
#define _EM_INEXACT 0x00000001
#define _CW_DEFAULT 0
#define _HEAPOK (-2)
#define _heapchk() _HEAPOK
#define _heapmin() 0
#define _CrtCheckMemory() 1
#define _CrtSetDbgFlag(x) 0
#define _ASSERT(x) ((void)0)
#define _ASSERTE(x) ((void)0)
#define _RPT0(...) ((void)0)
#define _RPT1(...) ((void)0)
#define _RPT2(...) ((void)0)
#define _RPTF0(...) ((void)0)

#ifdef __cplusplus
extern "C++" {
#endif
char* _strlwr(char* s);
char* _strupr(char* s);
char* _itoa(int v, char* buf, int radix);
char* _ltoa(long v, char* buf, int radix);
char* _ultoa(unsigned long v, char* buf, int radix);
char* _i64toa(long long v, char* buf, int radix);
char* _ui64toa(unsigned long long v, char* buf, int radix);
char* _gcvt(double v, int digits, char* buf);
char* _fullpath(char* absPath, const char* relPath, size_t maxLength);
void _splitpath(const char* path, char* drive, char* dir, char* fname, char* ext);
void _makepath(char* path, const char* drive, const char* dir, const char* fname, const char* ext);
long _filelength(int fd);
int _kbhit();
#ifdef __cplusplus
}
#endif
#define strlwr _strlwr
#define strupr _strupr
#define itoa _itoa
#define ltoa _ltoa
#define ultoa _ultoa
#define gcvt _gcvt
#ifdef __cplusplus
// MSVC's secure CRT, with its array-size template forms (truncating rather than failing).
inline int strcpy_s(char* d, size_t n, const char* s) { strncpy(d, s, n); d[n - 1] = 0; return 0; }
template <size_t N> inline int strcpy_s(char (&d)[N], const char* s) { return strcpy_s(d, N, s); }
inline int strcat_s(char* d, size_t n, const char* s) { strncat(d, s, n - strlen(d) - 1); return 0; }
template <size_t N> inline int strcat_s(char (&d)[N], const char* s) { return strcat_s(d, N, s); }
inline int fopen_s(FILE** pp, const char* p, const char* m) { *pp = fopen(p, m); return *pp ? 0 : errno; }
inline unsigned char* _mbstok_s(unsigned char* s, const unsigned char* d, unsigned char** ctx)
{
    return (unsigned char*)strtok_r((char*)s, (const char*)d, (char**)ctx);
}
#define sscanf_s sscanf   // only numeric conversions are used: no buffer sizes to drop
// Multibyte code pages are not emulated: every byte is a single-byte character.
#define _MBC_SINGLE 0
#define _MBC_LEAD 1
#define _MBC_TRAIL 2
inline int _mbsbtype(const unsigned char*, size_t) { return _MBC_SINGLE; }
inline size_t _mbclen(const unsigned char*) { return 1; }
#else
#define strcpy_s(d, n, s) (strncpy((d), (s), (n)), (d)[(n) - 1] = 0, 0)
#define strcat_s(d, n, s) (strncat((d), (s), (n) - strlen(d) - 1), 0)
#endif
#define sprintf_s snprintf
static inline int strncpy_s(char* d, size_t n, const char* s, size_t c)
{
    size_t l = strnlen(s, c);
    if (l >= n)
        l = n - 1;
    memcpy(d, s, l);
    d[l] = 0;
    return 0;
}
#define vsprintf_s vsnprintf
#if defined(__cplusplus) && !defined(NOMINMAX)
// windows.h's min and max, as functions: macros would break the C++ headers.
// By value: decltype of the conditional on two named parameters is a reference to one of them.
template <class A, class B> inline auto max(A a, B b) -> typename std::decay<decltype(a > b ? a : b)>::type
{
    return a > b ? a : b;
}
template <class A, class B> inline auto min(A a, B b) -> typename std::decay<decltype(a < b ? a : b)>::type
{
    return a < b ? a : b;
}
#endif
#define _snprintf_s(b, n, c, ...) snprintf((b), (n), __VA_ARGS__)
#define _vsnprintf_s(b, n, c, f, a) vsnprintf((b), (n), (f), (a))

// _findfirst family (io.h)
struct _finddata_t
{
    unsigned attrib;
    long long time_create, time_access, time_write;
    unsigned long size;
    char name[MAX_PATH];
};
#define _finddata64i32_t _finddata_t
#define _finddatai64_t _finddata_t
#define _A_NORMAL 0x00
#define _A_RDONLY 0x01
#define _A_HIDDEN 0x02
#define _A_SYSTEM 0x04
#define _A_SUBDIR 0x10
#define _A_ARCH 0x20
intptr_t _findfirst(const char* filespec, struct _finddata_t* fileinfo);
int _findnext(intptr_t handle, struct _finddata_t* fileinfo);
int _findclose(intptr_t handle);
#define _findfirst64i32 _findfirst
#define _findnext64i32 _findnext
#define _findfirsti64 _findfirst
#define _findnexti64 _findnext

// ---------------------------------------------------------------------------------------------------------------
// Intrinsics (intrin.h)
#ifdef __cplusplus
#if !__has_builtin(_BitScanForward)   // builtins under -fms-extensions
inline unsigned char _BitScanForward(unsigned int* index, unsigned int mask)
{
    if (!mask)
        return 0;
    *index = (unsigned int)__builtin_ctz(mask);
    return 1;
}
inline unsigned char _BitScanReverse(unsigned int* index, unsigned int mask)
{
    if (!mask)
        return 0;
    *index = 31u - (unsigned int)__builtin_clz(mask);
    return 1;
}
inline unsigned char _BitScanForward64(unsigned int* index, unsigned long long mask)
{
    if (!mask)
        return 0;
    *index = (unsigned int)__builtin_ctzll(mask);
    return 1;
}
inline unsigned char _BitScanReverse64(unsigned int* index, unsigned long long mask)
{
    if (!mask)
        return 0;
    *index = 63u - (unsigned int)__builtin_clzll(mask);
    return 1;
}
inline unsigned int _rotl(unsigned int v, int s) { s &= 31; return (v << s) | (v >> ((32 - s) & 31)); }
inline unsigned int _rotr(unsigned int v, int s) { s &= 31; return (v >> s) | (v << ((32 - s) & 31)); }
inline unsigned int _lrotl(unsigned int v, int s) { return _rotl(v, s); }
inline unsigned int _lrotr(unsigned int v, int s) { return _rotr(v, s); }
inline unsigned long long _rotl64(unsigned long long v, int s) { s &= 63; return (v << s) | (v >> ((64 - s) & 63)); }
inline unsigned short _byteswap_ushort(unsigned short v) { return __builtin_bswap16(v); }
inline unsigned int _byteswap_ulong(unsigned int v) { return __builtin_bswap32(v); }
inline unsigned long long _byteswap_uint64(unsigned long long v) { return __builtin_bswap64(v); }
#endif
#if defined(__x86_64__) || defined(__i386__)
#include <cpuid.h>
#include <x86intrin.h>
#undef __cpuid   // cpuid.h macro; MSVC has a function of that name
#if !__has_builtin(__cpuid)
inline void __cpuid(int info[4], int leaf) { __cpuid_count(leaf, 0, info[0], info[1], info[2], info[3]); }
inline void __cpuidex(int info[4], int leaf, int sub) { __cpuid_count(leaf, sub, info[0], info[1], info[2], info[3]); }
#endif
#else
inline void __cpuid(int info[4], int) { info[0] = info[1] = info[2] = info[3] = 0; }
inline void __cpuidex(int info[4], int, int) { info[0] = info[1] = info[2] = info[3] = 0; }
unsigned long long __rdtsc();
#endif
#endif

// ---------------------------------------------------------------------------------------------------------------
// COM
#define interface struct
#define STDMETHODCALLTYPE
#define STDMETHODVCALLTYPE
#define STDAPICALLTYPE
#define STDAPI extern "C" HRESULT
#define STDAPI_(t) extern "C" t
#define STDMETHODIMP HRESULT
#define STDMETHODIMP_(t) t
#define STDMETHOD(m) virtual HRESULT m
#define STDMETHOD_(t, m) virtual t m
#define PURE = 0
#define THIS_
#define THIS void
#define DECLARE_INTERFACE(i) struct i
#define DECLARE_INTERFACE_(i, b) struct i : public b
#define MIDL_INTERFACE(x) struct
#ifdef __cplusplus
struct IUnknown
{
    virtual HRESULT QueryInterface(REFIID riid, void** ppvObject) = 0;
    virtual ULONG AddRef() = 0;
    virtual ULONG Release() = 0;
};
typedef IUnknown* LPUNKNOWN;
#endif

// ---------------------------------------------------------------------------------------------------------------
// Code that only Gamebryo's WIN32 paths reach
#define _mbscmp(a, b) strcmp((const char*)(a), (const char*)(b))
#define _mbsnbcmp(a, b, n) strncmp((const char*)(a), (const char*)(b), (n))
#define _mbsstr(a, b) ((unsigned char*)strstr((const char*)(a), (const char*)(b)))
#define _mbstok(a, b) ((unsigned char*)strtok((char*)(a), (const char*)(b)))
#define _mbsnbcpy(d, s, n) ((unsigned char*)strncpy((char*)(d), (const char*)(s), (n)))
#define _mbsnbcat(d, s, n) ((unsigned char*)strncat((char*)(d), (const char*)(s), (n)))
#define _mbsupr(s) ((unsigned char*)_strupr((char*)(s)))
#define _mbslwr(s) ((unsigned char*)_strlwr((char*)(s)))
#define GetRValue(c) ((BYTE)(c))
#define GetGValue(c) ((BYTE)((c) >> 8))
#define GetBValue(c) ((BYTE)((c) >> 16))
#define _CVTBUFSIZE (309 + 40)
#define _time64(t) ((long long)time((time_t*)(t)))
#define _putenv_s(n, v) setenv((n), (v), 1)
#define _open(p, ...) port::OpenFileFD(p, __VA_ARGS__)
#define _get_heap_handle() ((intptr_t)0)
#define WA_INACTIVE 0
#define WA_ACTIVE 1
#define WA_CLICKACTIVE 2
static inline DWORD GetEnvironmentVariableA(const char* n, char* b, DWORD s)
{
    const char* v = getenv(n);
    if (!v)
        return 0;
    size_t l = strlen(v);
    if (l >= s)
        return (DWORD)(l + 1);
    memcpy(b, v, l + 1);
    return (DWORD)l;
}
static inline int _splitpath_s(const char* p, char* d, size_t, char* di, size_t, char* f, size_t, char* e, size_t)
{
    _splitpath(p, d, di, f, e);
    return 0;
}
static inline unsigned short RtlCaptureStackBackTrace(unsigned long, unsigned long, void**, unsigned long*) { return 0; }
typedef struct _PROCESS_MEMORY_COUNTERS
{
    DWORD cb, PageFaultCount;
    SIZE_T PeakWorkingSetSize, WorkingSetSize, QuotaPeakPagedPoolUsage, QuotaPagedPoolUsage,
        QuotaPeakNonPagedPoolUsage, QuotaNonPagedPoolUsage, PagefileUsage, PeakPagefileUsage, PrivateUsage;
} PROCESS_MEMORY_COUNTERS, PROCESS_MEMORY_COUNTERS_EX, *PPROCESS_MEMORY_COUNTERS;
BOOL GetProcessMemoryInfo(HANDLE hProcess, PROCESS_MEMORY_COUNTERS* p, DWORD cb);   // Win32Posix.cpp: /proc
typedef struct tagWINDOWPOS { HWND hwnd, hwndInsertAfter; int x, y, cx, cy; UINT flags; } WINDOWPOS, *LPWINDOWPOS;
#ifdef __cplusplus
static inline LRESULT DefWindowProcA(HWND, UINT, WPARAM, LPARAM) { return 0; }
static const IID IID_IUnknown = {0x00000000, 0x0000, 0x0000, {0xC0, 0, 0, 0, 0, 0, 0, 0x46}};
typedef unsigned (*_beginthreadex_proc_type)(void*);
uintptr_t _beginthreadex(void* security, unsigned stack, _beginthreadex_proc_type start, void* arg, unsigned flags,
    unsigned* id);   // Win32Posix.cpp
void _endthreadex(unsigned code);
#endif

#define HTCLIENT 1
typedef enum _FINDEX_INFO_LEVELS { FindExInfoStandard, FindExInfoBasic } FINDEX_INFO_LEVELS;
typedef enum _FINDEX_SEARCH_OPS { FindExSearchNameMatch, FindExSearchLimitToDirectories } FINDEX_SEARCH_OPS;
#define FIND_FIRST_EX_LARGE_FETCH 2
HANDLE FindFirstFileExA(LPCSTR p, FINDEX_INFO_LEVELS eLevel, LPVOID d, FINDEX_SEARCH_OPS, LPVOID, DWORD);   // FilesPosix.cpp
#define K32GetProcessMemoryInfo GetProcessMemoryInfo
static inline BOOL SetEnvironmentVariableA(const char* n, const char* v) { return (v ? setenv(n, v, 1) : unsetenv(n)) == 0; }
static inline DWORD GetLogicalDriveStringsA(DWORD n, char* b)
{
    if (n >= 2)
        b[0] = b[1] = 0;
    return 0;
}
static inline DWORD GetFileVersionInfoSizeA(const char*, DWORD* h)
{
    if (h)
        *h = 0;
    return 0;   // no version resource: the main menu shows no version string
}
static inline BOOL GetFileVersionInfoA(const char*, DWORD, DWORD, void*) { return FALSE; }
static inline BOOL VerQueryValueA(const void*, const char*, void**, UINT*) { return FALSE; }
static inline HRESULT CoInitialize(void*) { return 0; }
static inline void CoUninitialize() {}
#pragma pack(push, 2)
typedef struct tagBITMAPFILEHEADER { WORD bfType; DWORD bfSize; WORD bfReserved1, bfReserved2; DWORD bfOffBits; }
    BITMAPFILEHEADER;
#pragma pack(pop)
typedef struct tagBITMAPINFOHEADER
{
    DWORD biSize;
    LONG biWidth, biHeight;
    WORD biPlanes, biBitCount;
    DWORD biCompression, biSizeImage;
    LONG biXPelsPerMeter, biYPelsPerMeter;
    DWORD biClrUsed, biClrImportant;
} BITMAPINFOHEADER;
#ifndef BI_RGB
#define BI_RGB 0
#endif
typedef struct _HEAP_SUMMARY { DWORD cb; SIZE_T cbAllocated, cbCommitted, cbReserved, cbMaxReserve; } HEAP_SUMMARY;
BOOL HeapSummary(HANDLE hHeap, DWORD dwFlags, HEAP_SUMMARY* p);   // Win32Posix.cpp: malloc statistics
#include <pthread.h>
typedef pthread_rwlock_t SRWLOCK;
#define SRWLOCK_INIT PTHREAD_RWLOCK_INITIALIZER
static inline void AcquireSRWLockShared(SRWLOCK* l) { pthread_rwlock_rdlock(l); }
static inline void ReleaseSRWLockShared(SRWLOCK* l) { pthread_rwlock_unlock(l); }
static inline void AcquireSRWLockExclusive(SRWLOCK* l) { pthread_rwlock_wrlock(l); }
static inline void ReleaseSRWLockExclusive(SRWLOCK* l) { pthread_rwlock_unlock(l); }
typedef struct _INIT_ONCE { pthread_mutex_t kLock; int iDone; } INIT_ONCE, *PINIT_ONCE;
#define INIT_ONCE_STATIC_INIT {PTHREAD_MUTEX_INITIALIZER, 0}
typedef BOOL (*PINIT_ONCE_FN)(PINIT_ONCE, PVOID, PVOID*);
static inline BOOL InitOnceExecuteOnce(PINIT_ONCE o, PINIT_ONCE_FN f, PVOID p, PVOID* c)
{
    if (__atomic_load_n(&o->iDone, __ATOMIC_ACQUIRE))
        return TRUE;
    pthread_mutex_lock(&o->kLock);
    BOOL r = TRUE;
    if (!o->iDone && (r = f(o, p, c)))
        __atomic_store_n(&o->iDone, 1, __ATOMIC_RELEASE);
    pthread_mutex_unlock(&o->kLock);
    return r;
}
#ifdef __cplusplus
struct IMediaEvent;   // DirectShow music: declared, never used in VIBLIVION_SDL builds
#endif
#endif // !_WIN32
#endif
