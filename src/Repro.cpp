// Repro scripts: see Repro.h for the format.
#include "Repro.h"
#include "FpsUnlock.h"
#include "RenderThread.h"
#include "BSHavok/bhkWorld.h"
#include "TESShared/BSTimer.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TES.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "BSShared/BSUtilities.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/MenuConsole.h"
#ifdef VIBLIVION
#include "RHI/RHI.h"
#endif
#ifdef VIBLIVION_OBSE
#include "OBSE/Access.h"
#include "OBSE/GameAPI.h"
#include "OBSE/Hooks_Input.h"
#endif
#include <windows.h>
#include <ctype.h>
#include <float.h>
#include <stdarg.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <string>
#include <vector>

#ifdef VIBLIVION
extern SettingT<INISettingCollection> iMaxFPS;                  // FpsUnlock.cpp
#endif
extern SettingT<INISettingCollection> fGlobalTimeMultiplier;    // BSTimer.cpp
extern SettingT<INISettingCollection> sLocalSavePath;           // TESSaveLoadGame.cpp
extern bool bMenusOn;                                           // TESScriptFunctions.cpp
namespace ScreenShot
{
void TakeScreenShot(const char* apFilename);
}

namespace
{
const UInt32 kLoadTimeoutMs = 60000;                // a load that never finishes ends the script
const SInt32 kMaxLinesPerFrame = 64;                // console lines run back to back before a frame passes

enum StepType
{
    STEP_COMMAND,     // a console line
    STEP_FPS,         // iValue frames per second, 0 = off
    STEP_WAIT_TIME,   // fValue game seconds
    STEP_WAIT_FRAMES, // iValue frames
    STEP_WAIT_LOAD,
    STEP_HOLD,        // iValue input, fValue seconds
    STEP_PRESS,
    STEP_RELEASE,     // iValue input, -1 = all
    STEP_TAP,
    STEP_EXPECT,
    STEP_PRINT,
    STEP_ECHO,
    STEP_LET,         // kName = the value of kText
    STEP_REF,         // kName = the reference kText returns
    STEP_VIEW,        // iValue 1 = third person, 0 = first
    STEP_SCREENSHOT,  // kName: the picture's file name
};

enum CompareOp
{
    OP_EQ,
    OP_NE,
    OP_LT,
    OP_LE,
    OP_GT,
    OP_GE
};
const char* const kOpNames[] = {"==", "!=", "<", "<=", ">", ">="};

struct Step
{
    StepType eType;
    SInt32 iLine;         // 1-based line in the script text
    std::string kText;    // the command, expression or text
    std::string kName;    // @let: the value's name
    SInt32 iValue;
    float fValue;
    CompareOp eOp;
    std::string kExpected; // @expect: $name on the right-hand side, when not a literal number
    double dExpected;
    double dTolerance;
};

// A control by name, or a raw key: key:<DIK> (decimal or 0x hex), mouse:<button>.
struct InputName
{
    const char* pName;
    SInt32 iControl;
};
const InputName kInputs[] = {
    {"forward", UACTN_FORWARD},   {"back", UACTN_BACK},         {"left", UACTN_SLDLEFT},  {"right", UACTN_SLDRIGHT},
    {"attack", UACTN_USE},        {"activate", UACTN_ACTIVATE}, {"block", UACTN_BLOCK},   {"cast", UACTN_CAST},
    {"ready", UACTN_RDYITEM},     {"sneak", UACTN_CROUCH},      {"run", UACTN_RUN},       {"autorun", UACTN_TOGGLERUN},
    {"automove", UACTN_AUTOMOVE}, {"jump", UACTN_JUMP},         {"pov", UACTN_TOGGLEPOV}, {"grab", UACTN_GRAB},
};
const SInt32 kInputKeyBase = 0x1000;     // iValue >= this: a raw OBSE key code (keys 0-255, mouse 256+)

// Debug toggles that live outside the save, and the console command that flips each back.
struct Toggle
{
    const char* pCommand;
    bool (*pfnGet)();
    bool bNeedsWorld;
};
bool GetGodMode() { return PlayerCharacter::IsGodMode(); }
bool GetAI() { return g_processManager.bRunScheduals; }
bool GetDetection() { return g_processManager.bRunDetection; }
bool GetSchedules() { return g_processManager.bProcessSche; }
#ifdef VIBLIVION_OBSE
bool GetCombatAI() { return OBSEAccess::CombatController_bProcessCombat<CombatController>(); }
#endif
bool GetCollision() { return TES::QCollisionDisableFlag(); }
bool GetScripts() { return Script::GetProcessScripts(); }
bool GetMenus() { return bMenusOn; }
bool GetDebugText() { return Interface::IsDebugTextVisible(); }
#ifdef VIBLIVION_OBSE
bool GetFlyCam() { return pPlayer && PRIV(pPlayer, PlayerCharacter_bUFOMode); }
#endif
const Toggle kToggles[] = {
    {"ToggleGodMode", GetGodMode, false},     {"ToggleAI", GetAI, false},
    {"ToggleDetection", GetDetection, false}, {"ToggleAiSchedules", GetSchedules, false},
#ifdef VIBLIVION_OBSE
    {"ToggleCombatAI", GetCombatAI, false},
#endif
    {"ToggleCollision", GetCollision, false}, {"ToggleScripts", GetScripts, false},
    {"ToggleMenus", GetMenus, false},         {"ToggleDebugText", GetDebugText, false},
#ifdef VIBLIVION_OBSE
    {"ToggleFlyCam", GetFlyCam, true},
#endif
};
const SInt32 kToggleCount = sizeof(kToggles) / sizeof(kToggles[0]);

// A game or INI setting as it was before the script first changed it.
struct SettingUndo
{
    Setting* pSetting;
    SETTING_VALUE uValue;
    std::string kString;
};

// A @let or @ref value, read back as $name. A reference reads back as its form ID, so "$cuirass.GetPos Z" and
// "prid $cuirass" work.
struct Value
{
    std::string kName;
    double dValue;
    UInt32 uiRefID;    // @ref: the reference's form ID, else 0
    bool bIsRef;
};

enum Phase
{
    PHASE_IDLE,
    PHASE_START,
    PHASE_RUN,
    PHASE_RESTORE
};

struct Run
{
    std::string kTitle;
    std::string kSource;
    std::vector<Step> kSteps;
    size_t uiNext;
    bool bKeep;

    // waits
    bool bWaitLoad;
    SInt32 iSettleFrames;
    SInt32 iStopFrames;            // frames left before a stopped script tears down
    SInt32 iWaitFrames;
    float fWaitTime;
    SInt32 iHoldRelease;           // input released when the current wait ends, -1 none

    // teardown
    std::vector<std::pair<SInt32, SInt32>> kHeld;   // inputs held down, with the key each pressed
    bool abToggles[kToggleCount];
    std::vector<SettingUndo> kSettings;
    SInt32 iFps;                   // the @fps step, 0 = none
    bool bFpsSet;
    float fOldClamp;
    bool bViewSet;
    bool bOldThirdPerson;
    std::string kSaveDirectory;
    std::string kSaveName;
    std::string kSavePath;         // captured before the script can change the save directory
    WIN32_FILE_ATTRIBUTE_DATA kSaveInfo;
    WIN32_FILE_ATTRIBUTE_DATA kCoSaveInfo;
    bool bCoSave;
    bool bLogStarted;
    bool bSaved;
    bool bRestored;                // the world came back from the restore save
    UInt32 uiSelectedFormID;       // prid selection, kept across console pauses
    bool bStopRequested;           // repro stop: ends at the next frame, outside the console
    bool bMenuPaused;              // a menu or the console is open: held keys are temporarily lifted
    bool bWorldLost;               // the player loaded another game or quit: nothing to restore
    bool bClosing;                 // the game is shutting down: no HUD message
    UInt32 uiLastTick;             // GetTickCount() at the last frame, to time load waits
    UInt32 uiWaitMs;               // time spent in the current load wait, not counting the console being open

    // results
    SInt32 iPassed;
    SInt32 iFailed;
    SInt32 iErrors;
    std::vector<Value> kValues;    // @let and @ref values, read back as $name
    std::string kStopReason;
    std::vector<std::string> kLog;
};

struct ReproCompiler : public ScriptCompiler
{
    bool CompileScript(Script* apScript)
    {
        ScriptCompileData kData;
        kData.input = apScript->GetText();
        kData.pCurrentScript = apScript;
        kData.eCompilerIndex = SYSTEM_WINDOW_COMPILER;
        return Compile(apScript, &kData);
    }
};

Phase s_ePhase = PHASE_IDLE;
Run s_kRun;
const Script* s_pCommand;
bool s_bCommandFailed;
bool s_bPlayerMoved;
bool s_bSaving;
bool s_bRestoring;    // Teardown is loading the restore save
ReproCompiler* s_pCompiler;

// ---------------------------------------------------------------------------------------------------------------------
// Text helpers

std::string Trim(const std::string& akText)
{
    size_t uiStart = 0;
    size_t uiEnd = akText.size();
    while (uiStart < uiEnd && isspace((unsigned char)akText[uiStart]))
        uiStart++;
    while (uiEnd > uiStart && isspace((unsigned char)akText[uiEnd - 1]))
        uiEnd--;
    return akText.substr(uiStart, uiEnd - uiStart);
}

std::vector<std::string> Words(const std::string& akText)
{
    std::vector<std::string> kWords;
    size_t i = 0;
    while (i < akText.size())
    {
        while (i < akText.size() && isspace((unsigned char)akText[i]))
            i++;
        size_t uiStart = i;
        while (i < akText.size() && !isspace((unsigned char)akText[i]))
            i++;
        if (i > uiStart)
            kWords.push_back(akText.substr(uiStart, i - uiStart));
    }
    return kWords;
}

bool IsScriptDelim(char acChar) { return isspace((unsigned char)acChar) || acChar == ','; }

// Splits a console command the way ScriptCompiler::SkipWhiteSpace does (spaces, tabs and commas, respecting quotes).
std::vector<std::string> ScriptWords(const std::string& akText)
{
    std::vector<std::string> kWords;
    size_t i = 0;
    while (i < akText.size())
    {
        while (i < akText.size() && IsScriptDelim(akText[i]))
            i++;
        size_t uiStart = i;
        bool bInQuotes = false;
        while (i < akText.size() && (bInQuotes || !IsScriptDelim(akText[i])))
        {
            if (akText[i] == '"')
                bInQuotes = !bInQuotes;
            i++;
        }
        if (i > uiStart)
            kWords.push_back(akText.substr(uiStart, i - uiStart));
    }
    return kWords;
}

bool StartsWithWord(const std::string& akText, const char* apWord)
{
    size_t uiLen = strlen(apWord);
    return akText.size() >= uiLen && !_strnicmp(akText.c_str(), apWord, uiLen) &&
           (akText.size() == uiLen || isspace((unsigned char)akText[uiLen]));
}

// Strips a trailing ';' comment outside double quotes.
std::string StripInlineComment(const std::string& akText)
{
    bool bInQuotes = false;
    for (size_t i = 0; i < akText.size(); i++)
    {
        if (akText[i] == '"')
            bInQuotes = !bInQuotes;
        else if (!bInQuotes && akText[i] == ';')
            return Trim(akText.substr(0, i));
    }
    return Trim(akText);
}

bool IsHeaderLine(const std::string& akLine)
{
    if (akLine.empty() || akLine[0] != '@')
        return false;
    std::vector<std::string> kWords = Words(akLine.substr(1));
    return !kWords.empty() && !_stricmp(kWords[0].c_str(), "repro");
}

bool ParseNumber(const std::string& akText, double& adValue)
{
    if (akText.empty())
        return false;
    char* pEnd = 0;
    adValue = strtod(akText.c_str(), &pEnd);
    return pEnd && !*pEnd && _finite(adValue);  // strtod also reads "inf" and "nan"
}

// "1.5s", "250ms" (game seconds) or "90f" (frames).
bool ParseDuration(const std::string& akText, Step& arStep)
{
    std::string kNumber;
    double dValue;
    if (akText.size() > 2 && !_stricmp(akText.c_str() + akText.size() - 2, "ms"))
    {
        kNumber = akText.substr(0, akText.size() - 2);
        if (!ParseNumber(kNumber, dValue) || dValue < 0.0)
            return false;
        arStep.fValue = (float)(dValue * 0.001);
        arStep.iValue = -1;
        return true;
    }
    char cUnit = akText.empty() ? 0 : (char)tolower((unsigned char)akText[akText.size() - 1]);
    kNumber = akText.substr(0, akText.empty() ? 0 : akText.size() - 1);
    if ((cUnit != 's' && cUnit != 'f') || !ParseNumber(kNumber, dValue) || dValue < 0.0)
        return false;
    if (cUnit == 's')
    {
        arStep.fValue = (float)dValue;
        arStep.iValue = -1;
    }
    else
    {
        if (dValue != floor(dValue) || dValue > 10000000.0)
            return false;
        arStep.iValue = (SInt32)dValue;
    }
    return true;
}

bool ParseInput(const std::string& akText, SInt32& aiInput)
{
    for (size_t i = 0; i < sizeof(kInputs) / sizeof(kInputs[0]); i++)
    {
        if (!_stricmp(akText.c_str(), kInputs[i].pName))
        {
            aiInput = kInputs[i].iControl;
            return true;
        }
    }
    const char* pText = akText.c_str();
    UInt32 uiBase = 0;
    if (!_strnicmp(pText, "key:", 4))
        pText += 4;
    else if (!_strnicmp(pText, "mouse:", 6))
    {
        pText += 6;
        uiBase = 256;
    }
    else
        return false;
    char* pEnd = 0;
    unsigned long ulCode = strtoul(pText, &pEnd, 0);
    if (!*pText || !pEnd || *pEnd || ulCode > (uiBase ? 7ul : 255ul))
        return false;
    aiInput = kInputKeyBase + (SInt32)(uiBase + ulCode);
    return true;
}

std::string InputText(SInt32 aiInput)
{
    if (aiInput < kInputKeyBase)
    {
        for (size_t i = 0; i < sizeof(kInputs) / sizeof(kInputs[0]); i++)
        {
            if (kInputs[i].iControl == aiInput)
                return kInputs[i].pName;
        }
    }
    char acText[32];
    SInt32 iCode = aiInput - kInputKeyBase;
    _snprintf(acText, sizeof(acText) - 1, iCode >= 256 ? "mouse:%d" : "key:%d", iCode >= 256 ? iCode - 256 : iCode);
    acText[sizeof(acText) - 1] = 0;
    return acText;
}

// The function a console line calls: "player.moveto x" -> "moveto".
std::string CommandName(const std::string& akLine)
{
    std::vector<std::string> kWords = ScriptWords(StripInlineComment(akLine));
    if (kWords.empty())
        return std::string();
    const std::string& rFirst = kWords[0];
    bool bInQuotes = false;
    size_t uiDot = std::string::npos;
    for (size_t i = 0; i < rFirst.size(); i++)
    {
        if (rFirst[i] == '"')
            bInQuotes = !bInQuotes;
        else if (!bInQuotes && rFirst[i] == '.')
            uiDot = i;
    }
    return uiDot != std::string::npos ? rFirst.substr(uiDot + 1) : rFirst;
}

bool IsOneOf(const std::string& akName, const char* const* apNames)
{
    for (; *apNames; apNames++)
    {
        if (!_stricmp(akName.c_str(), *apNames))
            return true;
    }
    return false;
}

// Commands that start loading an area; the next line waits for it.
const char* const kLoadCommands[] = {
    "coc",           "CenterOnCell", "cow",      "CenterOnWorld", "coe", "CenterOnExterior", "moveto", "PositionCell",
    "PositionWorld", "load",         "LoadGame", "MoveToMarker",  0};
const char* const kQuitCommands[] = {"qqq", "QuitGame", 0};
const char* const kSaveIniCommands[] = {"saveini", "SaveINIFiles", 0};
const char* const kGameSettingCommands[] = {
    "SetGS", "SetGameSetting", "SetNumericGameSetting", "setngs", "SetStringGameSettingEX", "con_SetGameSetting", 0};
const char* const kIniSettingCommands[] = {
    "SetINI", "SetINISetting", "SetNumericINISetting", "setnis", "SetStringIniSetting", "con_SetINISetting", 0};

// ---------------------------------------------------------------------------------------------------------------------
// Output

void Report(const char* apFormat, ...)
{
    char acLine[1024];
    va_list kArgs;
    va_start(kArgs, apFormat);
    _vsnprintf(acLine, sizeof(acLine) - 1, apFormat, kArgs);
    va_end(kArgs);
    acLine[sizeof(acLine) - 1] = 0;
    Interface::PrintLine("repro: %s", acLine);
    if (Repro::bActive)
        s_kRun.kLog.push_back(acLine);
}

void ShowHud(const char* apText)
{
#ifdef VIBLIVION_OBSE
    QueueUIMessage(apText, 0, 1, 6.0f);
#endif
}

void WriteLog(bool abFinish = true)
{
    FILE* pFile = fopen("Repro.log", "a");
    if (!pFile)
        return;
    time_t kNow = time(0);
    char acTime[64] = "";
    struct tm* pTm = localtime(&kNow);
    if (pTm)
        strftime(acTime, sizeof(acTime), "%Y-%m-%d %H:%M:%S", pTm);
    if (!s_kRun.bLogStarted)
        fprintf(pFile, "== %s  %s  (%s)\n", acTime, s_kRun.kTitle.c_str(), s_kRun.kSource.c_str());
    for (size_t i = 0; i < s_kRun.kLog.size(); i++)
        fprintf(pFile, "   %s\n", s_kRun.kLog[i].c_str());
    if (abFinish)
        fprintf(pFile, "\n");
    fclose(pFile);
    s_kRun.bLogStarted = true;
    s_kRun.kLog.clear();
}

// ---------------------------------------------------------------------------------------------------------------------
// Game access

TESObjectREFR* RawSelectedRef()
{
#ifdef VIBLIVION_OBSE
    InterfaceManager* pIM = InterfaceManager::Instance(false, true);
    return pIM ? PRIV(pIM, InterfaceManager_pPickRef) : 0;
#else
    return 0;
#endif
}

void SetSelectedRef(TESObjectREFR* apRef)
{
    InterfaceManager* pIM = InterfaceManager::Instance(false, true);
    if (pIM)
        pIM->SetTargetREFR(apRef);
}

// Restores the script's prid selection if opening/closing the console cleared InterfaceManager::pPickRef.
TESObjectREFR* ActiveSelectedRef()
{
    TESObjectREFR* pRef = s_kRun.uiSelectedFormID
                              ? dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(s_kRun.uiSelectedFormID))
                              : 0;
    SetSelectedRef(pRef);
    return pRef;
}

ReproCompiler* Compiler()
{
    if (!s_pCompiler)
        s_pCompiler = new ReproCompiler;
    return s_pCompiler;
}

bool IsNameChar(char acChar) { return isalnum((unsigned char)acChar) || acChar == '_'; }

// The $names a line reads, in order.
std::vector<std::string> ValueRefs(const std::string& akText)
{
    std::vector<std::string> kNames;
    for (size_t i = akText.find('$'); i != std::string::npos; i = akText.find('$', i + 1))
    {
        // A name starts with a letter or _, so "costs $5" and a lone $ stay text.
        if (i + 1 >= akText.size() || (!isalpha((unsigned char)akText[i + 1]) && akText[i + 1] != '_'))
            continue;
        size_t uiEnd = i + 1;
        while (uiEnd < akText.size() && IsNameChar(akText[uiEnd]))
            uiEnd++;
        kNames.push_back(akText.substr(i + 1, uiEnd - i - 1));
    }
    return kNames;
}

// Fixed-point decimal (never scientific notation, which Oblivion's ScriptCompiler rejects).
std::string FormatScriptNumber(double adValue, bool abParenthesizeNegative)
{
    char acNumber[64];
    double dVal = fabs(adValue) < 0.5e-8 ? 0.0 : adValue;
    if (fabs(dVal) < 1e15)
    {
        _snprintf(acNumber, sizeof(acNumber) - 1, "%.8f", dVal);
        acNumber[sizeof(acNumber) - 1] = 0;
        char* pDot = strchr(acNumber, '.');
        if (pDot)
        {
            char* pEnd = acNumber + strlen(acNumber);
            while (pEnd > pDot + 1 && pEnd[-1] == '0')
                *--pEnd = 0;
            if (pEnd == pDot + 1)
                *pDot = 0;
        }
    }
    else
    {
        _snprintf(acNumber, sizeof(acNumber) - 1, "%.0f", dVal);
        acNumber[sizeof(acNumber) - 1] = 0;
    }
    if (abParenthesizeNegative && acNumber[0] == '-')
        return std::string("(") + acNumber + ")";
    return acNumber;
}

size_t AddFormRefSlot(std::vector<UInt32>& akFormIDs, UInt32 auiFormID)
{
    size_t uiSlot = 0;
    while (uiSlot < akFormIDs.size() && akFormIDs[uiSlot] != auiFormID)
        uiSlot++;
    if (uiSlot == akFormIDs.size())
        akFormIDs.push_back(auiFormID);
    return uiSlot;
}

// A line with each $name replaced by its @let/@ref value. In an expression, @ref variables outside quotes bind
// directly to local ref variables ("rReproRef0") so standalone "$me", "$me.GetPos X" and "GetDistance $me" all work,
// and negative @let values outside quotes are parenthesized so "x - $low" stays one subtraction.
std::string ExpandValues(const std::string& akText, bool abExpression, std::vector<UInt32>* apFormIDs = 0)
{
    if (akText.find('$') == std::string::npos)
        return akText;
    std::string kOut;
    bool bInQuotes = false;
    for (size_t i = 0; i < akText.size();)
    {
        if (akText[i] == '"')
        {
            bInQuotes = !bInQuotes;
            kOut += akText[i++];
            continue;
        }
        size_t uiEnd = i + 1;
        while (akText[i] == '$' && uiEnd < akText.size() && IsNameChar(akText[uiEnd]))
            uiEnd++;
        const Value* pValue = 0;
        for (size_t v = 0; akText[i] == '$' && v < s_kRun.kValues.size(); v++)
        {
            if (!_stricmp(s_kRun.kValues[v].kName.c_str(), akText.substr(i + 1, uiEnd - i - 1).c_str()))
                pValue = &s_kRun.kValues[v];
        }
        if (!pValue)
        {
            kOut += akText[i++];
            continue;
        }
        if (pValue->bIsRef)
        {
            if (abExpression && apFormIDs && !bInQuotes)
            {
                size_t uiSlot = AddFormRefSlot(*apFormIDs, pValue->uiRefID);
                char acVar[32];
                _snprintf(acVar, sizeof(acVar) - 1, "rReproRef%u", (unsigned int)uiSlot);
                acVar[sizeof(acVar) - 1] = 0;
                kOut += acVar;
            }
            else
            {
                char acID[16];
                _snprintf(acID, sizeof(acID) - 1, "%08X", (unsigned int)pValue->uiRefID);
                acID[sizeof(acID) - 1] = 0;
                kOut += acID;
            }
        }
        else
            kOut += FormatScriptNumber(pValue->dValue, abExpression && !bInQuotes);
        i = uiEnd;
    }
    return kOut;
}

// Saves the next frame presented as Repro_<name>.png (.bmp without the RHI renderer) beside the game.
void TakeScreenshot(const std::string& akName)
{
#ifdef VIBLIVION
    std::string kFile = "Repro_" + akName + (rhi::g_pActiveDevice ? ".png" : ".bmp");
    if (rhi::g_pActiveDevice)
    {
        RenderThreadTouch(RT_TOUCH_GENERAL);  // the frame still drawing would take it
        rhi::RequestScreenshot(kFile.c_str());
    }
    else
        ScreenShot::TakeScreenShot(kFile.c_str());
#else
    std::string kFile = "Repro_" + akName + ".bmp";
    ScreenShot::TakeScreenShot(kFile.c_str());
#endif
    Report("screenshot %s", kFile.c_str());
}

// ScriptCompiler::GetNextWord only splits unquoted "<ref>.<cmd>" when <ref> starts with a letter, whereas quoted
// "\"00000014\".SetAV" works for digit-leading form IDs too. Quote digit-leading hex form IDs before ".<ident>".
std::string QuoteCommandFormRefs(const std::string& akLine)
{
    std::string kOut;
    bool bInQuotes = false;
    for (size_t i = 0; i < akLine.size();)
    {
        if (akLine[i] == '"')
        {
            bInQuotes = !bInQuotes;
            kOut += akLine[i++];
            continue;
        }
        if (bInQuotes)
        {
            kOut += akLine[i++];
            continue;
        }
        size_t uiEnd = i;
        bool bStart = !i || (!IsNameChar(akLine[i - 1]) && akLine[i - 1] != '.' && akLine[i - 1] != '"');
        while (bStart && uiEnd < akLine.size() && uiEnd - i < 8 && isxdigit((unsigned char)akLine[uiEnd]))
            uiEnd++;
        if (uiEnd > i && isdigit((unsigned char)akLine[i]) && uiEnd + 1 < akLine.size() && akLine[uiEnd] == '.' &&
            isalpha((unsigned char)akLine[uiEnd + 1]))
        {
            kOut += '"';
            kOut.append(akLine, i, uiEnd - i);
            kOut += '"';
            i = uiEnd;
            continue;
        }
        kOut += akLine[i++];
    }
    return kOut;
}

// Keep the identity of the line being executed. A command can run unrelated scripts, including during a load.
bool RunCommand(const std::string& akLine, TESObjectREFR* apOwner)
{
    std::string kLine = QuoteCommandFormRefs(akLine);
    Script kScript;
    kScript.SetTemporary();
    kScript.SetText(kLine.c_str());
    s_pCommand = &kScript;
    s_bCommandFailed = false;
    s_bPlayerMoved = false;
    bool bCompiled =
        kScript.CompileAndRun(MenuConsole::Instance(true)->QConsoleCompiler(), SYSTEM_WINDOW_COMPILER, apOwner);
    s_pCommand = 0;
    return bCompiled && !s_bCommandFailed;
}

// Replaces each "<formID>.<func>" outside quotes with a local ref variable ("rReproRef0.<func>"), because the script
// compiler reads numeric form IDs as numbers. Using local ref variables keeps unqualified calls on the script's owner
// (SelectedRef or player) and allows multiple distinct form IDs in the same expression.
void BindFormRefs(std::string& akExpression, std::vector<UInt32>& akFormIDs)
{
    std::string kOut;
    bool bInQuotes = false;
    for (size_t i = 0; i < akExpression.size();)
    {
        if (akExpression[i] == '"')
        {
            bInQuotes = !bInQuotes;
            kOut += akExpression[i++];
            continue;
        }
        if (bInQuotes)
        {
            kOut += akExpression[i++];
            continue;
        }
        size_t uiEnd = i;
        bool bStart = !i || (!IsNameChar(akExpression[i - 1]) && akExpression[i - 1] != '.');
        while (bStart && uiEnd < akExpression.size() && uiEnd - i < 8 && isxdigit((unsigned char)akExpression[uiEnd]))
            uiEnd++;
        // An editor ID can be all hex letters too (Bed01); a form ID is written with its leading digits. A function
        // name follows the dot, which keeps a number such as 14.5 from reading as form 14.
        TESObjectREFR* pRef = 0;
        UInt32 uiFormID = 0;
        if (uiEnd > i && uiEnd + 1 < akExpression.size() && akExpression[uiEnd] == '.' &&
            isalpha((unsigned char)akExpression[uiEnd + 1]) &&
            (uiEnd - i == 8 || isdigit((unsigned char)akExpression[i])))
        {
            uiFormID = (UInt32)strtoul(akExpression.substr(i, uiEnd - i).c_str(), 0, 16);
            pRef = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiFormID));
        }
        if (!pRef)
        {
            kOut += akExpression[i++];
            continue;
        }
        size_t uiSlot = AddFormRefSlot(akFormIDs, uiFormID);
        char acVar[32];
        _snprintf(acVar, sizeof(acVar) - 1, "rReproRef%u", (unsigned int)uiSlot);
        acVar[sizeof(acVar) - 1] = 0;
        kOut += acVar;
        i = uiEnd;
    }
    akExpression = kOut;
}

// Evaluates an expression ("player.GetPos X", "00185fe1.GetPos X", "GetAV Health * 2") in a small script run on the
// selected reference, else the player, with any form-ID references bound to local ref variables. False when it fails
// to compile or encounters a runtime expression error (which clears dataSize). With apRefID the expression returns a
// reference ("player.PlaceAtMe 0001C6D1 1 55 0"), whose form ID goes there (0 when it returned none).
bool Evaluate(const std::string& akExpression, double& adValue, UInt32* apRefID = 0)
{
    const char* pResult = apRefID ? "rReproValue" : "fReproValue";
    std::vector<UInt32> kFormIDs;
    std::string kExpression = ExpandValues(akExpression, true, &kFormIDs);
    BindFormRefs(kExpression, kFormIDs);
    TESObjectREFR* pSelected = ActiveSelectedRef();
    TESObjectREFR* pOwner = pSelected ? pSelected : pPlayer;
    std::string kText = std::string("scn ReproEval\r\n") + (apRefID ? "ref " : "float ") + pResult + "\r\n";
    for (size_t n = 0; n < kFormIDs.size(); n++)
    {
        char acDecl[48];
        _snprintf(acDecl, sizeof(acDecl) - 1, "ref rReproRef%u\r\n", (unsigned int)n);
        acDecl[sizeof(acDecl) - 1] = 0;
        kText += acDecl;
    }
    kText += std::string("begin GameMode\r\nset ") + pResult + " to ";
    kText += kExpression;
    kText += "\r\nend\r\n";
    Script kScript;
    kScript.SetTemporary();
    kScript.SetText(kText.c_str());
    if (!Compiler()->CompileScript(&kScript) || !kScript.GetHeader()->dataSize)
        return false;
    UInt32 uiID = 0;
    if (!kScript.FindVariable(pResult, &uiID))
        return false;
    ScriptLocals* pLocals = kScript.CloneLocals();
    if (!pLocals)
        return false;
    for (size_t n = 0; n < kFormIDs.size(); n++)
    {
        char acVar[32];
        _snprintf(acVar, sizeof(acVar) - 1, "rReproRef%u", (unsigned int)n);
        acVar[sizeof(acVar) - 1] = 0;
        UInt32 uiRefID = 0;
        if (!kScript.FindVariable(acVar, &uiRefID))
        {
            delete pLocals;
            return false;
        }
        double dRef = 0.0;
        Script::PutNumericIDInDouble(kFormIDs[n], dRef);
        pLocals->SetVariable((SInt16)uiRefID, dRef);
    }
    // Run returns false for a normal block that reaches its end, whereas a runtime expression error clears dataSize.
    kScript.Run(pOwner, pLocals, 0, false);
    if (!kScript.GetHeader()->dataSize)
    {
        delete pLocals;
        return false;
    }
    adValue = pLocals->GetVariable(uiID, &kScript);
    if (apRefID)
    {
        Script::GetNumericIDFromDouble(*apRefID, adValue);
        adValue = (double)*apRefID;
    }
    else
    {
        // Reference-returning functions pack the 32-bit form ID into the low dword of a 0.0 double (an IEEE-754
        // subnormal that SSE FTZ flushes to 0.0 on subtraction); unpack it to its integer value so "!= 0" works.
        unsigned long long ullBits = 0;
        memcpy(&ullBits, &adValue, sizeof(ullBits));
        if ((ullBits >> 32) == 0 && (UInt32)ullBits != 0)
            adValue = (double)(UInt32)ullBits;
    }
    delete pLocals;
    return true;
}

// The OBSE key code an input presses now: a control through its current key or mouse binding.
SInt32 InputKey(SInt32 aiInput)
{
#ifdef VIBLIVION_OBSE
    if (g_inputGlobal)
    {
        if (aiInput >= kInputKeyBase)
            return aiInput - kInputKeyBase;
        UInt8 ucKey = g_inputGlobal->KeyboardInputControls[aiInput];
        if (ucKey != 0xFF)
            return ucKey;
        if (g_inputGlobal->MouseInputControls[aiInput] != 0xFF)
            return 256 + g_inputGlobal->GetMouseControlKey((UInt16)aiInput);
    }
#endif
    return -1;
}

void SetKey(SInt32 aiKey, bool abDown)
{
#ifdef VIBLIVION_OBSE
    if (aiKey < 0 || !g_inputGlobal)
        return;
    g_inputGlobal->SetReproHold((UInt16)aiKey, abDown);
#endif
}

bool TapInput(SInt32 aiInput, SInt32 aiLine)
{
    SInt32 iKey = InputKey(aiInput);
    if (iKey < 0)
    {
        Report("line %d: %s is not bound to a key or mouse button", aiLine, InputText(aiInput).c_str());
        s_kRun.iErrors++;
        return false;
    }
#ifdef VIBLIVION_OBSE
    if (g_inputGlobal)
        g_inputGlobal->SetTap((UInt16)iKey);
#endif
    return true;
}

// What the world is still waiting for, or nothing once the player is in a loaded cell with nothing left to load.
std::string NotReadyReason()
{
    if (!pPlayer || !pPlayer->GetParentCell())
        return "the player has no cell";
    if (pSaveLoadGame->GetLoading())
        return "a save is loading";
    char acText[64];
    if (Interface::GetMenuMode())
    {
        _snprintf(acText, sizeof(acText) - 1, "menu %d is open",
                  (int)InterfaceManager::Instance(false, true)->GetEnterStackTop());
        acText[sizeof(acText) - 1] = 0;
        return acText;
    }
    if (pModelLoader && pModelLoader->GetQueuedReferenceCount())
    {
        _snprintf(acText, sizeof(acText) - 1, "%d references still loading",
                  (int)pModelLoader->GetQueuedReferenceCount());
        acText[sizeof(acText) - 1] = 0;
        return acText;
    }
    return std::string();
}

bool WorldReady() { return NotReadyReason().empty(); }

void JournalSettingPtr(Setting* apSetting);

// The value a journaled setting had before the script.
SETTING_VALUE JournaledValue(Setting* apSetting)
{
    for (size_t i = 0; i < s_kRun.kSettings.size(); i++)
    {
        if (s_kRun.kSettings[i].pSetting == apSetting)
            return s_kRun.kSettings[i].uValue;
    }
    return apSetting->uValue;
}

// Starts the physics clock on a step boundary. When frames are shorter than a physics step (240 FPS against 1/60 s
// or 1/120 s steps), physics runs on only some frames, and which ones depends on how many frames earlier loads took.
// Lining it up when the script starts, after each load and at each @fps change puts a line on the same physics
// phase every run.
void AlignPhysicsStep()
{
#ifdef VIBLIVION
    bhkWorld::ResetTimeRemainder();
#endif
}

// Settings the game reads once at startup take effect now: [HAVOK] bPhysicsInterpolation. Returns whether the
// fixed-step interpolation mode flipped so the frame's physics step can realign cleanly before the next line.
bool ApplyLiveSettings()
{
#ifdef VIBLIVION
    bool bBefore = bhkWorld::bFixedStepInterp;
    FpsUnlock::ApplyPhysicsSettings();
    if (bhkWorld::bFixedStepInterp != bBefore)
    {
        bhkWorld::fInterpAlpha = 0.0f;
        return true;
    }
#endif
    return false;
}

// Remembers a setting before the line changes it, once per setting.
void JournalSetting(const std::string& akLine)
{
    std::string kClean = StripInlineComment(akLine);
    std::string kName = CommandName(kClean);
    bool bGame = IsOneOf(kName, kGameSettingCommands);
    if (!bGame && !IsOneOf(kName, kIniSettingCommands))
        return;
    std::vector<std::string> kWords = ScriptWords(kClean);
    if (kWords.size() < 2)
        return;
    std::string kSetting = kWords[1];
    if (kSetting.size() >= 2 && kSetting[0] == '"' && kSetting[kSetting.size() - 1] == '"')
        kSetting = kSetting.substr(1, kSetting.size() - 2);
    else if (!kSetting.empty() && kSetting[0] == '"')
        return;
    // OBSE's SetStringIniSetting / SetStringGameSettingEX pass "setting|value" (or a custom leading separator char).
    if (!_stricmp(kName.c_str(), "SetStringIniSetting") || !_stricmp(kName.c_str(), "SetStringGameSettingEX"))
    {
        char cSep = '|';
        if (kSetting.size() >= 2 && !isalnum((unsigned char)kSetting[0]) && kSetting[0] != '_')
        {
            cSep = kSetting[0];
            kSetting.erase(0, 1);
        }
        size_t uiSep = kSetting.find(cSep);
        if (uiSep == std::string::npos)
            return;
        kSetting.erase(uiSep);
    }
    kSetting = Trim(kSetting);
    Setting* pSetting = 0;
    if (bGame)
        SettingT<GameSettingCollection>::stCollection.SettingsA.GetAt(kSetting.c_str(), pSetting);
    else
        (&SettingT<INISettingCollection>::stCollection)->Get(kSetting.c_str(), pSetting);
    JournalSettingPtr(pSetting);
}

// Remembers a setting's value the first time anything changes it.
void JournalSettingPtr(Setting* apSetting)
{
    Setting* pSetting = apSetting;
    if (!pSetting)
        return;
    for (size_t i = 0; i < s_kRun.kSettings.size(); i++)
    {
        if (s_kRun.kSettings[i].pSetting == pSetting)
            return;
    }
    SettingUndo kUndo;
    kUndo.pSetting = pSetting;
    kUndo.uValue = pSetting->uValue;
    if (pSetting->DataType() == Setting::ST_STRING && pSetting->uValue.str)
        kUndo.kString = pSetting->uValue.str;
    s_kRun.kSettings.push_back(kUndo);
}

// Refuse to restore or clean up if the recorded files changed while the script was running.
bool UnchangedFile(const std::string& akPath, const WIN32_FILE_ATTRIBUTE_DATA& arOriginal)
{
    WIN32_FILE_ATTRIBUTE_DATA kNow;
    return GetFileAttributesExA(akPath.c_str(), GetFileExInfoStandard, &kNow) &&
           kNow.nFileSizeHigh == arOriginal.nFileSizeHigh && kNow.nFileSizeLow == arOriginal.nFileSizeLow &&
           !CompareFileTime(&kNow.ftLastWriteTime, &arOriginal.ftLastWriteTime) &&
           !CompareFileTime(&kNow.ftCreationTime, &arOriginal.ftCreationTime);
}

bool MissingFile(const std::string& akPath)
{
    return GetFileAttributesA(akPath.c_str()) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND;
}

bool RecoveryIntact()
{
    return UnchangedFile(s_kRun.kSavePath + ".ess", s_kRun.kSaveInfo) &&
           (s_kRun.bCoSave ? UnchangedFile(s_kRun.kSavePath + ".obse", s_kRun.kCoSaveInfo)
                           : MissingFile(s_kRun.kSavePath + ".obse"));
}

bool SaveForRestore()
{
    if (!sLocalSavePath.uValue.str)
        return false;
    std::string kDirectory = BSUtilities::pPersonalPath;
    kDirectory += sLocalSavePath.uValue.str;
    CreateDirectoryA(kDirectory.c_str(), 0);
    // Own a new directory, never an existing slot. The main menu enumerates only top-level saves for Continue.
    static UInt32 uiSequence;
    for (int i = 0; i < 100; ++i)
    {
        char acName[48];
        sprintf(acName, "Repro_%08X_%08X", (UInt32)GetCurrentProcessId(), (UInt32)GetTickCount() + ++uiSequence);
        s_kRun.kSaveDirectory = kDirectory + acName;
        s_kRun.kSaveName = std::string(acName) + "\\Restore";
        s_kRun.kSavePath = kDirectory + s_kRun.kSaveName;
        if (s_kRun.kSavePath.size() + 5 >= MAX_PATH)
            return false;
        if (!CreateDirectoryA(s_kRun.kSaveDirectory.c_str(), 0))
        {
            DWORD uiError = GetLastError();
            if (uiError == ERROR_FILE_EXISTS || uiError == ERROR_ALREADY_EXISTS)
                continue;
            return false;
        }
        s_bSaving = true;
        bool bSaved = pSaveLoadGame->SaveGame(0, s_kRun.kSaveName.c_str(), false);
        s_bSaving = false;
        std::string kSave = s_kRun.kSavePath + ".ess";
        std::string kCoSave = s_kRun.kSavePath + ".obse";
        if (!GetFileAttributesExA(kSave.c_str(), GetFileExInfoStandard, &s_kRun.kSaveInfo))
        {
            RemoveDirectoryA(s_kRun.kSaveDirectory.c_str());  // only succeeds if empty
            return false;
        }
        Report("Recovery save: %s (load \"%s\")", kSave.c_str(), s_kRun.kSaveName.c_str());
        s_kRun.bCoSave = GetFileAttributesExA(kCoSave.c_str(), GetFileExInfoStandard, &s_kRun.kCoSaveInfo) != 0;
#ifdef VIBLIVION_OBSE
        if (!s_kRun.bCoSave || (!s_kRun.kCoSaveInfo.nFileSizeLow && !s_kRun.kCoSaveInfo.nFileSizeHigh))
        {
            Report("ERROR  missing or empty OBSE recovery file");
            return false;
        }
#else
        if (!s_kRun.bCoSave && !MissingFile(kCoSave))
            return false;
#endif
        if (!bSaved || (!s_kRun.kSaveInfo.nFileSizeLow && !s_kRun.kSaveInfo.nFileSizeHigh))
            return false;
        WriteLog(false);  // close the log before executing commands so the path survives a crash
        return true;
    }
    return false;
}

void DeleteRestoreSave()
{
    if (!RecoveryIntact() || !DeleteFileA((s_kRun.kSavePath + ".ess").c_str()) ||
        (s_kRun.bCoSave && !DeleteFileA((s_kRun.kSavePath + ".obse").c_str())) ||
        !RemoveDirectoryA(s_kRun.kSaveDirectory.c_str()))
    {
        Report("ERROR  could not safely remove recovery files for %s", s_kRun.kSavePath.c_str());
        s_kRun.iErrors++;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Parsing

bool AddError(SInt32 aiLine, const char* apMessage, const std::string& akText)
{
    Interface::PrintLine("repro: line %d: %s: %s", aiLine, apMessage, akText.c_str());
    return false;
}

bool ParseExpect(const std::string& akArgs, Step& arStep)
{
    std::vector<std::string> kWords = Words(akArgs);
    size_t uiOp = 0;
    SInt32 iOp = -1;
    for (; uiOp < kWords.size() && iOp < 0; uiOp++)
    {
        for (SInt32 i = 0; i < 6; i++)
        {
            if (kWords[uiOp] == kOpNames[i] || (i == OP_EQ && kWords[uiOp] == "="))
                iOp = i;
        }
    }
    if (iOp < 0 || uiOp < 2 || uiOp >= kWords.size())
        return false;
    uiOp--;
    std::string kExpression;
    for (size_t i = 0; i < uiOp; i++)
        kExpression += (i ? " " : "") + kWords[i];
    const std::string& rExpected = kWords[uiOp + 1];
    if (rExpected.size() >= 2 && rExpected[0] == '$' && (isalpha((unsigned char)rExpected[1]) || rExpected[1] == '_'))
    {
        for (size_t c = 1; c < rExpected.size(); c++)
        {
            if (!IsNameChar(rExpected[c]))
                return false;
        }
        arStep.kExpected = rExpected.substr(1);
    }
    else if (!ParseNumber(rExpected, arStep.dExpected))
        return false;
    arStep.dTolerance = 0.0;
    size_t uiRest = uiOp + 2;
    if (uiRest < kWords.size())
    {
        // "+- 0.05", "+-0.05", "~ 0.05", "~0.05"
        std::string kTol = kWords[uiRest];
        std::string kMark;
        if (!kTol.compare(0, 2, "+-"))
            kMark = "+-";
        else if (!kTol.compare(0, 1, "~"))
            kMark = "~";
        if (kMark.empty())
            return false;
        kTol = kTol.substr(kMark.size());
        if (kTol.empty())
        {
            if (++uiRest >= kWords.size())
                return false;
            kTol = kWords[uiRest];
        }
        if (!ParseNumber(kTol, arStep.dTolerance) || arStep.dTolerance < 0.0 || uiRest + 1 != kWords.size())
            return false;
    }
    if ((iOp == OP_LT || iOp == OP_GT) && arStep.dTolerance > 0.0)
        return false;  // a tolerance only widens ==, !=, <= and >=
    arStep.eOp = (CompareOp)iOp;
    arStep.kText = kExpression;
    return true;
}

bool ParseScript(const char* apText, Run& arRun)
{
    if (!apText)
        return false;
    if ((unsigned char)apText[0] == 0xEF && (unsigned char)apText[1] == 0xBB && (unsigned char)apText[2] == 0xBF)
        apText += 3;
    std::vector<std::string> kLines;
    for (const char* p = apText; *p;)
    {
        const char* pEnd = p + strcspn(p, "\r\n");
        kLines.push_back(std::string(p, pEnd - p));
        p = pEnd;
        if (*p == '\r')
            p++;
        if (*p == '\n')
            p++;
    }
    bool bOk = true;
    bool bHeader = false;
    for (size_t i = 0; i < kLines.size(); i++)
    {
        SInt32 iLine = (SInt32)i + 1;
        std::string kLine = Trim(kLines[i]);
        if (kLine.empty() || kLine[0] == ';' || kLine[0] == '#' || !kLine.compare(0, 2, "//"))
            continue;
        Step kStep;
        kStep.iLine = iLine;
        kStep.iValue = 0;
        kStep.fValue = 0.0f;
        kStep.eOp = OP_EQ;
        kStep.dExpected = 0.0;
        kStep.dTolerance = 0.0;
        if (kLine[0] != '@')
        {
            if (!bHeader)
                return AddError(iLine, "a repro script starts with \"@repro <title>\"", kLine);
            kStep.eType = STEP_COMMAND;
            kStep.kText = StripInlineComment(kLine);
            if (kStep.kText.empty())
                continue;
            std::string kCmd = CommandName(kStep.kText);
            if (IsOneOf(kCmd, kQuitCommands))
                bOk = AddError(iLine, "a script cannot quit the game (it could not put things back)", kLine);
            else if (IsOneOf(kCmd, kSaveIniCommands))
                bOk = AddError(iLine, "a script cannot write the INI file (its setting changes are temporary)", kLine);
            arRun.kSteps.push_back(kStep);
            continue;
        }
        std::vector<std::string> kWords = Words(kLine.substr(1));
        std::string kDirective = kWords.empty() ? std::string() : kWords[0];
        std::string kArgs = Trim(kLine.substr(kLine.find(kDirective) + kDirective.size()));
        if (!_stricmp(kDirective.c_str(), "repro"))
        {
            if (bHeader)
                bOk = AddError(iLine, "@repro must appear once, on the first line", kLine);
            bHeader = true;
            arRun.kTitle = kArgs.empty() ? "untitled" : kArgs;
            continue;
        }
        if (!bHeader)
            return AddError(iLine, "a repro script starts with \"@repro <title>\"", kLine);
        if (_stricmp(kDirective.c_str(), "echo"))
        {
            kArgs = StripInlineComment(kArgs);
            kWords = Words(kDirective + " " + kArgs);
        }
        if (!_stricmp(kDirective.c_str(), "fps"))
        {
            double dFps = 0.0;
            kStep.eType = STEP_FPS;
            if (!_stricmp(kArgs.c_str(), "off"))
                kStep.iValue = 0;
            else if (ParseNumber(kArgs, dFps) && dFps >= 10.0 && dFps <= 1000.0 && dFps == floor(dFps))
                kStep.iValue = (SInt32)dFps;
            else
                bOk = AddError(iLine, "@fps takes a whole number from 10 to 1000, or off", kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "screenshot"))
        {
            // @screenshot before_landing -> Repro_before_landing.png beside the game
            kStep.eType = STEP_SCREENSHOT;
            bool bName = !kArgs.empty();
            for (size_t c = 0; c < kArgs.size(); c++)
                bName = bName && (IsNameChar(kArgs[c]) || kArgs[c] == '-' || kArgs[c] == '.');
            kStep.kName = kArgs;
            if (!bName)
                bOk = AddError(iLine, "@screenshot takes a file name (letters, digits, _ - .)", kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "view"))
        {
            kStep.eType = STEP_VIEW;
            kStep.iValue = !_stricmp(kArgs.c_str(), "third") ? 1 : 0;
            if (_stricmp(kArgs.c_str(), "third") && _stricmp(kArgs.c_str(), "first"))
                bOk = AddError(iLine, "@view takes first or third", kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "wait"))
        {
            if (!_stricmp(kArgs.c_str(), "load"))
                kStep.eType = STEP_WAIT_LOAD;
            else if (kWords.size() == 2 && ParseDuration(kArgs, kStep))
                kStep.eType = kStep.iValue >= 0 ? STEP_WAIT_FRAMES : STEP_WAIT_TIME;
            else
                bOk = AddError(iLine, "@wait takes a duration (1.5s, 250ms, 90f) or load", kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "hold"))
        {
            kStep.eType = STEP_HOLD;
            Step kTime = kStep;
            if (kWords.size() != 3 || !ParseInput(kWords[1], kStep.iValue) || !ParseDuration(kWords[2], kTime) ||
                kTime.iValue >= 0)
                bOk = AddError(iLine, "@hold takes an input and a time (forward 4s)", kLine);
            kStep.fValue = kTime.fValue;
        }
        else if (!_stricmp(kDirective.c_str(), "press") || !_stricmp(kDirective.c_str(), "tap"))
        {
            kStep.eType = tolower((unsigned char)kDirective[0]) == 'p' ? STEP_PRESS : STEP_TAP;
            if (kWords.size() != 2 || !ParseInput(kWords[1], kStep.iValue))
                bOk = AddError(iLine, "unknown input", kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "release"))
        {
            kStep.eType = STEP_RELEASE;
            if (kWords.size() == 2 && !_stricmp(kWords[1].c_str(), "all"))
                kStep.iValue = -1;
            else if (kWords.size() != 2 || !ParseInput(kWords[1], kStep.iValue))
                bOk = AddError(iLine, "unknown input", kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "expect"))
        {
            kStep.eType = STEP_EXPECT;
            if (!ParseExpect(kArgs, kStep))
                bOk = AddError(iLine, "@expect takes <expression> <==|!=|<|<=|>|>=> <number|$name> [+- <tolerance>]",
                               kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "print"))
        {
            kStep.eType = STEP_PRINT;
            kStep.kText = kArgs;
            if (kArgs.empty())
                bOk = AddError(iLine, "@print takes an expression", kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "let") || !_stricmp(kDirective.c_str(), "ref"))
        {
            // @let start = player.GetPos X
            // @ref cuirass = player.PlaceAtMe 0001C6D1 1 55 0
            kStep.eType = tolower((unsigned char)kDirective[0]) == 'r' ? STEP_REF : STEP_LET;
            size_t uiEquals = kArgs.find('=');
            if (uiEquals != std::string::npos)
            {
                kStep.kName = Trim(kArgs.substr(0, uiEquals));
                kStep.kText = Trim(kArgs.substr(uiEquals + 1));
            }
            bool bName = !kStep.kName.empty() && !isdigit((unsigned char)kStep.kName[0]);
            for (size_t c = 0; c < kStep.kName.size(); c++)
                bName = bName && IsNameChar(kStep.kName[c]);
            if (!bName || kStep.kText.empty())
                bOk = AddError(iLine,
                               kStep.eType == STEP_REF ? "@ref takes <name> = <expression> (letters, digits, _)"
                                                       : "@let takes <name> = <expression> (letters, digits, _)",
                               kLine);
        }
        else if (!_stricmp(kDirective.c_str(), "echo"))
        {
            kStep.eType = STEP_ECHO;
            kStep.kText = kArgs;
        }
        else if (!_stricmp(kDirective.c_str(), "keep"))
        {
            if (!kArgs.empty())
                bOk = AddError(iLine, "@keep takes no arguments", kLine);
            arRun.bKeep = true;
            continue;
        }
        else
        {
            bOk = AddError(iLine, "unknown directive", kLine);
            continue;
        }
        arRun.kSteps.push_back(kStep);
    }
    if (!bHeader)
        return AddError(1, "a repro script starts with \"@repro <title>\"", std::string());
    // Every $name must come from an earlier @let or @ref.
    std::vector<std::pair<std::string, bool>> kDefined;  // (name, bIsRef)
    for (size_t i = 0; i < arRun.kSteps.size(); i++)
    {
        const Step& rStep = arRun.kSteps[i];
        if (rStep.eType != STEP_COMMAND && rStep.eType != STEP_EXPECT && rStep.eType != STEP_PRINT &&
            rStep.eType != STEP_LET && rStep.eType != STEP_REF && rStep.eType != STEP_ECHO)
            continue;
        std::vector<std::string> kRefs = ValueRefs(rStep.kText);
        if (!rStep.kExpected.empty())
            kRefs.push_back(rStep.kExpected);
        for (size_t r = 0; r < kRefs.size(); r++)
        {
            bool bFound = false;
            for (size_t d = 0; d < kDefined.size(); d++)
                bFound = bFound || !_stricmp(kDefined[d].first.c_str(), kRefs[r].c_str());
            if (!bFound)
                bOk = AddError(rStep.iLine, "no earlier @let or @ref sets this value", "$" + kRefs[r]);
        }
        if (rStep.eType == STEP_EXPECT && !rStep.kExpected.empty())
        {
            for (size_t d = 0; d < kDefined.size(); d++)
            {
                if (!_stricmp(kDefined[d].first.c_str(), rStep.kExpected.c_str()) && kDefined[d].second &&
                    ((rStep.eOp != OP_EQ && rStep.eOp != OP_NE) || rStep.dTolerance > 0.0))
                {
                    bOk = AddError(rStep.iLine,
                                   "@expect against a @ref value only supports == and != (without tolerance)",
                                   "$" + rStep.kExpected);
                }
            }
        }
        if (rStep.eType == STEP_LET || rStep.eType == STEP_REF)
        {
            bool bIsRef = rStep.eType == STEP_REF;
            size_t d = 0;
            while (d < kDefined.size() && _stricmp(kDefined[d].first.c_str(), rStep.kName.c_str()))
                d++;
            if (d == kDefined.size())
                kDefined.push_back(std::make_pair(rStep.kName, bIsRef));
            else
                kDefined[d].second = bIsRef;
        }
    }
    return bOk;
}

// ---------------------------------------------------------------------------------------------------------------------
// Running

bool IsHeld(SInt32 aiInput)
{
    for (size_t i = 0; i < s_kRun.kHeld.size(); i++)
    {
        if (s_kRun.kHeld[i].first == aiInput)
            return true;
    }
    return false;
}

// Lets go of an input (-1: all), by the key it pressed even if its binding has changed since.
void Release(SInt32 aiInput)
{
    for (size_t i = 0; i < s_kRun.kHeld.size(); i++)
    {
        if (aiInput < 0 || s_kRun.kHeld[i].first == aiInput)
        {
            if (!s_kRun.bMenuPaused)
                SetKey(s_kRun.kHeld[i].second, false);
            s_kRun.kHeld.erase(s_kRun.kHeld.begin() + i);
            i--;
        }
    }
}

bool Press(SInt32 aiInput, SInt32 aiLine)
{
    if (IsHeld(aiInput))
        return true;
    SInt32 iKey = InputKey(aiInput);
    if (iKey < 0)
    {
        Report("line %d: %s is not bound to a key or mouse button", aiLine, InputText(aiInput).c_str());
        s_kRun.iErrors++;
        return false;
    }
    SetKey(iKey, true);
    s_kRun.kHeld.push_back(std::make_pair(aiInput, iKey));
    return true;
}

// Sets the frame step. iMaxFPS goes through the settings journal, so its value before the script is what teardown
// puts back, whatever else changed it.
void SetFps(SInt32 aiFps)
{
    if (!s_kRun.bFpsSet)
    {
        s_kRun.bFpsSet = true;
        s_kRun.fOldClamp = appTimer.QClampMs();
    }
    s_kRun.iFps = aiFps;
    appTimer.SetClampMs(aiFps ? 1000.0f / (float)aiFps : s_kRun.fOldClamp);
#ifdef VIBLIVION
    JournalSettingPtr(&iMaxFPS);
    iMaxFPS.uValue.u = aiFps ? (UInt32)aiFps : JournaledValue(&iMaxFPS).u;
#endif
}

// A wait of game time, counted in frames when the step is fixed: adding up 1/N s in floats can run a frame long.
// False when the wait is under half a frame and the next line can run now.
bool WaitTime(float afSeconds)
{
    if (s_kRun.iFps)
    {
        s_kRun.iWaitFrames = (SInt32)floor(afSeconds * (float)s_kRun.iFps + 0.5f);
        return s_kRun.iWaitFrames > 0;
    }
    s_kRun.fWaitTime = afSeconds;
    return afSeconds > 0.0f;
}

// Adds the time since the last frame to the current load wait, leaving out time the console was open (the player
// reading it) and long gaps (the window in the background); true once the wait has run out.
bool LoadTimedOut()
{
    UInt32 uiNow = GetTickCount();
    UInt32 uiStep = uiNow - s_kRun.uiLastTick;
    s_kRun.uiLastTick = uiNow;
    MenuConsole* pConsole = MenuConsole::Instance(false);
    if (!(pConsole && pConsole->IsVisible()))
        s_kRun.uiWaitMs += uiStep < 250 ? uiStep : 250;
    return s_kRun.uiWaitMs > kLoadTimeoutMs;
}

void Check(const Step& arStep)
{
    const Value* pExpectedVal = 0;
    if (!arStep.kExpected.empty())
    {
        for (size_t v = 0; v < s_kRun.kValues.size(); v++)
        {
            if (!_stricmp(s_kRun.kValues[v].kName.c_str(), arStep.kExpected.c_str()))
                pExpectedVal = &s_kRun.kValues[v];
        }
    }
    if (pExpectedVal && pExpectedVal->bIsRef)
    {
        double dUnused = 0.0;
        UInt32 uiActualRefID = 0;
        if (!Evaluate(arStep.kText, dUnused, &uiActualRefID))
        {
            Report("line %d: ERROR  %s could not be evaluated", arStep.iLine, arStep.kText.c_str());
            s_kRun.iErrors++;
            return;
        }
        bool bPass =
            arStep.eOp == OP_EQ ? (uiActualRefID == pExpectedVal->uiRefID) : (uiActualRefID != pExpectedVal->uiRefID);
        if (bPass)
            s_kRun.iPassed++;
        else
            s_kRun.iFailed++;
        Report("%s  %s = %08X  (expected %s %08X)", bPass ? "PASS" : "FAIL", arStep.kText.c_str(),
               (unsigned int)uiActualRefID, kOpNames[arStep.eOp], (unsigned int)pExpectedVal->uiRefID);
        return;
    }
    double dValue = 0.0;
    if (!Evaluate(arStep.kText, dValue))
    {
        Report("line %d: ERROR  %s could not be evaluated", arStep.iLine, arStep.kText.c_str());
        s_kRun.iErrors++;
        return;
    }
    double dExpected = pExpectedVal ? pExpectedVal->dValue : arStep.dExpected;
    bool bPass = false;
    double dTol = arStep.dTolerance;
    switch (arStep.eOp)
    {
        case OP_EQ: bPass = fabs(dValue - dExpected) <= dTol; break;
        case OP_NE: bPass = fabs(dValue - dExpected) > dTol; break;
        case OP_LT: bPass = dValue < dExpected; break;
        case OP_LE: bPass = dValue <= dExpected + dTol; break;
        case OP_GT: bPass = dValue > dExpected; break;
        case OP_GE: bPass = dValue >= dExpected - dTol; break;
    }
    if (bPass)
        s_kRun.iPassed++;
    else
        s_kRun.iFailed++;
    char acTol[48] = "";
    if (dTol > 0.0)
        _snprintf(acTol, sizeof(acTol) - 1, " +- %g", dTol);
    Report("%s  %s = %.4f  (expected %s %g%s)", bPass ? "PASS" : "FAIL", arStep.kText.c_str(), dValue,
           kOpNames[arStep.eOp], dExpected, acTol);
}

// Runs steps until one waits; false when the script is done.
bool RunSteps()
{
    for (SInt32 iLines = 0; s_kRun.uiNext < s_kRun.kSteps.size(); iLines++)
    {
        if (iLines >= kMaxLinesPerFrame)
            return true;
        const Step& rStep = s_kRun.kSteps[s_kRun.uiNext++];
        switch (rStep.eType)
        {
            case STEP_COMMAND:
            {
                std::string kLine = ExpandValues(rStep.kText, false);
                Interface::PrintLine("> %s", kLine.c_str());
                JournalSetting(kLine);
                TESObjectREFR* pSelected = ActiveSelectedRef();
                bool bRan = RunCommand(kLine, pSelected);
                std::string kCmd = CommandName(rStep.kText);
                if (!_stricmp(kCmd.c_str(), "load") || !_stricmp(kCmd.c_str(), "LoadGame"))
                {
                    SetSelectedRef(0);
                    s_kRun.uiSelectedFormID = 0;
                }
                else
                {
                    TESObjectREFR* pNow = RawSelectedRef();
                    s_kRun.uiSelectedFormID = pNow ? pNow->GetFormID() : 0;
                }
                if (!bRan)
                {
                    // Later lines depend on this one, so stop rather than run them against the wrong state.
                    Report("line %d: ERROR  console command failed: %s", rStep.iLine, kLine.c_str());
                    s_kRun.iErrors++;
                    s_kRun.uiNext = s_kRun.kSteps.size();
                    return false;
                }
                bool bModeChanged = IsOneOf(kCmd, kIniSettingCommands) && ApplyLiveSettings();
                if (IsOneOf(kCmd, kLoadCommands))
                {
                    s_kRun.bWaitLoad = true;
                    s_kRun.uiWaitMs = 0;
                    s_kRun.iSettleFrames = 1;
                    return true;
                }
                if (bModeChanged)
                {
                    AlignPhysicsStep();
                    s_kRun.iWaitFrames = 1;
                    return true;
                }
                break;
            }
            case STEP_FPS:
            {
                SInt32 iOldFps = s_kRun.iFps;
                SetFps(rStep.iValue);
                Report(rStep.iValue ? "fixed step 1/%d s" : "fixed step off", rStep.iValue);
                if (rStep.iValue != iOldFps)
                {
                    // appTimer and Havok already sampled the old delta this frame; start the next step on the new
                    // delta.
                    AlignPhysicsStep();
                    s_kRun.iWaitFrames = 1;
                    return true;
                }
                break;
            }
            case STEP_VIEW:
                if (!s_kRun.bViewSet)
                {
                    s_kRun.bViewSet = true;
                    s_kRun.bOldThirdPerson = pPlayer->Is3rdPerson();
                }
                if (pPlayer->Is3rdPerson() != (rStep.iValue != 0))
                    pPlayer->SetFirstPerson(!rStep.iValue);
                break;
            case STEP_SCREENSHOT:
                // The frame after the picture's is let pass too, so later lines cannot change it.
                TakeScreenshot(rStep.kName);
                s_kRun.iWaitFrames = 2;
                return true;
            case STEP_WAIT_TIME:
                if (WaitTime(rStep.fValue))
                    return true;
                break;
            case STEP_WAIT_FRAMES:
                s_kRun.iWaitFrames = rStep.iValue;
                if (rStep.iValue > 0)
                    return true;
                break;
            case STEP_WAIT_LOAD:
                s_kRun.bWaitLoad = true;
                s_kRun.uiWaitMs = 0;
                s_kRun.iSettleFrames = 1;
                return true;
            case STEP_HOLD:
            {
                // An input already down from @press stays down after the hold.
                bool bWasHeld = IsHeld(rStep.iValue);
                if (!Press(rStep.iValue, rStep.iLine))
                    break;
                if (!bWasHeld)
                    s_kRun.iHoldRelease = rStep.iValue;
                if (!WaitTime(rStep.fValue))
                    s_kRun.iWaitFrames = 1;  // held for at least one frame
                return true;
            }
            case STEP_PRESS: Press(rStep.iValue, rStep.iLine); break;
            case STEP_RELEASE: Release(rStep.iValue); break;
            case STEP_TAP:
                if (!TapInput(rStep.iValue, rStep.iLine))
                    break;
                s_kRun.iWaitFrames = 1;
                return true;
            case STEP_EXPECT: Check(rStep); break;
            case STEP_PRINT:
            case STEP_LET:
            case STEP_REF:
            {
                double dValue = 0.0;
                UInt32 uiRefID = 0;
                bool bRef = rStep.eType == STEP_REF;
                if (!Evaluate(rStep.kText, dValue, bRef ? &uiRefID : 0))
                {
                    Report("line %d: ERROR  %s could not be evaluated", rStep.iLine, rStep.kText.c_str());
                    s_kRun.iErrors++;
                    break;
                }
                if (bRef && !dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiRefID)))
                {
                    // Later lines would act on nothing, so stop as a console line that fails does.
                    Report("line %d: ERROR  %s returned no reference", rStep.iLine, rStep.kText.c_str());
                    s_kRun.iErrors++;
                    s_kRun.uiNext = s_kRun.kSteps.size();
                    return false;
                }
                if (rStep.eType == STEP_PRINT)
                {
                    Report("%s = %.4f", rStep.kText.c_str(), dValue);
                    break;
                }
                if (bRef)
                    Report("$%s = %08X  (%s)", rStep.kName.c_str(), (unsigned int)uiRefID, rStep.kText.c_str());
                else
                    Report("$%s = %.4f  (%s)", rStep.kName.c_str(), dValue, rStep.kText.c_str());
                size_t v = 0;
                while (v < s_kRun.kValues.size() && _stricmp(s_kRun.kValues[v].kName.c_str(), rStep.kName.c_str()))
                    v++;
                if (v == s_kRun.kValues.size())
                    s_kRun.kValues.push_back(Value());
                s_kRun.kValues[v].kName = rStep.kName;
                s_kRun.kValues[v].dValue = dValue;
                s_kRun.kValues[v].uiRefID = bRef ? uiRefID : 0;
                s_kRun.kValues[v].bIsRef = bRef;
                break;
            }
            case STEP_ECHO: Report("%s", ExpandValues(rStep.kText, false).c_str()); break;
        }
    }
    return false;
}

// Lets go of held inputs and puts back the frame step and every journaled setting, newest first.
void RestoreSettings()
{
    Release(-1);
    if (s_kRun.bFpsSet)
        appTimer.SetClampMs(s_kRun.fOldClamp);  // iMaxFPS is in the settings journal
    for (size_t i = s_kRun.kSettings.size(); i-- > 0;)
    {
        SettingUndo& rUndo = s_kRun.kSettings[i];
        if (rUndo.pSetting->DataType() == Setting::ST_STRING)
            *rUndo.pSetting = rUndo.kString.c_str();
        else
            rUndo.pSetting->uValue = rUndo.uValue;
    }
    s_kRun.kSettings.clear();
    s_kRun.bFpsSet = false;
    ApplyLiveSettings();
}

void RestoreToggles()
{
    bool bInWorld = !s_kRun.bWorldLost && pPlayer && pPlayer->GetParentCell();
    for (SInt32 i = 0; i < kToggleCount; i++)
    {
        if (kToggles[i].bNeedsWorld && !bInWorld)
            continue;
        if (kToggles[i].pfnGet() != s_kRun.abToggles[i] && !RunCommand(kToggles[i].pCommand, 0))
        {
            Report("ERROR  could not restore %s", kToggles[i].pCommand);
            s_kRun.iErrors++;
        }
    }
}

// Puts back what the script changed, in reverse: inputs, the frame step, settings, the view, the world, then toggles.
void Teardown()
{
    RestoreSettings();
    SetSelectedRef(0);
    s_kRun.uiSelectedFormID = 0;
    if (!s_kRun.bWorldLost && !s_kRun.bSaved && s_kRun.bViewSet && pPlayer &&
        pPlayer->Is3rdPerson() != s_kRun.bOldThirdPerson)
        pPlayer->SetFirstPerson(!s_kRun.bOldThirdPerson);
    s_ePhase = PHASE_IDLE;
    if (s_kRun.bSaved && !s_kRun.bWorldLost)
    {
        s_bRestoring = true;
        bool bSamePath =
            sLocalSavePath.uValue.str &&
            s_kRun.kSavePath == std::string(BSUtilities::pPersonalPath) + sLocalSavePath.uValue.str + s_kRun.kSaveName;
        bool bLoaded = bSamePath && RecoveryIntact() && pSaveLoadGame->LoadGame(0, s_kRun.kSaveName.c_str(), false);
        s_bRestoring = false;
        if (bLoaded)
        {
            s_kRun.uiWaitMs = 0;
            s_kRun.uiLastTick = GetTickCount();
            s_ePhase = PHASE_RESTORE;
        }
        else
        {
            if (s_kRun.bViewSet && pPlayer && pPlayer->Is3rdPerson() != s_kRun.bOldThirdPerson)
                pPlayer->SetFirstPerson(!s_kRun.bOldThirdPerson);
            Report("ERROR  recovery save missing, changed or unreadable: %s", s_kRun.kSaveName.c_str());
            s_kRun.iErrors++;
        }
    }
    RestoreToggles();
}

void Finish()
{
    if (s_kRun.bSaved && s_kRun.bRestored)
    {
        DeleteRestoreSave();
    }
    else if (s_kRun.bSaved)
        Report("world not restored; check the recovery save at %s.ess", s_kRun.kSavePath.c_str());
    char acSummary[256];
    const char* pVerdict = s_kRun.iFailed || s_kRun.iErrors ? "FAIL" : s_kRun.iPassed ? "PASS" : "DONE";
    if (!s_kRun.kStopReason.empty() && !s_kRun.iErrors)
        pVerdict = "STOPPED";
    _snprintf(acSummary, sizeof(acSummary) - 1, "%s: %s (%d passed, %d failed, %d errors)", s_kRun.kTitle.c_str(),
              pVerdict, s_kRun.iPassed, s_kRun.iFailed, s_kRun.iErrors);
    acSummary[sizeof(acSummary) - 1] = 0;
    if (!s_kRun.kStopReason.empty())
        Report("stopped: %s", s_kRun.kStopReason.c_str());
    Report("%s", acSummary);
    WriteLog();
    s_ePhase = PHASE_IDLE;
    Repro::bActive = false;
    char acHud[300];
    _snprintf(acHud, sizeof(acHud) - 1, "Repro %s - results in the console", acSummary);
    acHud[sizeof(acHud) - 1] = 0;
    if (!s_kRun.bClosing)
        ShowHud(acHud);
}

void EndRun()
{
    Teardown();
    if (s_ePhase == PHASE_IDLE)
        Finish();
}
}  // namespace

namespace Repro
{
bool bActive;

void CloseConsole()
{
    MenuConsole* pConsole = MenuConsole::Instance(false);
    if (pConsole && pConsole->IsVisible())
    {
        pConsole->ToggleVisible();
        InterfaceManager::Instance(false, true)->PopFromEnterStack(3, 0);
    }
}

bool IsScript(const char* apFirstLine) { return apFirstLine && IsHeaderLine(Trim(apFirstLine)); }

bool IsScriptText(const char* apText)
{
    if (!apText)
        return false;
    const char* p = apText;
    if ((unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF)
        p += 3;
    while (*p)
    {
        const char* pEnd = p + strcspn(p, "\r\n");
        std::string kLine = Trim(std::string(p, pEnd - p));
        p = pEnd;
        if (*p == '\r')
            p++;
        if (*p == '\n')
            p++;
        if (kLine.empty() || kLine[0] == ';' || kLine[0] == '#' || !kLine.compare(0, 2, "//"))
            continue;
        return IsHeaderLine(kLine);
    }
    return false;
}

bool Start(const char* apText, const char* apSource)
{
    if (bActive)
    {
        Interface::PrintLine("repro: a script is already running (\"repro stop\" ends it)");
        return false;
    }
    if (!pPlayer || !pPlayer->GetParentCell() || pSaveLoadGame->GetLoading())
    {
        Interface::PrintLine("repro: load a game first; scripts run in the world");
        return false;
    }
    s_kRun = Run();
    s_kRun.kSource = apSource ? apSource : "";
    s_kRun.iHoldRelease = -1;
    if (!ParseScript(apText, s_kRun))
    {
        Interface::PrintLine("repro: not started; fix the lines above");
        s_kRun = Run();
        return false;
    }
    for (SInt32 i = 0; i < kToggleCount; i++)
        s_kRun.abToggles[i] = kToggles[i].pfnGet();
    JournalSettingPtr(&fGlobalTimeMultiplier);  // sgtm and scripts change it without naming the setting
    s_kRun.uiLastTick = GetTickCount();
    s_ePhase = PHASE_START;
    bActive = true;
    Report("%s: %u steps from %s", s_kRun.kTitle.c_str(), (UInt32)s_kRun.kSteps.size(), s_kRun.kSource.c_str());

    CloseConsole();
    SetSelectedRef(0);
    char acHud[300];
    _snprintf(acHud, sizeof(acHud) - 1, "Repro: %s", s_kRun.kTitle.c_str());
    acHud[sizeof(acHud) - 1] = 0;
    ShowHud(acHud);
    return true;
}

// Asks the script to stop; the next frame tears it down, so a load never starts from inside the console's key handler.
void Stop(const char* apReason)
{
    if ((s_ePhase == PHASE_START || s_ePhase == PHASE_RUN) && !s_kRun.bStopRequested)
    {
        s_kRun.bStopRequested = true;
        if (s_kRun.kStopReason.empty())
            s_kRun.kStopReason = apReason ? apReason : "stopped";
    }
}

void OnPlayerMoved(const Script* apScript)
{
    if (s_pCommand && apScript == s_pCommand)
        s_bPlayerMoved = true;
}

void OnCommandFailure(const Script* apScript)
{
    if (s_pCommand && apScript == s_pCommand && !s_bPlayerMoved)
        s_bCommandFailed = true;
}

bool IsRecoverySave(const char* apName)
{
    if (!(s_bSaving || s_bRestoring) || !apName)
        return false;
    return !_stricmp(apName, s_kRun.kSaveName.c_str()) || !_stricmp(apName, (s_kRun.kSavePath + ".ess").c_str());
}

void OnWorldReplaced()
{
    if (s_pCommand || s_bRestoring)
        return;
    if (s_ePhase == PHASE_START || s_ePhase == PHASE_RUN)
    {
        s_kRun.bWorldLost = true;
        Stop("another game was loaded or the game went to the main menu");
    }
    else if (s_ePhase == PHASE_RESTORE)
    {
        s_kRun.bWorldLost = true;
        s_kRun.kStopReason = "the restore was interrupted by another load or a return to the main menu";
    }
}

// The game is closing: put settings back before it writes the INI, and leave the world as it is.
void Shutdown()
{
    if (s_ePhase == PHASE_IDLE)
        return;
    // Only what outlives the session: settings go to the INI. The world and the toggles end with the game.
    s_kRun.bClosing = true;
    s_kRun.bWorldLost = true;
    if (s_kRun.kStopReason.empty())
        s_kRun.kStopReason = "the game was closed";
    RestoreSettings();
    Finish();
}

void Tick()
{
    switch (s_ePhase)
    {
        case PHASE_START:
            if (s_kRun.bStopRequested)
            {
                EndRun();
                return;
            }
            if (!WorldReady())
            {
                if (LoadTimedOut())
                {
                    s_kRun.kStopReason = "the world was not ready within 60 s (" + NotReadyReason() + ")";
                    EndRun();
                }
                return;
            }
            if (!s_kRun.bKeep)
            {
                s_kRun.bSaved = SaveForRestore();
                if (!s_kRun.bSaved)
                {
                    s_kRun.iErrors++;
                    s_kRun.kStopReason = "could not save the game to restore it afterwards (add @keep to run without)";
                    EndRun();
                    return;
                }
            }
            AlignPhysicsStep();
            s_ePhase = PHASE_RUN;
            return;
        case PHASE_RUN: break;
        case PHASE_RESTORE:
            if (!s_kRun.bWorldLost && !WorldReady())
            {
                if (!LoadTimedOut())
                    return;
                Report("ERROR  the restore load did not finish");
                s_kRun.iErrors++;
            }
            else if (!s_kRun.bWorldLost)
                s_kRun.bRestored = true;
            Finish();
            return;
        default: bActive = false; return;
    }

    if (s_kRun.iStopFrames > 0)
    {
        // A stuck load's picture is being taken; tear down once it is.
        if (--s_kRun.iStopFrames <= 0)
            EndRun();
        return;
    }
    if (s_kRun.bStopRequested)
    {
        EndRun();
        return;
    }

    bool bPaused = Interface::GetMenuMode() != 0;
    if (bPaused != s_kRun.bMenuPaused)
    {
        s_kRun.bMenuPaused = bPaused;
        for (size_t i = 0; i < s_kRun.kHeld.size(); i++)
            SetKey(s_kRun.kHeld[i].second, !bPaused);
        if (!bPaused)
            AlignPhysicsStep();
    }
    if (s_kRun.bWaitLoad)
    {
        if (!WorldReady())
        {
            if (LoadTimedOut())
            {
                // Show what the game was stuck on, then stop once the picture is taken.
                s_kRun.kStopReason = "a load did not finish within 60 s (" + NotReadyReason() + ")";
                TakeScreenshot("stopped");
                s_kRun.iStopFrames = 3;
            }
            return;
        }
        if (s_kRun.iSettleFrames-- > 0)
        {
            if (s_kRun.iSettleFrames == 0)
                AlignPhysicsStep();  // aligned before the resume frame's bhkWorld::SetDeltaTime runs
            return;
        }
        s_kRun.bWaitLoad = false;
    }
    if (s_kRun.bMenuPaused)
        return;
    if (s_kRun.iWaitFrames > 0)
    {
        if (--s_kRun.iWaitFrames > 0)
            return;
    }
    else if (s_kRun.fWaitTime > 0.0f)
    {
        s_kRun.fWaitTime -= appTimer.fDelta;
        if (s_kRun.fWaitTime > 0.0f)
            return;
    }
    if (s_kRun.iHoldRelease >= 0)
    {
        Release(s_kRun.iHoldRelease);
        s_kRun.iHoldRelease = -1;
    }
    if (!RunSteps())
        EndRun();
}

bool ConsoleCommand(const char* apLine)
{
    std::string kLine = Trim(apLine ? apLine : "");
    if (!StartsWithWord(kLine, "repro"))
        return false;
    std::string kArgs = Trim(kLine.substr(5));
    if (!_stricmp(kArgs.c_str(), "stop"))
    {
        if (s_ePhase == PHASE_IDLE)
            Interface::PrintLine("repro: no script is running");
        else if (s_ePhase == PHASE_RESTORE)
            Interface::PrintLine("repro: already stopping; the world is being restored");
        else
        {
            Stop("stopped from the console");
            CloseConsole();
        }
        return true;
    }
    if (kArgs.empty())
    {
        std::vector<std::string> kLines;
        MenuConsole::ReadClipboardLines(kLines, true);
        std::string kText;
        for (size_t i = 0; i < kLines.size(); i++)
            kText += kLines[i] + "\n";
        if (!IsScriptText(kText.c_str()))
        {
            Interface::PrintLine("repro: the clipboard holds no script (its first line must be \"@repro <title>\")");
            Interface::PrintLine("repro: usage: repro | repro <file> | repro stop");
            return true;
        }
        Start(kText.c_str(), "clipboard");
        return true;
    }
    std::string kPath = kArgs;
    if (kPath.size() >= 2 && kPath[0] == '"' && kPath[kPath.size() - 1] == '"')
        kPath = kPath.substr(1, kPath.size() - 2);
    FILE* pFile = fopen(kPath.c_str(), "rb");
    if (!pFile)
    {
        Interface::PrintLine("repro: cannot open '%s'", kPath.c_str());
        return true;
    }
    std::string kRaw;
    char acBuffer[4096];
    for (;;)
    {
        size_t uiRead = fread(acBuffer, 1, sizeof(acBuffer), pFile);
        kRaw.append(acBuffer, uiRead);
        if (uiRead < sizeof(acBuffer))
            break;
    }
    bool bReadError = ferror(pFile) != 0;
    fclose(pFile);
    if (bReadError)
    {
        Interface::PrintLine("repro: cannot read '%s'", kPath.c_str());
        return true;
    }
    std::vector<std::string> kLines;
    MenuConsole::ParseTextLines(kRaw.c_str(), kLines, true, true);
    std::string kText;
    for (size_t i = 0; i < kLines.size(); i++)
        kText += kLines[i] + "\n";
    Start(kText.c_str(), kPath.c_str());
    return true;
}
}  // namespace Repro
