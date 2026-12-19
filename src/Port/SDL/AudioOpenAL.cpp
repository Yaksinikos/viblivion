// DirectSound on OpenAL Soft (see Port/Platform.h). Each secondary buffer owns its PCM memory and an OpenAL source
// playing a callback buffer that reads it, so Lock/Unlock behave as on a DirectSound static buffer, writes while it
// plays included (the voice decoder fills the tail of a playing voice). DS3D maps one to one: inverse distance
// clamped, min distance = reference distance, listener rolloff on every 3D source, millibels to gain, frequency to
// pitch; DirectSound's left-handed coordinates flip z. Deferred 3D settings apply at once. Checked against Windows
// DirectSound: DSBCAPS_MUTE3DATMAXDISTANCE buffers keep playing (silent) beyond max distance, and Play rejects
// location and voice-management flags on buffers without DSBCAPS_LOCDEFER.
#ifdef VIBLIVION_SDL

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include "Port/Platform.h"
#include "Port/PortLog.h"
#include "Port/SDL/PortSDL.h"
#include <AL/al.h>
#include <AL/alc.h>
#include <AL/alext.h>
#include <SDL.h>
#include <atomic>
#include <math.h>
#include <stdlib.h>
#include <string.h>
void ExitTrace(const char* apText);   // Main.cpp

namespace port
{
    static ALCdevice* s_pDevice;
    static ALCcontext* s_pContext;
    static LPALBUFFERCALLBACKSOFT s_pfnBufferCallback;
    static int s_iResampler = -1;
    static float s_fRolloff = 1.0f;
    static float s_afListener[3];        // DirectSound coordinates
    static SDL_SpinLock s_iListLock;     // the 3D buffer list
    static std::atomic<UInt32> s_uiErrors;
    void AudioCloseForExit();

    bool AudioCheck(const char* apWhere)
    {
        ALenum eError = alGetError();
        if (eError == AL_NO_ERROR)
            return true;
        if (++s_uiErrors <= 20)
            PortLog("OpenAL error 0x%X in %s\n", eError, apWhere);
        return false;
    }

    UInt32 AudioErrorCount()
    {
        return s_uiErrors;
    }

    int AudioResampler()
    {
        return s_iResampler;
    }

    static float Gain(LONG aiMillibels)
    {
        return aiMillibels <= DSBVOLUME_MIN ? 0.0f : powf(10.0f, aiMillibels / 2000.0f);
    }

    // The game parks the listener at FLT_MAX before the first frame; keep OpenAL's distance maths finite.
    static float Coord(float afValue)
    {
        if (!(afValue == afValue))
            return 0.0f;
        return afValue > 1e9f ? 1e9f : (afValue < -1e9f ? -1e9f : afValue);
    }

    // IDirectSoundBuffer8 with every method unsupported; the primary and secondary buffers override what they do.
    class BufferBase : public IDirectSoundBuffer8
    {
    public:
        STDMETHOD(GetCaps)(LPDSBCAPS) { return DSERR_UNSUPPORTED; }
        STDMETHOD(GetCurrentPosition)(LPDWORD, LPDWORD) { return DSERR_UNSUPPORTED; }
        STDMETHOD(GetFormat)(LPWAVEFORMATEX, DWORD, LPDWORD) { return DSERR_UNSUPPORTED; }
        STDMETHOD(GetVolume)(LPLONG) { return DSERR_UNSUPPORTED; }
        STDMETHOD(GetPan)(LPLONG apPan) { if (apPan) *apPan = 0; return DS_OK; }
        STDMETHOD(GetFrequency)(LPDWORD) { return DSERR_UNSUPPORTED; }
        STDMETHOD(GetStatus)(LPDWORD apStatus) { if (apStatus) *apStatus = 0; return DS_OK; }
        STDMETHOD(Initialize)(LPDIRECTSOUND, LPCDSBUFFERDESC) { return DSERR_ALREADYINITIALIZED; }
        STDMETHOD(Lock)(DWORD, DWORD, LPVOID*, LPDWORD, LPVOID*, LPDWORD, DWORD) { return DSERR_UNSUPPORTED; }
        STDMETHOD(Play)(DWORD, DWORD, DWORD) { return DS_OK; }
        STDMETHOD(SetCurrentPosition)(DWORD) { return DSERR_UNSUPPORTED; }
        STDMETHOD(SetFormat)(LPCWAVEFORMATEX) { return DS_OK; }
        STDMETHOD(SetVolume)(LONG) { return DSERR_UNSUPPORTED; }
        STDMETHOD(SetPan)(LONG) { return DS_OK; }
        STDMETHOD(SetFrequency)(DWORD) { return DSERR_UNSUPPORTED; }
        STDMETHOD(Stop)() { return DS_OK; }
        STDMETHOD(Unlock)(LPVOID, DWORD, LPVOID, DWORD) { return DS_OK; }
        STDMETHOD(Restore)() { return DS_OK; }
        STDMETHOD(SetFX)(DWORD, LPDSEFFECTDESC, LPDWORD) { return DSERR_UNSUPPORTED; }
        STDMETHOD(AcquireResources)(DWORD, DWORD, LPDWORD) { return DS_OK; }
        STDMETHOD(GetObjectInPath)(REFGUID, DWORD, REFGUID, LPVOID*) { return DSERR_UNSUPPORTED; }
    };

    class SoundBuffer;
    static SoundBuffer* s_pFirst3D;

    // Decrements a count that is above zero; returns the new count, or -1 if it was already zero.
    static LONG DecrementPositive(std::atomic<LONG>& arCount)
    {
        LONG i = arCount.load();
        while (i > 0 && !arCount.compare_exchange_weak(i, i - 1))
            ;
        return i - 1;
    }

    // A secondary buffer. The 3D interface is a separate object with its own count, as in DirectSound: the game
    // releases each interface until it reports zero, and the buffer goes when both are at zero (iTotal).
    class SoundBuffer : public BufferBase
    {
    public:
        class Buffer3D : public IDirectSound3DBuffer
        {
        public:
            SoundBuffer* pOwner;
            std::atomic<LONG> iRef;
            STDMETHOD(QueryInterface)(REFIID riid, LPVOID* ppv) { return pOwner->QueryInterface(riid, ppv); }
            STDMETHOD_(ULONG, AddRef)() { ++pOwner->iTotal; return (ULONG)++iRef; }
            STDMETHOD_(ULONG, Release)()
            {
                LONG i = DecrementPositive(iRef);
                if (i >= 0)
                    pOwner->ReleaseTotal();
                return i > 0 ? (ULONG)i : 0;
            }
            STDMETHOD(GetAllParameters)(LPDS3DBUFFER apOut)
            {
                if (!apOut)
                    return DSERR_INVALIDPARAM;
                memset(&apOut->vPosition, 0, sizeof(*apOut) - sizeof(DWORD));
                apOut->vPosition.x = pOwner->afPos[0];
                apOut->vPosition.y = pOwner->afPos[1];
                apOut->vPosition.z = pOwner->afPos[2];
                apOut->flMinDistance = pOwner->fMin;
                apOut->flMaxDistance = pOwner->fMax;
                apOut->dwMode = pOwner->uiMode;
                apOut->dwInsideConeAngle = apOut->dwOutsideConeAngle = DS3D_DEFAULTCONEANGLE;
                return DS_OK;
            }
            STDMETHOD(GetConeAngles)(LPDWORD apIn, LPDWORD apOut) { *apIn = *apOut = DS3D_DEFAULTCONEANGLE; return DS_OK; }
            STDMETHOD(GetConeOrientation)(D3DVECTOR* apOut) { apOut->x = apOut->y = 0.0f; apOut->z = 1.0f; return DS_OK; }
            STDMETHOD(GetConeOutsideVolume)(LPLONG apOut) { *apOut = 0; return DS_OK; }
            STDMETHOD(GetMaxDistance)(D3DVALUE* apOut) { *apOut = pOwner->fMax; return DS_OK; }
            STDMETHOD(GetMinDistance)(D3DVALUE* apOut) { *apOut = pOwner->fMin; return DS_OK; }
            STDMETHOD(GetMode)(LPDWORD apOut) { *apOut = pOwner->uiMode; return DS_OK; }
            STDMETHOD(GetPosition)(D3DVECTOR* apOut)
            {
                apOut->x = pOwner->afPos[0];
                apOut->y = pOwner->afPos[1];
                apOut->z = pOwner->afPos[2];
                return DS_OK;
            }
            STDMETHOD(GetVelocity)(D3DVECTOR* apOut) { apOut->x = apOut->y = apOut->z = 0.0f; return DS_OK; }
            STDMETHOD(SetAllParameters)(LPCDS3DBUFFER apIn, DWORD)
            {
                if (!apIn)
                    return DSERR_INVALIDPARAM;
                pOwner->SetMode(apIn->dwMode);
                pOwner->SetMinDistance(apIn->flMinDistance);
                pOwner->SetMaxDistance(apIn->flMaxDistance);
                pOwner->SetPosition(apIn->vPosition.x, apIn->vPosition.y, apIn->vPosition.z);
                return DS_OK;
            }
            STDMETHOD(SetConeAngles)(DWORD, DWORD, DWORD) { return DS_OK; }
            STDMETHOD(SetConeOrientation)(D3DVALUE, D3DVALUE, D3DVALUE, DWORD) { return DS_OK; }
            STDMETHOD(SetConeOutsideVolume)(LONG, DWORD) { return DS_OK; }
            STDMETHOD(SetMaxDistance)(D3DVALUE afValue, DWORD) { pOwner->SetMaxDistance(afValue); return DS_OK; }
            STDMETHOD(SetMinDistance)(D3DVALUE afValue, DWORD) { pOwner->SetMinDistance(afValue); return DS_OK; }
            STDMETHOD(SetMode)(DWORD auiMode, DWORD) { pOwner->SetMode(auiMode); return DS_OK; }
            STDMETHOD(SetPosition)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD) { pOwner->SetPosition(x, y, z); return DS_OK; }
            STDMETHOD(SetVelocity)(D3DVALUE, D3DVALUE, D3DVALUE, DWORD) { return DS_OK; }
        };

        std::atomic<LONG> iRef;
        Buffer3D k3D;
        ALuint uiSource, uiBuffer;
        UInt8* pData;
        UInt32 uiBytes, uiBlock;
        WAVEFORMATEX kFormat;
        DWORD uiFlags;
        std::atomic<UInt32> uiCursor;   // next byte handed to the mixer
        std::atomic<bool> bLoop;
        LONG iVolume;
        DWORD uiFrequency;
        bool b3D, bMuteAtMax, bMuted;
        float afPos[3], fMin, fMax;
        DWORD uiMode;
        SoundBuffer* pPrev3D;
        SoundBuffer* pNext3D;
        std::atomic<LONG> iTotal;   // both interfaces' counts

        SoundBuffer() : iRef(1), uiSource(0), uiBuffer(0), pData(0), uiBytes(0), uiBlock(1), uiFlags(0), uiCursor(0),
            bLoop(false), iVolume(0), uiFrequency(0), b3D(false), bMuteAtMax(false), bMuted(false), fMin(DS3D_DEFAULTMINDISTANCE),
            fMax(DS3D_DEFAULTMAXDISTANCE), uiMode(DS3DMODE_NORMAL), pPrev3D(0), pNext3D(0), iTotal(1)
        {
            k3D.pOwner = this;
            k3D.iRef = 0;
            afPos[0] = afPos[1] = afPos[2] = 0.0f;
            memset(&kFormat, 0, sizeof(kFormat));
        }

        virtual ~SoundBuffer()
        {
            ReleaseAL();
            free(pData);
        }

        void ReleaseAL()
        {
            if (b3D)
            {
                SDL_AtomicLock(&s_iListLock);
                if (pPrev3D)
                    pPrev3D->pNext3D = pNext3D;
                else
                    s_pFirst3D = pNext3D;
                if (pNext3D)
                    pNext3D->pPrev3D = pPrev3D;
                SDL_AtomicUnlock(&s_iListLock);
            }
            if (s_pContext)
            {
                // Stopping waits out the mixer, so the callback no longer reads pData.
                if (uiSource)
                {
                    alSourceStop(uiSource);
                    alSourcei(uiSource, AL_BUFFER, 0);
                    alDeleteSources(1, &uiSource);
                }
                if (uiBuffer)
                    alDeleteBuffers(1, &uiBuffer);
                AudioCheck("buffer release");
            }
            b3D = false;
            uiSource = uiBuffer = 0;
        }

        // VoiceDecoder::Cancel runs before the game drops the last reference, so no worker writes after this.
        void ReleaseTotal()
        {
            if (--iTotal == 0)
                delete this;
        }

        // Mixer thread: copies from the cursor, wrapping when looping. A short return ends the source; DirectSound
        // rewinds a finished one-shot buffer, so the cursor goes back to 0.
        static ALsizei AL_APIENTRY Callback(ALvoid* apUser, ALvoid* apOut, ALsizei aiBytes) noexcept
        {
            SoundBuffer* p = (SoundBuffer*)apUser;
            UInt32 uiPos = p->uiCursor.load(std::memory_order_relaxed);
            const bool bLooping = p->bLoop.load(std::memory_order_relaxed);
            UInt8* pOut = (UInt8*)apOut;
            UInt32 uiDone = 0;
            while (uiDone < (UInt32)aiBytes)
            {
                if (uiPos >= p->uiBytes)
                {
                    if (!bLooping)
                        break;
                    uiPos = 0;
                }
                UInt32 n = p->uiBytes - uiPos;
                if (n > (UInt32)aiBytes - uiDone)
                    n = (UInt32)aiBytes - uiDone;
                memcpy(pOut + uiDone, p->pData + uiPos, n);
                uiPos += n;
                uiDone += n;
            }
            if (uiDone < (UInt32)aiBytes)
                uiPos = 0;
            p->uiCursor.store(uiPos, std::memory_order_relaxed);
            return (ALsizei)uiDone;
        }

        static HRESULT Create(LPCDSBUFFERDESC apDesc, SoundBuffer** appOut)
        {
            *appOut = 0;
            const WAVEFORMATEX* pFormat = apDesc->lpwfxFormat;
            if (!pFormat || pFormat->wFormatTag != WAVE_FORMAT_PCM || (pFormat->nChannels != 1 && pFormat->nChannels != 2)
                || (pFormat->wBitsPerSample != 8 && pFormat->wBitsPerSample != 16) || !pFormat->nSamplesPerSec
                || apDesc->dwBufferBytes < DSBSIZE_MIN || apDesc->dwBufferBytes > DSBSIZE_MAX)
                return DSERR_INVALIDPARAM;
            if ((apDesc->dwFlags & DSBCAPS_CTRL3D) && pFormat->nChannels != 1)
                return DSERR_INVALIDPARAM;   // DirectSound 3D needs mono
            SoundBuffer* p = new SoundBuffer;
            memcpy(&p->kFormat, pFormat, sizeof(PCMWAVEFORMAT));
            p->uiFlags = apDesc->dwFlags;
            p->uiBlock = pFormat->nBlockAlign ? pFormat->nBlockAlign : 1;
            p->uiBytes = apDesc->dwBufferBytes - apDesc->dwBufferBytes % p->uiBlock;
            p->uiFrequency = pFormat->nSamplesPerSec;
            p->pData = (UInt8*)malloc(apDesc->dwBufferBytes);
            if (!p->pData)
            {
                delete p;
                return DSERR_OUTOFMEMORY;
            }
            memset(p->pData, pFormat->wBitsPerSample == 8 ? 0x80 : 0, apDesc->dwBufferBytes);
            p->b3D = (apDesc->dwFlags & DSBCAPS_CTRL3D) != 0;
            p->bMuteAtMax = p->b3D && (apDesc->dwFlags & DSBCAPS_MUTE3DATMAXDISTANCE);
            ALenum eFormat = pFormat->nChannels == 1 ? (pFormat->wBitsPerSample == 8 ? AL_FORMAT_MONO8 : AL_FORMAT_MONO16)
                : (pFormat->wBitsPerSample == 8 ? AL_FORMAT_STEREO8 : AL_FORMAT_STEREO16);
            alGenSources(1, &p->uiSource);
            if (!AudioCheck("alGenSources"))
            {
                p->uiSource = 0;
                delete p;
                return DSERR_OUTOFMEMORY;
            }
            alGenBuffers(1, &p->uiBuffer);
            s_pfnBufferCallback(p->uiBuffer, eFormat, (ALsizei)pFormat->nSamplesPerSec, Callback, p);
            alSourcei(p->uiSource, AL_BUFFER, (ALint)p->uiBuffer);
            if (s_iResampler >= 0)
                alSourcei(p->uiSource, AL_SOURCE_RESAMPLER_SOFT, s_iResampler);
            if (p->b3D)
            {
                alSourcef(p->uiSource, AL_ROLLOFF_FACTOR, s_fRolloff);
                alSourcef(p->uiSource, AL_REFERENCE_DISTANCE, p->fMin);
                alSourcef(p->uiSource, AL_MAX_DISTANCE, p->fMax);
                SDL_AtomicLock(&s_iListLock);
                p->pNext3D = s_pFirst3D;
                if (s_pFirst3D)
                    s_pFirst3D->pPrev3D = p;
                s_pFirst3D = p;
                SDL_AtomicUnlock(&s_iListLock);
            }
            else
            {
                alSourcei(p->uiSource, AL_SOURCE_RELATIVE, AL_TRUE);
                alSourcef(p->uiSource, AL_ROLLOFF_FACTOR, 0.0f);
            }
            if (!AudioCheck("CreateSoundBuffer"))
            {
                delete p;
                return DSERR_OUTOFMEMORY;
            }
            *appOut = p;
            return DS_OK;
        }

        ALint State()
        {
            ALint iState = AL_INITIAL;
            alGetSourcei(uiSource, AL_SOURCE_STATE, &iState);
            return iState;
        }

        void ApplyGain()
        {
            alSourcef(uiSource, AL_GAIN, bMuted ? 0.0f : Gain(iVolume));
        }

        // DSBCAPS_MUTE3DATMAXDISTANCE: silent beyond the max distance (OpenAL would hold the max-distance level).
        void UpdateMute()
        {
            if (!bMuteAtMax)
                return;
            float dx = afPos[0] - s_afListener[0], dy = afPos[1] - s_afListener[1], dz = afPos[2] - s_afListener[2];
            bool bMute = uiMode == DS3DMODE_NORMAL && dx * dx + dy * dy + dz * dz > fMax * fMax;
            if (bMute != bMuted)
            {
                bMuted = bMute;
                ApplyGain();
            }
        }

        void SetPosition(float x, float y, float z)
        {
            afPos[0] = x;
            afPos[1] = y;
            afPos[2] = z;
            if (uiMode != DS3DMODE_DISABLE)
                alSource3f(uiSource, AL_POSITION, Coord(x), Coord(y), -Coord(z));
            UpdateMute();
        }

        void SetMinDistance(float afValue)
        {
            fMin = afValue;
            alSourcef(uiSource, AL_REFERENCE_DISTANCE, afValue);
        }

        void SetMaxDistance(float afValue)
        {
            fMax = afValue;
            alSourcef(uiSource, AL_MAX_DISTANCE, afValue);
            UpdateMute();
        }

        void SetMode(DWORD auiMode)
        {
            uiMode = auiMode;
            alSourcei(uiSource, AL_SOURCE_RELATIVE, auiMode != DS3DMODE_NORMAL ? AL_TRUE : AL_FALSE);
            if (auiMode == DS3DMODE_DISABLE)
                alSource3f(uiSource, AL_POSITION, 0.0f, 0.0f, 0.0f);
            else
                alSource3f(uiSource, AL_POSITION, Coord(afPos[0]), Coord(afPos[1]), -Coord(afPos[2]));
            UpdateMute();
        }

        STDMETHOD(QueryInterface)(REFIID riid, LPVOID* ppv)
        {
            if (!ppv)
                return E_POINTER;
            *ppv = 0;
            if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDirectSoundBuffer) || IsEqualIID(riid, IID_IDirectSoundBuffer8))
            {
                ++iRef;
                ++iTotal;
                *ppv = static_cast<IDirectSoundBuffer8*>(this);
                return S_OK;
            }
            if (b3D && IsEqualIID(riid, IID_IDirectSound3DBuffer))
            {
                ++k3D.iRef;
                ++iTotal;
                *ppv = static_cast<IDirectSound3DBuffer*>(&k3D);
                return S_OK;
            }
            return E_NOINTERFACE;
        }
        STDMETHOD_(ULONG, AddRef)() { ++iTotal; return (ULONG)++iRef; }
        STDMETHOD_(ULONG, Release)()
        {
            LONG i = DecrementPositive(iRef);
            if (i >= 0)
                ReleaseTotal();
            return i > 0 ? (ULONG)i : 0;
        }
        STDMETHOD(GetCaps)(LPDSBCAPS apCaps)
        {
            if (!apCaps || apCaps->dwSize < sizeof(DSBCAPS))
                return DSERR_INVALIDPARAM;
            memset(&apCaps->dwFlags, 0, sizeof(DSBCAPS) - sizeof(DWORD));
            apCaps->dwFlags = uiFlags | DSBCAPS_LOCSOFTWARE;
            apCaps->dwBufferBytes = uiBytes;
            return DS_OK;
        }
        STDMETHOD(GetCurrentPosition)(LPDWORD apPlay, LPDWORD apWrite)
        {
            UInt32 uiPos = uiCursor;
            if (apPlay)
                *apPlay = uiPos;
            if (apWrite)
                *apWrite = uiPos;
            return DS_OK;
        }
        STDMETHOD(GetFormat)(LPWAVEFORMATEX apOut, DWORD auiSize, LPDWORD apWritten)
        {
            DWORD n = auiSize < sizeof(WAVEFORMATEX) ? auiSize : sizeof(WAVEFORMATEX);
            if (apOut)
                memcpy(apOut, &kFormat, n);
            if (apWritten)
                *apWritten = apOut ? n : sizeof(WAVEFORMATEX);
            return DS_OK;
        }
        STDMETHOD(GetVolume)(LPLONG apOut) { *apOut = iVolume; return DS_OK; }
        STDMETHOD(GetFrequency)(LPDWORD apOut) { *apOut = uiFrequency; return DS_OK; }
        STDMETHOD(GetStatus)(LPDWORD apOut)
        {
            *apOut = State() == AL_PLAYING ? (DSBSTATUS_PLAYING | (bLoop ? DSBSTATUS_LOOPING : 0)) : 0;
            return DS_OK;
        }
        STDMETHOD(Lock)(DWORD auiOffset, DWORD auiBytes, LPVOID* app1, LPDWORD ap1, LPVOID* app2, LPDWORD ap2, DWORD auiFlags)
        {
            if (auiFlags & DSBLOCK_ENTIREBUFFER)
            {
                auiOffset = 0;
                auiBytes = uiBytes;
            }
            else if (auiFlags & DSBLOCK_FROMWRITECURSOR)
                auiOffset = uiCursor;
            if (!app1 || !ap1 || auiOffset >= uiBytes || auiBytes > uiBytes)
                return DSERR_INVALIDPARAM;
            DWORD n = uiBytes - auiOffset < auiBytes ? uiBytes - auiOffset : auiBytes;
            *app1 = pData + auiOffset;
            *ap1 = n;
            if (app2 && ap2)
            {
                *app2 = n < auiBytes ? pData : 0;
                *ap2 = auiBytes - n;
            }
            return DS_OK;
        }
        STDMETHOD(Play)(DWORD, DWORD, DWORD auiFlags)
        {
            // Software DirectSound accepts the location flags on any buffer; rejecting them silenced most sounds.
            bLoop = (auiFlags & DSBPLAY_LOOPING) != 0;
            if (State() == AL_PLAYING)
                return DS_OK;
            alSourcePlay(uiSource);
            return AudioCheck("Play") ? DS_OK : DSERR_GENERIC;
        }
        STDMETHOD(SetCurrentPosition)(DWORD auiPos)
        {
            if (auiPos >= uiBytes)
                auiPos = uiBytes - uiBlock;
            auiPos -= auiPos % uiBlock;
            ALint iState = State();
            if (iState == AL_PLAYING || iState == AL_PAUSED)
                alSourceStop(uiSource);   // drops what the mixer already took from the old cursor
            uiCursor = auiPos;
            if (iState == AL_PLAYING)
                alSourcePlay(uiSource);
            return DS_OK;
        }
        STDMETHOD(SetVolume)(LONG aiVolume)
        {
            if (aiVolume < DSBVOLUME_MIN || aiVolume > DSBVOLUME_MAX)
                return DSERR_INVALIDPARAM;
            iVolume = aiVolume;
            ApplyGain();
            return DS_OK;
        }
        STDMETHOD(SetFrequency)(DWORD auiFrequency)
        {
            if (auiFrequency == DSBFREQUENCY_ORIGINAL)
                auiFrequency = kFormat.nSamplesPerSec;
            if (auiFrequency < DSBFREQUENCY_MIN || auiFrequency > DSBFREQUENCY_MAX)
                return DSERR_INVALIDPARAM;
            uiFrequency = auiFrequency;
            alSourcef(uiSource, AL_PITCH, (float)auiFrequency / (float)kFormat.nSamplesPerSec);
            return DS_OK;
        }
        STDMETHOD(Stop)()
        {
            if (State() == AL_PLAYING)
                alSourcePause(uiSource);   // DirectSound keeps the position
            return DS_OK;
        }
        STDMETHOD(SetFormat)(LPCWAVEFORMATEX) { return DSERR_INVALIDCALL; }
    };

    // The listener; its settings reach every 3D buffer.
    class Listener : public IDirectSound3DListener
    {
    public:
        float afFront[3], afTop[3];
        STDMETHOD(QueryInterface)(REFIID riid, LPVOID* ppv)
        {
            if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDirectSound3DListener))
            {
                *ppv = this;
                return S_OK;
            }
            *ppv = 0;
            return E_NOINTERFACE;
        }
        STDMETHOD_(ULONG, AddRef)() { return 1; }
        STDMETHOD_(ULONG, Release)() { return 1; }
        STDMETHOD(GetAllParameters)(LPDS3DLISTENER) { return DSERR_UNSUPPORTED; }
        STDMETHOD(GetDistanceFactor)(D3DVALUE* apOut) { *apOut = 1.0f; return DS_OK; }
        STDMETHOD(GetDopplerFactor)(D3DVALUE* apOut) { *apOut = 0.0f; return DS_OK; }
        STDMETHOD(GetOrientation)(D3DVECTOR* apFront, D3DVECTOR* apTop)
        {
            apFront->x = afFront[0]; apFront->y = afFront[1]; apFront->z = afFront[2];
            apTop->x = afTop[0]; apTop->y = afTop[1]; apTop->z = afTop[2];
            return DS_OK;
        }
        STDMETHOD(GetPosition)(D3DVECTOR* apOut)
        {
            apOut->x = s_afListener[0]; apOut->y = s_afListener[1]; apOut->z = s_afListener[2];
            return DS_OK;
        }
        STDMETHOD(GetRolloffFactor)(D3DVALUE* apOut) { *apOut = s_fRolloff; return DS_OK; }
        STDMETHOD(GetVelocity)(D3DVECTOR* apOut) { apOut->x = apOut->y = apOut->z = 0.0f; return DS_OK; }
        STDMETHOD(SetAllParameters)(LPCDS3DLISTENER apIn, DWORD auiApply)
        {
            SetPosition(apIn->vPosition.x, apIn->vPosition.y, apIn->vPosition.z, auiApply);
            SetOrientation(apIn->vOrientFront.x, apIn->vOrientFront.y, apIn->vOrientFront.z, apIn->vOrientTop.x,
                apIn->vOrientTop.y, apIn->vOrientTop.z, auiApply);
            return SetRolloffFactor(apIn->flRolloffFactor, auiApply);
        }
        STDMETHOD(SetDistanceFactor)(D3DVALUE, DWORD) { return DS_OK; }
        STDMETHOD(SetDopplerFactor)(D3DVALUE, DWORD) { return DS_OK; }
        STDMETHOD(SetOrientation)(D3DVALUE xf, D3DVALUE yf, D3DVALUE zf, D3DVALUE xt, D3DVALUE yt, D3DVALUE zt, DWORD)
        {
            afFront[0] = xf; afFront[1] = yf; afFront[2] = zf;
            afTop[0] = xt; afTop[1] = yt; afTop[2] = zt;
            ALfloat afOrient[6] = { xf, yf, -zf, xt, yt, -zt };
            alListenerfv(AL_ORIENTATION, afOrient);
            return DS_OK;
        }
        STDMETHOD(SetPosition)(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD)
        {
            s_afListener[0] = x;
            s_afListener[1] = y;
            s_afListener[2] = z;
            alListener3f(AL_POSITION, Coord(x), Coord(y), -Coord(z));
            SDL_AtomicLock(&s_iListLock);
            for (SoundBuffer* p = s_pFirst3D; p; p = p->pNext3D)
                p->UpdateMute();
            SDL_AtomicUnlock(&s_iListLock);
            return DS_OK;
        }
        STDMETHOD(SetRolloffFactor)(D3DVALUE afRolloff, DWORD)
        {
            if (afRolloff < DS3D_MINROLLOFFFACTOR || afRolloff > DS3D_MAXROLLOFFFACTOR)
                return DSERR_INVALIDPARAM;
            s_fRolloff = afRolloff;
            SDL_AtomicLock(&s_iListLock);
            for (SoundBuffer* p = s_pFirst3D; p; p = p->pNext3D)
                alSourcef(p->uiSource, AL_ROLLOFF_FACTOR, afRolloff);
            SDL_AtomicUnlock(&s_iListLock);
            return DS_OK;
        }
        STDMETHOD(SetVelocity)(D3DVALUE, D3DVALUE, D3DVALUE, DWORD) { return DS_OK; }
        STDMETHOD(CommitDeferredSettings)() { return DS_OK; }
    };
    static Listener s_kListener;

    // The primary buffer only hands out the listener.
    class PrimaryBuffer : public BufferBase
    {
    public:
        STDMETHOD(QueryInterface)(REFIID riid, LPVOID* ppv)
        {
            if (IsEqualIID(riid, IID_IDirectSound3DListener))
            {
                *ppv = static_cast<IDirectSound3DListener*>(&s_kListener);
                return S_OK;
            }
            if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDirectSoundBuffer))
            {
                *ppv = static_cast<IDirectSoundBuffer*>(this);
                return S_OK;
            }
            *ppv = 0;
            return E_NOINTERFACE;
        }
        STDMETHOD_(ULONG, AddRef)() { return 1; }
        STDMETHOD_(ULONG, Release)() { return 1; }
    };
    static PrimaryBuffer s_kPrimary;

    class Device : public IDirectSound8
    {
    public:
        std::atomic<LONG> iRef;
        STDMETHOD(QueryInterface)(REFIID riid, LPVOID* ppv)
        {
            if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDirectSound) || IsEqualIID(riid, IID_IDirectSound8))
            {
                ++iRef;
                *ppv = this;
                return S_OK;
            }
            *ppv = 0;
            return E_NOINTERFACE;
        }
        STDMETHOD_(ULONG, AddRef)() { return (ULONG)++iRef; }
        STDMETHOD_(ULONG, Release)()
        {
            LONG i = --iRef;
            if (i == 0 && s_pContext)
            {
                MusicShutdown();
                alcMakeContextCurrent(0);
                alcDestroyContext(s_pContext);
                alcCloseDevice(s_pDevice);
                s_pContext = 0;
                s_pDevice = 0;
            }
            return i > 0 ? (ULONG)i : 0;
        }
        STDMETHOD(CreateSoundBuffer)(LPCDSBUFFERDESC apDesc, LPDIRECTSOUNDBUFFER* appBuffer, LPUNKNOWN)
        {
            if (!apDesc || !appBuffer)
                return DSERR_INVALIDPARAM;
            *appBuffer = 0;
            if (apDesc->dwFlags & DSBCAPS_PRIMARYBUFFER)
            {
                *appBuffer = &s_kPrimary;
                return DS_OK;
            }
            SoundBuffer* p;
            HRESULT hr = SoundBuffer::Create(apDesc, &p);
            if (hr == DS_OK)
                *appBuffer = static_cast<IDirectSoundBuffer8*>(p);
            return hr;
        }
        STDMETHOD(GetCaps)(LPDSCAPS apCaps)
        {
            if (!apCaps)
                return DSERR_INVALIDPARAM;
            DWORD uiSize = apCaps->dwSize;
            memset(apCaps, 0, sizeof(DSCAPS));
            apCaps->dwSize = uiSize;
            return uiSize == sizeof(DSCAPS) ? DS_OK : DSERR_INVALIDPARAM;
        }
        STDMETHOD(DuplicateSoundBuffer)(LPDIRECTSOUNDBUFFER, LPDIRECTSOUNDBUFFER*) { return DSERR_UNSUPPORTED; }
        STDMETHOD(SetCooperativeLevel)(HWND, DWORD) { return DS_OK; }
        STDMETHOD(Compact)() { return DS_OK; }
        STDMETHOD(GetSpeakerConfig)(LPDWORD apOut) { *apOut = DSSPEAKER_STEREO; return DS_OK; }
        STDMETHOD(SetSpeakerConfig)(DWORD) { return DS_OK; }
        STDMETHOD(Initialize)(LPCGUID) { return DSERR_ALREADYINITIALIZED; }
        STDMETHOD(VerifyCertification)(LPDWORD apOut) { *apOut = DS_UNCERTIFIED; return DS_OK; }
    };
    static Device s_kDevice;

    long AudioCreateDevice(IDirectSound8** appDevice)
    {
        *appDevice = 0;
        if (!s_pContext)
        {
            s_pDevice = alcOpenDevice(0);
            if (!s_pDevice)
            {
                PortLog("OpenAL: no output device\n");
                return DSERR_NODRIVER;
            }
            // No HRTF (CPU, and DirectSound had none); room for every sound object the game keeps.
            const ALCint aiAttrs[] = { ALC_HRTF_SOFT, ALC_FALSE, ALC_MONO_SOURCES, 1024, ALC_STEREO_SOURCES, 256, 0 };
            s_pContext = alcCreateContext(s_pDevice, aiAttrs);
            if (!s_pContext || !alcMakeContextCurrent(s_pContext)
                || !alIsExtensionPresent("AL_SOFT_callback_buffer")
                || !(s_pfnBufferCallback = (LPALBUFFERCALLBACKSOFT)alGetProcAddress("alBufferCallbackSOFT")))
            {
                PortLog("OpenAL: context or AL_SOFT_callback_buffer unavailable\n");
                if (s_pContext)
                {
                    alcMakeContextCurrent(0);
                    alcDestroyContext(s_pContext);
                }
                alcCloseDevice(s_pDevice);
                s_pContext = 0;
                s_pDevice = 0;
                return DSERR_NODRIVER;
            }
            alDistanceModel(AL_INVERSE_DISTANCE_CLAMPED);
            alDopplerFactor(0.0f);
            if (alIsExtensionPresent("AL_SOFT_source_resampler"))
            {
                LPALGETSTRINGISOFT pfnName = (LPALGETSTRINGISOFT)alGetProcAddress("alGetStringiSOFT");
                ALint iCount = alGetInteger(AL_NUM_RESAMPLERS_SOFT);
                for (ALint i = 0; pfnName && i < iCount; ++i)
                {
                    const char* pName = pfnName(AL_RESAMPLER_NAME_SOFT, i);
                    if (pName && !SDL_strcasecmp(pName, "Linear"))
                        s_iResampler = i;
                }
            }
            ALCint iRate = 0;
            alcGetIntegerv(s_pDevice, ALC_FREQUENCY, 1, &iRate);
            PortLog("OpenAL: %s, %d Hz, linear resampler %d\n", alcGetString(s_pDevice, ALC_ALL_DEVICES_SPECIFIER), iRate,
                s_iResampler);
            AudioCheck("device setup");
            MusicInit();
            static bool s_bAtExit;
            if (!s_bAtExit)  // exit() paths skip ShutdownPlatform
            {
                s_bAtExit = true;
                atexit([] { AudioCloseForExit(); });
            }
        }
        ++s_kDevice.iRef;
        *appDevice = &s_kDevice;
        return DS_OK;
    }
    // At exit, whether or not the game let go of its DirectSound device: an open device keeps SDL's audio thread
    // running, and on the Switch that thread then runs in memory the next program owns (Atmosphere fatal).
    void AudioCloseForExit()
    {
        ExitTrace(s_pContext ? "audio close (open)" : "audio close (already closed)");
        if (!s_pContext)
            return;
        MusicShutdown();
        alcMakeContextCurrent(0);
        alcDestroyContext(s_pContext);
        alcCloseDevice(s_pDevice);
        s_pContext = 0;
        s_pDevice = 0;
    }
}

#endif
