// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESDataHandler.h).
#ifndef GAME_TESDATAHANDLER_H
#define GAME_TESDATAHANDLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESSkill.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum COUNT_TYPE
{
    COUNT_ALL = 0,
    COUNT_MASTERS = 1,
    COUNT_PLUGINS = 2,
    COUNT_ACTIVE = 3,
};

// Owner of the loaded plugins and form lists ("DataHandler" in xOBSE). Only the
// members used so far are declared.
class TESSkill;
class TESSound;
class TESForm;
class BirthSign;
class NiPoint3;

class TESRegionDataManager;
struct InventoryChanges;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TESRegionList;
class TESClass;

class TESTopic;
class TESPackage;
class TESClimate;
class TESWeather;
class EnchantmentItem;
class SpellItem;
class TESHair;
class TESEyes;
class TESRace;
class TESLandTexture;
class TESFaction;
class Script;
class TESGlobal;
class TESQuest;
class TESCombatStyle;
class TESLoadScreen;
class TESWaterForm;
class TESEffectShader;
class TESObjectANIO;
class TESObjectList;
class TESFile;

// CLASS TESDataHandler. Name src: OR PDB
// Per-thread game flag bytes (PC: TLS +0x184..+0x186; Xbox: after the Havok TLS).
extern __declspec(thread) UInt8 g_tlsbAllowChanges;    // Name src: inferred
extern __declspec(thread) UInt8 g_tlsbSaveLoad;        // Name src: inferred
extern __declspec(thread) UInt8 g_tlsbLoadingTempData; // Name src: inferred
#define TLS_BYTE_0x184 g_tlsbSaveLoad
#define TLS_BYTE_0x185 g_tlsbAllowChanges
#define TLS_BYTE_0x186 g_tlsbLoadingTempData
#define TLS_BYTE(off) TLS_BYTE_##off

class ItemChange;
// Type location src: OR PDB.
class TESDataHandler
{
    friend class TESSaveLoadGame;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClearingData(bool a) { bClearingData = a; }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // The flag lives in thread-local storage.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    bool GetSaveLoad() { return (bool&)TLS_BYTE(0x184); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    void SetSaveLoad(bool abNewbool) { (bool&)TLS_BYTE(0x184) = abNewbool; }
#else
    // 1.0 and 1.1 keep the flag in the data handler (CCA); 1.2 moved it to thread-local storage.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSaveLoad() { return bSaveLoad; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSaveLoad(bool abNewbool) { bSaveLoad = abNewbool; }
#endif
    class TESGlobal* GetGlobal(const char* apGlobalID);
    // Name src: OR PDB
    TESGlobal* GetGlobal(UInt32);
    void CloseAllTES();
    class TESObjectANIO* GetAnimObject(class TESIdleForm* apIdle, SInt32 aiIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044A2B0 XB1.2.1 0x82167BA8 PC1.2 0x0044A490 PC1.1 0x00445C60 PC1.0 0x00445DC0 XB1.0 ?.
    SInt32 BuildFileList(char* apDataPath);
    // Reports one texture map of a node to the unused textures log.
    void PrintTextureInfo(const class NiTexturingProperty::Map* apMap, class NiTriBasedGeom* apGeom, const char* apMapName,
        const char* apModel, bool abShader);
    // Walks a model and reports the textures of its geometry.
    void CheckTexturesRecurse(class NiAVObject* apNode, const char* apModel);
    // Tests the model of every base object.
    void CheckModels(bool abUpdateBounds);
    void CheckForNiRawImageData(char* pFilename);
    // Places a reference to a base form in a cell or world space, reusing an existing one if given.
    TESObjectREFR* CreateReferenceAtLocation(TESBoundObject* apObject, const NiPoint3& aLocation, const NiPoint3& aDirection,
        TESObjectCELL* apInterior, TESWorldSpace* apWorld, TESObjectREFR* apReference);
    // Calls a function for the references in range of a position.
    void EnumReferencesCloseToRef(TESObjectREFR* apRef, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
        bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004473A0 XB1.2.1 0x82166FE0 PC1.2 0x004475C0 PC1.1 0x004437A0 PC1.0 0x004438C0 XB1.0 ?.
    TESClass* GetClass(UInt32 classID);
    // Name src: OR PDB
    TESClass* GetClass(const char*);
    TESTopic* GetTopic(UInt32 topicID);
    // Name src: OR PDB
    TESTopic* GetTopic(const char*);
    // Name src: OR PDB
    TESTopic* GetTopic(DIALOGUE_TYPE, SInt32);
    TESFile* GetCompiledFile(SInt32 index);
    UInt32 CountCompiled();
    // Returns the skill form of a skill index (0-20).
    // Releases a runtime form ID when it was the last one handed out.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00446B40 XB1.2.1 ? PC1.2 0x00446DE0 PC1.1 0x00442F50 PC1.0 0x00443080 XB1.0 ?.
    void RemoveIDFromDataHandler(UInt32 aiID);
    // Removes a created base form.
    void ReleaseForm(TESForm* pKill);
    // Finds a loaded file by name.
    TESFile* GetListFile(char* apName);
    // Creates the exterior cell at grid coordinates.
    TESObjectCELL* NewCell(char* apName, SInt32 aiX, SInt32 aiY, TESWorldSpace* apWorldSpace);
    // Name src: OR PDB
    TESObjectCELL* NewCell(char*);
    // Handles a group header while loading a file.
    bool FormGroupLoadsInGame(TESFile* apFile, FORM* apFormGroup);
    // Creates and loads the form of the current record.
    SInt32 ConstructObject(TESFile* pFile, bool abNoExistingForms);
    // Loads the records of a file.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044F0C0 XB1.2.1 0x82169E60 PC1.2 0x0044F2A0 PC1.1 0x00449C40 PC1.0 0x00449DB0 XB1.0 ?.
    SInt32 ConstructObjectList(TESFile* pFile, bool abNoExistingForms);
    // Loads the selected plugin files and links their forms.
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum DAT_ERROR
    {
        DAT_ERROR_GENERIC = 0,
        DAT_ERROR_NO_FILE = 1,
        DAT_ERROR_LINK = 2,
        DAT_ERROR_UNKNOWN_FORM = 3,
        DAT_ERROR_FILE_FAILURE = 4,
    };
private:
    // Reports a load failure of the given kind.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DataError(DAT_ERROR aeError);
public:
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1: single flag
    // Name & args src: OR PDB; args: 1.0 exe (one bool).
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00449F40 PC1.0 0x0044A0D0 XB1.0 ?.
    SInt32 CompileFiles(bool abDownloadedContentOnly);
#else
    SInt32 CompileFiles(bool abDownloadedContentOnly, bool abUpdatePluginOnly);
#endif
#ifdef VIBLIVION
    // Keeps the plugin names of a Loadorder.ini, one double null terminated list, so the order outlives the file
    // list: rebuilding that list sorts the files by time stamp again, and every compile re-applies this order.
    // Name src: inferred.
    void SetLoadOrder(const char* apNames, UInt32 aiSize);
    // Moves the named files to the front of the file list, in the order they were named, masters ahead of plugins.
    // Name src: inferred.
    void ApplyLoadOrder();
#endif // VIBLIVION
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 CountCheckedFiles(COUNT_TYPE type);
    void GenerateDefaultObjects();
    void SortAllList();
    void SortInteriorCells();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00446AF0 XB1.2.1 ? PC1.2 0x00446D90 PC1.1 0x00441C20 PC1.0 0x00441CA0 XB1.0 ?.
    TESSkill* GetSkill(char skillIndex);
    // Looks up a sound form by ID. Name src: OR PDB
    TESSound* GetSound(UInt32 aiFormID);
    // Writes a form to the active plugin when it was changed by it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004470B0 XB1.2.1 0x821655F8 PC1.2 0x004472D0 PC1.1 0x00441980 PC1.0 0x00441A00 XB1.0 ?.
    bool SaveForm(TESForm* pForm, bool master);
    // Whether a form ID belongs to a form created at runtime (0xFF index).
    bool IsFormIDCreated(UInt32 aiFormID);
    // Called around loading the saved globals. Names unknown.
    void SetMasterFileLargeBuffer(SInt32 aiLargeBuffer);
    void UpdateAutoCalcNPCs();
#ifdef XENON
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8216F5E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void LoadUpdatePlugin();
    // Opens the downloaded-content plugins; true when any was added. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8216F2C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 Unk_8216F2C0();
    // Unlinks a file from the file list and deletes it; false when it is not listed. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82168260 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool Unk_82168260(TESFile* apFile);
#endif
    // Worldspace a cell belongs to, looked up by position.
    void CreateBarterContainer(TESObjectREFR* apVendor);
    UInt32 GetNextID();
#ifdef VIBLIVION
    UInt32 GetNextIDUnlocked();
#endif
    // Looks up a form by ID.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004471A0 XB1.2.1 0x82166908 PC1.2 0x004473C0 PC1.1 0x00443720 PC1.0 0x00443840 XB1.0 ?.
    TESForm* LookupForm(UInt32 formID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESForm* GetFormByNumericID(UInt32 aiFormID);
    TESObjectCELL* GetCellByEditorID(const char* apEditorID);
    // Finds the worldspace and grid of an exterior cell editor ID.
    TESWorldSpace* GetExtCellDataFromFileByEditorID(const char* apCellID, SInt32& aiOutX, SInt32& aiOutY);
    // Adds a form to the list of its type. Name src: EXE
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044D950 XB1.2.1 0x821656A0 PC1.2 0x0044DB30 PC1.1 0x00448B50 PC1.0 0x00448CB0 XB1.0 ?.
    bool AddFormToDataHandler(TESForm* pNew);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0044A270 XB1.2.1 ? PC1.2 0x0044A450 PC1.1 0x00445C20 PC1.0 0x00445D80 XB1.0 ?.
    TESObjectCELL* GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorldSpace, bool abCreateCell);
    TESObjectCELL* GetCellFromCellCoord(SInt32 aiX, SInt32 aiY, TESWorldSpace* apWorldSpace, bool abCreateCell);
    // Worldspace that owns a cell, checking the last match first.
    TESWorldSpace* GetWorldSpaceForCell(TESObjectCELL* apCell);
    void RunAllPersistentRefScripts();
    // Initializes the forms of listScripts, then runs the persistent reference scripts.
    void FixAllScriptIDs();
    void UnloadCell(TESObjectCELL* apCell);
    // Name src: OR PDB
    void UnloadCell(char*);
    // Name src: OR PDB
    void UnloadCell(SInt32, SInt32, TESWorldSpace*);
    // Looks up a form by editor ID.
    TESSound* GetSound(const char* soundID);
    // Calls a callback for the references near a position.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00446B90 XB1.2.1 ? PC1.2 0x00446E20 PC1.1 0x004430B0 PC1.0 0x004431E0 XB1.0 ?.
    void EnumReferencesCloseToPoint(TESObjectCELL* apPoint1Cell, const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                      bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData);

    // Frees every loaded form and file.
    BOOL ClearData();
    void CleanUpBadForms();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00447160 XB1.2.1 0x821668B0 PC1.2 0x00447380 PC1.1 0x004436E0 PC1.0 0x00443800 XB1.0 ?.
    TESForm* GetFormByEditorID(const char* apEditorID);

    // FUNCTION PC1.2.1 0x00446D80 XB1.2.1 0x82164220 PC1.2 0x00446FA0 PC1.1 0x00443300 PC1.0 0x00443410 XB1.0 ?.
    TESDataHandler();
    // FUNCTION PC1.2.1 0x004491D0 XB1.2.1 0x82164550 PC1.2 0x004493B0 PC1.1 0x004435B0 PC1.0 0x004436D0 XB1.0 ?.
    ~TESDataHandler();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESPackage*>* GetPackageList() { return &listPackages; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESWorldSpace*>* GetWorldSpaceList() { return &listWorldSpaces; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESClimate*>* GetClimateList() { return &listClimates; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESWeather*>* GetWeatherList() { return &listWeather; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<EnchantmentItem*>* GetEnchantmentItemList() { return &listEnchantmentItems; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<SpellItem*>* GetSpellItemList() { return &listSpellItems; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESHair*>* GetHairList() { return &listHair; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESEyes*>* GetEyesList() { return &listEyes; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESRace*>* GetRaceList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESLandTexture*>* GetLandTextList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESClass*>* GetClassList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESFaction*>* GetFactionList() { return &listFactions; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<Script*>* GetScriptList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESSound*>* GetSoundList() { return &listSounds; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESGlobal*>* GetGlobalList() { return &listGlobals; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESQuest*>* GetQuestList() { return &listQuests; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<BirthSign*>* GetBirthSignList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESCombatStyle*>* GetCombatStyleList() { return &listCombatStyles; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESLoadScreen*>* GetLoadScreenList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESWaterForm*>* GetWaterList() { return &listWater; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESEffectShader*>* GetEffectShaderList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESObjectANIO*>* GetAnimObjectList() { return &animObjects; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESTopic*>* GetTopicList();

private:
    TESObjectList* pObjectList;         // 000. Name src: OR PDB
    BSSimpleList<TESPackage*> listPackages; // 004 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESWorldSpace*> listWorldSpaces; // 00C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESClimate*> listClimates; // 014 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESWeather*> listWeather; // 01C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<EnchantmentItem*> listEnchantmentItems; // 024 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<SpellItem*> listSpellItems; // 02C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESHair*> listHair; // 034 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESEyes*> listEyes; // 03C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESRace*> listRaces; // 044 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESLandTexture*> listLandTexts; // 04C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESClass*> listClasses; // 054 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESFaction*> listFactions; // 05C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<Script*> listScripts; // 064 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESSound*> listSounds; // 06C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESGlobal*> listGlobals; // 074 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESTopic*> listTopics; // 07C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESQuest*> listQuests; // 084 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<BirthSign*> listBirthSigns; // 08C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESCombatStyle*> listCombatStyles; // 094 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESLoadScreen*> listLoadScreens; // 09C Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESWaterForm*> listWater; // 0A4 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESEffectShader*> listEffectShaders; // 0AC Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESObjectANIO*> animObjects; // 0B4 Name src: OR PDB. Name src: OR PDB
    TESRegionList* pRegionList;      // 0BC. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRegionList* GetRegionList() { return pRegionList; }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0 and 1.1 keep 16-bit counts here (the ctor stores four words at C8..CE); 1.2 widened it.
    typedef NiTArray<TESObjectCELL*> InteriorCellArray;
#else
    typedef NiTLargeArray<TESObjectCELL*> InteriorCellArray;
#endif
private:
    InteriorCellArray arrayInteriorCells; // 0C0. Name src: OR PDB
    TESSkill skill[21];             // 0D8. Name src: OR PDB
    BSSimpleList<TESForm*> listBadForms; // 8B8 Name src: OR PDB. Name src: OR PDB
    UInt32 iNextID;               // 8C0 next created ref ID. Name src: OR PDB
    TESFile* pActiveFile;           // 8C4 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESFile*> listFiles; // 8C8. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESFile*>* GetFileList() { return &listFiles; }
    // Name src: OR PDB
    void ClearFileList();
#ifdef VIBLIVION_OBSE
    // OBSE: number of loaded files (GetCompiledFile takes their load-order index).
    UInt32 GetCompiledFileCount() const { return iNumCompile; }
#endif
private:
    UInt32 iNumCompile;             // 8D0 number of loaded files. Name src: OR PDB
    TESFile* pFileIndex[255];       // 8D4 loaded files by compile index. Name src: OR PDB
    bool bMasterSave;              // CD0 Name src: OR PDB. Name src: OR PDB
    bool bSaveLoadGame;            // CD1 Name src: OR PDB. Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0 and 1.1 keep the save/load flag here (ctor store between bSaveLoadGame and bAutoSaving,
    // CCA reads where 1.2 reads TLS 0x184); 1.2 moved it to thread-local storage.
    bool bSaveLoad;                 // CCA in 1.0/1.1. Name src: inferred
#endif
    bool bAutoSaving;            // CD2 Name src: OR PDB. Name src: OR PDB
    bool bExportingPlugin;       // CD3 Name src: OR PDB. Name src: OR PDB
    bool bClearingData;             // CD4 Name src: OR PDB. Name src: OR PDB
    bool bHasDesiredFiles;       // CD5 Name src: OR PDB. Name src: OR PDB
    bool bCheckingModels;        // CD6 Name src: OR PDB. Name src: OR PDB
    bool bLoadingFiles;          // CD7 Name src: OR PDB. Name src: OR PDB
public:
#ifdef XENON
    // Xbox 360 only: one more dword here; its pRegionDataManager reads are at CDC, pBarterContainer at CE0.
    bool bHasDownloadedMaster;      // CD8 (Xbox) a downloaded .esm replaces the file list. Name src: inferred
    UInt8 padCD9[3];                // CD9 (Xbox). Name src: inferred
#endif
private:
    TESRegionDataManager* pRegionDataManager; // CD8 Name src: OR PDB. Name src: OR PDB
    InventoryChanges* pBarterContainer; // CDC Name src: OR PDB. Name src: OR PDB
public:
    static bool LoadForm(TESForm* pForm, TESFile* pFile);
    static TESForm* CreateFormOfType(UInt8 aType);
    void ClearLoadedFormCount();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00447530 XB1.2.1 ? PC1.2 0x00447750 PC1.1 0x00443930 PC1.0 0x00443A50 XB1.0 ?.
    void AddTopic(TESTopic* pNewTopic);
    // Loaded potion with the same effects and name. Name inferred.
    class AlchemyItem* DoesPotionMatch(class AlchemyItem* apPotionCompare);
    // Cell at an index of the packed cell array.
    // Effective size of the interior cell array.
    UInt32 GetInteriorCellCount();
    TESObjectCELL* GetInteriorCellByIndex(UInt32 aiIndex);
    // N-th entry of the 0B4 list whose 30 field matches.
    // Clears the change items of the inventory at CDC.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00446C10 XB1.2.1 ? PC1.2 0x00446EA0 PC1.1 0x00443130 PC1.0 0x00443260 XB1.0 ?.
    void ClearBarterContainer();
    // Looks up a birthsign by form id.
    BirthSign* GetBirthSign(UInt32 formID);
    void CheckIcons();
    void RemoveItemBarterContainer(ItemChange* apitem, SInt32 aiNumber, Actor* apActor);
    TESWorldSpace* FindEntryPoint(TESForm* apStartSpace, NiPoint3& aOutCoord, BSSimpleList<TESObjectREFR*>* apOutDoorList);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSaveLoadGame();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const InteriorCellArray& QArrayInteriorCells() const { return arrayInteriorCells; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRegionDataManager* GetRegionDataManager() { return pRegionDataManager; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetMasterSave() { return bMasterSave ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLoadingFiles();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    InventoryChanges* GetBarterContainer() { return pBarterContainer; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCheckingModels() { return bCheckingModels ? true : false; }
    TESFile* GetActiveFile();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetClearingData() { return bClearingData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActiveFile(TESFile* aActiveFile) { pActiveFile = aActiveFile; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNextFormID() { return iNextID; }
#ifdef VIBLIVION
private:
    // Loadorder.ini plugin names, see SetLoadOrder. 0 while no such file was read. Name src: inferred.
    char* pLoadOrder;
#endif // VIBLIVION
};

// GLOBAL PC1.2.1 0x00B33A98 XB1.2.1 0x82AF1250 PC1.2 0x00B33A98 PC1.1 0x00AED734 PC1.0 0x00AD76B4 XB1.0 ?. Name src: OR PDB
extern TESDataHandler* pDataHandler;

extern TESForm* pDefLootBag;
extern TESWorldSpace* pLastFoundWorld;
extern TESObjectCELL* pLastLoadedCell;
extern TESWorldSpace* pLastLoadedWorld;

extern TESForm* pStolenGoods;
extern TESForm* pJailShirt;
extern TESForm* pJailPants;
extern TESForm* pJailShoes;

#endif
