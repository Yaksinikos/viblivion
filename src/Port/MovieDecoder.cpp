// Movie playback on FFmpeg (see MovieDecoder.h).
#include "Port/MovieDecoder.h"
#ifdef VIBLIVION
#include "Port/Platform.h"
#endif
extern "C"
{
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/mem.h>
#include <libswscale/swscale.h>
}

// FFmpeg 5.1 moved the channel count from the old channels field to AVChannelLayout.
#if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100)
#define VIBLIVION_AV_FRAME_CHANNELS(frame) ((frame)->ch_layout.nb_channels)
#else
#define VIBLIVION_AV_FRAME_CHANNELS(frame) ((frame)->channels)
#endif

#if LIBAVCODEC_VERSION_INT >= AV_VERSION_INT(59, 37, 100)
#define VIBLIVION_AV_CODEC_CHANNELS(par) ((par)->ch_layout.nb_channels)
#else
#define VIBLIVION_AV_CODEC_CHANNELS(par) ((par)->channels)
#endif

#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <string>
#include <string.h>
#include <thread>
#include <vector>

namespace
{
    const int kSlots = 4;               // the current frame and up to three queued
    const size_t kMaxPackets = 64;      // video packets read ahead while the frame queue is full
    const double kAudioAhead = 0.3;     // seconds of sound decoded ahead of playback

    double Now()
    {
        return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    inline int16_t FloatToS16(float f)
    {
        int i = (int)(f * 32768.0f);
        return (int16_t)(i < -32768 ? -32768 : i > 32767 ? 32767 : i);
    }
}

struct MovieDecoder::Impl
{
    AVFormatContext* pFormat = nullptr;
    AVCodecContext* pVideo = nullptr;
    AVCodecContext* pAudio = nullptr;
    SwsContext* pSws = nullptr;
    AVPacket* pPacket = nullptr;
    AVFrame* pFrame = nullptr;
    AVFrame* pAudioFrame = nullptr;
    int iVideo = -1;
    int iAudio = -1;
    uint32_t uiWidth = 0, uiHeight = 0, uiFrames = 0, uiRateNum = 0, uiRateDen = 1;
    double fFrameTime = 0.0;
    MovieAudioSink* pSink = nullptr;
    uint32_t uiAudioRate = 0, uiAudioChannels = 0;

    // decoder thread only
    std::deque<AVPacket*> kVideoPackets;
    std::vector<int16_t> kPcm;
    size_t uiPcmRead = 0;
    bool bFrameHeld = false;        // pFrame waits for a free slot
    bool bDemuxEnd = false;         // this pass has been read to the end
    bool bFlushSent = false;
    uint32_t uiPassFrames = 0;
    int64_t iNextIndex = 0;
    uint64_t uiAudioDecoded = 0;
    uint64_t uiPlayed = 0;
    bool bSinkPlaying = false;

    // shared, under kLock
    std::mutex kLock;
    std::condition_variable kWake;
    std::thread kThread;
    bool bQuit = false;
    bool bStarted = false;
    bool bPaused = false;
    bool bVideoEnd = false;         // decoding stopped for good
    double fClockBase = 0.0;
    double fWallBase = 0.0;
    uint8_t* apPixels[kSlots] = {};
    int64_t aiIndex[kSlots] = {};
    bool abConverted[kSlots] = {};
    int aiQueue[kSlots] = {};
    int iQueueHead = 0, iQueueCount = 0;
    int aiFree[kSlots] = {};
    int iFreeCount = 0;
    int iCurrent = -1;
    bool bCurrentShown = false;
    uint32_t uiPitch = 0;
    MovieStats kStats = {};

    ~Impl()
    {
        for (size_t i = 0; i < kVideoPackets.size(); i++)
            av_packet_free(&kVideoPackets[i]);
        delete pSink;
        for (int i = 0; i < kSlots; i++)
            av_free(apPixels[i]);
        sws_freeContext(pSws);
        av_frame_free(&pFrame);
        av_frame_free(&pAudioFrame);
        av_packet_free(&pPacket);
        avcodec_free_context(&pVideo);
        avcodec_free_context(&pAudio);
        avformat_close_input(&pFormat);
    }

    double ClockLocked(double afNow) const
    {
        if (!bStarted)
            return 0.0;
        return bPaused ? fClockBase : fClockBase + (afNow - fWallBase);
    }

    static AVCodecContext* OpenCodec(AVStream* apStream)
    {
        const AVCodec* pCodec = avcodec_find_decoder(apStream->codecpar->codec_id);
        if (!pCodec)
            return nullptr;
        AVCodecContext* pCtx = avcodec_alloc_context3(pCodec);
        if (!pCtx)
            return nullptr;
        pCtx->thread_count = 1;
        if (avcodec_parameters_to_context(pCtx, apStream->codecpar) < 0 || avcodec_open2(pCtx, pCodec, nullptr) < 0)
            avcodec_free_context(&pCtx);
        return pCtx;
    }

    void Run();
    void ServiceAudio();
    bool StepVideo();
    bool StepDemux();
    void DecodeAudio(AVPacket* apPacket);
    void AppendPcm(const AVFrame* apFrame);
    bool Rewind();
};

void MovieDecoder::Impl::Run()
{
    for (;;)
    {
        {
            std::lock_guard<std::mutex> kGuard(kLock);
            if (bQuit)
                return;
        }
        ServiceAudio();
        if (StepVideo() || StepDemux())
            continue;
        std::unique_lock<std::mutex> kGuard(kLock);
        if (bQuit)
            return;
        kWake.wait_for(kGuard, std::chrono::milliseconds(pSink ? 5 : 20));
    }
}

// Feeds sound to the sink and syncs the clock to it; otherwise the clock runs on the wall timer.
void MovieDecoder::Impl::ServiceAudio()
{
    if (!pSink)
        return;
    bool bWant;
    {
        std::lock_guard<std::mutex> kGuard(kLock);
        bWant = bStarted && !bPaused;
    }
    if (bWant != bSinkPlaying)
    {
        pSink->Play(bWant);
        bSinkPlaying = bWant;
    }
    uint64_t uiWritten = 0;
    while (uiPcmRead < kPcm.size())
    {
        uint32_t uiAvail = (uint32_t)((kPcm.size() - uiPcmRead) / uiAudioChannels);
        uint32_t uiTook = pSink->Write(&kPcm[uiPcmRead], uiAvail);
        uiPcmRead += (size_t)uiTook * uiAudioChannels;
        uiWritten += uiTook;
        if (uiTook < uiAvail)
            break;
    }
    if (uiPcmRead == kPcm.size())
    {
        kPcm.clear();
        uiPcmRead = 0;
    }
    else if (uiPcmRead > 65536)
    {
        kPcm.erase(kPcm.begin(), kPcm.begin() + uiPcmRead);
        uiPcmRead = 0;
    }
    uint64_t uiPlayed = pSink->Played();
    bool bMoved = uiPlayed != this->uiPlayed;
    this->uiPlayed = uiPlayed;
    if (bMoved || uiWritten)
    {
        std::lock_guard<std::mutex> kGuard(kLock);
        kStats.uiAudioFrames += uiWritten;
        kStats.uiAudioPlayed = uiPlayed;
        if (bMoved && bStarted && !bPaused)
        {
            fClockBase = (double)uiPlayed / (double)uiAudioRate;
            fWallBase = Now();
        }
    }
}

bool MovieDecoder::Impl::StepVideo()
{
    if (bFrameHeld)
    {
        int iSlot;
        bool bLate;
        {
            std::lock_guard<std::mutex> kGuard(kLock);
            if (!iFreeCount)
                return false;
            iSlot = aiFree[--iFreeCount];
            bLate = bStarted && !bPaused && ClockLocked(Now()) >= (double)(iNextIndex + 1) * fFrameTime;
        }
        if (!bLate)
        {
            int iW = pFrame->width < (int)uiWidth ? pFrame->width : (int)uiWidth;
            int iH = pFrame->height < (int)uiHeight ? pFrame->height : (int)uiHeight;
            pSws = sws_getCachedContext(pSws, iW, iH, (AVPixelFormat)pFrame->format, iW, iH, AV_PIX_FMT_BGRA,
                SWS_BILINEAR, nullptr, nullptr, nullptr);
            if (pSws)
            {
                uint8_t* apDst[4] = {apPixels[iSlot], nullptr, nullptr, nullptr};
                int aiDstPitch[4] = {(int)uiPitch, 0, 0, 0};
                sws_scale(pSws, pFrame->data, pFrame->linesize, 0, iH, apDst, aiDstPitch);
            }
            else
                bLate = true;
        }
        av_frame_unref(pFrame);
        bFrameHeld = false;
        {
            std::lock_guard<std::mutex> kGuard(kLock);
            aiIndex[iSlot] = iNextIndex++;
            abConverted[iSlot] = !bLate;
            aiQueue[(iQueueHead + iQueueCount++) % kSlots] = iSlot;
            kStats.uiDecoded++;
            if (bLate)
                kStats.uiDropped++;
            uiPassFrames++;
        }
        kWake.notify_all();
        return true;
    }
    int iResult = avcodec_receive_frame(pVideo, pFrame);
    if (iResult == 0)
    {
        bFrameHeld = true;
        return true;
    }
    if (iResult == AVERROR(EAGAIN))
    {
        if (!kVideoPackets.empty())
        {
            AVPacket* pPacket = kVideoPackets.front();
            kVideoPackets.pop_front();
            avcodec_send_packet(pVideo, pPacket);   // a bad packet is dropped
            av_packet_free(&pPacket);
            return true;
        }
        if (bDemuxEnd && !bFlushSent)
        {
            int iSend = avcodec_send_packet(pVideo, nullptr);
            bFlushSent = true;
            if (iSend >= 0 || iSend == AVERROR_EOF)
                return true;
            {
                std::lock_guard<std::mutex> kGuard(kLock);
                bVideoEnd = true;
            }
            kWake.notify_all();
            return false;
        }
        return false;
    }
    if (iResult == AVERROR_EOF && uiPassFrames && Rewind())
        return true;
    {
        std::lock_guard<std::mutex> kGuard(kLock);
        bVideoEnd = true;
    }
    kWake.notify_all();
    return false;
}

// Back to the first frame: Bink loops a movie that is played past its end.
bool MovieDecoder::Impl::Rewind()
{
    if (av_seek_frame(pFormat, iVideo, 0, AVSEEK_FLAG_BACKWARD) < 0)
        return false;
    avcodec_flush_buffers(pVideo);
    if (pAudio)
        avcodec_flush_buffers(pAudio);
    bDemuxEnd = false;
    bFlushSent = false;
    uiPassFrames = 0;
    return true;
}

bool MovieDecoder::Impl::StepDemux()
{
    if (bDemuxEnd || kVideoPackets.size() >= kMaxPackets)
        return false;
    bool bNeedVideo = kVideoPackets.empty() && !bFrameHeld;
    if (bNeedVideo)
    {
        std::lock_guard<std::mutex> kGuard(kLock);
        bNeedVideo = iFreeCount > 0;
    }
    bool bNeedAudio = pSink && uiAudioDecoded - uiPlayed < (uint64_t)(kAudioAhead * uiAudioRate);
    if (!bNeedVideo && !bNeedAudio)
        return false;
    if (av_read_frame(pFormat, pPacket) < 0)
    {
        bDemuxEnd = true;
        return true;
    }
    if (pPacket->stream_index == iVideo)
    {
        AVPacket* pCopy = av_packet_alloc();
        if (pCopy)
        {
            av_packet_move_ref(pCopy, pPacket);
            kVideoPackets.push_back(pCopy);
        }
    }
    else if (pPacket->stream_index == iAudio && pAudio)
        DecodeAudio(pPacket);
    av_packet_unref(pPacket);
    return true;
}

void MovieDecoder::Impl::DecodeAudio(AVPacket* apPacket)
{
    if (avcodec_send_packet(pAudio, apPacket) < 0)
        return;
    while (avcodec_receive_frame(pAudio, pAudioFrame) == 0)
    {
        AppendPcm(pAudioFrame);
        av_frame_unref(pAudioFrame);
    }
}

// Interleaved 16-bit, first uiAudioChannels channels.
void MovieDecoder::Impl::AppendPcm(const AVFrame* apFrame)
{
    int iN = apFrame->nb_samples;
    int iSrcCh = VIBLIVION_AV_FRAME_CHANNELS(apFrame);
    int iCh = (int)uiAudioChannels;
    if (iN <= 0 || iSrcCh < iCh)
        return;
    size_t uiBase = kPcm.size();
    kPcm.resize(uiBase + (size_t)iN * iCh);
    int16_t* pOut = &kPcm[uiBase];
    for (int c = 0; c < iCh; c++)
    {
        switch (apFrame->format)
        {
        case AV_SAMPLE_FMT_FLTP:
        {
            const float* pIn = (const float*)apFrame->extended_data[c];
            for (int i = 0; i < iN; i++)
                pOut[i * iCh + c] = FloatToS16(pIn[i]);
            break;
        }
        case AV_SAMPLE_FMT_FLT:
        {
            const float* pIn = (const float*)apFrame->extended_data[0];
            for (int i = 0; i < iN; i++)
                pOut[i * iCh + c] = FloatToS16(pIn[i * iSrcCh + c]);
            break;
        }
        case AV_SAMPLE_FMT_S16P:
        {
            const int16_t* pIn = (const int16_t*)apFrame->extended_data[c];
            for (int i = 0; i < iN; i++)
                pOut[i * iCh + c] = pIn[i];
            break;
        }
        case AV_SAMPLE_FMT_S16:
        {
            const int16_t* pIn = (const int16_t*)apFrame->extended_data[0];
            for (int i = 0; i < iN; i++)
                pOut[i * iCh + c] = pIn[i * iSrcCh + c];
            break;
        }
        default:
            for (int i = 0; i < iN; i++)
                pOut[i * iCh + c] = 0;
            break;
        }
    }
    uiAudioDecoded += (uint64_t)iN;
}

MovieDecoder* MovieDecoder::Open(const char* apPath, MovieSinkFactory apSinkFactory, void* apSinkContext)
{
    std::string kPath(apPath);
    // Mod folders may hold the movie; on POSIX the resolver also applies slashes and the on-disk case.
#ifdef VIBLIVION
    kPath = port::ResolveReadPathTemp(apPath);
#endif
    av_log_set_level(AV_LOG_ERROR);
    Impl* p = new Impl;
    if (avformat_open_input(&p->pFormat, kPath.c_str(), nullptr, nullptr) < 0)
    {
        delete p;
        return nullptr;
    }
    p->iVideo = av_find_best_stream(p->pFormat, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);
    if (p->iVideo >= 0 && !p->pFormat->streams[p->iVideo]->codecpar->width)
    {
        avformat_find_stream_info(p->pFormat, nullptr);
        p->iVideo = av_find_best_stream(p->pFormat, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);
    }
    if (p->iVideo < 0 || !(p->pVideo = Impl::OpenCodec(p->pFormat->streams[p->iVideo])))
    {
        delete p;
        return nullptr;
    }
    AVStream* pStream = p->pFormat->streams[p->iVideo];
    p->uiWidth = (uint32_t)p->pVideo->width;
    p->uiHeight = (uint32_t)p->pVideo->height;
    AVRational kRate = pStream->avg_frame_rate.num > 0 ? pStream->avg_frame_rate
        : pStream->r_frame_rate.num > 0 ? pStream->r_frame_rate : av_inv_q(pStream->time_base);
    if (kRate.num <= 0 || kRate.den <= 0)
        kRate = av_make_q(30, 1);
    p->uiRateNum = (uint32_t)kRate.num;
    p->uiRateDen = (uint32_t)kRate.den;
    p->fFrameTime = (double)kRate.den / (double)kRate.num;
    p->uiFrames = (uint32_t)(pStream->nb_frames > 0 ? pStream->nb_frames : pStream->duration > 0 ? pStream->duration : 0);
    if (!p->uiWidth || !p->uiHeight || !p->uiFrames)
    {
        delete p;
        return nullptr;
    }

    // Bink plays the first sound track
    for (unsigned i = 0; i < p->pFormat->nb_streams && apSinkFactory; i++)
    {
        AVCodecParameters* pPar = p->pFormat->streams[i]->codecpar;
        if (pPar->codec_type != AVMEDIA_TYPE_AUDIO)
            continue;
        if (pPar->sample_rate > 0 && VIBLIVION_AV_CODEC_CHANNELS(pPar) > 0 &&
            (p->pAudio = Impl::OpenCodec(p->pFormat->streams[i])))
        {
            p->uiAudioRate = (uint32_t)pPar->sample_rate;
            p->uiAudioChannels =
                VIBLIVION_AV_CODEC_CHANNELS(pPar) > 2 ? 2 : (uint32_t)VIBLIVION_AV_CODEC_CHANNELS(pPar);
            p->pSink = apSinkFactory(apSinkContext, p->uiAudioRate, p->uiAudioChannels);
            if (p->pSink)
                p->iAudio = (int)i;
            else
            {
                avcodec_free_context(&p->pAudio);
                p->uiAudioRate = p->uiAudioChannels = 0;
            }
        }
        break;
    }
    for (unsigned i = 0; i < p->pFormat->nb_streams; i++)
        if ((int)i != p->iVideo && (int)i != p->iAudio)
            p->pFormat->streams[i]->discard = AVDISCARD_ALL;

    p->pPacket = av_packet_alloc();
    p->pFrame = av_frame_alloc();
    p->pAudioFrame = av_frame_alloc();
    p->uiPitch = (p->uiWidth * 4 + 63) & ~63u;
    bool bOk = p->pPacket && p->pFrame && p->pAudioFrame;
    for (int i = 0; i < kSlots && bOk; i++)
    {
        p->apPixels[i] = (uint8_t*)av_mallocz((size_t)p->uiPitch * p->uiHeight + AV_INPUT_BUFFER_PADDING_SIZE);
        bOk = p->apPixels[i] != nullptr;
        p->aiFree[p->iFreeCount++] = i;
    }
    if (!bOk)
    {
        delete p;
        return nullptr;
    }
    p->kThread = std::thread(&Impl::Run, p);
    return new MovieDecoder(p);
}

MovieDecoder::~MovieDecoder()
{
    {
        std::lock_guard<std::mutex> kGuard(pImpl->kLock);
        pImpl->bQuit = true;
    }
    pImpl->kWake.notify_all();
    if (pImpl->kThread.joinable())
        pImpl->kThread.join();
    delete pImpl;
}

uint32_t MovieDecoder::Width() const { return pImpl->uiWidth; }
uint32_t MovieDecoder::Height() const { return pImpl->uiHeight; }
uint32_t MovieDecoder::Frames() const { return pImpl->uiFrames; }
uint32_t MovieDecoder::RateNum() const { return pImpl->uiRateNum; }
uint32_t MovieDecoder::RateDen() const { return pImpl->uiRateDen; }
uint32_t MovieDecoder::AudioRate() const { return pImpl->uiAudioRate; }
uint32_t MovieDecoder::AudioChannels() const { return pImpl->uiAudioChannels; }

void MovieDecoder::Start()
{
    {
        std::unique_lock<std::mutex> kGuard(pImpl->kLock);
        if (pImpl->bStarted)
            return;
        // Match vanilla Bink: ensure frame 0 is decoded before starting playback so
        // freshly cleared tile textures are never drawn black behind the Main Menu UI.
        pImpl->kWake.wait(kGuard, [p = pImpl] {
            return p->iQueueCount > 0 || p->bVideoEnd || p->bQuit;
        });
        pImpl->bStarted = true;
        pImpl->fClockBase = 0.0;
        pImpl->fWallBase = Now();
    }
    pImpl->kWake.notify_all();
}

bool MovieDecoder::FrameReady()
{
    std::lock_guard<std::mutex> kGuard(pImpl->kLock);
    return pImpl->iQueueCount > 0 || pImpl->bVideoEnd;
}

bool MovieDecoder::FrameDue()
{
    std::lock_guard<std::mutex> kGuard(pImpl->kLock);
    if (!pImpl->iQueueCount)
        return pImpl->bVideoEnd;
    return pImpl->ClockLocked(Now()) >= (double)pImpl->aiIndex[pImpl->aiQueue[pImpl->iQueueHead]] * pImpl->fFrameTime;
}

bool MovieDecoder::Advance()
{
    Impl* p = pImpl;
    bool bResult = false;
    {
        std::lock_guard<std::mutex> kGuard(p->kLock);
        if (p->iCurrent >= 0)
            p->aiFree[p->iFreeCount++] = p->iCurrent;
        p->iCurrent = -1;
        p->bCurrentShown = false;
        if (p->iQueueCount)
        {
            int iSlot = p->aiQueue[p->iQueueHead];
            p->iQueueHead = (p->iQueueHead + 1) % kSlots;
            p->iQueueCount--;
            p->iCurrent = iSlot;
            // a frame whose successor is already due is not worth showing (never drop the first frame)
            bool bLate = p->bStarted && !p->bPaused && p->kStats.uiShown > 0
                && p->ClockLocked(Now()) >= (double)(p->aiIndex[iSlot] + 1) * p->fFrameTime;
            p->bCurrentShown = p->abConverted[iSlot] && !bLate;
            if (p->bCurrentShown)
            {
                p->kStats.uiShown++;
                double fLag = p->ClockLocked(Now()) - (double)p->aiIndex[iSlot] * p->fFrameTime;
                if (fLag > p->kStats.fMaxLag)
                    p->kStats.fMaxLag = fLag;
            }
            else if (p->abConverted[iSlot])
                p->kStats.uiDropped++;
            bResult = true;
        }
    }
    p->kWake.notify_all();
    return bResult;
}

const uint8_t* MovieDecoder::Pixels(uint32_t* apPitch)
{
    if (apPitch)
        *apPitch = pImpl->uiPitch;
    return pImpl->bCurrentShown ? pImpl->apPixels[pImpl->iCurrent] : nullptr;
}

void MovieDecoder::Pause(bool abPause)
{
    {
        std::lock_guard<std::mutex> kGuard(pImpl->kLock);
        if (pImpl->bPaused == abPause)
            return;
        double fNow = Now();
        if (abPause)
            pImpl->fClockBase = pImpl->ClockLocked(fNow);
        else
            pImpl->fWallBase = fNow;
        pImpl->bPaused = abPause;
    }
    pImpl->kWake.notify_all();
}

MovieStats MovieDecoder::Stats()
{
    std::lock_guard<std::mutex> kGuard(pImpl->kLock);
    MovieStats kStats = pImpl->kStats;
    kStats.fClock = pImpl->ClockLocked(Now());
    return kStats;
}
