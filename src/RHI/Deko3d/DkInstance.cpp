// deko3d RHI backend: instance, adapter queries and the D3D9 capability report.
//
// GetDeviceCaps reports a shader model 3 device and is ported from DXVK's D3D9Adapter::GetDeviceCaps
// (src/d3d9/d3d9_adapter.cpp, DXVK v2.7.1):
//   Copyright (c) 2017 Philip Rebohle
//   Copyright (c) 2019 Joshua Ashton
//   zlib/libpng licence: This software is provided 'as-is', without any express or implied warranty. In no event
//   will the authors be held liable for any damages arising from the use of this software. Permission is granted
//   to anyone to use this software for any purpose, including commercial applications, and to alter it and
//   redistribute it freely, subject to the following restrictions: 1. The origin of this software must not be
//   misrepresented; you must not claim that you wrote the original software. If you use this software in a
//   product, an acknowledgment in the product documentation would be appreciated but is not required.
//   2. Altered source versions must be plainly marked as such, and must not be misrepresented as being the
//   original software. 3. This notice may not be removed or altered from any source distribution.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkDevice.h"
#include "Port/Switch/SwitchPort.h"

#include <stdio.h>

namespace rhi
{
namespace dk
{

DInstance* g_pInstance;

void CurrentDisplaySize(uint32_t& w, uint32_t& h)
{
    bool bDocked = port::nx::IsDocked();
    w = bDocked ? 1920 : 1280;
    h = bDocked ? 1080 : 720;
}

static bool IsDisplayFormat(D3DFORMAT f)
{
    return f == D3DFMT_X8R8G8B8 || f == D3DFMT_A8R8G8B8 || f == D3DFMT_R5G6B5 || f == D3DFMT_X1R5G5B5;
}

// 16:9 from 640x360 to 1920x1080 in 16 px steps; Present scales.
static UINT ModeCount(D3DFORMAT f)
{
    return (f == D3DFMT_X8R8G8B8 || f == D3DFMT_A8R8G8B8) ? (1920 - 640) / 16 + 1 : 0;
}

HRESULT DInstance::GetAdapterIdentifier(UINT Adapter, DWORD, D3DADAPTER_IDENTIFIER9* p)
{
    if (Adapter != 0 || !p)
        return D3DERR_INVALIDCALL;
    memset(p, 0, sizeof(*p));
    // The game picks shaders by driver name: NVIDIA's package has SM3 and HDR.
    strncpy(p->Driver, "nvldumdx.dll", sizeof(p->Driver) - 1);
    strncpy(p->Description, "NVIDIA Tegra X1 (deko3d)", sizeof(p->Description) - 1);
    strncpy(p->DeviceName, "\\\\.\\DISPLAY1", sizeof(p->DeviceName) - 1);
    p->VendorId = 0x10DE;
    p->DeviceId = 0x092E;
    p->WHQLLevel = 1;
    return D3D_OK;
}

UINT DInstance::GetAdapterModeCount(UINT Adapter, D3DFORMAT Format)
{
    return Adapter == 0 && IsDisplayFormat(Format) ? ModeCount(Format) : 0;
}

HRESULT DInstance::EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode)
{
    if (Adapter != 0 || !pMode || Mode >= ModeCount(Format))
        return D3DERR_INVALIDCALL;
    pMode->Width = 640 + 16 * Mode;
    pMode->Height = pMode->Width * 9 / 16;
    pMode->RefreshRate = 60;
    pMode->Format = Format;
    return D3D_OK;
}

HRESULT DInstance::GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode)
{
    if (Adapter != 0 || !pMode)
        return D3DERR_INVALIDCALL;
    uint32_t w, h;
    CurrentDisplaySize(w, h);
    pMode->Width = w;
    pMode->Height = h;
    pMode->RefreshRate = 60;
    pMode->Format = D3DFMT_X8R8G8B8;
    return D3D_OK;
}

HRESULT DInstance::CheckDeviceType(UINT Adapter, D3DDEVTYPE DevType, D3DFORMAT AdapterFormat,
                                   D3DFORMAT BackBufferFormat, BOOL)
{
    if (Adapter != 0 || DevType != D3DDEVTYPE_HAL || !IsDisplayFormat(AdapterFormat))
        return D3DERR_NOTAVAILABLE;
    if (BackBufferFormat != D3DFMT_UNKNOWN && !IsDisplayFormat(BackBufferFormat))
        return D3DERR_NOTAVAILABLE;
    return D3D_OK;
}

HRESULT DInstance::CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT, DWORD Usage, D3DRESOURCETYPE RType,
                                     D3DFORMAT CheckFormat)
{
    if (Adapter != 0 || DeviceType != D3DDEVTYPE_HAL)
        return D3DERR_NOTAVAILABLE;
    // Not emulated.
    if (Usage & (D3DUSAGE_QUERY_SRGBREAD | D3DUSAGE_QUERY_SRGBWRITE | D3DUSAGE_QUERY_VERTEXTEXTURE))
        return D3DERR_NOTAVAILABLE;
    const FormatInfo& k = GetFormatInfo(CheckFormat);
    if (k.dk == DkImageFormat_None || CheckFormat == (D3DFORMAT)MAKEFOURCC('N', 'U', 'L', 'L'))
        return D3DERR_NOTAVAILABLE;
    if ((Usage & D3DUSAGE_DEPTHSTENCIL) && !k.depth)
        return D3DERR_NOTAVAILABLE;
    if ((Usage & D3DUSAGE_RENDERTARGET) && !k.render)
        return D3DERR_NOTAVAILABLE;
    if (RType == D3DRTYPE_VOLUMETEXTURE && k.depth)
        return D3DERR_NOTAVAILABLE;
    if ((Usage & D3DUSAGE_QUERY_FILTER) && k.depth)
        return D3DERR_NOTAVAILABLE;
    // D3DOK_NOAUTOGEN: no 2D-engine blit for the format, or a volume.
    if ((Usage & D3DUSAGE_AUTOGENMIPMAP) && (!k.blit || RType == D3DRTYPE_VOLUMETEXTURE))
        return (HRESULT)0x0876086F;
    return D3D_OK;
}

HRESULT DInstance::CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE, D3DFORMAT, BOOL,
                                              D3DMULTISAMPLE_TYPE MultiSampleType, DWORD* pQualityLevels)
{
    if (pQualityLevels)
        *pQualityLevels = 1;
    if (Adapter != 0)
        return D3DERR_INVALIDCALL;
    return MultiSampleType == D3DMULTISAMPLE_NONE || MultiSampleType == D3DMULTISAMPLE_2_SAMPLES ||
                   MultiSampleType == D3DMULTISAMPLE_4_SAMPLES
               ? D3D_OK
               : D3DERR_NOTAVAILABLE;
}

HRESULT DInstance::CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, D3DFORMAT DepthStencilFormat)
{
    if (Adapter != 0)
        return D3DERR_INVALIDCALL;
    return GetFormatInfo(DepthStencilFormat).depth ? D3D_OK : D3DERR_NOTAVAILABLE;
}

HRESULT DInstance::GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps)
{
    if (!pCaps || Adapter != 0)
        return D3DERR_INVALIDCALL;
    if (DeviceType != D3DDEVTYPE_HAL)
        return D3DERR_NOTAVAILABLE;
    memset(pCaps, 0, sizeof(*pCaps));
    pCaps->DeviceType = DeviceType;
    pCaps->AdapterOrdinal = 0;
    pCaps->Caps = D3DCAPS_READ_SCANLINE;
    pCaps->Caps2 = D3DCAPS2_FULLSCREENGAMMA | D3DCAPS2_DYNAMICTEXTURES | D3DCAPS2_CANAUTOGENMIPMAP;
    pCaps->Caps3 = D3DCAPS3_ALPHA_FULLSCREEN_FLIP_OR_DISCARD | D3DCAPS3_COPY_TO_VIDMEM | D3DCAPS3_COPY_TO_SYSTEMMEM;
    pCaps->PresentationIntervals =
        D3DPRESENT_INTERVAL_DEFAULT | D3DPRESENT_INTERVAL_ONE | D3DPRESENT_INTERVAL_IMMEDIATE;
    pCaps->CursorCaps = D3DCURSORCAPS_COLOR;
    pCaps->DevCaps = D3DDEVCAPS_EXECUTESYSTEMMEMORY | D3DDEVCAPS_EXECUTEVIDEOMEMORY | D3DDEVCAPS_TLVERTEXSYSTEMMEMORY |
                     D3DDEVCAPS_TLVERTEXVIDEOMEMORY | D3DDEVCAPS_TEXTUREVIDEOMEMORY | D3DDEVCAPS_DRAWPRIMTLVERTEX |
                     D3DDEVCAPS_CANRENDERAFTERFLIP | D3DDEVCAPS_TEXTURENONLOCALVIDMEM | D3DDEVCAPS_DRAWPRIMITIVES2 |
                     D3DDEVCAPS_DRAWPRIMITIVES2EX | D3DDEVCAPS_HWTRANSFORMANDLIGHT | D3DDEVCAPS_CANBLTSYSTONONLOCAL |
                     D3DDEVCAPS_HWRASTERIZATION | D3DDEVCAPS_PUREDEVICE;
    pCaps->PrimitiveMiscCaps =
        D3DPMISCCAPS_MASKZ | D3DPMISCCAPS_CULLNONE | D3DPMISCCAPS_CULLCW | D3DPMISCCAPS_CULLCCW |
        D3DPMISCCAPS_COLORWRITEENABLE | D3DPMISCCAPS_CLIPPLANESCALEDPOINTS | D3DPMISCCAPS_CLIPTLVERTS |
        D3DPMISCCAPS_TSSARGTEMP | D3DPMISCCAPS_BLENDOP | D3DPMISCCAPS_INDEPENDENTWRITEMASKS |
        D3DPMISCCAPS_PERSTAGECONSTANT | D3DPMISCCAPS_FOGANDSPECULARALPHA | D3DPMISCCAPS_SEPARATEALPHABLEND |
        D3DPMISCCAPS_MRTINDEPENDENTBITDEPTHS | D3DPMISCCAPS_MRTPOSTPIXELSHADERBLENDING | D3DPMISCCAPS_FOGVERTEXCLAMPED;
    pCaps->RasterCaps =
        D3DPRASTERCAPS_DITHER | D3DPRASTERCAPS_ZTEST | D3DPRASTERCAPS_FOGVERTEX | D3DPRASTERCAPS_FOGTABLE |
        D3DPRASTERCAPS_MIPMAPLODBIAS | D3DPRASTERCAPS_FOGRANGE | D3DPRASTERCAPS_ANISOTROPY | D3DPRASTERCAPS_WFOG |
        D3DPRASTERCAPS_ZFOG | D3DPRASTERCAPS_COLORPERSPECTIVE | D3DPRASTERCAPS_SCISSORTEST |
        D3DPRASTERCAPS_SLOPESCALEDEPTHBIAS | D3DPRASTERCAPS_DEPTHBIAS | D3DPRASTERCAPS_MULTISAMPLE_TOGGLE;
    pCaps->ZCmpCaps = D3DPCMPCAPS_NEVER | D3DPCMPCAPS_LESS | D3DPCMPCAPS_EQUAL | D3DPCMPCAPS_LESSEQUAL |
                      D3DPCMPCAPS_GREATER | D3DPCMPCAPS_NOTEQUAL | D3DPCMPCAPS_GREATEREQUAL | D3DPCMPCAPS_ALWAYS;
    pCaps->SrcBlendCaps = D3DPBLENDCAPS_ZERO | D3DPBLENDCAPS_ONE | D3DPBLENDCAPS_SRCCOLOR | D3DPBLENDCAPS_INVSRCCOLOR |
                          D3DPBLENDCAPS_SRCALPHA | D3DPBLENDCAPS_INVSRCALPHA | D3DPBLENDCAPS_DESTALPHA |
                          D3DPBLENDCAPS_INVDESTALPHA | D3DPBLENDCAPS_DESTCOLOR | D3DPBLENDCAPS_INVDESTCOLOR |
                          D3DPBLENDCAPS_SRCALPHASAT | D3DPBLENDCAPS_BOTHSRCALPHA | D3DPBLENDCAPS_BOTHINVSRCALPHA |
                          D3DPBLENDCAPS_BLENDFACTOR;
    pCaps->DestBlendCaps = pCaps->SrcBlendCaps;
    pCaps->AlphaCmpCaps = pCaps->ZCmpCaps;
    pCaps->ShadeCaps = D3DPSHADECAPS_COLORGOURAUDRGB | D3DPSHADECAPS_SPECULARGOURAUDRGB |
                       D3DPSHADECAPS_ALPHAGOURAUDBLEND | D3DPSHADECAPS_FOGGOURAUD;
    pCaps->TextureCaps = D3DPTEXTURECAPS_PERSPECTIVE | D3DPTEXTURECAPS_ALPHA |
                         D3DPTEXTURECAPS_TEXREPEATNOTSCALEDBYSIZE | D3DPTEXTURECAPS_ALPHAPALETTE |
                         D3DPTEXTURECAPS_PROJECTED | D3DPTEXTURECAPS_CUBEMAP | D3DPTEXTURECAPS_VOLUMEMAP |
                         D3DPTEXTURECAPS_MIPMAP | D3DPTEXTURECAPS_MIPVOLUMEMAP | D3DPTEXTURECAPS_MIPCUBEMAP;
    pCaps->TextureFilterCaps = D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR |
                               D3DPTFILTERCAPS_MINFANISOTROPIC | D3DPTFILTERCAPS_MIPFPOINT |
                               D3DPTFILTERCAPS_MIPFLINEAR | D3DPTFILTERCAPS_MAGFPOINT | D3DPTFILTERCAPS_MAGFLINEAR |
                               D3DPTFILTERCAPS_MAGFANISOTROPIC;
    pCaps->CubeTextureFilterCaps = pCaps->TextureFilterCaps;
    pCaps->VolumeTextureFilterCaps = pCaps->TextureFilterCaps;
    pCaps->TextureAddressCaps = D3DPTADDRESSCAPS_WRAP | D3DPTADDRESSCAPS_MIRROR | D3DPTADDRESSCAPS_CLAMP |
                                D3DPTADDRESSCAPS_BORDER | D3DPTADDRESSCAPS_INDEPENDENTUV | D3DPTADDRESSCAPS_MIRRORONCE;
    pCaps->VolumeTextureAddressCaps = pCaps->TextureAddressCaps;
    pCaps->LineCaps = D3DLINECAPS_TEXTURE | D3DLINECAPS_ZTEST | D3DLINECAPS_BLEND | D3DLINECAPS_ALPHACMP |
                      D3DLINECAPS_FOG | D3DLINECAPS_ANTIALIAS;
    pCaps->MaxTextureWidth = 16384;
    pCaps->MaxTextureHeight = 16384;
    pCaps->MaxVolumeExtent = 8192;
    pCaps->MaxTextureRepeat = 8192;
    pCaps->MaxTextureAspectRatio = 8192;
    pCaps->MaxAnisotropy = 16;
    pCaps->MaxVertexW = 1e10f;
    pCaps->GuardBandLeft = -32768.0f;
    pCaps->GuardBandTop = -32768.0f;
    pCaps->GuardBandRight = 32768.0f;
    pCaps->GuardBandBottom = 32768.0f;
    pCaps->StencilCaps = D3DSTENCILCAPS_KEEP | D3DSTENCILCAPS_ZERO | D3DSTENCILCAPS_REPLACE | D3DSTENCILCAPS_INCRSAT |
                         D3DSTENCILCAPS_DECRSAT | D3DSTENCILCAPS_INVERT | D3DSTENCILCAPS_INCR | D3DSTENCILCAPS_DECR |
                         D3DSTENCILCAPS_TWOSIDED;
    pCaps->FVFCaps = (8 & D3DFVFCAPS_TEXCOORDCOUNTMASK) | D3DFVFCAPS_PSIZE;
    pCaps->TextureOpCaps =
        D3DTEXOPCAPS_DISABLE | D3DTEXOPCAPS_SELECTARG1 | D3DTEXOPCAPS_SELECTARG2 | D3DTEXOPCAPS_MODULATE |
        D3DTEXOPCAPS_MODULATE2X | D3DTEXOPCAPS_MODULATE4X | D3DTEXOPCAPS_ADD | D3DTEXOPCAPS_ADDSIGNED |
        D3DTEXOPCAPS_ADDSIGNED2X | D3DTEXOPCAPS_SUBTRACT | D3DTEXOPCAPS_ADDSMOOTH | D3DTEXOPCAPS_BLENDDIFFUSEALPHA |
        D3DTEXOPCAPS_BLENDTEXTUREALPHA | D3DTEXOPCAPS_BLENDFACTORALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHAPM |
        D3DTEXOPCAPS_BLENDCURRENTALPHA | D3DTEXOPCAPS_PREMODULATE | D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR |
        D3DTEXOPCAPS_MODULATECOLOR_ADDALPHA | D3DTEXOPCAPS_MODULATEINVALPHA_ADDCOLOR |
        D3DTEXOPCAPS_MODULATEINVCOLOR_ADDALPHA | D3DTEXOPCAPS_BUMPENVMAP | D3DTEXOPCAPS_BUMPENVMAPLUMINANCE |
        D3DTEXOPCAPS_DOTPRODUCT3 | D3DTEXOPCAPS_MULTIPLYADD | D3DTEXOPCAPS_LERP;
    pCaps->MaxTextureBlendStages = 8;
    pCaps->MaxSimultaneousTextures = 8;
    pCaps->VertexProcessingCaps = D3DVTXPCAPS_TEXGEN | D3DVTXPCAPS_MATERIALSOURCE7 | D3DVTXPCAPS_DIRECTIONALLIGHTS |
                                  D3DVTXPCAPS_POSITIONALLIGHTS | D3DVTXPCAPS_LOCALVIEWER | D3DVTXPCAPS_TWEENING |
                                  D3DVTXPCAPS_TEXGEN_SPHEREMAP;
    pCaps->MaxActiveLights = 8;
    pCaps->MaxUserClipPlanes = 6;
    pCaps->MaxVertexBlendMatrices = 4;
    pCaps->MaxVertexBlendMatrixIndex = 0;
    pCaps->MaxPointSize = 256.0f;
    pCaps->MaxPrimitiveCount = 0x00555555;
    pCaps->MaxVertexIndex = 0x00ffffff;
    pCaps->MaxStreams = kNullStream;  // the last slot is the null attribute's
    pCaps->MaxStreamStride = 508;
    pCaps->VertexShaderVersion = D3DVS_VERSION(3, 0);
    pCaps->MaxVertexShaderConst = 256;
    pCaps->PixelShaderVersion = D3DPS_VERSION(3, 0);
    pCaps->PixelShader1xMaxValue = 3.402823466e+38f;
    pCaps->DevCaps2 = D3DDEVCAPS2_STREAMOFFSET | D3DDEVCAPS2_CAN_STRETCHRECT_FROM_TEXTURES |
                      D3DDEVCAPS2_VERTEXELEMENTSCANSHARESTREAMOFFSET;
    pCaps->NumberOfAdaptersInGroup = 1;
    pCaps->DeclTypes = D3DDTCAPS_UBYTE4 | D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT2N | D3DDTCAPS_SHORT4N |
                       D3DDTCAPS_USHORT2N | D3DDTCAPS_USHORT4N | D3DDTCAPS_UDEC3 | D3DDTCAPS_DEC3N |
                       D3DDTCAPS_FLOAT16_2 | D3DDTCAPS_FLOAT16_4;
    pCaps->NumSimultaneousRTs = 4;
    pCaps->StretchRectFilterCaps =
        D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MAGFPOINT | D3DPTFILTERCAPS_MAGFLINEAR;
    pCaps->VS20Caps.Caps = D3DVS20CAPS_PREDICATION;
    pCaps->VS20Caps.DynamicFlowControlDepth = D3DVS20_MAX_DYNAMICFLOWCONTROLDEPTH;
    pCaps->VS20Caps.NumTemps = D3DVS20_MAX_NUMTEMPS;
    pCaps->VS20Caps.StaticFlowControlDepth = D3DVS20_MAX_STATICFLOWCONTROLDEPTH;
    pCaps->PS20Caps.Caps = D3DPS20CAPS_ARBITRARYSWIZZLE | D3DPS20CAPS_GRADIENTINSTRUCTIONS | D3DPS20CAPS_PREDICATION |
                           D3DPS20CAPS_NODEPENDENTREADLIMIT | D3DPS20CAPS_NOTEXINSTRUCTIONLIMIT;
    pCaps->PS20Caps.DynamicFlowControlDepth = D3DPS20_MAX_DYNAMICFLOWCONTROLDEPTH;
    pCaps->PS20Caps.NumTemps = D3DPS20_MAX_NUMTEMPS;
    pCaps->PS20Caps.StaticFlowControlDepth = D3DPS20_MAX_STATICFLOWCONTROLDEPTH;
    pCaps->PS20Caps.NumInstructionSlots = D3DPS20_MAX_NUMINSTRUCTIONSLOTS;
    pCaps->VertexTextureFilterCaps = 0;
    pCaps->MaxVShaderInstructionsExecuted = 4294967295u;
    pCaps->MaxPShaderInstructionsExecuted = 4294967295u;
    pCaps->MaxVertexShader30InstructionSlots = 32768;
    pCaps->MaxPixelShader30InstructionSlots = 32768;
    return D3D_OK;
}

HRESULT DInstance::CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD,
                                D3DPRESENT_PARAMETERS* pParams, Device** ppDevice)
{
    if (!ppDevice || !pParams || Adapter != 0 || DeviceType != D3DDEVTYPE_HAL)
        return D3DERR_INVALIDCALL;
    *ppDevice = 0;
    if (g_pDevice)
    {
        Log("deko3d: a second device is not supported");
        return D3DERR_NOTAVAILABLE;
    }
    DDevice* pDevice = new DDevice(this);
    std::string kError;
    if (!pDevice->Init(hFocusWindow, pParams, kError))
    {
        Log("deko3d: device creation failed: %s", kError.c_str());
        pDevice->Release();
        return D3DERR_NOTAVAILABLE;
    }
    *ppDevice = pDevice;
    g_pActiveDevice = pDevice;
    g_pDevice = pDevice;
    return D3D_OK;
}

}  // namespace dk

Instance* CreateDeko3dInstance()
{
    dk::DInstance* p = new dk::DInstance();
    dk::g_pInstance = p;
    return p;
}

}  // namespace rhi

#endif
