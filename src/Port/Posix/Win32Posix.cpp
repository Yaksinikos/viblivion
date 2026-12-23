// Win32Compat.h on POSIX: errors, timing, threads and synchronisation, TLS, memory, process and string helpers.
// Files, paths and INI files are in FilesPosix.cpp.
#ifndef _WIN32

#include "Port/Win32Compat.h"
#include "Port/Posix/HandlePosix.h"
#include <SDL.h>
#include <atomic>
#include <condition_variable>
#include <map>
#include <mutex>
#include <vector>
#include <malloc.h>
#include <pthread.h>
#include <sched.h>
#ifdef __SWITCH__
#include "Port/Switch/SwitchPort.h"   // Horizon: no mmap, dlopen or /proc
#else
#include <dlfcn.h>
#include <sys/mman.h>
#ifdef __APPLE__
#include <mach/mach.h>
#include <malloc.h>   // Port/Posix/include-macos
#include <sys/sysctl.h>
#define MAP_FIXED_NOREPLACE 0   // a hint; the address check after mmap keeps it exact
#else
#include <malloc.h>
#include <sys/syscall.h>
#include <sys/sysinfo.h>
#endif
#endif

// ---------------------------------------------------------------------------------------------------------------
// MSVC's rand and srand in place of libc's (31-bit on glibc, Darwin and newlib): same generator, 15-bit results, state
// per thread starting at 1, as the CRT keeps it.
#ifdef __GLIBC__
#define PORT_LIBC_NOTHROW __THROW
#else
#define PORT_LIBC_NOTHROW
#endif
#ifdef __SWITCH__
#define sysconf(name) 4096L   // libnx has no sysconf; only the page size is asked for here (4 KB on Horizon)
#endif
static __thread unsigned int t_uiRandState = 1;

extern "C" void srand(unsigned int uiSeed) PORT_LIBC_NOTHROW { t_uiRandState = uiSeed; }

extern "C" int rand(void) PORT_LIBC_NOTHROW
{
    t_uiRandState = t_uiRandState * 214013u + 2531011u;
    return (int)((t_uiRandState >> 16) & 0x7FFF);
}

// ---------------------------------------------------------------------------------------------------------------
// Errors
static __thread DWORD t_uiLastError;

DWORD GetLastError() { return t_uiLastError; }
void SetLastError(DWORD auiError) { t_uiLastError = auiError; }

namespace port
{
    void SetErrorFromErrno(int aiErrno)
    {
        DWORD e;
        switch (aiErrno)
        {
        case 0: e = ERROR_SUCCESS; break;
        case ENOENT: e = ERROR_FILE_NOT_FOUND; break;
        case ENOTDIR: e = ERROR_PATH_NOT_FOUND; break;
        case EACCES: case EPERM: case EROFS: e = ERROR_ACCESS_DENIED; break;
        case EEXIST: e = ERROR_ALREADY_EXISTS; break;
        case ENOSPC: e = ERROR_DISK_FULL; break;
        case ENOMEM: e = ERROR_NOT_ENOUGH_MEMORY; break;
        case EBADF: e = ERROR_INVALID_HANDLE; break;
        default: e = ERROR_INVALID_PARAMETER; break;
        }
        t_uiLastError = e;
    }

    void Handle::Release()
    {
        if (--iRefs == 0)
            delete this;
    }

    static DWORD OsThreadId()
    {
#ifdef __SWITCH__
        return (DWORD)nx::CurrentThreadId();
#elif defined(__APPLE__)
        uint64_t id = 0;
        pthread_threadid_np(0, &id);
        return (DWORD)id;
#else
        return (DWORD)syscall(SYS_gettid);
#endif
    }
}

DWORD FormatMessageA(DWORD dwFlags, LPCVOID, DWORD dwMessageId, DWORD, LPSTR lpBuffer, DWORD nSize, va_list*)
{
    char acText[256];
    snprintf(acText, sizeof(acText), "Win32 error %u", dwMessageId);
    DWORD uiLen = (DWORD)strlen(acText);
    if (dwFlags & FORMAT_MESSAGE_ALLOCATE_BUFFER)
    {
        char* p = (char*)malloc(uiLen + 1);
        memcpy(p, acText, uiLen + 1);
        *(char**)lpBuffer = p;
        return uiLen;
    }
    if (!lpBuffer || !nSize)
        return 0;
    snprintf(lpBuffer, nSize, "%s", acText);
    return uiLen < nSize ? uiLen : nSize - 1;
}

HLOCAL LocalFree(HLOCAL hMem) { free(hMem); return 0; }
HLOCAL LocalAlloc(UINT uFlags, SIZE_T uBytes) { return (uFlags & LPTR) ? calloc(1, uBytes) : malloc(uBytes); }
HGLOBAL GlobalAlloc(UINT uFlags, SIZE_T dwBytes) { return (uFlags & GMEM_ZEROINIT) ? calloc(1, dwBytes) : malloc(dwBytes); }
HGLOBAL GlobalFree(HGLOBAL hMem) { free(hMem); return 0; }
LPVOID GlobalLock(HGLOBAL hMem) { return hMem; }
BOOL GlobalUnlock(HGLOBAL) { return TRUE; }

// ---------------------------------------------------------------------------------------------------------------
// Timing. QueryPerformanceCounter ticks at 10 MHz, as on current Windows.
static ULONGLONG MonotonicNs()
{
#ifdef __APPLE__
    // CLOCK_MONOTONIC goes through gettimeofday and the boot time on macOS; the raw uptime clock is a counter read.
    return (ULONGLONG)clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
#else
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (ULONGLONG)t.tv_sec * 1000000000ull + (ULONGLONG)t.tv_nsec;
#endif
}

DWORD GetTickCount() { return (DWORD)(MonotonicNs() / 1000000ull); }
ULONGLONG GetTickCount64() { return MonotonicNs() / 1000000ull; }
DWORD timeGetTime() { return GetTickCount(); }
MMRESULT timeBeginPeriod(UINT) { return TIMERR_NOERROR; }
MMRESULT timeEndPeriod(UINT) { return TIMERR_NOERROR; }

BOOL QueryPerformanceCounter(LARGE_INTEGER* p)
{
    p->QuadPart = (LONGLONG)(MonotonicNs() / 100ull);
    return TRUE;
}

BOOL QueryPerformanceFrequency(LARGE_INTEGER* p)
{
    p->QuadPart = 10000000;
    return TRUE;
}

void Sleep(DWORD dwMilliseconds)
{
    if (!dwMilliseconds)
    {
        sched_yield();
        return;
    }
    timespec t = {(time_t)(dwMilliseconds / 1000), (long)(dwMilliseconds % 1000) * 1000000L};
    while (nanosleep(&t, &t) && errno == EINTR)
        ;
}

DWORD SleepEx(DWORD dwMilliseconds, BOOL)
{
    Sleep(dwMilliseconds);
    return 0;
}

static const ULONGLONG kEpochDiff = 116444736000000000ull;   // 1601-01-01 to 1970-01-01 in 100 ns

namespace port
{
    void UnixToFileTime(time_t aiSec, long aiNsec, FILETIME* apOut)
    {
        ULONGLONG v = (ULONGLONG)aiSec * 10000000ull + (ULONGLONG)(aiNsec / 100) + kEpochDiff;
        apOut->dwLowDateTime = (DWORD)v;
        apOut->dwHighDateTime = (DWORD)(v >> 32);
    }

    void FileTimeToUnix(const FILETIME* apIn, time_t& aiSec, long& aiNsec)
    {
        ULONGLONG v = ((ULONGLONG)apIn->dwHighDateTime << 32) | apIn->dwLowDateTime;
        v = v > kEpochDiff ? v - kEpochDiff : 0;
        aiSec = (time_t)(v / 10000000ull);
        aiNsec = (long)(v % 10000000ull) * 100;
    }
}

static void TmToSystemTime(const tm& t, int aiMs, LPSYSTEMTIME p)
{
    p->wYear = (WORD)(t.tm_year + 1900);
    p->wMonth = (WORD)(t.tm_mon + 1);
    p->wDayOfWeek = (WORD)t.tm_wday;
    p->wDay = (WORD)t.tm_mday;
    p->wHour = (WORD)t.tm_hour;
    p->wMinute = (WORD)t.tm_min;
    p->wSecond = (WORD)t.tm_sec;
    p->wMilliseconds = (WORD)aiMs;
}

static void SystemTimeToTm(const SYSTEMTIME* p, tm& t)
{
    memset(&t, 0, sizeof(t));
    t.tm_year = p->wYear - 1900;
    t.tm_mon = p->wMonth - 1;
    t.tm_mday = p->wDay;
    t.tm_hour = p->wHour;
    t.tm_min = p->wMinute;
    t.tm_sec = p->wSecond;
}

void GetLocalTime(LPSYSTEMTIME p)
{
    timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    tm t;
    localtime_r(&ts.tv_sec, &t);
    TmToSystemTime(t, (int)(ts.tv_nsec / 1000000), p);
}

void GetSystemTime(LPSYSTEMTIME p)
{
    timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    tm t;
    gmtime_r(&ts.tv_sec, &t);
    TmToSystemTime(t, (int)(ts.tv_nsec / 1000000), p);
}

void GetSystemTimeAsFileTime(LPFILETIME p)
{
    timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    port::UnixToFileTime(ts.tv_sec, ts.tv_nsec, p);
}

BOOL FileTimeToSystemTime(const FILETIME* f, LPSYSTEMTIME s)
{
    time_t sec;
    long ns;
    port::FileTimeToUnix(f, sec, ns);
    tm t;
    gmtime_r(&sec, &t);
    TmToSystemTime(t, (int)(ns / 1000000), s);
    return TRUE;
}

#ifdef __SWITCH__
// newlib has no timegm: days from the civil date (proleptic Gregorian), no time zone.
static time_t timegm(tm* t)
{
    long long y = t->tm_year + 1900LL, m = t->tm_mon + 1;
    y -= m <= 2;
    const long long era = (y >= 0 ? y : y - 399) / 400, yoe = y - era * 400;
    const long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + t->tm_mday - 1;
    const long long days = era * 146097 + yoe * 365 + yoe / 4 - yoe / 100 + doy - 719468;
    return (time_t)(days * 86400 + t->tm_hour * 3600 + t->tm_min * 60 + t->tm_sec);
}
#endif

BOOL SystemTimeToFileTime(const SYSTEMTIME* s, LPFILETIME f)
{
    tm t;
    SystemTimeToTm(s, t);
    port::UnixToFileTime(timegm(&t), (long)s->wMilliseconds * 1000000L, f);
    return TRUE;
}

// Seconds east of UTC for a localtime_r result (newlib's tm has no tm_gmtoff).
static long GmtOffset(time_t aiSec, tm& akLocal)
{
#ifdef __SWITCH__
    return (long)(timegm(&akLocal) - aiSec);
#else
    (void)aiSec;
    return akLocal.tm_gmtoff;
#endif
}

BOOL FileTimeToLocalFileTime(const FILETIME* in, LPFILETIME out)
{
    time_t sec;
    long ns;
    port::FileTimeToUnix(in, sec, ns);
    tm t;
    localtime_r(&sec, &t);
    port::UnixToFileTime(sec + GmtOffset(sec, t), ns, out);
    return TRUE;
}

BOOL LocalFileTimeToFileTime(const FILETIME* in, LPFILETIME out)
{
    time_t sec;
    long ns;
    port::FileTimeToUnix(in, sec, ns);
    tm t;
    localtime_r(&sec, &t);
    port::UnixToFileTime(sec - GmtOffset(sec, t), ns, out);
    return TRUE;
}

BOOL SystemTimeToTzSpecificLocalTime(const void*, const SYSTEMTIME* u, LPSYSTEMTIME l)
{
    FILETIME f, lf;
    SystemTimeToFileTime(u, &f);
    FileTimeToLocalFileTime(&f, &lf);
    return FileTimeToSystemTime(&lf, l);
}

LONG CompareFileTime(const FILETIME* a, const FILETIME* b)
{
    ULONGLONG x = ((ULONGLONG)a->dwHighDateTime << 32) | a->dwLowDateTime;
    ULONGLONG y = ((ULONGLONG)b->dwHighDateTime << 32) | b->dwLowDateTime;
    return x < y ? -1 : x > y ? 1 : 0;
}

// ---------------------------------------------------------------------------------------------------------------
// Waitable objects
namespace
{
    struct Waitable : port::Handle
    {
        std::mutex kLock;
        std::condition_variable kCond;
        // Called with kLock held: true and consumes the signal (auto-reset, semaphore, mutex) if signalled.
        virtual bool TryAcquire() = 0;
        // A waiter holds a reference: CloseHandle while a thread still waits (a loader thread at shutdown) must not
        // destroy the condition under it, which would block in pthread_cond_destroy.
        DWORD Wait(DWORD auiMs)
        {
            ++iRefs;
            DWORD r = WaitLocked(auiMs);
            Release();
            return r;
        }
        DWORD WaitLocked(DWORD auiMs)
        {
            std::unique_lock<std::mutex> l(kLock);
            if (auiMs == INFINITE)
            {
                kCond.wait(l, [this] { return TryAcquire(); });
                return WAIT_OBJECT_0;
            }
            return kCond.wait_for(l, std::chrono::milliseconds(auiMs), [this] { return TryAcquire(); }) ? WAIT_OBJECT_0
                                                                                                         : WAIT_TIMEOUT;
        }
    };

    struct Event : Waitable
    {
        bool bManual, bSignalled;
        Event(bool abManual, bool abInitial) : bManual(abManual), bSignalled(abInitial) { iType = port::kEvent; }
        bool TryAcquire() override
        {
            if (!bSignalled)
                return false;
            if (!bManual)
                bSignalled = false;
            return true;
        }
    };

    struct Semaphore : Waitable
    {
        LONG iCount, iMax;
        Semaphore(LONG aiCount, LONG aiMax) : iCount(aiCount), iMax(aiMax) { iType = port::kSemaphore; }
        bool TryAcquire() override
        {
            if (iCount <= 0)
                return false;
            --iCount;
            return true;
        }
    };

    struct Mutex : Waitable
    {
        pid_t iOwner;
        int iDepth;
        Mutex() : iOwner(0), iDepth(0) { iType = port::kMutex; }
        bool TryAcquire() override
        {
            pid_t self = (pid_t)GetCurrentThreadId();
            if (iOwner && iOwner != self)
                return false;
            iOwner = self;
            ++iDepth;
            return true;
        }
    };

    struct Thread : Waitable
    {
        pthread_t kThread;
        LPTHREAD_START_ROUTINE pfnStart;
        LPVOID pParam;
        DWORD uiExitCode;
        DWORD uiId;
        bool bStarted;   // start gate (CREATE_SUSPENDED)
        bool bDone;
        Thread() : pfnStart(0), pParam(0), uiExitCode(STILL_ACTIVE), uiId(0), bStarted(false), bDone(false)
        {
            iType = port::kThread;
        }
        bool TryAcquire() override { return bDone; }
    };

    __thread Thread* t_pThread;

#ifdef __SWITCH__
    // The Homebrew loader keeps the process: a CreateThread thread must be joined to unmap its stack.
    std::mutex g_kThreadsLock;
    std::vector<Thread*> g_kThreads;   // each holds a reference until joined

    // Joins finished threads; at exit, logs those still running (their owners must stop them first).
    void ReapThreads(bool abReport)
    {
        std::vector<Thread*> kDone;
        {
            std::lock_guard<std::mutex> l(g_kThreadsLock);
            for (size_t i = 0; i < g_kThreads.size();)
            {
                Thread* p = g_kThreads[i];
                bool bDone;
                {
                    std::lock_guard<std::mutex> lt(p->kLock);
                    bDone = p->bDone;
                }
                if (bDone)
                {
                    kDone.push_back(p);
                    g_kThreads[i] = g_kThreads.back();
                    g_kThreads.pop_back();
                }
                else
                {
                    if (abReport)
                        fprintf(stderr, "Switch: thread %u still running at exit\n", (unsigned)p->uiId);
                    ++i;
                }
            }
        }
        for (Thread* p : kDone)
        {
            pthread_join(p->kThread, 0);
            p->Release();
        }
    }
#endif

    void FinishThread(Thread* p, DWORD auiCode)
    {
        {
            std::lock_guard<std::mutex> l(p->kLock);
            p->uiExitCode = auiCode;
            p->bDone = true;
        }
        p->kCond.notify_all();
        p->Release();   // the thread's own reference
    }

    void* ThreadMain(void* apArg)
    {
        Thread* p = (Thread*)apArg;
        t_pThread = p;
        {
            std::unique_lock<std::mutex> l(p->kLock);
            p->uiId = port::OsThreadId();
            p->kCond.notify_all();
            p->kCond.wait(l, [p] { return p->bStarted; });
        }
        DWORD uiCode = p->pfnStart(p->pParam);
        t_pThread = 0;
        FinishThread(p, uiCode);
        return 0;
    }

    Waitable* AsWaitable(HANDLE h)
    {
        if (!h || h == INVALID_HANDLE_VALUE)
            return 0;
        port::Handle* p = (port::Handle*)h;
        switch (p->iType)
        {
        case port::kEvent: case port::kSemaphore: case port::kMutex: case port::kThread:
            return static_cast<Waitable*>(p);
        default:
            return 0;
        }
    }

    const HANDLE kCurrentThread = (HANDLE)(LONG_PTR)-2;
    const HANDLE kCurrentProcess = (HANDLE)(LONG_PTR)-1;
}

HANDLE CreateThread(LPSECURITY_ATTRIBUTES, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter,
                    DWORD dwCreationFlags, LPDWORD lpThreadId)
{
    Thread* p = new Thread;
    p->pfnStart = lpStartAddress;
    p->pParam = lpParameter;
    p->bStarted = !(dwCreationFlags & CREATE_SUSPENDED);
    p->iRefs = 2;   // the caller's handle and the running thread
    pthread_attr_t a;
    pthread_attr_init(&a);
    size_t uiStack = dwStackSize ? dwStackSize : 1024 * 1024;   // Windows' default reserve
#ifdef PTHREAD_STACK_MIN
    if (uiStack < (size_t)PTHREAD_STACK_MIN)
        uiStack = PTHREAD_STACK_MIN;
#endif
    pthread_attr_setstacksize(&a, (uiStack + 0xFFFF) & ~(size_t)0xFFFF);
#ifdef __SWITCH__
    ReapThreads(false);
    p->iRefs = 3;   // and the registry's, until joined
#else
    pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
#endif
    int r = pthread_create(&p->kThread, &a, ThreadMain, p);
    pthread_attr_destroy(&a);
    if (r)
    {
        delete p;
        port::SetErrorFromErrno(r);
        return 0;
    }
    {
        std::unique_lock<std::mutex> l(p->kLock);
        p->kCond.wait(l, [p] { return p->uiId != 0; });
    }
    if (lpThreadId)
        *lpThreadId = p->uiId;
#ifdef __SWITCH__
    {
        std::lock_guard<std::mutex> l(g_kThreadsLock);
        g_kThreads.push_back(p);
    }
#endif
    return p;
}

namespace port
{
    void ShutdownThreads()
    {
#ifdef __SWITCH__
        ReapThreads(true);
#endif
    }
}

DWORD ResumeThread(HANDLE hThread)
{
    Waitable* w = AsWaitable(hThread);
    if (!w || w->iType != port::kThread)
        return 0;
    Thread* p = static_cast<Thread*>(w);
    std::lock_guard<std::mutex> l(p->kLock);
    DWORD uiPrev = p->bStarted ? 0 : 1;
    p->bStarted = true;
    p->kCond.notify_all();
    return uiPrev;
}

// No POSIX equivalent; the engine suspends only at shutdown and around a stubbed movie open.
DWORD SuspendThread(HANDLE) { return 0; }

void ExitThread(DWORD dwExitCode)
{
    if (Thread* p = t_pThread)
    {
        t_pThread = 0;
        FinishThread(p, dwExitCode);
    }
    pthread_exit(0);
}

BOOL TerminateThread(HANDLE, DWORD) { return FALSE; }

BOOL GetExitCodeThread(HANDLE hThread, LPDWORD lpExitCode)
{
    Waitable* w = AsWaitable(hThread);
    if (!w || w->iType != port::kThread)
        return FALSE;
    std::lock_guard<std::mutex> l(w->kLock);
    *lpExitCode = static_cast<Thread*>(w)->uiExitCode;
    return TRUE;
}

DWORD GetCurrentThreadId()
{
    static __thread DWORD s_uiId;
    if (!s_uiId)
        s_uiId = port::OsThreadId();
    return s_uiId;
}

HANDLE GetCurrentThread() { return kCurrentThread; }
DWORD GetThreadId(HANDLE h)
{
    if (h == kCurrentThread)
        return GetCurrentThreadId();
    Waitable* w = AsWaitable(h);
    return w && w->iType == port::kThread ? static_cast<Thread*>(w)->uiId : 0;
}
HANDLE GetCurrentProcess() { return kCurrentProcess; }
DWORD GetCurrentProcessId() { return (DWORD)getpid(); }
// Priorities and affinity are left to the scheduler (macOS has no affinity; the handheld's cores are alike).
BOOL SetThreadPriority(HANDLE, int) { return TRUE; }
int GetThreadPriority(HANDLE) { return THREAD_PRIORITY_NORMAL; }
DWORD_PTR SetThreadAffinityMask(HANDLE, DWORD_PTR) { return 1; }
DWORD SetThreadIdealProcessor(HANDLE, DWORD) { return 0; }
BOOL SetPriorityClass(HANDLE, DWORD) { return TRUE; }
BOOL SwitchToThread() { return sched_yield() == 0; }

BOOL CloseHandle(HANDLE hObject)
{
    if (!hObject || hObject == INVALID_HANDLE_VALUE || hObject == kCurrentThread || hObject == kCurrentProcess)
        return FALSE;
    ((port::Handle*)hObject)->Close();
    return TRUE;
}

BOOL DuplicateHandle(HANDLE, HANDLE hSource, HANDLE, LPHANDLE lpTarget, DWORD, BOOL, DWORD)
{
    if (!hSource || hSource == kCurrentThread || hSource == kCurrentProcess)
        return FALSE;
    ++((port::Handle*)hSource)->iRefs;
    *lpTarget = hSource;
    return TRUE;
}

DWORD WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds)
{
    Waitable* w = AsWaitable(hHandle);
    if (!w)
        return WAIT_FAILED;
#ifdef __APPLE__
    // Cocoa delivers events on the main thread only: a long wait there keeps moving them into SDL's queue for the
    // thread that drains it meanwhile (the movie player). Pumping runs no game code.
    if (pthread_main_np() && dwMilliseconds > 16 && SDL_WasInit(SDL_INIT_VIDEO))
    {
        const ULONGLONG uiEnd = GetTickCount64() + dwMilliseconds;
        for (;;)
        {
            DWORD uiSlice = 16;
            if (dwMilliseconds != INFINITE)
            {
                const ULONGLONG uiNow = GetTickCount64();
                if (uiNow >= uiEnd)
                    return WAIT_TIMEOUT;
                uiSlice = (DWORD)(uiEnd - uiNow < 16 ? uiEnd - uiNow : 16);
            }
            const DWORD r = w->Wait(uiSlice);
            if (r != WAIT_TIMEOUT)
                return r;
            SDL_PumpEvents();
        }
    }
#endif
    return w->Wait(dwMilliseconds);
}

DWORD WaitForSingleObjectEx(HANDLE hHandle, DWORD dwMilliseconds, BOOL)
{
    return WaitForSingleObject(hHandle, dwMilliseconds);
}

DWORD WaitForMultipleObjects(DWORD nCount, const HANDLE* lpHandles, BOOL bWaitAll, DWORD dwMilliseconds)
{
    if (bWaitAll)
    {
        for (DWORD i = 0; i < nCount; ++i)
            if (WaitForSingleObject(lpHandles[i], dwMilliseconds) != WAIT_OBJECT_0)
                return WAIT_TIMEOUT;
        return WAIT_OBJECT_0;
    }
    ULONGLONG uiEnd = GetTickCount64() + dwMilliseconds;
    for (;;)
    {
        for (DWORD i = 0; i < nCount; ++i)
            if (WaitForSingleObject(lpHandles[i], 0) == WAIT_OBJECT_0)
                return WAIT_OBJECT_0 + i;
        if (dwMilliseconds != INFINITE && GetTickCount64() >= uiEnd)
            return WAIT_TIMEOUT;
        Sleep(1);
    }
}

HANDLE CreateEventA(LPSECURITY_ATTRIBUTES, BOOL bManualReset, BOOL bInitialState, LPCSTR)
{
    return new Event(bManualReset != 0, bInitialState != 0);
}

BOOL SetEvent(HANDLE hEvent)
{
    Waitable* w = AsWaitable(hEvent);
    if (!w || w->iType != port::kEvent)
        return FALSE;
    {
        std::lock_guard<std::mutex> l(w->kLock);
        static_cast<Event*>(w)->bSignalled = true;
    }
    w->kCond.notify_all();
    return TRUE;
}

BOOL ResetEvent(HANDLE hEvent)
{
    Waitable* w = AsWaitable(hEvent);
    if (!w || w->iType != port::kEvent)
        return FALSE;
    std::lock_guard<std::mutex> l(w->kLock);
    static_cast<Event*>(w)->bSignalled = false;
    return TRUE;
}

BOOL PulseEvent(HANDLE hEvent)
{
    SetEvent(hEvent);
    return ResetEvent(hEvent);
}

HANDLE CreateSemaphoreA(LPSECURITY_ATTRIBUTES, LONG lInitialCount, LONG lMaximumCount, LPCSTR)
{
    return new Semaphore(lInitialCount, lMaximumCount);
}

BOOL ReleaseSemaphore(HANDLE hSemaphore, LONG lReleaseCount, LPLONG lpPreviousCount)
{
    Waitable* w = AsWaitable(hSemaphore);
    if (!w || w->iType != port::kSemaphore)
        return FALSE;
    Semaphore* s = static_cast<Semaphore*>(w);
    {
        std::lock_guard<std::mutex> l(w->kLock);
        if (lpPreviousCount)
            *lpPreviousCount = s->iCount;
        if (s->iCount + lReleaseCount > s->iMax)
            return FALSE;
        s->iCount += lReleaseCount;
    }
    w->kCond.notify_all();
    return TRUE;
}

HANDLE CreateMutexA(LPSECURITY_ATTRIBUTES, BOOL bInitialOwner, LPCSTR)
{
    Mutex* m = new Mutex;
    if (bInitialOwner)
    {
        m->iOwner = (pid_t)GetCurrentThreadId();
        m->iDepth = 1;
    }
    return m;
}

BOOL ReleaseMutex(HANDLE hMutex)
{
    Waitable* w = AsWaitable(hMutex);
    if (!w || w->iType != port::kMutex)
        return FALSE;
    Mutex* m = static_cast<Mutex*>(w);
    {
        std::lock_guard<std::mutex> l(w->kLock);
        if (m->iOwner != (pid_t)GetCurrentThreadId())
            return FALSE;
        if (--m->iDepth == 0)
            m->iOwner = 0;
    }
    w->kCond.notify_all();
    return TRUE;
}

// ---------------------------------------------------------------------------------------------------------------
// Critical sections: a recursive pthread mutex in LockSemaphore; OwningThread and RecursionCount kept as on Windows.
static pthread_mutex_t* CsMutex(LPCRITICAL_SECTION cs)
{
    pthread_mutex_t* m = (pthread_mutex_t*)__atomic_load_n(&cs->LockSemaphore, __ATOMIC_ACQUIRE);
    if (m)
        return m;
    // Zero-initialised and never initialised: create on first use.
    pthread_mutex_t* n = (pthread_mutex_t*)malloc(sizeof(pthread_mutex_t));
    pthread_mutexattr_t a;
    pthread_mutexattr_init(&a);
    pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(n, &a);
    pthread_mutexattr_destroy(&a);
    HANDLE expected = 0;
    if (__atomic_compare_exchange_n(&cs->LockSemaphore, &expected, (HANDLE)n, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE))
        return n;
    pthread_mutex_destroy(n);
    free(n);
    return (pthread_mutex_t*)expected;
}

void InitializeCriticalSection(LPCRITICAL_SECTION cs)
{
    memset(cs, 0, sizeof(*cs));
    cs->LockCount = -1;
    CsMutex(cs);
}

BOOL InitializeCriticalSectionAndSpinCount(LPCRITICAL_SECTION cs, DWORD dwSpinCount)
{
    InitializeCriticalSection(cs);
    cs->SpinCount = dwSpinCount;
    return TRUE;
}

BOOL InitializeCriticalSectionEx(LPCRITICAL_SECTION cs, DWORD dwSpinCount, DWORD)
{
    return InitializeCriticalSectionAndSpinCount(cs, dwSpinCount);
}

DWORD SetCriticalSectionSpinCount(LPCRITICAL_SECTION cs, DWORD dwSpinCount)
{
    DWORD uiOld = (DWORD)cs->SpinCount;
    cs->SpinCount = dwSpinCount;
    return uiOld;
}

void DeleteCriticalSection(LPCRITICAL_SECTION cs)
{
    if (pthread_mutex_t* m = (pthread_mutex_t*)cs->LockSemaphore)
    {
        pthread_mutex_destroy(m);
        free(m);
    }
    cs->LockSemaphore = 0;
}

void EnterCriticalSection(LPCRITICAL_SECTION cs)
{
    pthread_mutex_lock(CsMutex(cs));
    cs->OwningThread = (HANDLE)(ULONG_PTR)GetCurrentThreadId();
    ++cs->RecursionCount;
}

void LeaveCriticalSection(LPCRITICAL_SECTION cs)
{
    if (--cs->RecursionCount == 0)
        cs->OwningThread = 0;
    pthread_mutex_unlock(CsMutex(cs));
}

BOOL TryEnterCriticalSection(LPCRITICAL_SECTION cs)
{
    if (pthread_mutex_trylock(CsMutex(cs)))
        return FALSE;
    cs->OwningThread = (HANDLE)(ULONG_PTR)GetCurrentThreadId();
    ++cs->RecursionCount;
    return TRUE;
}

// ---------------------------------------------------------------------------------------------------------------
// TLS
#ifdef __SWITCH__
// libnx backs pthread keys with about a dozen hardware TLS slots; each lock-free container takes one. Windows
// guarantees 1088, so the slots are a per-thread table here.
namespace
{
    const DWORD kTlsSlots = 1088;
    std::mutex g_kTlsLock;
    bool g_abTlsUsed[kTlsSlots];
    // A reused TLS slot reads as zero, as on Windows: older owners carry an older generation.
    std::atomic<DWORD> g_auiTlsGen[kTlsSlots];
    __thread void* t_apTls[kTlsSlots];
    __thread DWORD t_auiTlsGen[kTlsSlots];
}

DWORD TlsAlloc()
{
    std::lock_guard<std::mutex> kLock(g_kTlsLock);
    for (DWORD i = 0; i < kTlsSlots; ++i)
    {
        if (!g_abTlsUsed[i])
        {
            g_abTlsUsed[i] = true;
            g_auiTlsGen[i].fetch_add(1, std::memory_order_release);
            return i;
        }
    }
    return TLS_OUT_OF_INDEXES;
}

BOOL TlsFree(DWORD dwTlsIndex)
{
    if (dwTlsIndex >= kTlsSlots)
        return FALSE;
    std::lock_guard<std::mutex> kLock(g_kTlsLock);
    g_abTlsUsed[dwTlsIndex] = false;
    return TRUE;
}

LPVOID TlsGetValue(DWORD dwTlsIndex)
{
    if (dwTlsIndex >= kTlsSlots || t_auiTlsGen[dwTlsIndex] != g_auiTlsGen[dwTlsIndex].load(std::memory_order_acquire))
        return 0;
    return t_apTls[dwTlsIndex];
}

BOOL TlsSetValue(DWORD dwTlsIndex, LPVOID lpTlsValue)
{
    if (dwTlsIndex >= kTlsSlots)
        return FALSE;
    t_apTls[dwTlsIndex] = lpTlsValue;
    t_auiTlsGen[dwTlsIndex] = g_auiTlsGen[dwTlsIndex].load(std::memory_order_acquire);
    return TRUE;
}
#else
DWORD TlsAlloc()
{
    pthread_key_t k;
    if (pthread_key_create(&k, 0))
        return TLS_OUT_OF_INDEXES;
    return (DWORD)k;
}

BOOL TlsFree(DWORD dwTlsIndex) { return pthread_key_delete((pthread_key_t)dwTlsIndex) == 0; }
LPVOID TlsGetValue(DWORD dwTlsIndex) { return pthread_getspecific((pthread_key_t)dwTlsIndex); }
BOOL TlsSetValue(DWORD dwTlsIndex, LPVOID lpTlsValue)
{
    return pthread_setspecific((pthread_key_t)dwTlsIndex, lpTlsValue) == 0;
}
#endif

void GetSystemInfo(LPSYSTEM_INFO p)
{
    memset(p, 0, sizeof(*p));
    p->dwPageSize = (DWORD)sysconf(_SC_PAGESIZE);
    p->dwAllocationGranularity = 65536;
#ifdef __SWITCH__
    long n = 3;   // core 3 belongs to the system
#else
    long n = sysconf(_SC_NPROCESSORS_ONLN);
#endif
    p->dwNumberOfProcessors = n > 0 ? (DWORD)n : 1;
    p->dwActiveProcessorMask = p->dwNumberOfProcessors >= 64 ? ~(DWORD_PTR)0 : (((DWORD_PTR)1 << p->dwNumberOfProcessors) - 1);
    p->lpMinimumApplicationAddress = (LPVOID)0x10000;
    p->lpMaximumApplicationAddress = (LPVOID)0x7FFFFFFEFFFFull;
#if defined(__x86_64__)
    p->wProcessorArchitecture = 9;   // PROCESSOR_ARCHITECTURE_AMD64
#else
    p->wProcessorArchitecture = 12;   // PROCESSOR_ARCHITECTURE_ARM64
#endif
}

BOOL IsProcessorFeaturePresent(DWORD ProcessorFeature)
{
#if defined(__x86_64__)
    return ProcessorFeature == PF_XMMI_INSTRUCTIONS_AVAILABLE || ProcessorFeature == PF_XMMI64_INSTRUCTIONS_AVAILABLE;
#else
    return FALSE;
#endif
}

#if !defined(__x86_64__) && !defined(__i386__)
unsigned long long __rdtsc() { return MonotonicNs(); }
#endif

// ---------------------------------------------------------------------------------------------------------------
// Virtual memory: reservations are PROT_NONE mappings; commit and decommit change protection. Sizes of
// reservations are kept so MEM_RELEASE with size 0 works.
namespace
{
    std::mutex g_kVmLock;
    std::map<uintptr_t, size_t>* g_pVmRegions;

    void AddRegion(void* p, size_t uiSize)
    {
        std::lock_guard<std::mutex> l(g_kVmLock);
        if (!g_pVmRegions)
            g_pVmRegions = new std::map<uintptr_t, size_t>;
        (*g_pVmRegions)[(uintptr_t)p] = uiSize;
    }

    size_t TakeRegion(void* p)
    {
        std::lock_guard<std::mutex> l(g_kVmLock);
        if (!g_pVmRegions)
            return 0;
        auto it = g_pVmRegions->find((uintptr_t)p);
        if (it == g_pVmRegions->end())
            return 0;
        size_t uiSize = it->second;
        g_pVmRegions->erase(it);
        return uiSize;
    }
}

#ifdef __SWITCH__
// Applications get no mmap on Horizon: a reservation is a zeroed heap block, already committed; commit, decommit and
// protection only keep Windows' contents rules. The guard heap's 1 TB arena then fails, which leaves it off.
LPVOID VirtualAlloc(LPVOID lpAddress, SIZE_T dwSize, DWORD flAllocationType, DWORD)
{
    size_t uiSize = (dwSize + 0xFFF) & ~(size_t)0xFFF;
    if (!uiSize)
        return 0;
    if (lpAddress && !(flAllocationType & MEM_RESERVE))
        return lpAddress;
    if (lpAddress)   // fixed addresses: only the 32-bit pools ask, and VIBLIVION builds turn them off
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return 0;
    }
    void* p = memalign(0x1000, uiSize);
    if (!p)
    {
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return 0;
    }
    memset(p, 0, uiSize);
    AddRegion(p, uiSize);
    return p;
}

BOOL VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType)
{
    if (dwFreeType & MEM_RELEASE)
    {
        if (!TakeRegion(lpAddress))
            return FALSE;
        free(lpAddress);
        return TRUE;
    }
    if (dwFreeType & MEM_DECOMMIT)
    {
        memset(lpAddress, 0, dwSize);   // recommitted pages read as zero
        return TRUE;
    }
    return FALSE;
}

BOOL VirtualProtect(LPVOID, SIZE_T, DWORD, PDWORD lpflOldProtect)
{
    if (lpflOldProtect)
        *lpflOldProtect = PAGE_READWRITE;
    return TRUE;
}
#else
namespace
{
    int ProtFlags(DWORD p)
    {
        switch (p & 0xFF)
        {
        case PAGE_NOACCESS: return PROT_NONE;
        case PAGE_READONLY: return PROT_READ;
        case PAGE_EXECUTE: return PROT_EXEC;
        case PAGE_EXECUTE_READ: return PROT_READ | PROT_EXEC;
        case PAGE_EXECUTE_READWRITE: return PROT_READ | PROT_WRITE | PROT_EXEC;
        default: return PROT_READ | PROT_WRITE;
        }
    }

    size_t PageRound(size_t n)
    {
        size_t p = (size_t)sysconf(_SC_PAGESIZE);
        return (n + p - 1) & ~(p - 1);
    }
}

LPVOID VirtualAlloc(LPVOID lpAddress, SIZE_T dwSize, DWORD flAllocationType, DWORD flProtect)
{
    size_t uiSize = PageRound(dwSize);
    if (!uiSize)
        return 0;
    if (lpAddress && !(flAllocationType & MEM_RESERVE))
    {
        // Commit inside an existing reservation.
        uintptr_t a = (uintptr_t)lpAddress & ~((uintptr_t)sysconf(_SC_PAGESIZE) - 1);
        if (mprotect((void*)a, uiSize, ProtFlags(flProtect)))
        {
            port::SetErrorFromErrno(errno);
            return 0;
        }
        return lpAddress;
    }
    int iProt = (flAllocationType & MEM_COMMIT) ? ProtFlags(flProtect) : PROT_NONE;
    // A requested address is exact, as on Windows: fail rather than map elsewhere (the pools key on it).
    int iFlags = MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | (lpAddress ? MAP_FIXED_NOREPLACE : 0);
    void* p = mmap(lpAddress, uiSize, iProt, iFlags, -1, 0);
    if (p != MAP_FAILED && lpAddress && p != lpAddress)
    {
        munmap(p, uiSize);
        p = MAP_FAILED;
        errno = EEXIST;
    }
    if (p == MAP_FAILED)
    {
        port::SetErrorFromErrno(errno);
        return 0;
    }
    AddRegion(p, uiSize);
    return p;
}

BOOL VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType)
{
    if (dwFreeType & MEM_RELEASE)
    {
        size_t uiSize = TakeRegion(lpAddress);
        if (!uiSize)
            return FALSE;
        return munmap(lpAddress, uiSize) == 0;
    }
    if (dwFreeType & MEM_DECOMMIT)
    {
        size_t uiSize = PageRound(dwSize);
        madvise(lpAddress, uiSize, MADV_DONTNEED);
        return mprotect(lpAddress, uiSize, PROT_NONE) == 0;
    }
    return FALSE;
}

BOOL VirtualProtect(LPVOID lpAddress, SIZE_T dwSize, DWORD flNewProtect, PDWORD lpflOldProtect)
{
    if (lpflOldProtect)
        *lpflOldProtect = PAGE_READWRITE;
    uintptr_t a = (uintptr_t)lpAddress & ~((uintptr_t)sysconf(_SC_PAGESIZE) - 1);
    return mprotect((void*)a, PageRound(dwSize + ((uintptr_t)lpAddress - a)), ProtFlags(flNewProtect)) == 0;
}
#endif

// Reports the containing reservation as committed read-write (the engine only asks for bases and sizes).
SIZE_T VirtualQuery(LPCVOID lpAddress, PMEMORY_BASIC_INFORMATION p, SIZE_T)
{
    memset(p, 0, sizeof(*p));
    std::lock_guard<std::mutex> l(g_kVmLock);
    if (!g_pVmRegions)
        return 0;
    auto it = g_pVmRegions->upper_bound((uintptr_t)lpAddress);
    if (it == g_pVmRegions->begin())
        return 0;
    --it;
    if ((uintptr_t)lpAddress >= it->first + it->second)
        return 0;
    p->BaseAddress = p->AllocationBase = (PVOID)it->first;
    p->RegionSize = it->second;
    p->State = MEM_COMMIT;
    p->Protect = p->AllocationProtect = PAGE_READWRITE;
    p->Type = MEM_PRIVATE;
    return sizeof(*p);
}

HANDLE GetProcessHeap() { return (HANDLE)(ULONG_PTR)1; }
HANDLE HeapCreate(DWORD, SIZE_T, SIZE_T) { return (HANDLE)(ULONG_PTR)2; }
BOOL HeapDestroy(HANDLE) { return TRUE; }
LPVOID HeapAlloc(HANDLE, DWORD dwFlags, SIZE_T dwBytes)
{
    return (dwFlags & HEAP_ZERO_MEMORY) ? calloc(1, dwBytes ? dwBytes : 1) : malloc(dwBytes ? dwBytes : 1);
}
LPVOID HeapReAlloc(HANDLE, DWORD, LPVOID lpMem, SIZE_T dwBytes) { return realloc(lpMem, dwBytes); }
BOOL HeapFree(HANDLE, DWORD, LPVOID lpMem)
{
    free(lpMem);
    return TRUE;
}
SIZE_T HeapSize(HANDLE, DWORD, LPCVOID lpMem) { return malloc_usable_size((void*)lpMem); }
BOOL HeapValidate(HANDLE, DWORD, LPCVOID) { return TRUE; }
SIZE_T HeapCompact(HANDLE, DWORD) { return 0; }

#ifdef __SWITCH__
// The whole application heap is mapped at start; free is what malloc has not handed out.
void GlobalMemoryStatus(LPMEMORYSTATUS p)
{
    port::nx::HeapStats s = port::nx::GetHeapStats();
    memset(p, 0, sizeof(*p));
    p->dwLength = sizeof(*p);
    p->dwTotalPhys = p->dwTotalPageFile = p->dwTotalVirtual = (SIZE_T)s.uiTotal;
    p->dwAvailPhys = p->dwAvailPageFile = p->dwAvailVirtual = (SIZE_T)(s.uiTotal - s.uiUsed);
    p->dwMemoryLoad = s.uiTotal ? (DWORD)(s.uiUsed * 100 / s.uiTotal) : 0;
}

BOOL GetProcessMemoryInfo(HANDLE, PROCESS_MEMORY_COUNTERS* p, DWORD cb)
{
    port::nx::HeapStats s = port::nx::GetHeapStats();
    memset(p, 0, cb);
    p->cb = cb;
    p->WorkingSetSize = p->PagefileUsage = p->PrivateUsage = (SIZE_T)s.uiUsed;
    p->PeakWorkingSetSize = p->PeakPagefileUsage = (SIZE_T)s.uiPeak;
    return TRUE;
}
#elif defined(__APPLE__)
void GlobalMemoryStatus(LPMEMORYSTATUS p)
{
    memset(p, 0, sizeof(*p));
    p->dwLength = sizeof(*p);
    uint64_t uiTotal = 0;
    size_t uiLen = sizeof(uiTotal);
    sysctlbyname("hw.memsize", &uiTotal, &uiLen, 0, 0);
    vm_statistics64_data_t kVm;
    mach_msg_type_number_t uiCount = HOST_VM_INFO64_COUNT;
    uint64_t uiFree = 0;
    if (host_statistics64(mach_host_self(), HOST_VM_INFO64, (host_info64_t)&kVm, &uiCount) == KERN_SUCCESS)
        uiFree = (uint64_t)(kVm.free_count + kVm.inactive_count + kVm.purgeable_count) * vm_page_size;
    p->dwTotalPhys = (SIZE_T)uiTotal;
    p->dwAvailPhys = (SIZE_T)(uiFree < uiTotal ? uiFree : uiTotal);
    p->dwTotalPageFile = p->dwTotalPhys;
    p->dwAvailPageFile = p->dwAvailPhys;
    p->dwTotalVirtual = (SIZE_T)1 << 47;
    p->dwAvailVirtual = p->dwTotalVirtual;
    p->dwMemoryLoad = p->dwTotalPhys ? (DWORD)(100 - p->dwAvailPhys * 100 / p->dwTotalPhys) : 0;
}

BOOL GetProcessMemoryInfo(HANDLE, PROCESS_MEMORY_COUNTERS* p, DWORD cb)
{
    memset(p, 0, cb);
    p->cb = cb;
    mach_task_basic_info_data_t kBasic;
    mach_msg_type_number_t uiCount = MACH_TASK_BASIC_INFO_COUNT;
    if (task_info(mach_task_self(), MACH_TASK_BASIC_INFO, (task_info_t)&kBasic, &uiCount) == KERN_SUCCESS)
    {
        p->WorkingSetSize = (SIZE_T)kBasic.resident_size;
        p->PeakWorkingSetSize = (SIZE_T)kBasic.resident_size_max;
    }
    task_vm_info_data_t kVm;
    uiCount = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&kVm, &uiCount) == KERN_SUCCESS)
        p->PagefileUsage = p->PeakPagefileUsage = p->PrivateUsage = (SIZE_T)kVm.phys_footprint;
    return TRUE;
}
#else
void GlobalMemoryStatus(LPMEMORYSTATUS p)
{
    struct sysinfo si;
    sysinfo(&si);
    memset(p, 0, sizeof(*p));
    p->dwLength = sizeof(*p);
    p->dwTotalPhys = (SIZE_T)si.totalram * si.mem_unit;
    p->dwAvailPhys = (SIZE_T)(si.freeram + si.bufferram) * si.mem_unit;
    p->dwTotalPageFile = p->dwTotalPhys + (SIZE_T)si.totalswap * si.mem_unit;
    p->dwAvailPageFile = p->dwAvailPhys + (SIZE_T)si.freeswap * si.mem_unit;
    p->dwTotalVirtual = (SIZE_T)1 << 47;
    p->dwAvailVirtual = p->dwTotalVirtual;
    p->dwMemoryLoad = p->dwTotalPhys ? (DWORD)(100 - p->dwAvailPhys * 100 / p->dwTotalPhys) : 0;
}

BOOL GetProcessMemoryInfo(HANDLE, PROCESS_MEMORY_COUNTERS* p, DWORD cb)
{
    memset(p, 0, cb);
    p->cb = cb;
    unsigned long long uiSize = 0, uiRes = 0, uiShared = 0, uiText = 0, uiLib = 0, uiData = 0;
    if (FILE* f = fopen("/proc/self/statm", "r"))
    {
        if (fscanf(f, "%llu %llu %llu %llu %llu %llu", &uiSize, &uiRes, &uiShared, &uiText, &uiLib, &uiData) != 6)
            uiRes = uiData = 0;
        fclose(f);
    }
    const SIZE_T uiPage = (SIZE_T)sysconf(_SC_PAGESIZE);
    p->WorkingSetSize = p->PeakWorkingSetSize = (SIZE_T)uiRes * uiPage;
    p->PagefileUsage = p->PeakPagefileUsage = p->PrivateUsage = (SIZE_T)uiData * uiPage;
    if (FILE* f = fopen("/proc/self/status", "r"))
    {
        char acLine[128];
        unsigned long long uiKB;
        while (fgets(acLine, sizeof(acLine), f))
            if (sscanf(acLine, "VmHWM: %llu kB", &uiKB) == 1)
                p->PeakWorkingSetSize = (SIZE_T)uiKB * 1024;
        fclose(f);
    }
    return TRUE;
}
#endif

uintptr_t _beginthreadex(void*, unsigned stack, _beginthreadex_proc_type start, void* arg, unsigned flags, unsigned* id)
{
    DWORD uiId = 0;
    HANDLE h = CreateThread(0, stack, (LPTHREAD_START_ROUTINE)start, arg, flags, &uiId);
    if (id)
        *id = uiId;
    return (uintptr_t)h;
}

void _endthreadex(unsigned code) { ExitThread(code); }

BOOL HeapSummary(HANDLE, DWORD, HEAP_SUMMARY* p)
{
#ifdef __APPLE__
    malloc_statistics_t m;
    malloc_zone_statistics(0, &m);
    p->cbAllocated = m.size_in_use;
    p->cbCommitted = p->cbReserved = m.size_allocated;
#else
#ifdef __SWITCH__
    struct mallinfo m = mallinfo();   // newlib: no mallinfo2, but its fields are size_t already
#else
    struct mallinfo2 m = mallinfo2();
#endif
    p->cbAllocated = m.uordblks + m.hblkhd;
    p->cbCommitted = p->cbReserved = m.arena + m.hblkhd;
#endif
    p->cbMaxReserve = 0;
    return TRUE;
}

extern "C" int _purecall() { abort(); }   // MSVC's pure-virtual handler; the code names it

size_t _msize(void* p) { return malloc_usable_size(p); }

// Aligned blocks keep the raw pointer and size just below the returned address.
void* _aligned_malloc(size_t size, size_t alignment)
{
    if (alignment < sizeof(void*))
        alignment = sizeof(void*);
    char* raw = (char*)malloc(size + alignment + 2 * sizeof(size_t));
    if (!raw)
        return 0;
    uintptr_t a = ((uintptr_t)raw + 2 * sizeof(size_t) + alignment - 1) & ~(uintptr_t)(alignment - 1);
    ((size_t*)a)[-1] = (size_t)(a - (uintptr_t)raw);
    ((size_t*)a)[-2] = size;
    return (void*)a;
}

void _aligned_free(void* p)
{
    if (p)
        free((char*)p - ((size_t*)p)[-1]);
}

void* _aligned_realloc(void* p, size_t size, size_t alignment)
{
    if (!p)
        return _aligned_malloc(size, alignment);
    if (!size)
    {
        _aligned_free(p);
        return 0;
    }
    void* n = _aligned_malloc(size, alignment);
    if (n)
    {
        size_t old = ((size_t*)p)[-2];
        memcpy(n, p, old < size ? old : size);
        _aligned_free(p);
    }
    return n;
}

// ---------------------------------------------------------------------------------------------------------------
// Process and UI
void ExitTrace(const char* apText);
#ifdef __SWITCH__
void AsyncShutdown();  // FpsUnlock.cpp: the bench files' last lines; exit() runs static destructors it needs
void ExitProcess(UINT uExitCode)
{
    ExitTrace("ExitProcess");
    AsyncShutdown();
    port::nx::GpuClockRestore();
    port::nx::ProfilerFinish();
    exit((int)uExitCode);
}
BOOL TerminateProcess(HANDLE, UINT uExitCode)
{
    ExitTrace("TerminateProcess");
    AsyncShutdown();
    port::nx::GpuClockRestore();
    port::nx::ProfilerFinish();
    _exit((int)uExitCode);
}
#else
void ExitProcess(UINT uExitCode) { exit((int)uExitCode); }
BOOL TerminateProcess(HANDLE, UINT uExitCode) { _exit((int)uExitCode); }
#endif
void OutputDebugStringA(LPCSTR lpOutputString)
{
    if (lpOutputString)
        fputs(lpOutputString, stderr);
}
BOOL IsDebuggerPresent() { return FALSE; }

int MessageBoxA(HWND, LPCSTR lpText, LPCSTR lpCaption, UINT uType)
{
    fprintf(stderr, "%s: %s\n", lpCaption ? lpCaption : "Oblivion", lpText ? lpText : "");
#ifdef __SWITCH__
    port::nx::FlushLog();  // the dialog may be the last thing this process does
    if ((uType & 0xF0) == MB_ICONERROR)
        port::nx::ShowError(lpCaption ? lpCaption : "Oblivion", lpText ? lpText : "");
#endif
    SDL_MessageBoxButtonData akButtons[3];
    int iCount = 0;
    switch (uType & 0xF)
    {
    case MB_OKCANCEL: akButtons[0] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDOK, "OK"};
        akButtons[1] = {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDCANCEL, "Cancel"}; iCount = 2; break;
    case MB_YESNO: akButtons[0] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDYES, "Yes"};
        akButtons[1] = {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDNO, "No"}; iCount = 2; break;
    case MB_YESNOCANCEL: akButtons[0] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDYES, "Yes"};
        akButtons[1] = {0, IDNO, "No"}; akButtons[2] = {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDCANCEL, "Cancel"};
        iCount = 3; break;
    case MB_RETRYCANCEL: akButtons[0] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDRETRY, "Retry"};
        akButtons[1] = {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDCANCEL, "Cancel"}; iCount = 2; break;
    case MB_ABORTRETRYIGNORE: akButtons[0] = {0, IDABORT, "Abort"};
        akButtons[1] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDRETRY, "Retry"};
        akButtons[2] = {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDIGNORE, "Ignore"}; iCount = 3; break;
    default: akButtons[0] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT | SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDOK, "OK"};
        iCount = 1; break;
    }
    SDL_MessageBoxData kData = {};
    kData.flags = (uType & 0xF0) == MB_ICONERROR ? SDL_MESSAGEBOX_ERROR
                  : (uType & 0xF0) == MB_ICONWARNING ? SDL_MESSAGEBOX_WARNING : SDL_MESSAGEBOX_INFORMATION;
    kData.title = lpCaption ? lpCaption : "Oblivion";
    kData.message = lpText ? lpText : "";
    kData.numbuttons = iCount;
    kData.buttons = akButtons;
    int iPressed = 0;
    bool bNoBox = getenv("VIBLIVION_NO_MESSAGEBOX") || getenv("TES4_NO_MESSAGEBOX");   // TES4_: the old name
    if (bNoBox || SDL_ShowMessageBox(&kData, &iPressed) || iPressed <= 0)
        return akButtons[iCount - 1].buttonid;   // the escape choice
    return iPressed;
}

BOOL GetUserNameA(LPSTR lpBuffer, LPDWORD pcbBuffer)
{
    const char* p = getenv("USER");
    if (!p)
        p = "Player";
    DWORD n = (DWORD)strlen(p) + 1;
    if (n > *pcbBuffer)
    {
        *pcbBuffer = n;
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return FALSE;
    }
    memcpy(lpBuffer, p, n);
    *pcbBuffer = n;
    return TRUE;
}

BOOL GetComputerNameA(LPSTR lpBuffer, LPDWORD nSize)
{
    if (gethostname(lpBuffer, *nSize))
        return FALSE;
    lpBuffer[*nSize - 1] = 0;
    *nSize = (DWORD)strlen(lpBuffer);
    return TRUE;
}

// Windows-1252 0x80-0x9F; the rest of the code page is Latin-1.
static const unsigned short kCp1252High[32] = {
    0x20AC, 0x0081, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0x008D, 0x017D,
    0x008F, 0x0090, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x009D,
    0x017E, 0x0178};

int MultiByteToWideChar(UINT CodePage, DWORD, LPCSTR s, int n, LPWSTR d, int cch)
{
    if (n < 0)
        n = (int)strlen(s) + 1;
    int o = 0;
    for (int i = 0; i < n;)
    {
        unsigned c = (unsigned char)s[i++];
        unsigned w = c;
        if (CodePage == CP_UTF8 && c >= 0x80)
        {
            int extra = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
            w = c & (0x3F >> extra);
            for (int k = 0; k < extra && i < n; ++k)
                w = (w << 6) | ((unsigned char)s[i++] & 0x3F);
        }
        else if (c >= 0x80 && c < 0xA0)
            w = kCp1252High[c - 0x80];
        if (cch)
        {
            if (o >= cch)
            {
                SetLastError(ERROR_INSUFFICIENT_BUFFER);
                return 0;
            }
            d[o] = (WCHAR)w;
        }
        ++o;
    }
    return o;
}

int WideCharToMultiByte(UINT CodePage, DWORD, LPCWSTR s, int n, LPSTR d, int cb, LPCSTR lpDefaultChar, LPBOOL lpUsedDefault)
{
    if (n < 0)
        n = (int)wcslen(s) + 1;
    if (lpUsedDefault)
        *lpUsedDefault = FALSE;
    int o = 0;
    for (int i = 0; i < n; ++i)
    {
        unsigned w = (unsigned)s[i];
        char buf[4];
        int len = 1;
        if (CodePage == CP_UTF8)
        {
            if (w < 0x80) buf[0] = (char)w;
            else if (w < 0x800) { buf[0] = (char)(0xC0 | (w >> 6)); buf[1] = (char)(0x80 | (w & 0x3F)); len = 2; }
            else if (w < 0x10000) { buf[0] = (char)(0xE0 | (w >> 12)); buf[1] = (char)(0x80 | ((w >> 6) & 0x3F));
                buf[2] = (char)(0x80 | (w & 0x3F)); len = 3; }
            else { buf[0] = (char)(0xF0 | (w >> 18)); buf[1] = (char)(0x80 | ((w >> 12) & 0x3F));
                buf[2] = (char)(0x80 | ((w >> 6) & 0x3F)); buf[3] = (char)(0x80 | (w & 0x3F)); len = 4; }
        }
        else
        {
            int c = -1;
            if (w < 0x80 || (w >= 0xA0 && w < 0x100))
                c = (int)w;
            else
                for (int k = 0; k < 32; ++k)
                    if (kCp1252High[k] == w)
                        c = 0x80 + k;
            if (c < 0)
            {
                c = lpDefaultChar ? (unsigned char)*lpDefaultChar : '?';
                if (lpUsedDefault)
                    *lpUsedDefault = TRUE;
            }
            buf[0] = (char)c;
        }
        if (cb)
        {
            if (o + len > cb)
            {
                SetLastError(ERROR_INSUFFICIENT_BUFFER);
                return 0;
            }
            memcpy(d + o, buf, len);
        }
        o += len;
    }
    return o;
}

LPSTR CharLowerA(LPSTR p) { return _strlwr(p); }
LPSTR CharUpperA(LPSTR p) { return _strupr(p); }
int lstrlenA(LPCSTR p) { return p ? (int)strlen(p) : 0; }
LPSTR lstrcpyA(LPSTR a, LPCSTR b) { return strcpy(a, b); }
LPSTR lstrcatA(LPSTR a, LPCSTR b) { return strcat(a, b); }
int lstrcmpiA(LPCSTR a, LPCSTR b) { return strcasecmp(a, b); }
int lstrcmpA(LPCSTR a, LPCSTR b) { return strcmp(a, b); }

// No OS window besides SDL's; these report no window and no cursor.
HWND GetActiveWindow() { return 0; }
HWND GetForegroundWindow() { return 0; }
HWND GetDesktopWindow() { return 0; }
HWND FindWindowA(LPCSTR, LPCSTR) { return 0; }
BOOL SetForegroundWindow(HWND) { return FALSE; }
int ShowCursor(BOOL bShow) { return bShow ? 0 : -1; }
BOOL GetCursorPos(LPPOINT p) { p->x = p->y = 0; return TRUE; }
BOOL SetCursorPos(int, int) { return TRUE; }
BOOL ClipCursor(const RECT*) { return TRUE; }
BOOL ShowWindow(HWND, int) { return FALSE; }
BOOL IsIconic(HWND) { return FALSE; }
BOOL IsWindow(HWND h) { return h != 0; }
BOOL GetClientRect(HWND, LPRECT r) { memset(r, 0, sizeof(*r)); return FALSE; }
BOOL GetWindowRect(HWND, LPRECT r) { memset(r, 0, sizeof(*r)); return FALSE; }
BOOL PostMessageA(HWND, UINT Msg, WPARAM, LPARAM)
{
    if (Msg == WM_CLOSE || Msg == WM_QUIT)
    {
        SDL_Event e;
        e.type = SDL_QUIT;
        SDL_PushEvent(&e);
    }
    return TRUE;
}
BOOL SwapMouseButton(BOOL) { return FALSE; }
UINT GetDoubleClickTime() { return 500; }
int GetSystemMetrics(int) { return 0; }
SHORT GetAsyncKeyState(int) { return 0; }
SHORT GetKeyState(int) { return 0; }

LONG RegOpenKeyExA(HKEY, LPCSTR, DWORD, REGSAM, PHKEY phkResult)
{
    *phkResult = 0;
    return ERROR_FILE_NOT_FOUND;
}
LONG RegCreateKeyExA(HKEY, LPCSTR, DWORD, LPSTR, DWORD, REGSAM, LPSECURITY_ATTRIBUTES, PHKEY phkResult, LPDWORD)
{
    *phkResult = 0;
    return ERROR_ACCESS_DENIED;
}
LONG RegQueryValueExA(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD) { return ERROR_FILE_NOT_FOUND; }
LONG RegSetValueExA(HKEY, LPCSTR, DWORD, DWORD, const BYTE*, DWORD) { return ERROR_ACCESS_DENIED; }
LONG RegCloseKey(HKEY) { return ERROR_SUCCESS; }

#ifdef __SWITCH__
// One static executable: the module is the image base, and there is nothing to load.
extern "C" char __start__[];
HMODULE GetModuleHandleA(LPCSTR lpModuleName) { return lpModuleName ? 0 : (HMODULE)__start__; }
HMODULE LoadLibraryA(LPCSTR) { return 0; }
FARPROC GetProcAddress(HMODULE, LPCSTR) { return 0; }
BOOL FreeLibrary(HMODULE) { return FALSE; }
#else
HMODULE GetModuleHandleA(LPCSTR lpModuleName)
{
    return lpModuleName ? 0 : (HMODULE)dlopen(0, RTLD_NOW);
}

// "foo.dll" loads libfoo.so.
HMODULE LoadLibraryA(LPCSTR lpLibFileName)
{
    char acName[MAX_PATH];
    const char* pBase = strrchr(lpLibFileName, '/');
    if (!pBase)
        pBase = strrchr(lpLibFileName, '\\');
    pBase = pBase ? pBase + 1 : lpLibFileName;
    size_t n = strlen(pBase);
    if (n > 4 && !strcasecmp(pBase + n - 4, ".dll"))
        snprintf(acName, sizeof(acName), "lib%.*s.so", (int)(n - 4), pBase);
    else
        snprintf(acName, sizeof(acName), "%s", pBase);
    return (HMODULE)dlopen(acName, RTLD_NOW | RTLD_LOCAL);
}

FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName) { return hModule ? dlsym(hModule, lpProcName) : 0; }
BOOL FreeLibrary(HMODULE hLibModule) { return hLibModule && dlclose(hLibModule) == 0; }
#endif

// ---------------------------------------------------------------------------------------------------------------
// C runtime extras
char* _strlwr(char* s)
{
    for (char* p = s; *p; ++p)
        *p = (char)tolower((unsigned char)*p);
    return s;
}

char* _strupr(char* s)
{
    for (char* p = s; *p; ++p)
        *p = (char)toupper((unsigned char)*p);
    return s;
}

static char* UToA(unsigned long long v, char* buf, int radix, bool neg)
{
    char tmp[72];
    int n = 0;
    do
    {
        int d = (int)(v % (unsigned)radix);
        tmp[n++] = (char)(d < 10 ? '0' + d : 'a' + d - 10);
        v /= (unsigned)radix;
    } while (v);
    char* p = buf;
    if (neg)
        *p++ = '-';
    while (n)
        *p++ = tmp[--n];
    *p = 0;
    return buf;
}

char* _itoa(int v, char* buf, int radix)
{
    bool neg = radix == 10 && v < 0;
    return UToA(neg ? 0ull - (unsigned long long)(long long)v : (unsigned long long)(unsigned)v, buf, radix, neg);
}
char* _ltoa(long v, char* buf, int radix) { return _i64toa(v, buf, radix); }
char* _ultoa(unsigned long v, char* buf, int radix) { return UToA(v, buf, radix, false); }
char* _i64toa(long long v, char* buf, int radix)
{
    bool neg = radix == 10 && v < 0;
    return UToA(neg ? 0ull - (unsigned long long)v : (unsigned long long)v, buf, radix, neg);
}
char* _ui64toa(unsigned long long v, char* buf, int radix) { return UToA(v, buf, radix, false); }
char* _gcvt(double v, int digits, char* buf)
{
    sprintf(buf, "%.*g", digits, v);
    return buf;
}

long _filelength(int fd)
{
    struct stat s;
    return fstat(fd, &s) ? -1 : (long)s.st_size;
}

int _kbhit() { return 0; }

#endif
