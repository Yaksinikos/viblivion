// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Clouds.cpp).
// Constant-pool address corroborated by GetBackgroundColor, UpdateWind and TESWeather::GetWeatherData.
#include "BSShader/SkyShaderProperty.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESWeather.h"
#ifdef VIBLIVION
#include <float.h>
#include <math.h>
#endif

// FUNCTION PC1.2.1 0x0053BC80 XB1.2.1 ? PC1.2 0x0053BCF0 PC1.1 0x00530250 PC1.0 0x00530800 XB1.0 ?.
Clouds::Clouds()
{
    ZeroGeo();
    ClearTransTextures();
}

// FUNCTION PC1.2.1 0x0053BD20 XB1.2.1 0x8228FA98 PC1.2 0x0053BD90 PC1.1 0x005302E0 PC1.0 0x00530890 XB1.0 ?.
Clouds::~Clouds()
{
    ZeroGeo();
    ClearTransTextures();
}

extern SettingT<GameSettingCollection> fWeatherCloudSpeedMax;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline SkyShaderProperty* Clouds_GetSkyShader(NiAVObject* apLayer)
{
    NiProperty* pProperty = apLayer->GetProperty(NiProperty::SHADE);
    if (!pProperty)
        return 0;
    return pProperty->IsKindOf(&SkyShaderProperty::ms_RTTI) ? (SkyShaderProperty*)pProperty : 0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0053B730 XB1.2.1 0x8228FDC0 PC1.2 0x0053B7A0 PC1.1 0x00530370 PC1.0 0x00530920 XB1.0 ?.
void Clouds::Update(Sky* apSky, float afSecondsPassed)
{
    SkyObject::Update(apSky, afSecondsPassed);
    TESWeather* pCurrent = apSky->GetCurrentWeather();
    TESWeather* pTransition = apSky->GetLastWeather();
    if (!pCurrent)
        return;
    UInt32 uiLayer = 0;
    do
    {
        if (!spClouds[uiLayer])
            return;
        uiLayer = (uiLayer + 1) % 3;
    } while ((SInt32)uiLayer < 2);
    if (apSky->GetMode() == 3 || apSky->GetMode() == 2)
    {
        NiColor kcolor[] = { apSky->SkyColor[TESWeather::CLOUDS_UPPER], apSky->SkyColor[TESWeather::CLOUDS_LOWER] };
        SkyShaderProperty* pShader = (!this->spClouds[0]->GetProperty(NiProperty::SHADE) ? false : ((BSShaderProperty*)this->spClouds[0]->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() == 0xB)
            ? (SkyShaderProperty*)spClouds[0]->GetProperty(NiProperty::SHADE) : 0;
        if (pShader)
            {
                NiColorA kColor(kcolor[0].r, kcolor[0].g, kcolor[0].b, 1.0f);
                pShader->VertexColor = kColor;
            }
        pShader = (!spClouds[1]->GetProperty(NiProperty::SHADE) ? false : ((BSShaderProperty*)spClouds[1]->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() == 0xB)
            ? (SkyShaderProperty*)spClouds[1]->GetProperty(NiProperty::SHADE) : 0;
        if (pShader)
            {
                NiColorA kColor(kcolor[1].r, kcolor[1].g, kcolor[1].b, 1.0f);
                pShader->VertexColor = kColor;
            }
        UInt32 i = 0;
        do
        {
            float fSpeed = pCurrent->GetWeatherData(TESWeather::GetWeatherDataFlagFromCloudLayer((TESWeather::CloudLayer)i), fWeatherCloudSpeedMax.uValue.f, 0.0f);
            if (pTransition)
            {
                fSpeed *= apSky->GetCurrentWeatherPct();
                float fPct = apSky->GetCurrentWeatherPct();
                fSpeed += (1.0f - fPct) * pTransition->GetWeatherData(TESWeather::GetWeatherDataFlagFromCloudLayer((TESWeather::CloudLayer)i), fWeatherCloudSpeedMax.uValue.f, 0.0f);
            }
            if ((UInt16)i < 2)
            {
                fSpeed = apSky->GetWindSpeed() * afSecondsPassed * fSpeed;
#ifdef VIBLIVION
                static double s_adCloudScroll[2];
                static float s_afPrevCloudScroll[2];
                UInt16 usLayer = (UInt16)i;
                if (g_afCloudScroll[usLayer] != s_afPrevCloudScroll[usLayer])
                    s_adCloudScroll[usLayer] = _finite(g_afCloudScroll[usLayer]) ? fmod((double)g_afCloudScroll[usLayer], 2.0) : 0.0;
                if (_finite(fSpeed))
                {
                    double dScroll = fmod(s_adCloudScroll[usLayer] + (double)fSpeed, 2.0);
                    if (dScroll < 0.0)
                        dScroll += 2.0;
                    s_adCloudScroll[usLayer] = dScroll;
                    g_afCloudScroll[usLayer] = (float)dScroll;
                    s_afPrevCloudScroll[usLayer] = g_afCloudScroll[usLayer];
                }
#else
                g_afCloudScroll[(UInt16)i] += fSpeed;
#endif
            }
            i = (i + 1) % 3;
        } while ((SInt32)i < 2);
    }
    if ((apSky->uiFlags & 3) > 0)
    {
        if (pTransition)
        {
            UInt32 i = 0;
            do
            {
                void* pCallback = i == 1 ? (void*)Sky::SetLowerTransTex : (void*)Sky::SetUpperTransTex;
                LoadSkyLayerTexture(0, &pCurrent->cloudTexture[i], pCallback, 0);
                if (pSaveLoadGame->GetLoading())
                    LoadSkyLayerTexture(spClouds[i], &pTransition->cloudTexture[i], 0, 0);
                i = (i + 1) % 3;
            } while ((SInt32)i < 2);
        }
        else if (apSky->GetMode() == 3 || apSky->GetMode() == 2)
        {
            UInt32 i = 0;
            do
            {
                LoadSkyLayerTexture(spClouds[i], &pCurrent->cloudTexture[i], 0, 0);
                i = (i + 1) % 3;
            } while ((SInt32)i < 2);
        }
    }
    UInt32 i = 0;
    do
    {
        if (spTransTexture[i])
        {
            SkyShaderProperty* pShader = Clouds_GetSkyShader(spClouds[i]);
            if (pShader)
            {
                pShader->SetBaseMap(this->spTransTexture[i]->GetBaseMap() ? this->spTransTexture[i]->GetBaseMap()->GetTexture() : 0);
                pShader->fBlendValue = apSky->GetCurrentWeatherPct();
            }
            if (!pTransition)
            {
                spClouds[i]->RemoveProperty(6);
                spClouds[i]->AttachProperty(spTransTexture[i]);
                spTransTexture[i] = 0;
                pShader->SetBaseMap(0);
                pShader->fBlendValue = 0.0f;
                spClouds[i]->UpdateProperties();
            }
        }
        NiAVObject* pLayer = spClouds[i];
        if (!pLayer->GetProperty(NiProperty::TEXTURING))
            pLayer->m_uFlags |= 1;
        else
            pLayer->m_uFlags &= ~1;
        i = (i + 1) % 3;
    } while ((SInt32)i < 2);
}

// GLOBAL PC1.2.1 0x00B4315C XB1.2.1 ? PC1.2 0x00B9EC9C PC1.1 0x00B690F0 PC1.0 0x00B4F438 XB1.0 ?. Name src: inferred
float g_afCloudScroll[2];

// FUNCTION PC1.2.1 0x0053C010 XB1.2.1 0x8228FA38 PC1.2 0x0053C080 PC1.1 0x005307E0 PC1.0 0x00530D90 XB1.0 ?.

// Game settings defined in this file.
// INIT PC1.2.1 0x009E5BF0 XB1.2.1 0x829E6F78 PC1.2 0x009E5910 PC1.1 0x009B3AE0 PC1.0 0x009A5D00 XB1.0 ?.
// DEST PC1.2.1 0x00A1D250 XB1.2.1 0x82A19F00 PC1.2 0x00A1CF70 PC1.1 0x009F2900 PC1.0 0x009E1280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365B4 XB1.2.1 ? PC1.2 0x00B365B4 PC1.1 0x00AF55C0 PC1.0 0x00ADC7F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeatherCloudSpeedMax("fWeatherCloudSpeedMax", 0.1f);

// Tints the vertex colours of every geometry under a node.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0053B6D0 XB1.2.1 ? PC1.2 F0x0053B740 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x0053BDB0 XB1.2.1 0x8228FBA0 PC1.2 0x0053BE20 PC1.1 0x00530800 PC1.0 0x00530DB0 XB1.0 ?.
void Clouds::Initialize(NiNode* apSkyRoot)
{
    SkyObject::Initialize(apSkyRoot);
    spRoot->SetName("Cloud Root");
    BSStream stream;
    BSStringT<char> strTemp;
    strTemp.SPrintF("Meshes\\Sky\\Clouds.nif");
    if (!stream.Load(strTemp.m_data, 0) || stream.GetObjectCount() != 1
        || !NiIsKindOf(NiNode, stream.GetObjectAt(0)))
    {
        Warning("Cannot load the clouds.");
        return;
    }
    NiNode* proot = (NiNode*)stream.GetObjectAt(0);
    if (!proot)
    {
        Warning("Could not find the root node in Clouds.nif.");
        return;
    }
    for (UInt32 l = 0; (SInt32)l < 2; l = (l + 1) % 3)
    {
        spClouds[l] = (NiTriShape*)proot->GetAt(l);
        if (!this->spClouds[l])
        {
            Warning("Missing expected geometry layer in Clouds.nif");
            return;
        }
        spClouds[l]->GetModelData()->SetConsistency(NiGeometryData::MUTABLE);
        spClouds[l]->SetSelectiveUpdate(true);
        spRoot->AttachChild(spClouds[l], true);
    }
    NiColor kColor[2];
    kColor[0] = NiColor(1.0f, 0.0f, 0.0f);
    kColor[1] = NiColor(1.0f, 0.0f, 0.0f);
    Sky::ChangeObjectColor(spRoot, kColor, false);
}

// Debug hook compiled to `return true`.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053BBC0 XB1.2.1 0x822903E8 PC1.2 0x0053BC30 PC1.1 0x00530190 PC1.0 0x00530740 XB1.0 ?.
void Clouds::ClearTransTextures()
{
    SetDeviceThreadMode(3);
    for (TESWeather::CloudLayer l = TESWeather::UPPER; l < TESWeather::NUM_LAYERS; ++l)
    {
        spTransTexture[l] = 0;
        if (spClouds[l])
        {
            NiProperty* pprop = this->spClouds[l]->GetProperty(NiProperty::SHADE);
            if (pprop)
            {
                SkyShaderProperty* pSky = pprop->IsKindOf(&SkyShaderProperty::ms_RTTI) ? (SkyShaderProperty*)pprop : 0;
                if (pSky)
                {
                    pSky->SetBaseMap(0);
                    pSky->fBlendValue = 0.0f;
                }
            }
        }
    }
    SetDeviceThreadMode(2);
}
