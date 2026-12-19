// Per-frame logs written from a background thread: the caller only appends to memory, so an SD card write never
// stalls the main or render thread (each took 6-18 ms on the Switch). Defined in FpsUnlock.cpp.
#ifndef ASYNCFILE_H
#define ASYNCFILE_H
#ifdef VIBLIVION

#include <stddef.h>

struct AsyncFile;
// fopen's modes; null if the file can't be opened.
AsyncFile* AsyncOpen(const char* apPath, const char* apMode);
void AsyncWrite(AsyncFile* apFile, const char* apData, size_t auiSize);
void AsyncPrintf(AsyncFile* apFile, const char* apFormat, ...);
// Writes what is left and closes, on the calling thread.
void AsyncClose(AsyncFile* apFile);
// Stops and joins the writer thread and writes what is pending; later writes go straight to the file. Call when
// WinMain returns: on the Switch the loader keeps the process, so a thread left running outlives the game's code.
void AsyncShutdown();

#endif
#endif
