// Music stream (see Port/Platform.h): minimp3 decodes the track on a worker into four small buffers queued on one
// OpenAL source (about 0.4 s in flight at 44.1 kHz).
// Reads and decodes unlocked: a slow SD read never stalls the game.
#ifdef VIBLIVION_SDL

#define MINIMP3_IMPLEMENTATION
#include <minimp3.h>
#include "Port/Platform.h"
#include "Port/PortLog.h"
#include "Port/SDL/PortSDL.h"
#include <AL/al.h>
#include <AL/alext.h>
#include <SDL.h>
#include <atomic>
#include <math.h>
#include <stdio.h>
#include <string.h>

namespace port
{
    enum { MUSIC_BUFFERS = 4, MUSIC_FRAMES = 4 * 1152 };

    struct Music
    {
        FILE* pFile;
        long lDataStart;             // after an ID3v2 tag
        mp3dec_t kDecoder;
        UInt8 aucIn[16 * 1024];
        UInt32 uiInPos, uiInEnd;
        bool bEof;
        short asOut[MUSIC_FRAMES * 2];
        int iRate, iChannels;
        ALuint uiSource, auiBuffers[MUSIC_BUFFERS];
        ALuint auiFree[MUSIC_BUFFERS];
        int iFree;
        bool bOpen, bPlaying, bPaused;
        std::atomic<bool> bFinished;
    };
    static Music s_kMusic;
    static SDL_mutex* s_pLock;
    static SDL_cond* s_pWake;
    static SDL_cond* s_pIdle;
    static bool s_bFilling;          // worker owns file and decoder
    static bool s_bFillStop;         // stop after the buffer in hand
    static SDL_Thread* s_pThread;
    static bool s_bQuit;

    static void Rewind(Music& m)
    {
        fseek(m.pFile, m.lDataStart, SEEK_SET);
        mp3dec_init(&m.kDecoder);
        m.uiInPos = m.uiInEnd = 0;
        m.bEof = false;
    }

    // Next MP3 frame into apPcm (null: header only); 0 samples at the end of the file.
    static int DecodeFrame(Music& m, short* apPcm, mp3dec_frame_info_t& akInfo)
    {
        for (;;)
        {
            if (!m.bEof && m.uiInEnd - m.uiInPos < sizeof(m.aucIn) / 2)
            {
                memmove(m.aucIn, m.aucIn + m.uiInPos, m.uiInEnd - m.uiInPos);
                m.uiInEnd -= m.uiInPos;
                m.uiInPos = 0;
                size_t n = fread(m.aucIn + m.uiInEnd, 1, sizeof(m.aucIn) - m.uiInEnd, m.pFile);
                m.uiInEnd += (UInt32)n;
                if (!n)
                    m.bEof = true;
            }
            if (m.uiInPos >= m.uiInEnd)
                return 0;
            int iSamples = mp3dec_decode_frame(&m.kDecoder, m.aucIn + m.uiInPos, (int)(m.uiInEnd - m.uiInPos), apPcm, &akInfo);
            if (!akInfo.frame_bytes)
            {
                if (m.bEof)
                    return 0;
                m.uiInPos = m.uiInEnd;   // no frame in a full buffer: skip it
                continue;
            }
            m.uiInPos += akInfo.frame_bytes;
            if (iSamples && akInfo.channels == m.iChannels && akInfo.hz == m.iRate)
                return iSamples;
            if (iSamples && !apPcm)
                return iSamples;
        }
    }

    static int Decode(Music& m)
    {
        int iFrames = 0;
        mp3dec_frame_info_t kInfo;
        while (iFrames + MINIMP3_MAX_SAMPLES_PER_FRAME / 2 <= MUSIC_FRAMES)
        {
            int n = DecodeFrame(m, m.asOut + iFrames * m.iChannels, kInfo);
            if (!n)
                break;
            iFrames += n;
        }
        return iFrames;
    }

    static void Queue(Music& m, ALuint auiBuffer, int aiFrames)
    {
        alBufferData(auiBuffer, m.iChannels == 2 ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16, m.asOut,
                     aiFrames * m.iChannels * (int)sizeof(short), m.iRate);
        alSourceQueueBuffers(m.uiSource, 1, &auiBuffer);
    }

    static void StopLocked(Music& m)
    {
        alSourceStop(m.uiSource);
        alSourcei(m.uiSource, AL_BUFFER, 0);   // unqueues everything
        alSourceRewind(m.uiSource);  // stopped would count all as played
        m.iFree = 0;
        m.bPlaying = m.bPaused = false;
    }

    // Cuts the worker's unlocked fill short and waits for it.
    static void WaitFill()
    {
        while (s_bFilling)
        {
            s_bFillStop = true;
            SDL_CondWait(s_pIdle, s_pLock);
        }
        s_bFillStop = false;
    }

    // Lock held. False if refused: no id is written, and none is 0.
    static bool Unqueue(Music& m, int aiCount)
    {
        if (aiCount > MUSIC_BUFFERS - m.iFree)
            aiCount = MUSIC_BUFFERS - m.iFree;
        if (aiCount <= 0)
            return true;
        ALuint* pIds = m.auiFree + m.iFree;
        pIds[0] = 0;
        alSourceUnqueueBuffers(m.uiSource, aiCount, pIds);
        if (!pIds[0])
            return false;
        m.iFree += aiCount;
        return true;
    }

    // Lock held. Rewinds a dry source so the aiFresh queued count as unplayed.
    static void Reclaim(Music& m, int aiFresh)
    {
        ALint iPlayed = 0, iState = AL_STOPPED;
        alGetSourcei(m.uiSource, AL_BUFFERS_PROCESSED, &iPlayed);  // before the state
        alGetSourcei(m.uiSource, AL_SOURCE_STATE, &iState);
        if (iState != AL_STOPPED)
        {
            Unqueue(m, iPlayed);
            return;
        }
        alGetSourcei(m.uiSource, AL_BUFFERS_QUEUED, &iPlayed);
        if (!Unqueue(m, iPlayed - aiFresh))
        {
            alSourcei(m.uiSource, AL_BUFFER, 0);
            memcpy(m.auiFree, m.auiBuffers, sizeof(m.auiFree));
            m.iFree = MUSIC_BUFFERS;
        }
        alSourceRewind(m.uiSource);
    }

    // Worker, lock held; drops it to decode. Only it restarts a dry source.
    static void Service(Music& m)
    {
        Reclaim(m, 0);
        bool bEnd = false;
        if (m.iFree)
        {
            s_bFilling = true;
            for (int i = 0; i < MUSIC_BUFFERS && m.iFree && !bEnd && !s_bFillStop; ++i)
            {
                SDL_UnlockMutex(s_pLock);
                int iFrames = Decode(m);
                SDL_LockMutex(s_pLock);
                if (iFrames)
                {
                    Queue(m, m.auiFree[--m.iFree], iFrames);
                    Reclaim(m, 1);
                }
                else
                    bEnd = true;
            }
            s_bFilling = false;
            SDL_CondBroadcast(s_pIdle);
        }
        ALint iQueued = 0, iState = AL_STOPPED;
        alGetSourcei(m.uiSource, AL_BUFFERS_QUEUED, &iQueued);
        alGetSourcei(m.uiSource, AL_SOURCE_STATE, &iState);
        if (!iQueued && bEnd)
        {
            m.bPlaying = false;
            m.bFinished.store(true);
        }
        else if (iQueued && !m.bPaused && (iState == AL_INITIAL || iState == AL_PAUSED))
            alSourcePlay(m.uiSource);
        AudioCheck("music");
    }

    static int SDLCALL Worker(void*)
    {
        SDL_LockMutex(s_pLock);
        while (!s_bQuit)
        {
            if (s_kMusic.bPlaying)
            {
                Service(s_kMusic);
                SDL_CondWaitTimeout(s_pWake, s_pLock, 20);
            }
            else
                SDL_CondWait(s_pWake, s_pLock);
        }
        SDL_UnlockMutex(s_pLock);
        return 0;
    }

    void MusicInit()
    {
        Music& m = s_kMusic;
        alGenSources(1, &m.uiSource);
        alGenBuffers(MUSIC_BUFFERS, m.auiBuffers);
        alSourcei(m.uiSource, AL_SOURCE_RELATIVE, AL_TRUE);
        alSourcef(m.uiSource, AL_ROLLOFF_FACTOR, 0.0f);
        if (AudioResampler() >= 0)
            alSourcei(m.uiSource, AL_SOURCE_RESAMPLER_SOFT, AudioResampler());
        AudioCheck("music init");
        s_pLock = SDL_CreateMutex();
        s_pWake = SDL_CreateCond();
        s_pIdle = SDL_CreateCond();
        s_pThread = SDL_CreateThread(Worker, "music", 0);
    }

    void MusicShutdown()
    {
        if (!s_pThread)
            return;
        SDL_LockMutex(s_pLock);
        WaitFill();
        s_bQuit = true;
        Music& m = s_kMusic;
        StopLocked(m);
        if (m.pFile)
            fclose(m.pFile);
        m.pFile = 0;
        m.bOpen = false;
        SDL_CondSignal(s_pWake);
        SDL_UnlockMutex(s_pLock);
        SDL_WaitThread(s_pThread, 0);
        s_pThread = 0;
        alDeleteSources(1, &m.uiSource);
        alDeleteBuffers(MUSIC_BUFFERS, m.auiBuffers);
    }

    bool MusicOpen(const char* apPath)
    {
        if (!s_pThread)
            return false;
        SDL_LockMutex(s_pLock);
        WaitFill();
        Music& m = s_kMusic;
        StopLocked(m);
        if (m.pFile)
            fclose(m.pFile);
        m.bOpen = false;
        m.bFinished.store(false);
#ifdef VIBLIVION
        m.pFile = port::OpenReadFile(apPath, "rb");   // a mod folder may supply the track
#else
        m.pFile = fopen(apPath, "rb");
#endif
        bool bOk = false;
        if (m.pFile)
        {
            UInt8 aucTag[10];
            m.lDataStart = 0;
            if (fread(aucTag, 1, 10, m.pFile) == 10 && !memcmp(aucTag, "ID3", 3))
                m.lDataStart = 10 + ((aucTag[6] & 0x7F) << 21 | (aucTag[7] & 0x7F) << 14 | (aucTag[8] & 0x7F) << 7
                    | (aucTag[9] & 0x7F)) + ((aucTag[5] & 0x10) ? 10 : 0);
            Rewind(m);
            mp3dec_frame_info_t kInfo;
            if (DecodeFrame(m, 0, kInfo) && (kInfo.channels == 1 || kInfo.channels == 2))
            {
                m.iRate = kInfo.hz;
                m.iChannels = kInfo.channels;
                Rewind(m);
                m.bOpen = bOk = true;
            }
            else
            {
                PortLog("music: no MP3 frames in %s\n", apPath);
                fclose(m.pFile);
                m.pFile = 0;
            }
        }
        SDL_UnlockMutex(s_pLock);
        return bOk;
    }

    bool MusicPlay(bool abPaused)
    {
        if (!s_pThread)
            return false;
        SDL_LockMutex(s_pLock);
        WaitFill();
        Music& m = s_kMusic;
        bool bOk = false;
        if (m.bOpen)
        {
            StopLocked(m);
            Rewind(m);
            m.bFinished.store(false);
            int iQueued = 0, iFrames;
            while (iQueued < MUSIC_BUFFERS && (iFrames = Decode(m)) != 0)
                Queue(m, m.auiBuffers[iQueued++], iFrames);
            for (int i = iQueued; i < MUSIC_BUFFERS; ++i)
                m.auiFree[m.iFree++] = m.auiBuffers[i];
            if (iQueued)
            {
                m.bPlaying = true;
                m.bPaused = abPaused;
                if (!abPaused)
                    alSourcePlay(m.uiSource);
                bOk = AudioCheck("music play");
                SDL_CondSignal(s_pWake);
            }
        }
        SDL_UnlockMutex(s_pLock);
        return bOk;
    }

    void MusicPause()
    {
        if (!s_pThread)
            return;
        SDL_LockMutex(s_pLock);
        if (s_kMusic.bPlaying)
        {
            s_kMusic.bPaused = true;
            alSourcePause(s_kMusic.uiSource);
        }
        SDL_UnlockMutex(s_pLock);
    }

    void MusicResume()
    {
        if (!s_pThread)
            return;
        SDL_LockMutex(s_pLock);
        if (s_kMusic.bPlaying && s_kMusic.bPaused)
        {
            s_kMusic.bPaused = false;
            // Only from a pause: a dry source would replay old audio.
            ALint iState = AL_INITIAL;
            alGetSourcei(s_kMusic.uiSource, AL_SOURCE_STATE, &iState);
            if (iState == AL_PAUSED)
                alSourcePlay(s_kMusic.uiSource);
            SDL_CondSignal(s_pWake);
        }
        SDL_UnlockMutex(s_pLock);
    }

    void MusicStop()
    {
        if (!s_pThread)
            return;
        SDL_LockMutex(s_pLock);
        WaitFill();
        StopLocked(s_kMusic);
        SDL_UnlockMutex(s_pLock);
    }

    void MusicClose()
    {
        if (!s_pThread)
            return;
        SDL_LockMutex(s_pLock);
        WaitFill();
        Music& m = s_kMusic;
        StopLocked(m);
        if (m.pFile)
            fclose(m.pFile);
        m.pFile = 0;
        m.bOpen = false;
        m.bFinished.store(false);
        SDL_UnlockMutex(s_pLock);
    }

    void MusicSetVolume(SInt32 aiMillibels)
    {
        if (!s_pThread)
            return;
        alSourcef(s_kMusic.uiSource, AL_GAIN, aiMillibels <= -10000 ? 0.0f : powf(10.0f, aiMillibels / 2000.0f));
    }

    bool MusicTakeFinished()
    {
        if (!s_pThread)
            return false;
        return s_kMusic.bFinished.exchange(false);
    }

    void* MusicHandle()
    {
        return &s_kMusic;
    }
}

#endif
