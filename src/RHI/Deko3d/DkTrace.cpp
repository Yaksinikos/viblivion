// deko3d RHI backend: VIBLIVION_DK_TRACE=<seconds>:<frames> text trace.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkDevice.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

namespace rhi
{
namespace dk
{

static int64_t TraceNowNs()
{
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

// For emulators that pass no argv. Variables already set win.
void LoadDiagFile()
{
    FILE* f = fopen("sdmc:/switch/oblivion/dkdiag.txt", "r");
    if (!f)
        return;
    char ac[256];
    while (fgets(ac, sizeof(ac), f))
    {
        char* pEnd = ac + strcspn(ac, "\r\n");
        *pEnd = 0;
        char* pEq = strchr(ac, '=');
        if (!pEq || strncmp(ac, "VIBLIVION_", 10))
            continue;
        *pEq = 0;
        if (getenv(ac))
            Log("deko3d: dkdiag.txt: %s already set, kept", ac);
        else
        {
            setenv(ac, pEq + 1, 0);
            Log("deko3d: dkdiag.txt: %s=%s", ac, pEq + 1);
        }
    }
    fclose(f);
}

bool DDevice::DiagKilled() const
{
    const uint32_t k = m_uiDiagKill;
    const uint32_t uiVSConsts = m_pVS ? m_pVS->m_kProg.info.floatConstCount : 0;
    if ((k & 1) && uiVSConsts >= 256)
        return true;
    if ((k & 2) && m_adwRS[D3DRS_ALPHABLENDENABLE] && (m_adwRS[D3DRS_COLORWRITEENABLE] & 0xF))
        return true;
    if ((k & 4) && m_pDecl)
        for (const D3DVERTEXELEMENT9& e : m_pDecl->m_kElements)
            if (e.Stream != 0xFF && (e.Usage == D3DDECLUSAGE_BLENDINDICES || e.Usage == D3DDECLUSAGE_BLENDWEIGHT))
                return true;
    if ((k & 8) && (!m_pVS || !m_pPS))
        return true;
    if ((k & 16) && uiVSConsts > 64)
        return true;
    return false;
}

void DDevice::TraceInit()
{
    if (const char* pKill = getenv("VIBLIVION_DK_KILL"))
    {
        m_uiDiagKill = (uint32_t)strtoul(pKill, nullptr, 0);
        Log("deko3d: diagnostics: draws killed by class mask 0x%x", m_uiDiagKill);
    }
    m_bNoQuery = getenv("VIBLIVION_DK_NOQUERY") && atoi(getenv("VIBLIVION_DK_NOQUERY"));
    if (m_bNoQuery)
        Log("deko3d: diagnostics: occlusion queries report visible");
    if (const char* pDump = getenv("VIBLIVION_DK_DUMPRT"))
    {
        m_iDumpDelayNs = (int64_t)(atof(pDump) * 1e9);
        m_bDumpArmed = true;
        Log("deko3d: render target dump armed: %.1f s after the first present", m_iDumpDelayNs / 1e9);
    }
    const char* p = getenv("VIBLIVION_DK_TRACE");
    float fSec = 0.0f;
    unsigned uiFrames = 1;
    if (!p || sscanf(p, "%f:%u", &fSec, &uiFrames) < 1)
        return;
    m_iTraceDelayNs = (int64_t)(fSec * 1e9f);
    m_uiTraceFrames = uiFrames ? uiFrames : 1;
    m_bTraceArmed = true;
    Log("deko3d: trace armed: %.1f s after the first present, %u frame(s)", fSec, m_uiTraceFrames);
}

void DDevice::Trace(const char* pFormat, ...)
{
    if (!m_pTrace)
        return;
    va_list a;
    va_start(a, pFormat);
    vfprintf(m_pTrace, pFormat, a);
    va_end(a);
    fputc('\n', m_pTrace);
}

void DDevice::TracePresent()
{
    if (m_pTrace)
    {
        Trace("== present %llu", (unsigned long long)m_uiPresents);
        if (--m_uiTraceFrames)
            return;
        fclose(m_pTrace);
        m_pTrace = nullptr;
        m_bTraceArmed = false;
        Log("deko3d: trace written");
        return;
    }
    int64_t iNow = TraceNowNs();
    if (m_iTraceStartNs < 0)
    {
        m_iTraceStartNs = iNow + m_iTraceDelayNs;
        return;
    }
    if (iNow < m_iTraceStartNs)
        return;
    char ac[96];
    for (int i = 0; i < 100; i++)
    {
        snprintf(ac, sizeof(ac), "sdmc:/switch/oblivion/DkTrace-%d.txt", i);
        if (FILE* f = fopen(ac, "rb"))
        {
            fclose(f);
            continue;
        }
        m_pTrace = fopen(ac, "w");
        break;
    }
    if (!m_pTrace)
    {
        Log("deko3d: trace file could not be opened");
        m_bTraceArmed = false;
        return;
    }
    Log("deko3d: tracing %u frame(s) to %s", m_uiTraceFrames, ac);
    Trace("deko3d trace: present %llu, back buffer %ux%u", (unsigned long long)m_uiPresents,
          m_pBackBuffer ? m_pBackBuffer->Width() : 0, m_pBackBuffer ? m_pBackBuffer->Height() : 0);
    Trace("# D draw: vs/ps = FNV-1a 64 of the D3D bytecode (FF = fixed function); vp x,y,w,h,minz-maxz; "
          "blend en src/dst op; wm write mask; z test/write/func; st stencil en/func/ref; cull; at alpha test/ref");
    m_uiTraceDraw = 0;
    TraceTargets("frame");
}

static void SurfText(char* p, size_t n, TexStorage* s, uint32_t uiSub)
{
    if (!s)
        snprintf(p, n, "-");
    else
        snprintf(p, n, "#%u:%u %ux%u f%u%s", s->imageId, uiSub, s->width, s->height, (unsigned)s->d3dFormat,
                 s->renderable ? " rt" : "");
}

void DDevice::TraceTargets(const char* pWhy)
{
    char acRT[64], acDS[64];
    SurfText(acRT, sizeof(acRT), m_apRT[0] ? m_apRT[0]->m_pStorage : nullptr, m_apRT[0] ? m_apRT[0]->m_uiSub : 0);
    SurfText(acDS, sizeof(acDS), m_pDS ? m_pDS->m_pStorage : nullptr, m_pDS ? m_pDS->m_uiSub : 0);
    Trace("T %s rt0 %s ds %s%s", pWhy, acRT, acDS, m_apRT[1] ? " +mrt" : "");
}

void DDevice::TraceSurfaces(const char* pWhat, DSurface* s, const RECT& kS, DSurface* d, const RECT& kD, DWORD dwX)
{
    char acS[64], acD[64];
    SurfText(acS, sizeof(acS), s ? s->m_pStorage : nullptr, s ? s->m_uiSub : 0);
    SurfText(acD, sizeof(acD), d ? d->m_pStorage : nullptr, d ? d->m_uiSub : 0);
    Trace("%s %s [%ld,%ld,%ld,%ld] -> %s [%ld,%ld,%ld,%ld] x%lu", pWhat, acS, (long)kS.left, (long)kS.top,
          (long)kS.right, (long)kS.bottom, acD, (long)kD.left, (long)kD.top, (long)kD.right, (long)kD.bottom,
          (unsigned long)dwX);
}

static uint64_t CodeHash(const std::vector<uint32_t>& k) { return HashBytes(k.data(), k.size() * 4); }

void DDevice::TraceDraw(D3DPRIMITIVETYPE eType, uint32_t uiCount, uint32_t uiFirst, int32_t iBase, bool bIndexed,
                        const DxsoShaderInfo* pVSInfo, const DxsoShaderInfo* pPSInfo)
{
    const DWORD* rs = m_adwRS;
    char ac[2048];
    int n = snprintf(
        ac, sizeof(ac),
        "D%u vs %016llx ps %016llx p%u n%u f%u b%d%s vp %lu,%lu,%lu,%lu,%.3g-%.3g sc %d[%ld,%ld,%ld,%ld] "
        "blend %lu %lu/%lu op%lu wm %lx z %lu/%lu/%lu st %lu/%lu/%lu cull %lu at %lu/%lu fog %lu clip %lx",
        m_uiTraceDraw++, m_pVS ? (unsigned long long)CodeHash(m_pVS->m_kProg.code) : 0ull,
        m_pPS ? (unsigned long long)CodeHash(m_pPS->m_kProg.code) : 0ull, (unsigned)eType, uiCount, uiFirst, iBase,
        bIndexed ? " idx" : "", (unsigned long)m_kViewport.X, (unsigned long)m_kViewport.Y,
        (unsigned long)m_kViewport.Width, (unsigned long)m_kViewport.Height, m_kViewport.MinZ, m_kViewport.MaxZ,
        (int)rs[D3DRS_SCISSORTESTENABLE], (long)m_kScissor.left, (long)m_kScissor.top, (long)m_kScissor.right,
        (long)m_kScissor.bottom, (unsigned long)rs[D3DRS_ALPHABLENDENABLE], (unsigned long)rs[D3DRS_SRCBLEND],
        (unsigned long)rs[D3DRS_DESTBLEND], (unsigned long)rs[D3DRS_BLENDOP], (unsigned long)rs[D3DRS_COLORWRITEENABLE],
        (unsigned long)rs[D3DRS_ZENABLE], (unsigned long)rs[D3DRS_ZWRITEENABLE], (unsigned long)rs[D3DRS_ZFUNC],
        (unsigned long)rs[D3DRS_STENCILENABLE], (unsigned long)rs[D3DRS_STENCILFUNC],
        (unsigned long)rs[D3DRS_STENCILREF], (unsigned long)rs[D3DRS_CULLMODE],
        (unsigned long)rs[D3DRS_ALPHATESTENABLE], (unsigned long)rs[D3DRS_ALPHAREF], (unsigned long)rs[D3DRS_FOGENABLE],
        (unsigned long)rs[D3DRS_CLIPPLANEENABLE]);
    uint32_t uiMask = m_pPS ? pPSInfo->samplerMask : 0xFF;
    for (uint32_t i = 0; i < 16 && n < (int)sizeof(ac) - 80; i++)
    {
        if (!(uiMask & (1u << i)) || !m_apTextures[i])
            continue;
        char acT[64];
        SurfText(acT, sizeof(acT), StorageOf(m_apTextures[i]), 0);
        const DWORD* s = m_adwSS[i];
        n += snprintf(ac + n, sizeof(ac) - n, " t%u %s a%lu/%lu", i, acT, (unsigned long)s[D3DSAMP_ADDRESSU],
                      (unsigned long)s[D3DSAMP_ADDRESSV]);
    }
    fprintf(m_pTrace, "%s\n", ac);
    // "rel": the VS addresses constants relatively (a0).
    if (m_pDecl)
    {
        fprintf(m_pTrace, "  decl");
        for (const D3DVERTEXELEMENT9& e : m_pDecl->m_kElements)
            if (e.Stream != 0xFF)
                fprintf(m_pTrace, " s%u+%u t%u u%u.%u", e.Stream, e.Offset, e.Type, e.Usage, e.UsageIndex);
        for (uint32_t b = 0; b < kMaxStreams; b++)
            if (m_uiAttrStreams & (1u << b))
                fprintf(m_pTrace, " | s%u stride %u off %u", b, m_akStreams[b].stride, m_akStreams[b].offset);
        if (m_pVS && pVSInfo->floatConstCount >= 256)
            fprintf(m_pTrace, " rel");
        fputc('\n', m_pTrace);
    }
    auto Consts = [this](const char* pTag, const float(*c)[4], uint32_t uiCount) {
        if (!uiCount)
            return;
        fprintf(m_pTrace, "  %s", pTag);
        for (uint32_t r = 0; r < uiCount; r++)
            fprintf(m_pTrace, " c%u(%.4g %.4g %.4g %.4g)", r, c[r][0], c[r][1], c[r][2], c[r][3]);
        fputc('\n', m_pTrace);
    };
    if (m_pVS)
        Consts("vsc", m_afVSConstF, std::min(pVSInfo->floatConstCount, 12u));
    if (m_pPS)
        Consts("psc", m_afPSConstF, std::min(pPSInfo->floatConstCount, 8u));
    if (uiCount > 6)
        return;
    auto Words = [this](const char* pTag, uint32_t uiOff, uint32_t uiId) {
        uint32_t w[8];
        memcpy(w, m_pFixedCpu + uiOff + uiId * 32, 32);
        fprintf(m_pTrace, " %s %u %08x %08x %08x %08x %08x %08x %08x %08x", pTag, uiId, w[0], w[1], w[2], w[3], w[4],
                w[5], w[6], w[7]);
    };
    for (uint32_t i = 0; i < 16; i++)
    {
        if (!(m_auiBoundTexValid[0] & (1u << i)) || !(uiMask & (1u << i)))
            continue;
        const uint32_t h = (uint32_t)m_akBoundTex[0][i];
        fprintf(m_pTrace, "  h%u %08x", i, h);
        Words("tic", m_uiImageDescOff, h & 0xFFFFF);
        Words("tsc", m_uiSamplerDescOff, h >> 20);
        fputc('\n', m_pTrace);
    }
}

// ---- render target dumps (VIBLIVION_DK_DUMPRT) ----------------------------------------------------------------------

static const uint32_t kMaxDumpFiles = 16, kDumpSmall = 512;

void DDevice::DumpPresent()
{
    if (m_iDumpStartNs < 0)
    {
        m_iDumpStartNs = TraceNowNs() + m_iDumpDelayNs;
        return;
    }
    if (!m_bDumping)
        return;
    if (m_pDumpIndex)
        fclose(m_pDumpIndex);
    m_pDumpIndex = nullptr;
    m_bDumping = m_bDumpArmed = false;
    Log("deko3d: render target dump: %u file(s) written", m_uiDumpFiles);
}

void DDevice::DumpStorage(TexStorage* s, uint32_t uiSub, const char* pWhen)
{
    if (!s || !s->hasImage || m_uiDumpFiles >= kMaxDumpFiles)
        return;
    char ac[96];
    snprintf(ac, sizeof(ac), "sdmc:/switch/oblivion/DkDump-%u-%s-%u.bmp", m_uiFrameDraws, pWhen, s->imageId);
    bool bOk = SaveStorage(*s, uiSub, false, ac);
    m_uiDumpFiles++;
    if (m_uiDumpIdCount < sizeof(m_auiDumpIds) / sizeof(m_auiDumpIds[0]))
        m_auiDumpIds[m_uiDumpIdCount++] = s->imageId;
    char acS[64];
    SurfText(acS, sizeof(acS), s, uiSub);
    if (m_pDumpIndex)
        fprintf(m_pDumpIndex, "draw %u %s %s vs %016llx ps %016llx %s%s\n", m_uiFrameDraws, pWhen, acS,
                m_pVS ? (unsigned long long)CodeHash(m_pVS->m_kProg.code) : 0ull,
                m_pPS ? (unsigned long long)CodeHash(m_pPS->m_kProg.code) : 0ull, ac + 22, bOk ? "" : " (failed)");
    Trace("X dump %s %s -> %s", pWhen, acS, ac + 22);
}

void DDevice::DumpBeforeDraw()
{
    if (m_bDumpEnded || (!m_bDumping && TraceNowNs() < m_iDumpStartNs))
        return;
    DSurface* pRT = m_apRT[0];
    if (!pRT)
        return;
    const uint32_t uiW = pRT->Width(), uiH = pRT->Height();
    if (m_pPS)
        WaitShader(m_pPS->m_kProg);  // the shader worker may still be writing info
    const uint32_t uiMask = m_pPS ? m_pPS->m_kProg.info.samplerMask : 0xFF;
    if (!m_bDumping)
    {
        if (uiW > kDumpSmall || uiH > kDumpSmall)
            return;
        bool bChain = false;
        for (uint32_t i = 0; i < 16 && !bChain; i++)
        {
            TexStorage* t = (uiMask & (1u << i)) ? StorageOf(m_apTextures[i]) : nullptr;
            bChain = t && t->renderable && (uint64_t)t->width * t->height > (uint64_t)uiW * uiH;
        }
        if (!bChain)
            return;
        m_bDumping = true;
        m_uiDumpFiles = m_uiDumpIdCount = 0;
        m_bDumpEnded = false;
        m_pDumpIndex = fopen("sdmc:/switch/oblivion/DkDump.txt", "w");
        if (m_pDumpIndex)
            fprintf(m_pDumpIndex,
                    "present %llu; draw = index in the frame; pre = sampled before the draw, post = "
                    "the target after it\n",
                    (unsigned long long)m_uiPresents);
        Log("deko3d: render target dump started at present %llu, draw %u", (unsigned long long)m_uiPresents,
            m_uiFrameDraws);
    }
    for (uint32_t i = 0; i < 16; i++)
    {
        TexStorage* t = (uiMask & (1u << i)) ? StorageOf(m_apTextures[i]) : nullptr;
        if (!t || !t->renderable)
            continue;
        bool bDone = false;
        for (uint32_t j = 0; j < m_uiDumpIdCount; j++)
            bDone |= m_auiDumpIds[j] == t->imageId;
        if (!bDone)
            DumpStorage(t, 0, "pre");
    }
}

void DDevice::DumpAfterDraw()
{
    DSurface* pRT = m_apRT[0];
    if (!pRT || m_bDumpEnded)
        return;
    DumpStorage(pRT->m_pStorage, pRT->m_uiSub, "post");
    m_bDumpEnded = pRT->Width() > kDumpSmall || pRT->Height() > kDumpSmall || m_uiDumpFiles >= kMaxDumpFiles;
}

void DDevice::TraceQuery(const void* pQuery, const char* pWhat, uint64_t uiValue)
{
    Trace("Q %p %s %llu", pQuery, pWhat, (unsigned long long)uiValue);
    if (m_iTraceQueryLogs < 200)
    {
        m_iTraceQueryLogs++;
        Log("deko3d: query %p %s %llu", pQuery, pWhat, (unsigned long long)uiValue);
    }
}

}  // namespace dk
}  // namespace rhi

#endif  // VIBLIVION_DEKO3D
