// File src: inferred.
#ifndef TYPES_H
#define TYPES_H

#include "OblivionVersion.h"
#include "TESShared/Defines.h"
#include <stddef.h>

// VIBLIVION: the port (64-bit fixes, timing, raised limits, fixes for the game's own bugs); never set in the x86 build.
#if !defined(VIBLIVION) && (defined(_WIN64) || defined(__LP64__) || defined(__x86_64__) || defined(__aarch64__))
#define VIBLIVION 1
#endif

#ifdef VIBLIVION
// Cache prefetch hint: GCC and clang have the builtin, MSVC takes _mm_prefetch.
#if defined(_MSC_VER) && !defined(__clang__)
#include <xmmintrin.h>
#define VIBLIVION_PREFETCH(p) _mm_prefetch((const char*)(p), _MM_HINT_T0)
#else
#define VIBLIVION_PREFETCH(p) __builtin_prefetch(p)
#endif
#endif

typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef signed char SInt8;
typedef signed short SInt16;
typedef signed int SInt32;
typedef unsigned char NiBool;

// A va_list passed by address: char** in the retail signatures (MSVC's va_list is char*).
#ifdef _WIN32
typedef char** VaListPtr;
#else
#include <stdarg.h>
typedef va_list* VaListPtr;
#endif

// inline body that units without it call: MSVC emits it in every unit (/Zc:inline-), clang only when used.
#ifdef __clang__
#define CPP_INLINE inline __attribute__((used))
#else
#define CPP_INLINE inline
#endif

#endif
