// Music stream (see Port/Platform.h): minimp3 decodes the track on a worker into four small buffers queued on one
// OpenAL source (about 0.4 s in flight at 44.1 kHz).
#ifdef VIBLIVION_SDL

#define MINIMP3_IMPLEMENTATION
#include <minimp3.h>
#include "Port/Platform.h"
#include "Port/PortLog.h"
#include "Port/SDL/PortSDL.h"
#include <AL/al.h>
#include <AL/alext.h>
#include <SDL.h>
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
        bool bOpen, bPlaying, bPaused, bFinished;
    };
    static Music s_kMusic;
    static SDL_mutex* s_pLock;
    static SDL_cond* s_pWake;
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

    // Fills and queues one buffer; false at the end of the track.
    static bool Fill(Music& m, ALuint auiBuffer)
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
        if (!iFrames)
            return false;
        alBufferData(auiBuffer, m.iChannels == 2 ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16, m.asOut,
            iFrames * m.iChannels * (int)sizeof(short), m.iRate);
        alSourceQueueBuffers(m.uiSource, 1, &auiBuffer);
        return true;
    }

    static void StopLocked(Music& m)
    {
        alSourceStop(m.uiSource);
        alSourcei(m.uiSource, AL_BUFFER, 0);   // unqueues everything
        m.bPlaying = m.bPaused = false;
    }

    // Worker: refills processed buffers, restarts after an underrun, flags the end of the track.
    static void Service(Music& m)
    {
        ALint iProcessed = 0;
        alGetSourcei(m.uiSource, AL_BUFFERS_PROCESSED, &iProcessed);
        while (iProcessed-- > 0)
        {
            ALuint uiBuffer;
            alSourceUnqueueBuffers(m.uiSource, 1, &uiBuffer);
            Fill(m, uiBuffer);
        }
        ALint iQueued = 0, iState = AL_STOPPED;
        alGetSourcei(m.uiSource, AL_BUFFERS_QUEUED, &iQueued);
        alGetSourcei(m.uiSource, AL_SOURCE_STATE, &iState);
        if (!iQueued)
        {
            m.bPlaying = false;
            m.bFinished = true;
        }
        else if (iState != AL_PLAYING && !m.bPaused)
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
        s_pThread = SDL_CreateThread(Worker, "music", 0);
    }

    void MusicShutdown()
    {
        if (!s_pThread)
            return;
        SDL_LockMutex(s_pLock);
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
        Music& m = s_kMusic;
        StopLocked(m);
        if (m.pFile)
            fclose(m.pFile);
        m.bOpen = m.bFinished = false;
        m.pFile = OpenReadFile(apPath, "rb");   // a mod folder may supply the track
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
        Music& m = s_kMusic;
        bool bOk = false;
        if (m.bOpen)
        {
            StopLocked(m);
            Rewind(m);
            m.bFinished = false;
            int iQueued = 0;
            while (iQueued < MUSIC_BUFFERS && Fill(m, m.auiBuffers[iQueued]))
                ++iQueued;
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
        StopLocked(s_kMusic);
        SDL_UnlockMutex(s_pLock);
    }

    void MusicClose()
    {
        if (!s_pThread)
            return;
        SDL_LockMutex(s_pLock);
        Music& m = s_kMusic;
        StopLocked(m);
        if (m.pFile)
            fclose(m.pFile);
        m.pFile = 0;
        m.bOpen = m.bFinished = false;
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
        SDL_LockMutex(s_pLock);
        bool bFinished = s_kMusic.bFinished;
        s_kMusic.bFinished = false;
        SDL_UnlockMutex(s_pLock);
        return bFinished;
    }

    void* MusicHandle()
    {
        return &s_kMusic;
    }
}

#endif
