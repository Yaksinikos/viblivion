// deko3d RHI backend: draws. No pipeline objects: a draw emits only changed state.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkDevice.h"
#include "RHI/Vulkan/VkShaderInterface.h"

#include <stdio.h>

#include <algorithm>

namespace rhi
{
namespace dk
{

using vk::FFInputs;
using vk::FFPSKey;
using vk::FFStateBlock;
using vk::FFVSKey;
using vk::kConstHeaderBytes;
using vk::RenderStateBlock;

static_assert(sizeof(DkViewport) == 24, "deko3d.h was parsed with the near/far macros (include DkCommon.h first)");

enum : uint32_t
{
    kVSConstBytes = (kConstHeaderBytes + 256 * 16 + 255) & ~255u,
    kPSConstBytes = (kConstHeaderBytes + 224 * 16 + 255) & ~255u,
    kRSBytes = (sizeof(RenderStateBlock) + 255) & ~255u,
    kFFBytes = (sizeof(FFStateBlock) + 255) & ~255u,
    kMaxFFShaders = 4096,
};

// ---- resources ----------------------------------------------------------------------------------------------------

// Render thread only.
uint64_t g_uiStatConstBytes, g_uiStatConstPushes;

static void PushConstants(DkCmdBuf c, DkGpuAddr uiAddr, uint32_t uiSize, uint32_t uiOff, uint32_t uiBytes,
                          const void* pData)
{
    const uint8_t* p = (const uint8_t*)pData;
    g_uiStatConstBytes += uiBytes;
    g_uiStatConstPushes++;
    while (uiBytes)
    {
        // Ryujinx's inline constant updater takes at most 2 KB a packet.
        uint32_t n = uiBytes < 2048 ? uiBytes : 2048;
        dkCmdBufPushConstants(c, uiAddr, uiSize, uiOff, n, p);
        uiOff += n;
        p += n;
        uiBytes -= n;
    }
}

// Runs closer than this merge: a push costs about as much.
static const uint32_t kPushGapRegs = 4;

static void PushChanged(DkCmdBuf c, DkGpuAddr uiAddr, uint32_t uiSize, const uint8_t* pNew, uint8_t* pLast,
                        uint32_t uiBytes, bool bAll)
{
    const uint32_t n = uiBytes / 16;
    uint32_t i = 0;
    while (i < n)
    {
        if (!bAll && !memcmp(pNew + i * 16, pLast + i * 16, 16))
        {
            i++;
            continue;
        }
        uint32_t uiEnd = i + 1, uiGap = 0;
        for (uint32_t j = i + 1; j < n && uiGap < kPushGapRegs; j++)
            if (bAll || memcmp(pNew + j * 16, pLast + j * 16, 16))
                uiEnd = j + 1, uiGap = 0;
            else
                uiGap++;
        PushConstants(c, uiAddr, uiSize, i * 16, (uiEnd - i) * 16, pNew + i * 16);
        memcpy(pLast + i * 16, pNew + i * 16, (uiEnd - i) * 16);
        i = uiEnd;
    }
}

static void PushDirtyRegs(DkCmdBuf c, DkGpuAddr uiAddr, uint32_t uiSize, const float (*pRegs)[4], uint64_t* pDirty,
                          uint32_t uiLimit)
{
    auto Dirty = [pDirty](uint32_t r) { return (pDirty[r >> 6] >> (r & 63)) & 1; };
    uint32_t r = 0;
    while (r < uiLimit)
    {
        uint64_t uiWord = pDirty[r >> 6] >> (r & 63);
        if (!uiWord)
        {
            r = (r | 63) + 1;
            continue;
        }
        r += (uint32_t)__builtin_ctzll(uiWord);
        if (r >= uiLimit)
            break;
        uint32_t uiEnd = r + 1, uiGap = 0;
        for (uint32_t j = r + 1; j < uiLimit && uiGap < kPushGapRegs; j++)
            if (Dirty(j))
                uiEnd = j + 1, uiGap = 0;
            else
                uiGap++;
        PushConstants(c, uiAddr, uiSize, kConstHeaderBytes + r * 16, (uiEnd - r) * 16, pRegs[r]);
        for (uint32_t j = r; j < uiEnd; j++)
            pDirty[j >> 6] &= ~(1ull << (j & 63));
        r = uiEnd;
    }
}

static bool CreateDummy(DDevice* d, TexStorage& s, D3DRESOURCETYPE eType)
{
    uint32_t uiFaces = eType == D3DRTYPE_CUBETEXTURE ? 6 : 1;
    if (FAILED(d->CreateTexStorage(s, eType, 1, 1, 1, 1, uiFaces, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED)))
        return false;
    if (s.holdsDeviceRef)
    {
        s.holdsDeviceRef = false;
        d->Release();
    }
    static const uint32_t s_uiPixel = 0xFF000000;  // what D3D9 samples when unbound
    DDevice::UploadPart akParts[6];
    for (uint32_t f = 0; f < uiFaces; f++)
        akParts[f] = {f, (const uint8_t*)&s_uiPixel, 4};
    d->UploadSubs(s, akParts, uiFaces, false);
    return true;
}

bool DDevice::InitDrawResources(std::string& kError)
{
    uint32_t uiOff = 0;
    auto Place = [&](uint32_t& uiDst, uint32_t uiSize) {
        uiDst = uiOff;
        uiOff = (uint32_t)AlignUp(uiOff + uiSize, 256);
    };
    Place(m_uiImageDescOff, kMaxImageDescriptors * sizeof(DkImageDescriptor));
    Place(m_uiSamplerDescOff, kMaxSamplerDescriptors * sizeof(DkSamplerDescriptor));
    Place(m_uiVSConstOff, kVSConstBytes);
    Place(m_uiPSConstOff, kPSConstBytes);
    Place(m_uiRSOff, kRSBytes);
    Place(m_uiFFOff, kFFBytes);
    Place(m_uiNullVtxOff, 256);
    Place(m_uiQueryOff, kQueryPairs * 32);
    m_uiVSConstSize = kVSConstBytes;
    m_uiPSConstSize = kPSConstBytes;
    m_uiRSSize = kRSBytes;
    m_uiFFSize = kFFBytes;
    if (!m_kDynHeap.Alloc(uiOff, 256, m_kFixed) || !m_kFixed.cpu)
    {
        kError = "descriptor and constant memory";
        return false;
    }
    m_pFixedCpu = m_kFixed.cpu;
    m_uiFixedGpu = m_kFixed.gpu;
    memset(m_pFixedCpu, 0, uiOff);
    float afNull[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    memcpy(m_pFixedCpu + m_uiNullVtxOff, afNull, 16);
    for (uint32_t i = kQueryPairs; i-- > 0;)
        m_kFreeQuerySlots.push_back(i);
    // Sampler 0: the fallback when the sampler array is full.
    DkSampler kSampler;
    dkSamplerDefaults(&kSampler);
    DkSamplerDescriptor kDesc;
    dkSamplerDescriptorInitialize(&kDesc, &kSampler);
    memcpy(m_pFixedCpu + m_uiSamplerDescOff, &kDesc, sizeof(kDesc));
    m_uiNextSamplerId = 1;
    if (!CreateDummy(this, m_kDummy2D, D3DRTYPE_TEXTURE) || !CreateDummy(this, m_kDummyCube, D3DRTYPE_CUBETEXTURE) ||
        !CreateDummy(this, m_kDummy3D, D3DRTYPE_VOLUMETEXTURE))
    {
        kError = "dummy textures";
        return false;
    }
    return true;
}

static DWORD FloatBits(float f)
{
    DWORD d;
    memcpy(&d, &f, 4);
    return d;
}

void DDevice::ResetState()
{
    memset(m_adwRS, 0, sizeof(m_adwRS));
    DWORD* rs = m_adwRS;
    rs[D3DRS_ZENABLE] = m_kParams.EnableAutoDepthStencil ? D3DZB_TRUE : D3DZB_FALSE;
    rs[D3DRS_FILLMODE] = D3DFILL_SOLID;
    rs[D3DRS_SHADEMODE] = D3DSHADE_GOURAUD;
    rs[D3DRS_ZWRITEENABLE] = TRUE;
    rs[D3DRS_LASTPIXEL] = TRUE;
    rs[D3DRS_SRCBLEND] = D3DBLEND_ONE;
    rs[D3DRS_DESTBLEND] = D3DBLEND_ZERO;
    rs[D3DRS_CULLMODE] = D3DCULL_CCW;
    rs[D3DRS_ZFUNC] = D3DCMP_LESSEQUAL;
    rs[D3DRS_ALPHAFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_FOGTABLEMODE] = D3DFOG_NONE;
    rs[D3DRS_FOGSTART] = FloatBits(0.0f);
    rs[D3DRS_FOGEND] = FloatBits(1.0f);
    rs[D3DRS_FOGDENSITY] = FloatBits(1.0f);
    rs[D3DRS_STENCILFAIL] = D3DSTENCILOP_KEEP;
    rs[D3DRS_STENCILZFAIL] = D3DSTENCILOP_KEEP;
    rs[D3DRS_STENCILPASS] = D3DSTENCILOP_KEEP;
    rs[D3DRS_STENCILFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_STENCILMASK] = 0xFFFFFFFF;
    rs[D3DRS_STENCILWRITEMASK] = 0xFFFFFFFF;
    rs[D3DRS_TEXTUREFACTOR] = 0xFFFFFFFF;
    rs[D3DRS_CLIPPING] = TRUE;
    rs[D3DRS_LIGHTING] = TRUE;
    rs[D3DRS_FOGVERTEXMODE] = D3DFOG_NONE;
    rs[D3DRS_COLORVERTEX] = TRUE;
    rs[D3DRS_LOCALVIEWER] = TRUE;
    rs[D3DRS_DIFFUSEMATERIALSOURCE] = D3DMCS_COLOR1;
    rs[D3DRS_SPECULARMATERIALSOURCE] = D3DMCS_COLOR2;
    rs[D3DRS_AMBIENTMATERIALSOURCE] = D3DMCS_MATERIAL;
    rs[D3DRS_EMISSIVEMATERIALSOURCE] = D3DMCS_MATERIAL;
    rs[D3DRS_VERTEXBLEND] = D3DVBF_DISABLE;
    rs[D3DRS_POINTSIZE] = FloatBits(1.0f);
    rs[D3DRS_POINTSIZE_MIN] = FloatBits(1.0f);
    rs[D3DRS_POINTSIZE_MAX] = FloatBits(64.0f);
    rs[D3DRS_POINTSCALE_A] = FloatBits(1.0f);
    rs[D3DRS_MULTISAMPLEANTIALIAS] = TRUE;
    rs[D3DRS_MULTISAMPLEMASK] = 0xFFFFFFFF;
    rs[D3DRS_COLORWRITEENABLE] = 0xF;
    rs[D3DRS_BLENDOP] = D3DBLENDOP_ADD;
    rs[D3DRS_CCW_STENCILFAIL] = D3DSTENCILOP_KEEP;
    rs[D3DRS_CCW_STENCILZFAIL] = D3DSTENCILOP_KEEP;
    rs[D3DRS_CCW_STENCILPASS] = D3DSTENCILOP_KEEP;
    rs[D3DRS_CCW_STENCILFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_COLORWRITEENABLE1] = 0xF;
    rs[D3DRS_COLORWRITEENABLE2] = 0xF;
    rs[D3DRS_COLORWRITEENABLE3] = 0xF;
    rs[D3DRS_BLENDFACTOR] = 0xFFFFFFFF;
    rs[D3DRS_SRCBLENDALPHA] = D3DBLEND_ONE;
    rs[D3DRS_DESTBLENDALPHA] = D3DBLEND_ZERO;
    rs[D3DRS_BLENDOPALPHA] = D3DBLENDOP_ADD;

    memset(m_adwTSS, 0, sizeof(m_adwTSS));
    for (DWORD i = 0; i < 8; i++)
    {
        DWORD* t = m_adwTSS[i];
        t[D3DTSS_COLOROP] = i == 0 ? D3DTOP_MODULATE : D3DTOP_DISABLE;
        t[D3DTSS_COLORARG1] = D3DTA_TEXTURE;
        t[D3DTSS_COLORARG2] = D3DTA_CURRENT;
        t[D3DTSS_ALPHAOP] = i == 0 ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE;
        t[D3DTSS_ALPHAARG1] = D3DTA_TEXTURE;
        t[D3DTSS_ALPHAARG2] = D3DTA_CURRENT;
        t[D3DTSS_TEXCOORDINDEX] = i;
        t[D3DTSS_COLORARG0] = D3DTA_CURRENT;
        t[D3DTSS_ALPHAARG0] = D3DTA_CURRENT;
        t[D3DTSS_RESULTARG] = D3DTA_CURRENT;
        t[D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_DISABLE;
    }
    for (DWORD i = 0; i < kMaxStages; i++)
    {
        DWORD* s = m_adwSS[i];
        memset(s, 0, sizeof(m_adwSS[i]));
        s[D3DSAMP_ADDRESSU] = s[D3DSAMP_ADDRESSV] = s[D3DSAMP_ADDRESSW] = D3DTADDRESS_WRAP;
        s[D3DSAMP_MAGFILTER] = s[D3DSAMP_MINFILTER] = D3DTEXF_POINT;
        s[D3DSAMP_MIPFILTER] = D3DTEXF_NONE;
        s[D3DSAMP_MAXANISOTROPY] = 1;
        m_auiSamplerIds[i] = 0;
    }
    for (BaseTexture*& p : m_apTextures)
        if (p)
        {
            p->Release();
            p = 0;
        }
    D3DMATRIX kIdentity = {};
    kIdentity._11 = kIdentity._22 = kIdentity._33 = kIdentity._44 = 1.0f;
    for (D3DMATRIX& m : m_akTransforms)
        m = kIdentity;
    memset(&m_kMaterial, 0, sizeof(m_kMaterial));
    m_kLights.clear();
    m_kLightEnabled.clear();
    memset(m_aafClipPlanes, 0, sizeof(m_aafClipPlanes));
    memset(m_afVSConstF, 0, sizeof(m_afVSConstF));
    memset(m_aiVSConstI, 0, sizeof(m_aiVSConstI));
    memset(m_afPSConstF, 0, sizeof(m_afPSConstF));
    memset(m_aiPSConstI, 0, sizeof(m_aiPSConstI));
    m_uiVSConstB = m_uiPSConstB = 0;
    for (Stream& s : m_akStreams)
    {
        if (s.vb)
            s.vb->Release();
        s = Stream();
    }
    if (m_pIB)
        m_pIB->Release();
    m_pIB = 0;
    if (m_pDecl)
        m_pDecl->Release();
    m_pDecl = 0;
    m_dwFVF = 0;
    if (m_pVS)
        m_pVS->Release();
    m_pVS = 0;
    if (m_pPS)
        m_pPS->Release();
    m_pPS = 0;
    for (int i = 0; i < 4; i++)
        m_auiVSDirty[i] = m_auiPSDirty[i] = ~0ull;
    m_bVSHeaderDirty = m_bPSHeaderDirty = m_bRSDirty = m_bFFDirty = m_bFFKeyDirty = true;
    m_bFFBlockValid = false;
    g_uiStageGen++;
    m_bStateDirty = m_bViewportDirty = m_bRTDirty = true;
    m_pAttrShader = nullptr;
}

// ---- samplers -----------------------------------------------------------------------------------------------------

static DkWrapMode WrapMode(DWORD d)
{
    switch (d)
    {
        case D3DTADDRESS_MIRROR: return DkWrapMode_MirroredRepeat;
        case D3DTADDRESS_CLAMP: return DkWrapMode_ClampToEdge;
        case D3DTADDRESS_MIRRORONCE: return DkWrapMode_MirrorClampToEdge;
        case D3DTADDRESS_BORDER: return DkWrapMode_ClampToBorder;
        default: return DkWrapMode_Repeat;
    }
}

uint32_t DDevice::GetSamplerId(uint32_t uiStage)
{
    if (m_auiSamplerIds[uiStage])
        return m_auiSamplerIds[uiStage] - 1;
    const DWORD* s = m_adwSS[uiStage];
    // Anisotropy is in the key: frames in flight keep their samplers.
    int iForcedAniso = GetAnisotropy();
    bool bForceAniso =
        iForcedAniso > 1 && s[D3DSAMP_MINFILTER] == D3DTEXF_LINEAR && s[D3DSAMP_MIPFILTER] != D3DTEXF_NONE;
    uint64_t uiKey = HashBytes(s + 1, 13 * sizeof(DWORD)) ^ (bForceAniso ? (uint64_t)iForcedAniso << 56 : 0);
    uint32_t uiId = 0;
    auto it = m_kSamplerIds.find(uiKey);
    if (it != m_kSamplerIds.end())
        uiId = it->second;
    else if (m_uiNextSamplerId >= kMaxSamplerDescriptors)
        VIBLIVION_DK_LOG_ONCE("deko3d: out of sampler descriptors (%u); new sampler states use the default",
                              kMaxSamplerDescriptors);
    else
    {
        DkSampler k;
        dkSamplerDefaults(&k);
        bool bAniso = s[D3DSAMP_MINFILTER] == D3DTEXF_ANISOTROPIC || s[D3DSAMP_MAGFILTER] == D3DTEXF_ANISOTROPIC;
        auto Filter = [](DWORD f) {
            return f == D3DTEXF_POINT || f == D3DTEXF_NONE ? DkFilter_Nearest : DkFilter_Linear;
        };
        k.magFilter = Filter(s[D3DSAMP_MAGFILTER]);
        k.minFilter = Filter(s[D3DSAMP_MINFILTER]);
        k.mipFilter = s[D3DSAMP_MIPFILTER] == D3DTEXF_LINEAR ? DkMipFilter_Linear : DkMipFilter_Nearest;
        k.wrapMode[0] = WrapMode(s[D3DSAMP_ADDRESSU]);
        k.wrapMode[1] = WrapMode(s[D3DSAMP_ADDRESSV]);
        k.wrapMode[2] = WrapMode(s[D3DSAMP_ADDRESSW]);
        k.lodBias = std::min(std::max(AsFloat(s[D3DSAMP_MIPMAPLODBIAS]), -15.0f), 15.0f);
        if (bAniso && s[D3DSAMP_MAXANISOTROPY] > 1)
            k.maxAnisotropy = (float)std::min<DWORD>(s[D3DSAMP_MAXANISOTROPY], 16);
        else if (bForceAniso)
            k.maxAnisotropy = (float)std::min(iForcedAniso, 16);
        k.lodClampMin = (float)s[D3DSAMP_MAXMIPLEVEL];
        k.lodClampMax = s[D3DSAMP_MIPFILTER] == D3DTEXF_NONE ? k.lodClampMin + 0.25f : 1000.0f;
        if (m_fDiagMaxLod >= 0.0f)
            k.lodClampMax = std::max(std::min(k.lodClampMax, m_fDiagMaxLod), k.lodClampMin);
        DWORD b = s[D3DSAMP_BORDERCOLOR];
        float afBorder[4];
        ColorToFloat(b, afBorder);
        for (int i = 0; i < 4; i++)
            k.borderColor[i].value_f = afBorder[i];
        DkSamplerDescriptor kDesc;
        dkSamplerDescriptorInitialize(&kDesc, &k);
        uiId = m_uiNextSamplerId++;
        memcpy(m_pFixedCpu + m_uiSamplerDescOff + uiId * sizeof(DkSamplerDescriptor), &kDesc, sizeof(kDesc));
        m_aDescWritten = true;
        m_kSamplerIds[uiKey] = uiId;
    }
    m_auiSamplerIds[uiStage] = uiId + 1;
    return uiId;
}

// ---- fixed function -----------------------------------------------------------------------------------------------

static DxsoSamplerType TexType(BaseTexture* p)
{
    if (!p)
        return DxsoSamplerType::None;
    switch (p->GetType())
    {
        case D3DRTYPE_CUBETEXTURE: return DxsoSamplerType::Cube;
        case D3DRTYPE_VOLUMETEXTURE: return DxsoSamplerType::Volume;
        default: return DxsoSamplerType::Tex2D;
    }
}

void DDevice::FillFFInputs(FFInputs& k, std::vector<D3DLIGHT9>& kLights)
{
    k.renderStates = m_adwRS;
    k.textureStages = m_adwTSS;
    k.world = &m_akTransforms[D3DTS_WORLD];
    k.view = &m_akTransforms[D3DTS_VIEW];
    k.projection = &m_akTransforms[D3DTS_PROJECTION];
    k.textureTransforms = &m_akTransforms[D3DTS_TEXTURE0];
    k.material = &m_kMaterial;
    kLights.clear();
    for (size_t i = 0; i < m_kLights.size() && kLights.size() < 8; i++)
        if (m_kLightEnabled[i])
            kLights.push_back(m_kLights[i]);
    k.lights = kLights.data();
    k.enabledLightCount = (uint32_t)kLights.size();
    k.vertexElements = m_pDecl ? m_pDecl->m_kElements.data() : 0;
    for (int i = 0; i < 8; i++)
        k.textureTypes[i] = TexType(m_apTextures[i]);
    k.viewport = m_kViewport;
    k.vertexShaderBound = m_pVS != 0;
}

const DDevice::FFShader* DDevice::GetFFShader(const FFInputs& kIn, bool bPixel)
{
    uint64_t h;
    FFVSKey kVS;
    FFPSKey kPS;
    if (bPixel)
    {
        vk::BuildFFPSKey(kIn, kPS);
        if (m_pLastFFPSHit && !memcmp(&kPS, &m_kLastFFPSKey, sizeof(kPS)))
            return m_pLastFFPSHit;
        h = HashBytes(&kPS, sizeof(kPS), 0x5053ull);
    }
    else
    {
        vk::BuildFFVSKey(kIn, kVS);
        if (m_pLastFFVSHit && !memcmp(&kVS, &m_kLastFFVSKey, sizeof(kVS)))
            return m_pLastFFVSHit;
        h = HashBytes(&kVS, sizeof(kVS), 0x5653ull);
    }
    const FFShader*& pHit = bPixel ? m_pLastFFPSHit : m_pLastFFVSHit;
    if (bPixel)
        m_kLastFFPSKey = kPS;
    else
        m_kLastFFVSKey = kVS;
    auto it = m_kFFShaders.find(h);
    if (it != m_kFFShaders.end())
        return pHit = &it->second;
    FFShader& f = m_kFFShaders[h];
    std::string kGlsl = bPixel ? vk::GenerateFFPixelShader(kPS, f.info) : vk::GenerateFFVertexShader(kVS, f.info);
    char acName[40];
    snprintf(acName, sizeof(acName), "%s_%016llx", bPixel ? "ffps" : "ffvs", (unsigned long long)h);
    f.shader = m_bShadersOk ? m_kShaders.Get(kGlsl, bPixel, acName) : nullptr;
    return pHit = &f;
}

// ---- engine shaders -----------------------------------------------------------------------------------------------

void DDevice::TranslateProgram(ShaderProgram& p)
{
    std::string kGlsl, kError;
    vk::DxsoOptions kOpt;
    kOpt.flatSelects = true;  // must match dksh_pack
    DxsoShaderInfo kInfo;
    if (!vk::TranslateDxso(p.code.data(), p.code.size(), kOpt, kGlsl, kInfo, kError))
    {
        Log("deko3d: shader translation failed: %s", kError.c_str());
        p.state.store(2, std::memory_order_release);
        return;
    }
    char acName[48];
    snprintf(acName, sizeof(acName), "%s_%016llx", p.pixel ? "ps" : "vs",
             (unsigned long long)HashBytes(p.code.data(), p.code.size() * 4));
    p.info = kInfo;
    p.shader = m_bShadersOk ? m_kShaders.Get(kGlsl, p.pixel, acName) : nullptr;
    p.state.store(p.shader ? 1 : 2, std::memory_order_release);
}

void DDevice::ShaderWorkerMain()
{
    std::unique_lock<std::mutex> kLock(m_kShaderMutex);
    for (;;)
    {
        m_kShaderCv.wait(kLock, [this] { return m_bShaderStop || !m_kShaderQueue.empty(); });
        if (m_bShaderStop)
            return;
        ShaderProgram* p = m_kShaderQueue.front();
        m_kShaderQueue.pop_front();
        m_pShaderBusy = p;
        kLock.unlock();
        TranslateProgram(*p);
        kLock.lock();
        m_pShaderBusy = nullptr;
        m_kShaderCv.notify_all();
    }
}

void DDevice::QueueShader(ShaderProgram& p)
{
    {
        std::lock_guard<std::mutex> kLock(m_kShaderMutex);
        if (!m_bShaderStop && m_kShaderWorker.joinable())
        {
            m_kShaderQueue.push_back(&p);
            m_kShaderCv.notify_all();
            return;
        }
    }
    TranslateProgram(p);
}

void DDevice::WaitShader(ShaderProgram& p)
{
    if (p.state.load(std::memory_order_acquire))
        return;
    std::unique_lock<std::mutex> kLock(m_kShaderMutex);
    auto it = std::find(m_kShaderQueue.begin(), m_kShaderQueue.end(), &p);
    if (it != m_kShaderQueue.end())
    {
        m_kShaderQueue.erase(it);
        kLock.unlock();
        TranslateProgram(p);
        return;
    }
    m_kShaderCv.wait(kLock, [&] { return p.state.load(std::memory_order_acquire) != 0 || m_pShaderBusy != &p; });
    if (!p.state.load(std::memory_order_acquire))
    {
        kLock.unlock();
        TranslateProgram(p);
    }
}

void DDevice::CancelShader(ShaderProgram& p)
{
    std::unique_lock<std::mutex> kLock(m_kShaderMutex);
    auto it = std::find(m_kShaderQueue.begin(), m_kShaderQueue.end(), &p);
    if (it != m_kShaderQueue.end())
        m_kShaderQueue.erase(it);
    m_kShaderCv.wait(kLock, [&] { return m_pShaderBusy != &p; });
}

template <class T> static HRESULT CreateDxsoShader(DDevice* d, const DWORD* pFunction, bool bPixel, T** pp)
{
    if (!pFunction || !pp)
        return D3DERR_INVALIDCALL;
    size_t n = vk::DxsoLength((const uint32_t*)pFunction, 1 << 20);
    if (!n)
        return D3DERR_INVALIDCALL;
    T* p = new T();
    p->m_pDevice = d;
    d->AddRef();
    p->m_kProg.code.assign((const uint32_t*)pFunction, (const uint32_t*)pFunction + n);
    p->m_kProg.pixel = bPixel;
    d->QueueShader(p->m_kProg);
    *pp = p;
    return D3D_OK;
}

HRESULT DDevice::CreateVertexShader(const DWORD* pFunction, VertexShader** pp)
{
    DVertexShader* p = 0;
    HRESULT hr = CreateDxsoShader(this, pFunction, false, &p);
    if (pp)
        *pp = p;
    return hr;
}

HRESULT DDevice::CreatePixelShader(const DWORD* pFunction, PixelShader** pp)
{
    DPixelShader* p = 0;
    HRESULT hr = CreateDxsoShader(this, pFunction, true, &p);
    if (pp)
        *pp = p;
    return hr;
}

DVertexShader::~DVertexShader()
{
    m_pDevice->CancelShader(m_kProg);
    m_pDevice->Release();
}

DPixelShader::~DPixelShader()
{
    m_pDevice->CancelShader(m_kProg);
    m_pDevice->Release();
}

HRESULT DVertexShader::GetFunction(void* pData, UINT* pSize)
{
    if (!pSize)
        return D3DERR_INVALIDCALL;
    if (pData)
        memcpy(pData, m_kProg.code.data(), std::min<size_t>(*pSize, m_kProg.code.size() * 4));
    *pSize = (UINT)m_kProg.code.size() * 4;
    return D3D_OK;
}

HRESULT DPixelShader::GetFunction(void* pData, UINT* pSize)
{
    if (!pSize)
        return D3DERR_INVALIDCALL;
    if (pData)
        memcpy(pData, m_kProg.code.data(), std::min<size_t>(*pSize, m_kProg.code.size() * 4));
    *pSize = (UINT)m_kProg.code.size() * 4;
    return D3D_OK;
}

// ---- matrices -----------------------------------------------------------------------------------------------------

static void MatMul(const float* a, const float* b, float* o)  // row-major 4x4, o = a * b
{
    float r[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r[i * 4 + j] = a[i * 4 + 0] * b[0 * 4 + j] + a[i * 4 + 1] * b[1 * 4 + j] + a[i * 4 + 2] * b[2 * 4 + j] +
                           a[i * 4 + 3] * b[3 * 4 + j];
    memcpy(o, r, sizeof(r));
}

static bool MatInvert(const float* m, float* o)
{
    float inv[16];
    inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] +
             m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] -
             m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] +
             m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] -
              m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] -
             m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] +
             m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] -
             m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] +
              m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] +
             m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] -
             m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] +
              m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] -
              m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] -
             m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] +
             m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] -
              m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] -
              m[8] * m[2] * m[5];
    float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (det == 0.0f)
        return false;
    det = 1.0f / det;
    for (int i = 0; i < 16; i++)
        o[i] = inv[i] * det;
    return true;
}

// ---- state translation --------------------------------------------------------------------------------------------

static DkBlendFactor BlendFactor(DWORD d, bool bNoDstAlpha)
{
    switch (d)
    {
        case D3DBLEND_ZERO: return DkBlendFactor_Zero;
        case D3DBLEND_ONE: return DkBlendFactor_One;
        case D3DBLEND_SRCCOLOR: return DkBlendFactor_SrcColor;
        case D3DBLEND_INVSRCCOLOR: return DkBlendFactor_InvSrcColor;
        case D3DBLEND_SRCALPHA: return DkBlendFactor_SrcAlpha;
        case D3DBLEND_INVSRCALPHA: return DkBlendFactor_InvSrcAlpha;
        case D3DBLEND_DESTALPHA: return bNoDstAlpha ? DkBlendFactor_One : DkBlendFactor_DstAlpha;
        case D3DBLEND_INVDESTALPHA: return bNoDstAlpha ? DkBlendFactor_Zero : DkBlendFactor_InvDstAlpha;
        case D3DBLEND_DESTCOLOR: return DkBlendFactor_DstColor;
        case D3DBLEND_INVDESTCOLOR: return DkBlendFactor_InvDstColor;
        case D3DBLEND_SRCALPHASAT: return DkBlendFactor_SrcAlphaSaturate;
        case D3DBLEND_BLENDFACTOR: return DkBlendFactor_ConstColor;
        case D3DBLEND_INVBLENDFACTOR: return DkBlendFactor_InvConstColor;
        default: return DkBlendFactor_One;
    }
}

static void ResolveBlend(DWORD src, DWORD dst, DkBlendFactor& s, DkBlendFactor& d, bool bNoDstAlpha)
{
    if (src == D3DBLEND_BOTHSRCALPHA)
    {
        s = DkBlendFactor_SrcAlpha;
        d = DkBlendFactor_InvSrcAlpha;
        return;
    }
    if (src == D3DBLEND_BOTHINVSRCALPHA)
    {
        s = DkBlendFactor_InvSrcAlpha;
        d = DkBlendFactor_SrcAlpha;
        return;
    }
    s = BlendFactor(src, bNoDstAlpha);
    d = BlendFactor(dst, bNoDstAlpha);
}

static DkBlendOp BlendOp(DWORD d)
{
    switch (d)
    {
        case D3DBLENDOP_SUBTRACT: return DkBlendOp_Sub;
        case D3DBLENDOP_REVSUBTRACT: return DkBlendOp_RevSub;
        case D3DBLENDOP_MIN: return DkBlendOp_Min;
        case D3DBLENDOP_MAX: return DkBlendOp_Max;
        default: return DkBlendOp_Add;
    }
}

// D3DCMPFUNC and D3DSTENCILOP have deko3d's values.
static DkCompareOp CompareOp(DWORD d) { return (d >= 1 && d <= 8) ? (DkCompareOp)d : DkCompareOp_Always; }

static DkStencilOp StencilOp(DWORD d) { return (d >= 1 && d <= 8) ? (DkStencilOp)d : DkStencilOp_Keep; }

static DkPrimitive Primitive(D3DPRIMITIVETYPE e)
{
    switch (e)
    {
        case D3DPT_POINTLIST: return DkPrimitive_Points;
        case D3DPT_LINELIST: return DkPrimitive_Lines;
        case D3DPT_LINESTRIP: return DkPrimitive_LineStrip;
        case D3DPT_TRIANGLESTRIP: return DkPrimitive_TriangleStrip;
        case D3DPT_TRIANGLEFAN: return DkPrimitive_TriangleFan;
        default: return DkPrimitive_Triangles;
    }
}

static uint32_t VertexCount(D3DPRIMITIVETYPE e, UINT n)
{
    switch (e)
    {
        case D3DPT_POINTLIST: return n;
        case D3DPT_LINELIST: return n * 2;
        case D3DPT_LINESTRIP: return n + 1;
        case D3DPT_TRIANGLESTRIP:
        case D3DPT_TRIANGLEFAN: return n + 2;
        default: return n * 3;
    }
}

struct AttribFormat
{
    DkVtxAttribSize size;
    DkVtxAttribType type;
    bool bgra;
};
static const AttribFormat kAttribFormats[17] = {
    {DkVtxAttribSize_1x32, DkVtxAttribType_Float, false},  // FLOAT1
    {DkVtxAttribSize_2x32, DkVtxAttribType_Float, false},  // FLOAT2
    {DkVtxAttribSize_3x32, DkVtxAttribType_Float, false},  // FLOAT3
    {DkVtxAttribSize_4x32, DkVtxAttribType_Float, false},  // FLOAT4
    {DkVtxAttribSize_4x8, DkVtxAttribType_Unorm, true},  // D3DCOLOR
    {DkVtxAttribSize_4x8, DkVtxAttribType_Uscaled, false},  // UBYTE4
    {DkVtxAttribSize_2x16, DkVtxAttribType_Sscaled, false},  // SHORT2
    {DkVtxAttribSize_4x16, DkVtxAttribType_Sscaled, false},  // SHORT4
    {DkVtxAttribSize_4x8, DkVtxAttribType_Unorm, false},  // UBYTE4N
    {DkVtxAttribSize_2x16, DkVtxAttribType_Snorm, false},  // SHORT2N
    {DkVtxAttribSize_4x16, DkVtxAttribType_Snorm, false},  // SHORT4N
    {DkVtxAttribSize_2x16, DkVtxAttribType_Unorm, false},  // USHORT2N
    {DkVtxAttribSize_4x16, DkVtxAttribType_Unorm, false},  // USHORT4N
    {DkVtxAttribSize_10_10_10_2, DkVtxAttribType_Uscaled, false},  // UDEC3
    {DkVtxAttribSize_10_10_10_2, DkVtxAttribType_Snorm, false},  // DEC3N
    {DkVtxAttribSize_2x16, DkVtxAttribType_Float, false},  // FLOAT16_2
    {DkVtxAttribSize_4x16, DkVtxAttribType_Float, false},  // FLOAT16_4
};

static DkVtxAttribState NullAttrib()
{
    DkVtxAttribState a;
    memset(&a, 0, sizeof(a));
    a.bufferId = kNullStream;
    a.size = DkVtxAttribSize_4x32;
    a.type = DkVtxAttribType_Float;
    return a;
}

void DDevice::BuildAttribs(const DxsoShaderInfo& kInfo)
{
    m_uiAttrCount = 0;
    m_uiAttrStreams = 0;
    for (const vk::DxsoVertexInput& in : kInfo.vsInputs)
        if (in.reg < 16)
            m_uiAttrCount = std::max(m_uiAttrCount, in.reg + 1);
    for (uint32_t i = 0; i < m_uiAttrCount; i++)
        m_akAttrs[i] = NullAttrib();
    bool bNull = false;
    for (const vk::DxsoVertexInput& in : kInfo.vsInputs)
    {
        if (in.reg >= 16)
            continue;
        const D3DVERTEXELEMENT9* pFound = 0;
        for (const D3DVERTEXELEMENT9& e : m_pDecl->m_kElements)
            if (e.Stream != 0xFF && e.Usage == in.usage && e.UsageIndex == in.usageIndex)
            {
                pFound = &e;
                break;
            }
        if (!pFound && in.usage == D3DDECLUSAGE_POSITION)
            for (const D3DVERTEXELEMENT9& e : m_pDecl->m_kElements)
                if (e.Stream != 0xFF && e.Usage == D3DDECLUSAGE_POSITIONT && e.UsageIndex == in.usageIndex)
                {
                    pFound = &e;
                    break;
                }
        if (!pFound || pFound->Type > D3DDECLTYPE_FLOAT16_4 || pFound->Stream >= kNullStream)
        {
            if (pFound && pFound->Stream >= kNullStream)
                VIBLIVION_DK_LOG_ONCE("deko3d: vertex stream %u is not supported (reads 0, 0, 0, 1)", pFound->Stream);
            bNull = true;
            continue;
        }
        DkVtxAttribState& a = m_akAttrs[in.reg];
        const AttribFormat& f = kAttribFormats[pFound->Type];
        a.bufferId = pFound->Stream;
        a.offset = pFound->Offset;
        a.size = f.size;
        a.type = f.type;
        a.isBgra = f.bgra;
        m_uiAttrStreams |= 1u << pFound->Stream;
    }
    for (uint32_t i = 0; i < m_uiAttrCount; i++)
        if (m_akAttrs[i].bufferId == kNullStream)
            bNull = true;
    if (bNull)
        m_uiAttrStreams |= 1u << kNullStream;
}

// ---- draws --------------------------------------------------------------------------------------------------------

bool DDevice::PrepareDraw(D3DPRIMITIVETYPE eType)
{
    (void)eType;
    if (!m_pDecl)
    {
        if (!m_bLoggedNoDecl)
            Log("deko3d: draw without a vertex declaration skipped");
        m_bLoggedNoDecl = true;
        m_auiSkips[SKIP_DECL]++;
        return false;
    }
    DkCmdBuf c = Main();
    if (const int iAniso = GetAnisotropy(); iAniso != m_iSamplerAniso)
    {
        m_iSamplerAniso = iAniso;
        memset(m_auiSamplerIds, 0, sizeof(m_auiSamplerIds));
        g_uiStageGen++;
    }
    if (m_uiDiagNoCache & 1)
        m_bEmitAll = m_bRTDirty = m_bStateDirty = m_bViewportDirty = true;
    if (m_uiDiagNoCache & 2)
    {
        memset(m_auiVSDirty, 0xFF, sizeof(m_auiVSDirty));
        memset(m_auiPSDirty, 0xFF, sizeof(m_auiPSDirty));
        m_bVSHeaderDirty = m_bPSHeaderDirty = m_bRSDirty = m_bFFDirty = m_bFFKeyDirty = true;
        m_bFFBlockValid = false;
    }
    bool bFF = !m_pVS || !m_pPS;
    FFInputs kFF;
    bool bFFFilled = false;
    if (bFF && (m_bFFKeyDirty || !m_pFFVS || !m_pFFPS))
    {
        FillFFInputs(kFF, m_kFFLights);
        bFFFilled = true;
        if (m_kFFShaders.size() >= kMaxFFShaders)
        {
            m_kFFShaders.clear();  // the library owns the DkShaders
            m_pLastFFVSHit = m_pLastFFPSHit = nullptr;
            g_uiStageGen++;
        }
        m_pFFVS = GetFFShader(kFF, false);
        m_pFFPS = GetFFShader(kFF, true);
        m_bFFKeyDirty = false;
    }
    const DkShader* pVS;
    const DkShader* pPS;
    const DxsoShaderInfo* pVSInfo;
    const DxsoShaderInfo* pPSInfo;
    if (m_pVS)
    {
        WaitShader(m_pVS->m_kProg);
        pVS = m_pVS->m_kProg.shader;
        pVSInfo = &m_pVS->m_kProg.info;
    }
    else
    {
        pVS = m_pFFVS->shader;
        pVSInfo = &m_pFFVS->info;
    }
    if (m_pPS)
    {
        WaitShader(m_pPS->m_kProg);
        pPS = m_pPS->m_kProg.shader;
        pPSInfo = &m_pPS->m_kProg.info;
    }
    else
    {
        pPS = m_pFFPS->shader;
        pPSInfo = &m_pFFPS->info;
    }
    if (!pVS || !pPS)
    {
        m_auiSkips[pVS ? SKIP_PS : SKIP_VS]++;
        return false;
    }

    EnterDraw();
    if (m_bRTDirty)
        BindRenderTargets();

    if (m_bEmitAll || pVS != m_apBoundShader[0] || pPS != m_apBoundShader[1])
    {
        const DkShader* apShaders[2] = {pVS, pPS};
        dkCmdBufBindShaders(c, DkStageFlag_GraphicsMask, apShaders, 2);
        m_apBoundShader[0] = pVS;
        m_apBoundShader[1] = pPS;
    }

    uint32_t uiRTW = m_apRT[0] ? m_apRT[0]->Width() : (m_pDS ? m_pDS->Width() : 1);
    uint32_t uiRTH = m_apRT[0] ? m_apRT[0]->Height() : (m_pDS ? m_pDS->Height() : 1);
    if (m_bStateDirty || m_bEmitAll)
    {
        const DWORD* rs = m_adwRS;
        bool bDS = m_pDS && m_pDS->m_pStorage->hasImage;
        const FormatInfo* pDSFmt = bDS ? m_pDS->m_pStorage->fmt : nullptr;
        bool bNoDstAlpha = m_apRT[0] && m_apRT[0]->m_pStorage->d3dFormat == D3DFMT_X8R8G8B8;

        DkRasterizerState kRaster;
        memset(&kRaster, 0, sizeof(kRaster));
        dkRasterizerStateDefaults(&kRaster);
        DWORD dwCull = rs[D3DRS_CULLMODE];
        kRaster.cullMode = dwCull == D3DCULL_CW ? DkFace_Front : dwCull == D3DCULL_CCW ? DkFace_Back : DkFace_None;
        kRaster.frontFace = DkFrontFace_CW;
        DkPolygonMode eFill = rs[D3DRS_FILLMODE] == D3DFILL_WIREFRAME ? DkPolygonMode_Line
                              : rs[D3DRS_FILLMODE] == D3DFILL_POINT   ? DkPolygonMode_Point
                                                                      : DkPolygonMode_Fill;
        kRaster.polygonModeFront = kRaster.polygonModeBack = eFill;
        kRaster.provokingVertex = DkProvokingVertex_First;
        // D3DRS_CLIPPING off: depth clamp is the nearest equivalent.
        kRaster.depthClampEnable = m_bDiagDepthClamp || !rs[D3DRS_CLIPPING];
        float fBiasScale = pDSFmt && pDSFmt->dk == DkImageFormat_Z16 ? 65535.0f : 16777215.0f;
        float afBias[2] = {AsFloat(rs[D3DRS_DEPTHBIAS]) * fBiasScale, AsFloat(rs[D3DRS_SLOPESCALEDEPTHBIAS])};
        kRaster.depthBiasEnableMask = (afBias[0] != 0.0f || afBias[1] != 0.0f) ? 7 : 0;
        if (m_bEmitAll || memcmp(&kRaster, &m_kLastRaster, sizeof(kRaster)))
        {
            dkCmdBufBindRasterizerState(c, &kRaster);
            m_kLastRaster = kRaster;
        }
        if (m_bEmitAll || memcmp(afBias, m_afLastBias, sizeof(afBias)))
        {
            dkCmdBufSetDepthBias(c, afBias[0], 0.0f, afBias[1]);
            memcpy(m_afLastBias, afBias, sizeof(afBias));
        }

        DkDepthStencilState kDS;
        memset(&kDS, 0, sizeof(kDS));
        bool bDepth = rs[D3DRS_ZENABLE] != D3DZB_FALSE && bDS;
        kDS.depthTestEnable = bDepth;
        kDS.depthWriteEnable = bDepth && rs[D3DRS_ZWRITEENABLE];
        kDS.depthCompareOp = CompareOp(rs[D3DRS_ZFUNC]);
        if (bDepth && m_bZcull && !m_bZcullGreaterLogged &&
            (rs[D3DRS_ZFUNC] == D3DCMP_GREATER || rs[D3DRS_ZFUNC] == D3DCMP_GREATEREQUAL))
        {
            // Zcull stays LESS, as in NVK: the hardware reconciles them.
            m_bZcullGreaterLogged = true;
            Log("deko3d: a draw depth-tests GREATER with zcull set for LESS");
        }
        kDS.stencilTestEnable = rs[D3DRS_STENCILENABLE] && pDSFmt && pDSFmt->stencil;
        kDS.stencilFrontFailOp = StencilOp(rs[D3DRS_STENCILFAIL]);
        kDS.stencilFrontPassOp = StencilOp(rs[D3DRS_STENCILPASS]);
        kDS.stencilFrontDepthFailOp = StencilOp(rs[D3DRS_STENCILZFAIL]);
        kDS.stencilFrontCompareOp = CompareOp(rs[D3DRS_STENCILFUNC]);
        bool bTwoSided = rs[D3DRS_TWOSIDEDSTENCILMODE] != 0;
        kDS.stencilBackFailOp = bTwoSided ? StencilOp(rs[D3DRS_CCW_STENCILFAIL]) : kDS.stencilFrontFailOp;
        kDS.stencilBackPassOp = bTwoSided ? StencilOp(rs[D3DRS_CCW_STENCILPASS]) : kDS.stencilFrontPassOp;
        kDS.stencilBackDepthFailOp = bTwoSided ? StencilOp(rs[D3DRS_CCW_STENCILZFAIL]) : kDS.stencilFrontDepthFailOp;
        kDS.stencilBackCompareOp = bTwoSided ? CompareOp(rs[D3DRS_CCW_STENCILFUNC]) : kDS.stencilFrontCompareOp;
        if (m_bEmitAll || memcmp(&kDS, &m_kLastDS, sizeof(kDS)))
        {
            dkCmdBufBindDepthStencilState(c, &kDS);
            m_kLastDS = kDS;
        }
        uint32_t auiStencil[3] = {rs[D3DRS_STENCILWRITEMASK] & 0xFF, rs[D3DRS_STENCILREF] & 0xFF,
                                  rs[D3DRS_STENCILMASK] & 0xFF};
        if (m_bEmitAll || memcmp(auiStencil, m_auiLastStencil, sizeof(auiStencil)))
        {
            dkCmdBufSetStencil(c, DkFace_FrontAndBack, (uint8_t)auiStencil[0], (uint8_t)auiStencil[1],
                               (uint8_t)auiStencil[2]);
            memcpy(m_auiLastStencil, auiStencil, sizeof(auiStencil));
        }

        // D3D9 compares round(a * 255): offset the float reference half a step.
        DkColorState kColor;
        memset(&kColor, 0, sizeof(kColor));
        dkColorStateDefaults(&kColor);
        kColor.blendEnableMask = rs[D3DRS_ALPHABLENDENABLE] ? 0xF : 0;
        float fRef = (float)(rs[D3DRS_ALPHAREF] & 0xFF);
        DkCompareOp eAlpha = DkCompareOp_Always;
        if (rs[D3DRS_ALPHATESTENABLE])
            switch (rs[D3DRS_ALPHAFUNC])
            {
                case D3DCMP_NEVER: eAlpha = DkCompareOp_Never; break;
                case D3DCMP_LESS:
                    eAlpha = DkCompareOp_Less;
                    fRef -= 0.5f;
                    break;
                case D3DCMP_LESSEQUAL:
                    eAlpha = DkCompareOp_Less;
                    fRef += 0.5f;
                    break;
                case D3DCMP_GREATER:
                    eAlpha = DkCompareOp_Gequal;
                    fRef += 0.5f;
                    break;
                case D3DCMP_GREATEREQUAL:
                    eAlpha = DkCompareOp_Gequal;
                    fRef -= 0.5f;
                    break;
                case D3DCMP_EQUAL:
                    eAlpha = DkCompareOp_Equal;  // inexact with one float reference; rare
                    break;
                case D3DCMP_NOTEQUAL: eAlpha = DkCompareOp_NotEqual; break;
                default: break;
            }
        kColor.alphaCompareOp = eAlpha;
        if (m_bEmitAll || memcmp(&kColor, &m_kLastColor, sizeof(kColor)))
        {
            dkCmdBufBindColorState(c, &kColor);
            m_kLastColor = kColor;
        }
        fRef /= 255.0f;
        if (eAlpha != DkCompareOp_Always && (m_bEmitAll || fRef != m_fLastAlphaRef))
        {
            dkCmdBufSetAlphaRef(c, fRef);
            m_fLastAlphaRef = fRef;
        }

        m_uiRSWriteMask = (rs[D3DRS_COLORWRITEENABLE] & 0xF) | ((rs[D3DRS_COLORWRITEENABLE1] & 0xF) << 4) |
                          ((rs[D3DRS_COLORWRITEENABLE2] & 0xF) << 8) | ((rs[D3DRS_COLORWRITEENABLE3] & 0xF) << 12);

        if (rs[D3DRS_ALPHABLENDENABLE])
        {
            DkBlendState kBlend;
            memset(&kBlend, 0, sizeof(kBlend));
            DkBlendFactor s, d;
            ResolveBlend(rs[D3DRS_SRCBLEND], rs[D3DRS_DESTBLEND], s, d, bNoDstAlpha);
            kBlend.srcColorBlendFactor = s;
            kBlend.dstColorBlendFactor = d;
            kBlend.colorBlendOp = BlendOp(rs[D3DRS_BLENDOP]);
            if (rs[D3DRS_SEPARATEALPHABLENDENABLE])
            {
                ResolveBlend(rs[D3DRS_SRCBLENDALPHA], rs[D3DRS_DESTBLENDALPHA], s, d, bNoDstAlpha);
                kBlend.alphaBlendOp = BlendOp(rs[D3DRS_BLENDOPALPHA]);
            }
            else
                kBlend.alphaBlendOp = kBlend.colorBlendOp;
            kBlend.srcAlphaBlendFactor = s;
            kBlend.dstAlphaBlendFactor = d;
            if (m_bEmitAll || memcmp(&kBlend, &m_kLastBlend, sizeof(kBlend)))
            {
                DkBlendState akBlend[kMaxRenderTargets] = {kBlend, kBlend, kBlend, kBlend};
                dkCmdBufBindBlendStates(c, 0, akBlend, kMaxRenderTargets);
                m_kLastBlend = kBlend;
            }
            float afConst[4];
            ColorToFloat(rs[D3DRS_BLENDFACTOR], afConst);
            if (m_bEmitAll || memcmp(afConst, m_afLastBlendConst, sizeof(afConst)))
            {
                dkCmdBufSetBlendConst(c, afConst[0], afConst[1], afConst[2], afConst[3]);
                memcpy(m_afLastBlendConst, afConst, sizeof(afConst));
            }
        }

        DkScissor kSc = {0, 0, uiRTW, uiRTH};
        if (rs[D3DRS_SCISSORTESTENABLE])
        {
            LONG x0 = std::max<LONG>(0, m_kScissor.left), y0 = std::max<LONG>(0, m_kScissor.top);
            LONG x1 = std::min<LONG>((LONG)uiRTW, m_kScissor.right),
                 y1 = std::min<LONG>((LONG)uiRTH, m_kScissor.bottom);
            kSc = {(uint32_t)x0, (uint32_t)y0, (uint32_t)std::max<LONG>(0, x1 - x0),
                   (uint32_t)std::max<LONG>(0, y1 - y0)};
        }
        EmitScissor(kSc);
        m_bStateDirty = false;
    }
    {
        // Maxwell stores stale registers to targets the shader leaves unwritten.
        static const uint16_t kMasks[16] = {0x0000, 0x000F, 0x00F0, 0x00FF, 0x0F00, 0x0F0F, 0x0FF0, 0x0FFF,
                                            0xF000, 0xF00F, 0xF0F0, 0xF0FF, 0xFF00, 0xFF0F, 0xFFF0, 0xFFFF};
        DkColorWriteState kWrite;
        kWrite.masks = m_uiRSWriteMask & kMasks[pPSInfo->outputMask & 0xF];
        if (m_bEmitAll || kWrite.masks != m_kLastWrite.masks)
        {
            dkCmdBufBindColorWriteState(c, &kWrite);
            m_kLastWrite = kWrite;
        }
    }
    if (m_bViewportDirty || m_bEmitAll)
    {
        // Aggregate init: near and far are macros here (DkCommon.h).
        float fNear = std::min(std::max(m_kViewport.MinZ, 0.0f), 1.0f);
        float fFar = std::min(std::max(m_kViewport.MaxZ, fNear), 1.0f);
        DkViewport kVp = {(float)m_kViewport.X + 0.5f,
                          (float)m_kViewport.Y + 0.5f,
                          (float)m_kViewport.Width,
                          (float)m_kViewport.Height,
                          fNear,
                          fFar};
        if (m_bEmitAll || memcmp(&kVp, &m_kLastViewport, sizeof(kVp)))
        {
            dkCmdBufSetViewports(c, 0, &kVp, 1);
            m_kLastViewport = kVp;
        }
        m_bViewportDirty = false;
    }

    DkGpuAddr uiVS = m_uiFixedGpu + m_uiVSConstOff, uiPS = m_uiFixedGpu + m_uiPSConstOff;
    if (m_pTrace)
    {
        auto Pushes = [this](const char* pTag, const float(*pRegs)[4], const uint64_t* pDirty, uint32_t uiLimit) {
            for (uint32_t r = 0; r < std::min(uiLimit, 8u); r++)
                if ((pDirty[0] >> r) & 1)
                {
                    uint32_t w[4];
                    memcpy(w, pRegs[r], 16);
                    Trace("P %s c%u off %u size 16 %08x %08x %08x %08x", pTag, r, kConstHeaderBytes + r * 16, w[0],
                          w[1], w[2], w[3]);
                }
        };
        Pushes("vs", m_afVSConstF, m_auiVSDirty, pVSInfo->floatConstCount);
        Pushes("ps", m_afPSConstF, m_auiPSDirty, pPSInfo->floatConstCount);
    }
    if (m_bVSHeaderDirty)
    {
        uint8_t ac[kConstHeaderBytes] = {};
        memcpy(ac, m_aiVSConstI, 256);
        memcpy(ac + 256, &m_uiVSConstB, 4);
        PushConstants(c, uiVS, m_uiVSConstSize, 0, kConstHeaderBytes, ac);
        m_bVSHeaderDirty = false;
    }
    PushDirtyRegs(c, uiVS, m_uiVSConstSize, m_afVSConstF, m_auiVSDirty, std::min(pVSInfo->floatConstCount, 256u));
    if (m_bPSHeaderDirty)
    {
        uint8_t ac[kConstHeaderBytes] = {};
        memcpy(ac, m_aiPSConstI, 256);
        memcpy(ac + 256, &m_uiPSConstB, 4);
        PushConstants(c, uiPS, m_uiPSConstSize, 0, kConstHeaderBytes, ac);
        m_bPSHeaderDirty = false;
    }
    PushDirtyRegs(c, uiPS, m_uiPSConstSize, m_afPSConstF, m_auiPSDirty, std::min(pPSInfo->floatConstCount, 224u));
    bool bFFClip = !m_pVS;
    if (m_bRSDirty || bFFClip != m_bLastFFClip)
    {
        RenderStateBlock rs;
        memset(&rs, 0, sizeof(rs));
        ColorToFloat(m_adwRS[D3DRS_FOGCOLOR], rs.fogColor);
        float fStart = AsFloat(m_adwRS[D3DRS_FOGSTART]), fEnd = AsFloat(m_adwRS[D3DRS_FOGEND]);
        rs.fogParams[0] = fStart;
        rs.fogParams[1] = fEnd;
        rs.fogParams[2] = AsFloat(m_adwRS[D3DRS_FOGDENSITY]);
        rs.fogParams[3] = fEnd != fStart ? 1.0f / (fEnd - fStart) : 0.0f;
        rs.fogModes[0] = m_adwRS[D3DRS_FOGENABLE] ? 1 : 0;
        rs.fogModes[1] = (int32_t)m_adwRS[D3DRS_FOGTABLEMODE];
        rs.fogModes[2] = (int32_t)m_adwRS[D3DRS_FOGVERTEXMODE];
        rs.fogModes[3] = m_adwRS[D3DRS_RANGEFOGENABLE] ? 1 : 0;
        rs.alphaRef[0] = (m_adwRS[D3DRS_ALPHAREF] & 0xFF) / 255.0f;
        rs.miscI[0] = m_adwRS[D3DRS_ALPHATESTENABLE] ? (int32_t)m_adwRS[D3DRS_ALPHAFUNC] : D3DCMP_ALWAYS;
        rs.miscI[1] = (int32_t)(m_adwRS[D3DRS_CLIPPLANEENABLE] & 0x3F);
        float afInvVP[16];
        bool bInv = false;
        if (bFFClip && rs.miscI[1])
        {
            // Clip planes are in world space, the shader tests clip space.
            float afVP[16];
            MatMul(&m_akTransforms[D3DTS_VIEW]._11, &m_akTransforms[D3DTS_PROJECTION]._11, afVP);
            bInv = MatInvert(afVP, afInvVP);
        }
        for (int i = 0; i < 6; i++)
        {
            const float* p = m_aafClipPlanes[i];
            if (bInv)
                for (int j = 0; j < 4; j++)
                    rs.clipPlanes[i][j] = afInvVP[j * 4 + 0] * p[0] + afInvVP[j * 4 + 1] * p[1] +
                                          afInvVP[j * 4 + 2] * p[2] + afInvVP[j * 4 + 3] * p[3];
            else
                memcpy(rs.clipPlanes[i], p, 16);
        }
        for (int i = 0; i < 8; i++)
        {
            rs.bumpEnvMat[i][0] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVMAT00]);
            rs.bumpEnvMat[i][1] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVMAT01]);
            rs.bumpEnvMat[i][2] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVMAT10]);
            rs.bumpEnvMat[i][3] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVMAT11]);
            rs.bumpEnvLum[i][0] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVLSCALE]);
            rs.bumpEnvLum[i][1] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVLOFFSET]);
        }
        PushConstants(c, m_uiFixedGpu + m_uiRSOff, m_uiRSSize, 0, sizeof(rs), &rs);
        m_bRSDirty = false;
        m_bLastFFClip = bFFClip;
    }
    if (bFF && m_bFFDirty)
    {
        if (!bFFFilled)
            FillFFInputs(kFF, m_kFFLights);
        FFStateBlock kBlock;
        vk::FillFFStateBlock(kFF, kBlock);
        PushChanged(c, m_uiFixedGpu + m_uiFFOff, m_uiFFSize, (const uint8_t*)&kBlock, (uint8_t*)&m_kLastFFBlock,
                    sizeof(kBlock), !m_bFFBlockValid);
        m_bFFBlockValid = true;
        m_bFFDirty = false;
    }

    auto BindStage = [&](const DxsoShaderInfo& info, uint32_t uiBase, uint32_t uiCount, int iStage) {
        StageBindKey& k = m_akStageBindKey[iStage];
        if (!m_bEmitAll && k.gen == g_uiStageGen && k.serial == m_kMain.serial && k.mask == info.samplerMask &&
            !memcmp(k.types, info.samplers, sizeof(k.types)))
            return;
        k.gen = g_uiStageGen;
        k.serial = m_kMain.serial;
        k.mask = info.samplerMask;
        memcpy(k.types, info.samplers, sizeof(k.types));
        DkResHandle akHandles[16];
        uint32_t uiValid = 0;
        for (uint32_t uiBits = info.samplerMask & ((1u << uiCount) - 1); uiBits; uiBits &= uiBits - 1)
        {
            uint32_t i = (uint32_t)__builtin_ctz(uiBits);
            uint32_t uiStage = uiBase + i;
            DxsoSamplerType eWant =
                info.samplers[i] == DxsoSamplerType::None ? DxsoSamplerType::Tex2D : info.samplers[i];
            TexStorage* s = StorageOf(m_apTextures[uiStage]);
            bool bOk = s && s->hasImage && s->imageId && TexType(m_apTextures[uiStage]) == eWant;
            if (bOk)
            {
                for (DSurface* rt : m_apRT)
                    if (rt && rt->m_pStorage == s)
                        bOk = false;  // feedback loop: sample the dummy
                if (m_pDS && m_pDS->m_pStorage == s)
                    bOk = false;
            }
            if (!bOk)
                s = eWant == DxsoSamplerType::Cube     ? &m_kDummyCube
                    : eWant == DxsoSamplerType::Volume ? &m_kDummy3D
                                                       : &m_kDummy2D;
            s->Touch(m_kMain.serial);
            akHandles[i] = dkMakeTextureHandle(s->imageId, GetSamplerId(uiStage));
            uiValid |= 1u << i;
        }
        DkResHandle* pBound = m_akBoundTex[iStage];
        for (uint32_t i = 0; i < uiCount;)
        {
            bool bChanged =
                (uiValid & (1u << i)) && (!(m_auiBoundTexValid[iStage] & (1u << i)) || pBound[i] != akHandles[i]);
            if (!bChanged)
            {
                i++;
                continue;
            }
            uint32_t e = i;
            while (e < uiCount && (uiValid & (1u << e)) &&
                   (!(m_auiBoundTexValid[iStage] & (1u << e)) || pBound[e] != akHandles[e]))
            {
                pBound[e] = akHandles[e];
                e++;
            }
            dkCmdBufBindTextures(c, iStage == 0 ? DkStage_Fragment : DkStage_Vertex, i, akHandles + i, e - i);
            m_auiBoundTexValid[iStage] |= ((1u << (e - i)) - 1) << i;
            i = e;
        }
    };
    BindStage(*pPSInfo, 0, 16, 0);
    BindStage(*pVSInfo, 16, 4, 1);

    if (m_pAttrShader != pVS || m_uiAttrDeclHash != m_pDecl->m_uiHash)
    {
        BuildAttribs(*pVSInfo);
        m_pAttrShader = pVS;
        m_uiAttrDeclHash = m_pDecl->m_uiHash;
    }
    if (m_bEmitAll || m_uiAttrCount != m_uiBoundAttribCount ||
        memcmp(m_akAttrs, m_akBoundAttribs, m_uiAttrCount * sizeof(DkVtxAttribState)))
    {
        if (m_uiAttrCount)
            dkCmdBufBindVtxAttribState(c, m_akAttrs, m_uiAttrCount);
        memcpy(m_akBoundAttribs, m_akAttrs, m_uiAttrCount * sizeof(DkVtxAttribState));
        m_uiBoundAttribCount = m_uiAttrCount;
    }
    return true;
}

void DDevice::DoDraw(D3DPRIMITIVETYPE eType, uint32_t uiCount, uint32_t uiFirst, int32_t iBaseVertex, bool bIndexed,
                     DkGpuAddr uiUPAddr, uint32_t uiUPSize, UINT uiUPStride)
{
    MarkRenderThread();
    if (!uiCount)
    {
        m_auiSkips[SKIP_EMPTY]++;
        return;
    }
    if (!PrepareDraw(eType))
        return;
    if (m_uiDiagKill && DiagKilled())
    {
        m_uiDiagKilled++;
        if (m_pTrace)
        {
            TraceDraw(eType, uiCount, uiFirst, iBaseVertex, bIndexed, m_pVS ? &m_pVS->m_kProg.info : nullptr,
                      m_pPS ? &m_pPS->m_kProg.info : nullptr);
            Trace("K killed (class mask 0x%x)", m_uiDiagKill);
        }
        return;
    }
    DkCmdBuf c = Main();
    DkVtxBufferState akState[kMaxStreams];
    DkBufExtents akExt[kMaxStreams];
    memcpy(akState, m_akBoundBufState, sizeof(akState));
    bool bStateChanged = m_bEmitAll;
    for (uint32_t b = 0; b < kMaxStreams; b++)
    {
        if (!(m_uiAttrStreams & (1u << b)))
            continue;
        DkVtxBufferState kState = {0, 0};
        DkBufExtents kExt = {m_uiFixedGpu + m_uiNullVtxOff, 16};
        if (b == kNullStream)
            kState = {16, 1};
        else if (b == 0 && uiUPAddr != DK_GPU_ADDR_INVALID)
        {
            kState.stride = uiUPStride;
            kExt = {uiUPAddr, uiUPSize};
        }
        else if (m_akStreams[b].vb && m_akStreams[b].offset < m_akStreams[b].vb->b.m_uiLength)
        {
            Stream& s = m_akStreams[b];
            kState.stride = s.stride;
            kExt = {s.vb->b.Gpu() + s.offset, s.vb->b.m_uiLength - s.offset};
            s.vb->b.m_aLastUse = m_kMain.serial;
        }
        else
            kState = {0, 0};  // unbound stream: every vertex reads the null data
        if (memcmp(&kState, &akState[b], sizeof(kState)))
        {
            akState[b] = kState;
            bStateChanged = true;
        }
        akExt[b] = kExt;
        if (m_bEmitAll || !(m_uiBoundVBValid & (1u << b)) || memcmp(&kExt, &m_akBoundVB[b], sizeof(kExt)))
        {
            dkCmdBufBindVtxBuffers(c, b, &kExt, 1);
            m_akBoundVB[b] = kExt;
            m_uiBoundVBValid |= 1u << b;
        }
    }
    if (bStateChanged)
    {
        dkCmdBufBindVtxBufferState(c, akState, kMaxStreams);
        memcpy(m_akBoundBufState, akState, sizeof(akState));
    }
    m_bEmitAll = false;
    FlushDescriptors(c);
    DiagBarrier(c);
    if (m_pTrace)
        TraceDraw(eType, uiCount, uiFirst, iBaseVertex, bIndexed, m_pVS ? &m_pVS->m_kProg.info : nullptr,
                  m_pPS ? &m_pPS->m_kProg.info : nullptr);
    if (bIndexed)
    {
        if (m_uiDrawIB != m_uiBoundIB || m_eDrawIBFormat != m_eBoundIBFormat)
        {
            dkCmdBufBindIdxBuffer(c, m_eDrawIBFormat, m_uiDrawIB);
            m_uiBoundIB = m_uiDrawIB;
            m_eBoundIBFormat = m_eDrawIBFormat;
        }
        dkCmdBufDrawIndexed(c, Primitive(eType), uiCount, 1, uiFirst, iBaseVertex, 0);
    }
    else
        dkCmdBufDraw(c, Primitive(eType), uiCount, 1, uiFirst, 0);
    if (m_bGpuDrawMarks)
        GpuMarkDraw(eType, uiCount);
    // Zcull tests rasterized depth, not a shader's: invalidate it.
    if (m_bZcull && m_pPS && m_pPS->m_kProg.info.writesDepth && m_pDS && m_adwRS[D3DRS_ZENABLE] &&
        m_adwRS[D3DRS_ZWRITEENABLE])
    {
        if (!m_uiZcullShaderDepth++)
            Log("deko3d: a pixel shader wrote depth: zcull is invalidated at the next depth bind");
        ZcullInvalidateNext();
    }
    m_uiGpuEvents = 0;
    m_bDrawnSinceBarrier = true;
    m_uiFrameDraws++;
    m_uiDraws++;
    if (m_bDumping)
        DumpAfterDraw();
}

HRESULT DDevice::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    DumpCheck();
    DoDraw(PrimitiveType, VertexCount(PrimitiveType, PrimitiveCount), StartVertex, 0, false, DK_GPU_ADDR_INVALID, 0, 0);
    return D3D_OK;
}

HRESULT DDevice::DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT, UINT, UINT startIndex,
                                      UINT primCount)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    if (!m_pIB || !m_pIB->b.m_kMem.block)
    {
        m_auiSkips[SKIP_ARGS]++;
        return D3DERR_INVALIDCALL;
    }
    DumpCheck();
    m_uiDrawIB = m_pIB->b.Gpu();
    m_eDrawIBFormat = m_pIB->m_eFormat == D3DFMT_INDEX32 ? DkIdxFormat_Uint32 : DkIdxFormat_Uint16;
    m_pIB->b.m_aLastUse = m_kMain.serial;
    DoDraw(PrimitiveType, VertexCount(PrimitiveType, primCount), startIndex, BaseVertexIndex, true, DK_GPU_ADDR_INVALID,
           0, 0);
    return D3D_OK;
}

HRESULT DDevice::DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, const void* pData, UINT Stride)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    DumpCheck();
    uint32_t uiCount = VertexCount(PrimitiveType, PrimitiveCount);
    uint32_t uiBytes = uiCount * Stride;
    Slice k;
    if (!pData || !uiBytes || !MainAlloc(uiBytes, 16, k))
    {
        m_auiSkips[SKIP_ARGS]++;
        return D3DERR_INVALIDCALL;
    }
    memcpy(k.cpu, pData, uiBytes);
    DoDraw(PrimitiveType, uiCount, 0, 0, false, k.gpu, uiBytes, Stride);
    SetStreamSource(0, 0, 0, 0);  // D3D9 unbinds stream 0 after a UP draw
    return D3D_OK;
}

HRESULT DDevice::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices,
                                        UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat,
                                        const void* pVertexData, UINT Stride)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    DumpCheck();
    uint32_t uiCount = VertexCount(PrimitiveType, PrimitiveCount);
    uint32_t uiIndexSize = IndexDataFormat == D3DFMT_INDEX32 ? 4 : 2;
    uint32_t uiVBytes = (MinVertexIndex + NumVertices) * Stride;
    uint32_t uiIBytes = uiCount * uiIndexSize;
    // One allocation: a second could submit the list holding the first.
    const uint32_t uiIOff = (uiVBytes + 15u) & ~15u;
    Slice k;
    if (!pIndexData || !pVertexData || !uiVBytes || !uiIBytes || !MainAlloc(uiIOff + uiIBytes, 16, k))
    {
        m_auiSkips[SKIP_ARGS]++;
        return D3DERR_INVALIDCALL;
    }
    memcpy(k.cpu, pVertexData, uiVBytes);
    memcpy(k.cpu + uiIOff, pIndexData, uiIBytes);
    m_uiDrawIB = k.gpu + uiIOff;
    m_eDrawIBFormat = uiIndexSize == 4 ? DkIdxFormat_Uint32 : DkIdxFormat_Uint16;
    DoDraw(PrimitiveType, uiCount, 0, 0, true, k.gpu, uiVBytes, Stride);
    SetStreamSource(0, 0, 0, 0);
    SetIndices(0);
    return D3D_OK;
}

}  // namespace dk
}  // namespace rhi

#endif
