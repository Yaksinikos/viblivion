// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Sun.cpp).
#include "BSShader/BSShaderAccumulator.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#endif
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/SkyShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <intrin.h>
#include <math.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWeather.h"

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009E6250 XB1.2.1 0x829E77D8 PC1.2 0x009E5F70 PC1.1 0x009B48C0 PC1.0 0x009A6980 XB1.0 ?.
// DEST PC1.2.1 0x00A1D480 XB1.2.1 0x82A1A110 PC1.2 0x00A1D1A0 PC1.1 0x009F2B10 PC1.0 0x009E1490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11E2C XB1.2.1 ? PC1.2 0x00B11E2C PC1.1 0x00AF5900 PC1.0 0x00ADCAE0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Sun::fSunBaseSize("fSunBaseSize:Weather", 2.5e+02f);
// INIT PC1.2.1 0x009E62B0 XB1.2.1 0x829E7818 PC1.2 0x009E5FD0 PC1.1 0x009B48E0 PC1.0 0x009A69A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D4B0 XB1.2.1 0x82A1A120 PC1.2 0x00A1D1D0 PC1.1 0x009F2B20 PC1.0 0x009E14A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11E34 XB1.2.1 ? PC1.2 0x00B11E34 PC1.1 0x00AF5928 PC1.0 0x00ADCB08 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Sun::fSunGlareSize("fSunGlareSize:Weather", 3.5e+02f);

// Globals the code reaches by their executable address.
class TES;

// FUNCTION PC1.2.1 0x00544B50 XB1.2.1 0x822998F0 PC1.2 0x00544C10 PC1.1 0x005390D0 PC1.0 0x00539750 XB1.0 ?.
Sun::Sun()
{
    spRoot = 0;
    spSunBaseNode = 0;
    spSunGlareNode = 0;
    spSunBase = 0;
    spSunGlare = 0;
    spLight = 0;
    pSunGlarePick = 0;
    fGlareScale = 0.0f;
    bDoOcclusionTests = false;
}

// FUNCTION PC1.2.1 0x00544CA0 XB1.2.1 0x82299A38 PC1.2 0x00544D60 PC1.1 0x00539200 PC1.0 0x00539880 XB1.0 ?.
Sun::~Sun()
{
    spRoot = 0;
    spSunBaseNode = 0;
    spSunGlareNode = 0;
    spSunBase = 0;
    spSunGlare = 0;
    spLight = 0;
    if (pSunGlarePick)
        delete this->pSunGlarePick;
}

// FUNCTION PC1.2.1 0x00546170 XB1.2.1 0x822999D8 PC1.2 0x00546230 PC1.1 0x0053A5B0 PC1.0 0x0053AC30 XB1.0 ?.

// Game settings defined in this file.
// INIT PC1.2.1 0x009E6130 XB1.2.1 0x829E7658 PC1.2 0x009E5E50 PC1.1 0x009B4800 PC1.0 0x009A68C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D420 XB1.2.1 0x82A1A0B0 PC1.2 0x00A1D140 PC1.1 0x009F2AB0 PC1.0 0x009E1430 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366B0 XB1.2.1 ? PC1.2 0x00B366B0 PC1.1 0x00AF5938 PC1.0 0x00ADCB18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> Sun::fSunMinimumGlareScale("fSunMinimumGlareScale", 0.25f);
// INIT PC1.2.1 0x009E6160 XB1.2.1 0x829E7698 PC1.2 0x009E5E80 PC1.1 0x009B4820 PC1.0 0x009A68E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D430 XB1.2.1 0x82A1A0C0 PC1.2 0x00A1D150 PC1.1 0x009F2AC0 PC1.0 0x009E1440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366B8 XB1.2.1 ? PC1.2 0x00B366B8 PC1.1 0x00AF5940 PC1.0 0x00ADCB20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> Sun::fSunReduceGlareSpeed("fSunReduceGlareSpeed", 4.0f);
// INIT PC1.2.1 0x009E6190 XB1.2.1 0x829E76D8 PC1.2 0x009E5EB0 PC1.1 0x009B4840 PC1.0 0x009A6900 XB1.0 ?.
// DEST PC1.2.1 0x00A1D440 XB1.2.1 0x82A1A0D0 PC1.2 0x00A1D160 PC1.1 0x009F2AD0 PC1.0 0x009E1450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366C0 XB1.2.1 ? PC1.2 0x00B366C0 PC1.1 0x00AF5910 PC1.0 0x00ADCAF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> Sun::fSunAlphaTransTime("fSunAlphaTransTime", 2.0f);
// INIT PC1.2.1 0x009E61C0 XB1.2.1 0x829E7718 PC1.2 0x009E5EE0 PC1.1 0x009B4860 PC1.0 0x009A6920 XB1.0 ?.
// DEST PC1.2.1 0x00A1D450 XB1.2.1 0x82A1A0E0 PC1.2 0x00A1D170 PC1.1 0x009F2AE0 PC1.0 0x009E1460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366C8 XB1.2.1 ? PC1.2 0x00B366C8 PC1.1 0x00AF58D8 PC1.0 0x00ADCAB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> Sun::fSunXExtreme("fSunXExtreme", -4e+02f);
// INIT PC1.2.1 0x009E61F0 XB1.2.1 0x829E7758 PC1.2 0x009E5F10 PC1.1 0x009B4880 PC1.0 0x009A6940 XB1.0 ?.
// DEST PC1.2.1 0x00A1D460 XB1.2.1 0x82A1A0F0 PC1.2 0x00A1D180 PC1.1 0x009F2AF0 PC1.0 0x009E1470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366D0 XB1.2.1 ? PC1.2 0x00B366D0 PC1.1 0x00AF595C PC1.0 0x00ADCB3C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> Sun::fSunYExtreme("fSunYExtreme", 25.0f);
// INIT PC1.2.1 0x009E6220 XB1.2.1 0x829E7798 PC1.2 0x009E5F40 PC1.1 0x009B48A0 PC1.0 0x009A6960 XB1.0 ?.
// DEST PC1.2.1 0x00A1D470 XB1.2.1 0x82A1A100 PC1.2 0x00A1D190 PC1.1 0x009F2B00 PC1.0 0x009E1480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366D8 XB1.2.1 ? PC1.2 0x00B366D8 PC1.1 0x00AF5918 PC1.0 0x00ADCAF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> Sun::fSunZExtreme("fSunZExtreme", -1e+02f);

#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.2 reads the accumulator in Update
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00539080 PC1.0 0x00539700 XB1.0 ?.
float Sun::GetSunOcclusionPercent()
{
    BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator();
    if (pAccumulator)
        return pAccumulator->fPercentSunOccludedStored;
    return 0.0f;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00544AD0 XB1.2.1 ? PC1.2 0x00544B90 PC1.1 0x005390A0 PC1.0 0x00539720 XB1.0 ?.
void Sun::StartSunOcclusion()
{
    bDoOcclusionTests = true;
    BSShaderAccumulator* paccum = BSShaderManager::GetAccumulator();
    if (paccum)
        paccum->ResetSunOcclusion();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00544AF0 XB1.2.1 ? PC1.2 0x00544BB0 PC1.1 0x005390C0 PC1.0 0x00539740 XB1.0 ?.
void Sun::StopSunOcclusion()
{
    bDoOcclusionTests = false;
}

// Whether a geometry's shade property is the sun shader property.
#define Sun_IsSunShader(GEOM) ((GEOM)->GetProperty(NiProperty::SHADE) ? ((BSShaderProperty*)(GEOM)->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() == 0xB : 0)

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00544B00 XB1.2.1 0x8229AF38 PC1.2 0x00544BC0 PC1.1 0x0053A550 PC1.0 0x0053ABD0 XB1.0 ?.
float Sun::GetIntensity()
{
    NiProperty* pProperty;
    int bSunShader = 0;
    if (spSunGlare->GetProperty(NiProperty::SHADE))
        bSunShader = ((BSShaderProperty*)spSunGlare->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() == 0xB;
    if (bSunShader
        && (pProperty = this->spSunGlare->GetProperty(NiProperty::SHADE)) != 0)
        return static_cast<SkyShaderProperty*>(pProperty)->VertexColor.a;
    return 0.0f;
}

// Copies the sun rotation and the sky ambient, diffuse and specular colours into the sun light.
// Sets the sun shader colour (sky colour 5) and alpha of a sun geometry.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00546120 XB1.2.1 0x8229AEA8 PC1.2 0x005461E0 PC1.1 0x0053A4F0 PC1.0 0x0053AB70 XB1.0 ?.
void Sun::CalculateSunGlare(UInt32 aiTestNumber)
{
    if (spSunBase && bDoOcclusionTests)
    {
        BSShaderAccumulator* apAccumulator = BSShaderManager::GetAccumulator();
        if (apAccumulator)
        {
            NiAVObject* pObject = this->spSunBase;
#ifdef VIBLIVION
            WorldSnap::Live kLive;  // the test draws the shrunk sun, not the one the scene registered
#endif
            pObject->m_kWorld.m_fScale /= 25.0f;
            apAccumulator->DoSunOcclusionQueury((NiGeometry*)pObject, aiTestNumber);
            pObject->m_kWorld.m_fScale *= 25.0f;
        }
    }
}

// Interiors (sky modes 0 and 1): the light direction comes from the cell's directional rotation (degrees).
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00545830 XB1.2.1 0x8229A4F0 PC1.2 0x005458F0 PC1.1 0x00539DA0 PC1.0 0x0053A420 XB1.0 ?.
void Sun::Update(Sky* apSky, float afSecondsPassed)
{
    NiPoint3 newLoc = NiPoint3::ZERO;
    float fhour = apSky->GetCurrentGameHour();
    SkyObject::Update(apSky, afSecondsPassed);
    if (apSky->GetMode() == 0)
    {
    {
        NiMatrix3 lightDir = NiMatrix3::IDENTITY;
        TESObjectCELL* pcell = tes ? tes->GetInterior() : 0;
        if (pcell)
        {
            lightDir.MakeZRotation((float)(UInt32)pcell->GetDataDirectionalXY() * 0.01745329238474369f);
            NiMatrix3 rotmat;
            rotmat.MakeYRotation((float)(UInt32)pcell->GetDataDirectionalZ() * 0.01745329238474369f);
            lightDir = lightDir * rotmat;
        }
        else
        {
            lightDir.SetEntry(1, 0, -0.785398185f);
            lightDir.SetEntry(2, 0, -0.785398185f);
        }
        spLight->SetRotate(lightDir);
        this->spLight->SetAmbientColor(apSky->SkyColor[3]);
        spLight->SetDiffuseColor(apSky->SkyColor[4]);
        spLight->SetSpecularColor(apSky->GetSunLightSpecularColor());
    }
        return;
    }
    if (apSky->GetMode() == 1)
    {
    {
        NiMatrix3 lightDir = NiMatrix3::IDENTITY;
        TESObjectCELL* pcell = tes ? tes->GetInterior() : 0;
        if (pcell)
        {
            lightDir.MakeZRotation((float)(UInt32)pcell->GetDataDirectionalXY() * 0.01745329238474369f);
            NiMatrix3 rotmat;
            rotmat.MakeYRotation((float)(UInt32)pcell->GetDataDirectionalZ() * 0.01745329238474369f);
            lightDir = lightDir * rotmat;
        }
        else
        {
            lightDir.SetEntry(1, 0, -0.785398185f);
            lightDir.SetEntry(2, 0, -0.785398185f);
        }
        spLight->SetRotate(lightDir);
        spLight->SetAmbientColor(apSky->SkyColor[3]);
        spLight->SetDiffuseColor(apSky->SkyColor[4]);
        spLight->SetSpecularColor(apSky->GetSunLightSpecularColor());
    }
        return;
    }
    if (apSky->GetMode() != 3 && apSky->GetMode() != 2)
        return;
    spRoot->SetAppCulled(!spRoot->GetDisplayObject());
    // Glare fade: ramps in over the sunrise window and out over the sunset window (fSunAlphaTransTime half width).
    float fSunriseBegin = apSky->GetSunriseBegin();
    float fSunsetEnd = apSky->GetSunsetEnd();
    float fhalftrans = Sun::fSunAlphaTransTime.uValue.f * 0.5f;
    float fAlphaInBegin = fSunriseBegin - fhalftrans;
    float fRiseEnd = fSunriseBegin + fhalftrans;
    float fSetBegin = fSunsetEnd - fhalftrans;
    float fAlphaOutEnd = fSunsetEnd + fhalftrans;
    float fFade = 1.0f;
    if (!(fAlphaInBegin <= fhour) || !(fAlphaOutEnd >= fhour))
        fFade = 0.0f;
    else if (fAlphaInBegin < fhour && fhour < fRiseEnd)
        fFade = (fhour - fAlphaInBegin) / (fRiseEnd - fAlphaInBegin);
    else if (fSetBegin < fhour && fhour < fAlphaOutEnd)
        fFade = 1.0f - (fhour - fSetBegin) / (fAlphaOutEnd - fSetBegin);
    // Weather sun glare (byte 4C of the weather) blended by the transition.
    float fPercent = apSky->GetCurrentWeatherPct();
    TESWeather* pCur = apSky->GetCurrentWeather();
    TESWeather* pLast = apSky->GetLastWeather();
    float fGlare;
    if (pCur)
    {
        float fMax = fPercent * fFade;
        fGlare = pCur->GetWeatherData(TESWeather::WD_SUN_GLARE, fMax, 0.0f);
    }
    else
        fGlare = fFade;
    float fDisc;
    if (pLast)
    {
        float fMax = (1.0f - fPercent) * fFade;
        fDisc = pLast->GetWeatherData(TESWeather::WD_SUN_GLARE, fMax, 0.0f);
    }
    else
        fDisc = 0.0f;
    float fAlpha = fGlare + fDisc;
    {
        NiProperty* pProperty;
        if (Sun_IsSunShader(spSunBase) && (pProperty = spSunBase->GetProperty(NiProperty::SHADE)) != 0)
        {
            ((SkyShaderProperty*)pProperty)->VertexColor = NiColorA(apSky->SkyColor[5].r, apSky->SkyColor[5].g, apSky->SkyColor[5].b, fFade);
        }
    }
    {
        NiProperty* pProperty;
        if (Sun_IsSunShader(spSunGlare) && (pProperty = spSunGlare->GetProperty(NiProperty::SHADE)) != 0)
        {
            ((SkyShaderProperty*)pProperty)->VertexColor = NiColorA(apSky->SkyColor[5].r, apSky->SkyColor[5].g, apSky->SkyColor[5].b, fAlpha);
        }
    }
    // Sun position across the sky: x runs from +extreme at sunrise to -extreme at sunset, and back through the night.
    float fxNewAim = 0.0f;
    NiMatrix3 lightDir = NiMatrix3::IDENTITY;
    if (fAlphaInBegin < fhour && fhour < fAlphaOutEnd)
    {
        float fT = (fhour - fAlphaInBegin) / (fAlphaOutEnd - fAlphaInBegin);
        fxNewAim = (1.0f - fT * 2.0f) * Sun::fSunXExtreme.uValue.f;
    }
    else if (fhour >= fAlphaOutEnd)
    {
        float fT = (fhour - fAlphaOutEnd) / (24.0f - (fAlphaOutEnd - fAlphaInBegin));
        fxNewAim = (fT * 2.0f - 1.0) * Sun::fSunXExtreme.uValue.f;
    }
    else if (fhour <= fAlphaInBegin)
    {
        float fT = (fhour + (24.0 - fAlphaOutEnd)) / (24.0 - (fAlphaOutEnd - fAlphaInBegin));
        fxNewAim = (fT * 2.0f - 1.0) * Sun::fSunXExtreme.uValue.f;
    }
    newLoc.x = -fxNewAim;
    newLoc.y = Sun::fSunYExtreme.uValue.f;
    newLoc.z = NiAbs(Sun::fSunXExtreme.uValue.f) - fabsf(fxNewAim);
    spRoot->SetTranslate(newLoc);
    spSunGlareNode->SetTranslate(newLoc);
    lightDir.SetEntry(0, 0, fxNewAim);
    lightDir.SetEntry(1, 0, Sun::fSunYExtreme.uValue.f);
    lightDir.SetEntry(2, 0, Sun::fSunZExtreme.uValue.f);
    spLight->SetRotate(lightDir);
    spLight->SetAmbientColor(apSky->SkyColor[3]);
    spLight->SetDiffuseColor(apSky->SkyColor[4]);
    spLight->SetSpecularColor(apSky->GetSunLightSpecularColor());
    if (tes && tes->GetRoot())
    {
        // Glare fades out (fSunReduceGlareSpeed) while the sun is occluded, down to fSunMinimumGlareScale, and back in.
        float fStep = Sun::fSunReduceGlareSpeed.uValue.f * afSecondsPassed;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        bool bOccluded = GetSunOcclusionPercent() >= 1.0f;
#else
        BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator();
        bool bOccluded = pAccumulator && pAccumulator->fPercentSunOccludedStored >= 1.0f;
#endif
        bDoOcclusionTests = false;
        if (bOccluded)
        {
            double ftemp = fGlareScale - fStep;
            if (*Sun::fSunMinimumGlareScale.GetFloatPtr() > ftemp)
            {
                spSunGlareNode->SetAppCulled(true);
                this->fGlareScale = 0.0f;
            }
            else
            {
                this->spSunGlareNode->SetAppCulled(false);
                this->fGlareScale = this->fGlareScale - fStep;
                spSunGlareNode->SetScale(this->fGlareScale);
            }
        }
        else
        {
            if (this->fGlareScale + fStep >= 1.0f || this->fGlareScale >= 1.0f)
                this->fGlareScale = 1.0f;
            else
                this->fGlareScale = this->fGlareScale + fStep;
            spSunGlareNode->SetAppCulled(false);
            spSunGlareNode->SetScale(this->fGlareScale);
        }
        if (!spSunGlareNode->GetDisplayObject())
            spSunGlareNode->SetAppCulled(true);
    }
    spSunBaseNode->SetAppCulled((apSky->uiFlags & 4) > 0);
}

// Builds the sun: a billboarded disc and glare quad under the sun root, the sun directional
// light and the pick used for the glare occlusion test.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00544EA0 XB1.2.1 0x82299B70 PC1.2 0x00544F60 PC1.1 0x005393E0 PC1.0 0x00539A60 XB1.0 ?.
void Sun::Initialize(NiNode* apSkyRoot)
{
    SkyObject::Initialize(apSkyRoot);
    spRoot->SetName("Sun Root");

    // Both quads are built attribute by attribute before either shape is made.
    NiPoint3* psunVertices = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    psunVertices[0] = NiPoint3(Sun::fSunBaseSize.uValue.f * -1.0f, Sun::fSunBaseSize.uValue.f, 0.0f);
    psunVertices[1] = NiPoint3(Sun::fSunBaseSize.uValue.f * -1.0f, Sun::fSunBaseSize.uValue.f * -1.0f, 0.0f);
    psunVertices[2] = NiPoint3(Sun::fSunBaseSize.uValue.f, Sun::fSunBaseSize.uValue.f, 0.0f);
    psunVertices[3] = NiPoint3(Sun::fSunBaseSize.uValue.f, Sun::fSunBaseSize.uValue.f * -1.0f, 0.0f);
    NiPoint3* psunNormals = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    psunNormals[0] = NiPoint3::ZERO;
    psunNormals[1] = NiPoint3::ZERO;
    psunNormals[2] = NiPoint3::ZERO;
    psunNormals[3] = NiPoint3::ZERO;
    NiPoint3* pglareVertices = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    pglareVertices[0] = NiPoint3(Sun::fSunGlareSize.uValue.f * -1.0f, Sun::fSunGlareSize.uValue.f, 0.0f);
    pglareVertices[1] = NiPoint3(Sun::fSunGlareSize.uValue.f * -1.0f, Sun::fSunGlareSize.uValue.f * -1.0f, 0.0f);
    pglareVertices[2] = NiPoint3(Sun::fSunGlareSize.uValue.f, Sun::fSunGlareSize.uValue.f, 0.0f);
    pglareVertices[3] = NiPoint3(Sun::fSunGlareSize.uValue.f, Sun::fSunGlareSize.uValue.f * -1.0f, 0.0f);
    NiPoint3* pglareNormals = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    pglareNormals[0] = NiPoint3::ZERO;
    pglareNormals[1] = NiPoint3::ZERO;
    pglareNormals[2] = NiPoint3::ZERO;
    pglareNormals[3] = NiPoint3::ZERO;
    NiColorA defaultColor(1.0f, 0.0f, 0.0f, 1.0f);
    NiColorA* psunColors = new NiColorA[4];
    psunColors[0] = defaultColor;
    psunColors[1] = defaultColor;
    psunColors[2] = defaultColor;
    psunColors[3] = defaultColor;
    NiColorA* pglareColors = new NiColorA[4];
    pglareColors[0] = defaultColor;
    pglareColors[1] = defaultColor;
    pglareColors[2] = defaultColor;
    pglareColors[3] = defaultColor;
    NiPoint2* psunTexture = (NiPoint2*)FormHeap_Allocate(sizeof(NiPoint2) * 4);
    psunTexture[0] = NiPoint2(0.0f, 0.0f);
    psunTexture[1] = NiPoint2(0.0f, 1.0f);
    psunTexture[2] = NiPoint2(1.0f, 0.0f);
    psunTexture[3] = NiPoint2(1.0f, 1.0f);
    NiPoint2* pglareTexture = (NiPoint2*)FormHeap_Allocate(sizeof(NiPoint2) * 4);
    pglareTexture[0] = NiPoint2(0.0f, 0.0f);
    pglareTexture[1] = NiPoint2(0.0f, 1.0f);
    pglareTexture[2] = NiPoint2(1.0f, 0.0f);
    pglareTexture[3] = NiPoint2(1.0f, 1.0f);
    UInt16* ssunVertOrder = (UInt16*)FormHeap_Allocate(sizeof(UInt16) * 6);
    ssunVertOrder[0] = 0; ssunVertOrder[1] = 1; ssunVertOrder[2] = 2;
    ssunVertOrder[3] = 2; ssunVertOrder[4] = 1; ssunVertOrder[5] = 3;
    UInt16* sglareVertOrder = (UInt16*)FormHeap_Allocate(sizeof(UInt16) * 6);
    sglareVertOrder[0] = 0; sglareVertOrder[1] = 1; sglareVertOrder[2] = 2;
    sglareVertOrder[3] = 2; sglareVertOrder[4] = 1; sglareVertOrder[5] = 3;

    spSunBase = new NiTriShape(4, psunVertices, psunNormals, psunColors, psunTexture, 1, NiGeometryData::NBT_METHOD_NONE, 2, ssunVertOrder);

    this->spSunBase->SetName("Sun Geometry");
    this->spSunBase->SetSelectiveUpdate(true);
    spSunBaseNode = new NiBillboardNode;
    this->spSunBaseNode->SetName("Sun Billboard Node");
    this->spSunBaseNode->SetSelectiveUpdate(true);
    ((NiBillboardNode*)(NiAVObject*)this->spSunBaseNode)->SetMode(NiBillboardNode::RIGID_FACE_CAMERA);
    ((NiNode*)(NiAVObject*)this->spSunBaseNode)->AttachChild(this->spSunBase, false);

    spSunGlare = new NiTriShape(4, pglareVertices, pglareNormals, pglareColors, pglareTexture, 1, NiGeometryData::NBT_METHOD_NONE, 2, sglareVertOrder);
    this->spSunGlare->SetName("Sun Glare Geometry");
    spSunGlare->SetSelectiveUpdate(true);
    spSunGlareNode = new NiBillboardNode;
    this->spSunGlareNode->SetName("Sun Glare Billboard Node");
    spSunGlareNode->SetSelectiveUpdate(true);
    ((NiBillboardNode*)(NiAVObject*)spSunGlareNode)->SetMode(NiBillboardNode::RIGID_FACE_CAMERA);
    ((NiAVObject*)spSunGlareNode)->SetScale(fGlareScale);
    ((NiNode*)(NiAVObject*)spSunGlareNode)->AttachChild(spSunGlare, false);
    spRoot->AttachChild(this->spSunBaseNode, false);

    spLight = new NiDirectionalLight;
    this->spLight->SetName("Sun Directional Light");
    spLight->SetDimmer(1.0f);
    spLight->SetAmbientColor(NiColor::WHITE);
    spLight->SetDiffuseColor(NiColor::WHITE);
    spRoot->AttachChild(spLight, false);

    pSunGlarePick = new NiPick;
    this->pSunGlarePick->SetPickType((NiPick::PickType)1);
    pSunGlarePick->SetIntersectType((NiPick::IntersectType)1);
    pSunGlarePick->SetFrontOnly(true);
    pSunGlarePick->SetObserveAppCullFlag(true);
    BSShaderManager::PrepareObject(spSunGlareNode, 10, 0, 1);
    BSShaderManager::PrepareObject(this->spSunBaseNode, 10, 0, 1);
}
