// Engine side of the Switch port (see SwitchPort.h): Oblivion.ini with handheld and docked profiles.
#ifdef __SWITCH__

#include "Port/Win32Compat.h"
#include "Port/Switch/SwitchPort.h"
#include "Port/Platform.h"
#include <string>
#include <vector>

namespace
{
    const char kIni[] = ".\\Oblivion.ini";
    const char kPresetPath[] = "romfs:/preset.txt";

    // Per-profile keys; the inactive profile waits in [SwitchHandheld]/[SwitchDocked], [SwitchPreset] holds what the preset wrote.
    const char* const kapProfileKeys[] = {
        "Display:fGamma", "Display:bActorSelfShadowing", "Display:bShadowsOnGrass", "Display:bDoCanopyShadowPass",
        "Display:bDoActorShadows", "Display:bDoStaticAndArchShadows", "Display:bDrawShadows",
        "Display:iActorShadowCountExt", "Display:iActorShadowCountInt", "Display:fSpecularLOD1", "Display:fSpecularLOD2",
        "Display:fShadowLOD1", "Display:fShadowLOD2", "Display:iShadowFilter", "Display:iShadowMapResolution",
        "Display:iTexMipMapSkip", "Display:iMultiSample", "Display:bDynamicWindowReflections",
        "Display:bDecalsOnSkinnedGeometry", "Display:fDecalLifetime", "Display:fNoLODFarDistancePct",
        "Display:fDefaultFOV", "Display:iSceneScale", "Display:iMaxFPS", "Display:iMaxAnisotropy",
        "Display:bAdaptiveResolution", "Display:iUIScale", "Display:fAdaptiveTargetFPS", "Display:iMaxDecalsPerFrame",
        "BlurShaderHDR:bDoHighDynamicRange", "BlurShader:bUseBlurShader", "Water:bUseWaterReflections",
        "Water:bUseWaterHiRes", "Water:bUseWaterDisplacements", "LOD:fLODFadeOutMultActors", "LOD:fLODFadeOutMultItems",
        "LOD:fLODFadeOutMultObjects", "LOD:fLODMultTrees", "LOD:bDisplayLODLand", "LOD:bDisplayLODBuildings",
        "LOD:bDisplayLODTrees", "General:uGridDistantCount", "General:uGridDistantTreeRange",
        "Grass:fGrassEndDistance", "Grass:fGrassStartFadeDistance", "Grass:iMinGrassSize", "Switch:iRenderScale",
    };

    struct PresetLine
    {
        std::string kSection, kKey, kValue;
        bool bDocked;
        std::string Name() const { return kSection + ":" + kKey; }
    };

    std::vector<std::string> g_kProfileKeys;
    bool g_bForcedDocked;

    // "Section:Key=Value" lines, '#' comments; "Docked." lines are the docked profile's.
    std::vector<PresetLine> ReadPreset(const char* apPath)
    {
        std::vector<PresetLine> kLines;
        FILE* f = fopen(apPath, "r");
        if (!f)
            return kLines;
        char acLine[512];
        while (fgets(acLine, sizeof(acLine), f))
        {
            acLine[strcspn(acLine, "\r\n")] = 0;
            bool bDocked = !strncmp(acLine, "Docked.", 7);
            char* pSection = bDocked ? acLine + 7 : acLine;
            char* pColon = strchr(pSection, ':');
            char* pEq = pColon ? strchr(pColon, '=') : 0;
            if (acLine[0] == '#' || !pEq)
                continue;
            *pColon = *pEq = 0;
            kLines.push_back({pSection, pColon + 1, pEq + 1, bDocked});
        }
        fclose(f);
        return kLines;
    }

    int PresetVersion(const std::vector<PresetLine>& akLines)
    {
        int iVersion = 0;
        for (const PresetLine& k : akLines)
            if (!k.bDocked && k.kSection == "Switch" && k.kKey == "iPresetVersion")
                iVersion = atoi(k.kValue.c_str());
        return iVersion;
    }

    bool IsProfileKey(const std::string& akName)
    {
        for (const std::string& k : g_kProfileKeys)
            if (!_stricmp(k.c_str(), akName.c_str()))
                return true;
        return false;
    }

    void BuildProfileKeys(const std::vector<PresetLine>& akLines)
    {
        g_kProfileKeys.assign(kapProfileKeys, kapProfileKeys + sizeof(kapProfileKeys) / sizeof(kapProfileKeys[0]));
        for (const PresetLine& k : akLines)
            if (k.bDocked && !IsProfileKey(k.Name()))
                g_kProfileKeys.push_back(k.Name());
    }

    // A raw ini value; false when the key is absent.
    bool ReadRaw(const char* apSection, const char* apKey, std::string& akOut)
    {
        static const char kAbsent[] = "\x01";
        char acValue[512];
        GetPrivateProfileStringA(apSection, apKey, kAbsent, acValue, sizeof(acValue), kIni);
        if (!strcmp(acValue, kAbsent))
            return false;
        akOut = acValue;
        return true;
    }

    std::string ActiveProfile()
    {
        std::string k;
        return ReadRaw("Switch", "sProfile", k) ? k : std::string("handheld");
    }

    const char* ProfileSection(const std::string& akProfile)
    {
        return akProfile == "docked" ? "SwitchDocked" : "SwitchHandheld";
    }

    // Where a profile's value of a key lives: the main sections for the active profile and for shared keys.
    bool ReadProfile(const std::string& akProfile, const std::string& akSection, const std::string& akKey,
        std::string& akOut)
    {
        std::string kName = akSection + ":" + akKey;
        if (akProfile == ActiveProfile() || !IsProfileKey(kName))
            return ReadRaw(akSection.c_str(), akKey.c_str(), akOut);
        return ReadRaw(ProfileSection(akProfile), kName.c_str(), akOut);
    }

    void WriteProfile(const std::string& akProfile, const std::string& akSection, const std::string& akKey,
        const std::string& akValue)
    {
        std::string kName = akSection + ":" + akKey;
        if (akProfile == ActiveProfile() || !IsProfileKey(kName))
            WritePrivateProfileStringA(akSection.c_str(), akKey.c_str(), akValue.c_str(), kIni);
        else
            WritePrivateProfileStringA(ProfileSection(akProfile), kName.c_str(), akValue.c_str(), kIni);
    }

    // The docked profile starts as the handheld values with the preset's Docked. lines over them.
    void SeedDocked(const std::vector<PresetLine>& akLines)
    {
        for (const std::string& kName : g_kProfileKeys)
        {
            size_t uiColon = kName.find(':');
            std::string kValue;
            if (ReadRaw(kName.substr(0, uiColon).c_str(), kName.substr(uiColon + 1).c_str(), kValue))
                WritePrivateProfileStringA("SwitchDocked", kName.c_str(), kValue.c_str(), kIni);
        }
        for (const PresetLine& k : akLines)
            if (k.bDocked)
            {
                WritePrivateProfileStringA("SwitchDocked", k.Name().c_str(), k.kValue.c_str(), kIni);
                WritePrivateProfileStringA("SwitchPreset", ("Docked." + k.Name()).c_str(), k.kValue.c_str(), kIni);
            }
        WritePrivateProfileStringA("Switch", "sProfile", "handheld", kIni);
    }

    // A newer preset replaces only values still as it wrote them (an ini without [SwitchPreset] takes it all).
    void ApplyPresetUpdate(const std::vector<PresetLine>& akLines)
    {
        std::string kActive;
        bool bLegacy = !ReadRaw("Switch", "sProfile", kActive);
        for (const PresetLine& k : akLines)
        {
            std::string kShadowName = (k.bDocked ? "Docked." : "") + k.Name();
            std::string kShadow, kValue;
            bool bShadow = ReadRaw("SwitchPreset", kShadowName.c_str(), kShadow);
            std::vector<std::string> kProfiles;
            if (k.bDocked)
                kProfiles.push_back("docked");
            else
            {
                kProfiles.push_back("handheld");
                bool bDockedLine = false;
                for (const PresetLine& o : akLines)
                    bDockedLine |= o.bDocked && o.Name() == k.Name();
                if (!bLegacy && IsProfileKey(k.Name()) && !bDockedLine)
                    kProfiles.push_back("docked");
            }
            for (const std::string& kProfile : kProfiles)
            {
                bool bHave = ReadProfile(kProfile, k.kSection, k.kKey, kValue);
                if (!bHave || !bShadow || kValue == kShadow)
                    WriteProfile(kProfile, k.kSection, k.kKey, k.kValue);
            }
            WritePrivateProfileStringA("SwitchPreset", kShadowName.c_str(), k.kValue.c_str(), kIni);
        }
        if (bLegacy)
            SeedDocked(akLines);
    }

    // The screen's size times Switch:iRenderScale (percent), on the 16:9 sizes the mode list offers.
    void AutoSize(bool abDocked)
    {
        if (!GetPrivateProfileIntA("Switch", "bAutoResolution", 1, kIni))
            return;
        int iScale = (int)GetPrivateProfileIntA("Switch", "iRenderScale", 100, kIni);
        iScale = iScale < 50 ? 50 : iScale > 100 ? 100 : iScale;
        int iW = ((abDocked ? 1920 : 1280) * iScale / 100 + 8) / 16 * 16;
        char acW[16], acH[16];
        snprintf(acW, sizeof(acW), "%d", iW);
        snprintf(acH, sizeof(acH), "%d", iW * 9 / 16);
        port::SetSessionIni("Display", "iSize W", acW);
        port::SetSessionIni("Display", "iSize H", acH);
    }
}

namespace port
{
namespace nx
{
void PrepareIni(bool abFresh)
{
    if (GetFileAttributesA("Data\\Oblivion.esm") == INVALID_FILE_ATTRIBUTES)
    {
        ShowError("Oblivion data not found.",
                  "Copy the Data folder of your own Oblivion installation (with Oblivion.esm and the .bsa archives) "
                  "to sdmc:/switch/oblivion/Data, and optionally Oblivion_default.ini next to it.");
        exit(1);
    }
    std::vector<PresetLine> kPreset = ReadPreset(kPresetPath);
    BuildProfileKeys(kPreset);
    int iVersion = PresetVersion(kPreset);
    if (abFresh)
    {
        port::SetMemoryIni(kIni, "Oblivion_default.ini");
        fprintf(stderr, "Switch: fresh Oblivion.ini in memory for this run (Oblivion_default.ini %s)\n",
                GetFileAttributesA("Oblivion_default.ini") == INVALID_FILE_ATTRIBUTES ? "absent" : "used");
    }
    if (abFresh || GetFileAttributesA(kIni) == INVALID_FILE_ATTRIBUTES)
    {
        // The user's own Oblivion_default.ini if they copied it, then the Switch preset (which keeps the ini,
        // saves and plugins.txt in this folder rather than My Games).
        if (!abFresh)
            CopyFileA("Oblivion_default.ini", kIni, TRUE);
        for (const PresetLine& k : kPreset)
            if (!k.bDocked)
            {
                WritePrivateProfileStringA(k.kSection.c_str(), k.kKey.c_str(), k.kValue.c_str(), kIni);
                WritePrivateProfileStringA("SwitchPreset", k.Name().c_str(), k.kValue.c_str(), kIni);
            }
        SeedDocked(kPreset);
        fprintf(stderr, "Switch: created Oblivion.ini\n");
    }
    else if ((int)GetPrivateProfileIntA("Switch", "iPresetVersion", 0, kIni) < iVersion)
    {
        ApplyPresetUpdate(kPreset);
        fprintf(stderr, "Switch: applied preset version %d\n", iVersion);
    }
}

    bool SwapProfile(bool abDocked)
    {
        AutoSize(abDocked);
        // The file's own values throughout, the profile name included: a session override is this run's, not the
        // profile's.
        port::SetIniFileOnly(true);
        std::string kFrom = ActiveProfile(), kTo = abDocked ? "docked" : "handheld";
        if (kFrom == kTo)
        {
            port::SetIniFileOnly(false);
            return false;
        }
        // The outgoing values to their section, then the incoming ones (where it has them) over the main sections.
        for (const std::string& kName : g_kProfileKeys)
        {
            size_t uiColon = kName.find(':');
            std::string kValue;
            if (ReadRaw(kName.substr(0, uiColon).c_str(), kName.substr(uiColon + 1).c_str(), kValue))
                WritePrivateProfileStringA(ProfileSection(kFrom), kName.c_str(), kValue.c_str(), kIni);
        }
        for (const std::string& kName : g_kProfileKeys)
        {
            size_t uiColon = kName.find(':');
            std::string kValue;
            if (ReadRaw(ProfileSection(kTo), kName.c_str(), kValue))
                WritePrivateProfileStringA(kName.substr(0, uiColon).c_str(), kName.substr(uiColon + 1).c_str(),
                    kValue.c_str(), kIni);
        }
        WritePrivateProfileStringA("Switch", "sProfile", kTo.c_str(), kIni);
        port::SetIniFileOnly(false);
        fprintf(stderr, "Switch: %s profile active\n", kTo.c_str());
        return true;
    }

    unsigned long ProfileKeyCount()
    {
        return (unsigned long)g_kProfileKeys.size() + 2;
    }

    const char* ProfileKey(unsigned long auiIndex)
    {
        // The automatic size follows the profile too.
        if (auiIndex == g_kProfileKeys.size())
            return "Display:iSize W";
        if (auiIndex == g_kProfileKeys.size() + 1)
            return "Display:iSize H";
        return auiIndex < g_kProfileKeys.size() ? g_kProfileKeys[auiIndex].c_str() : 0;
    }

    bool DockForced()
    {
        return g_bForcedDocked;
    }

    void SessionPreset()
    {
        int iCount = 0;
        for (const PresetLine& k : ReadPreset(kPresetPath))
            if (!k.bDocked && k.kSection != "Switch")
            {
                port::SetSessionIni(k.kSection.c_str(), k.kKey.c_str(), k.kValue.c_str());
                iCount++;
            }
        fprintf(stderr, "Switch: handheld preset for this run, %d values\n", iCount);
    }

    void ApplyDockProfile()
    {
        const char* pForce = getenv("SWITCH_FORCE_DOCKED");
        bool bForced = pForce && *pForce == '1' && !IsDocked();
        bool bDocked = bForced || IsDocked();
        g_bForcedDocked = bForced;
        SwapProfile(bDocked);
        if (bForced)   // the docked clocks on the handheld screen
        {
            SetGpuClock(768, false);
            if (!getenv("SWITCH_EMC_MHZ"))
                setenv("SWITCH_EMC_MHZ", "1600", 1);
        }
        else
        {
            // 460.8 MHz is the fastest handheld GPU clock the system profiles use; 0 leaves the clock to the system.
            int iGpuMHz = (int)GetPrivateProfileIntA("Switch", "iHandheldGpuMHz", 0, kIni);
            if (iGpuMHz > 0)
                SetGpuClock((unsigned)iGpuMHz, true);
        }
        fprintf(stderr, "Switch: %s profile\n", bForced ? "docked (forced)" : bDocked ? "docked" : "handheld");
    }
}
}

#endif
