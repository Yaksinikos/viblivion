// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Tile.h).
#ifndef GAME_TILE_H
#define GAME_TILE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "Types.h"

class Menu;
class NiNode;


class Tile;

// CLASS Tile. Name src: EXE
class XMLStorage;
// Type location src: OR PDB.
class Tile
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class MenuConsole;
    friend class Interface;
public:
    // GLOBAL PC1.2.1 0x00B3B0A2 XB1.2.1 0x82AF155D PC1.2 0x00B3B0A2 PC1.1 0x00AFB661 PC1.0 0x00AE2111 XB1.0 ?. Name src: OR PDB
    static bool bLoadHiddensAnyway;
    // GLOBAL PC1.2.1 0x00B3B0A1 XB1.2.1 0x82AF155C PC1.2 0x00B3B0A1 PC1.1 0x00AFB660 PC1.0 0x00AE2110 XB1.0 ?. Name src: OR PDB
    static bool bIsMenuLoading;
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumbfUpdate
    {
        ebfNone = 0,
        ebfPosition = 1,
        ebfCreate = 2,
        ebfVisibility = 4,
        ebfColor = 8,
        ebfGeometry = 16,
        ebfTexture = 32,
        ebfNIFFile = 64,
        ebfFadeControl = 128,
        ebfScissorWindow = 256,
        ebfScissor = 512,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumXMLname
    {
        TAG_START = 0,
        TAG_NAME = 1,
        TAG_CLOSE = 2,
        TAG_DATA = 3,
        TAG_COMMENT = 4,
        ATTR_NAME = 5,
        ATTR_VALUE = 6,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumWORDTYPE
    {
        eEmpty = 0,
        eStart = 1,
        eClosed = 2,
        eEnd = 3,
        eData = 4,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumType
    {
        eNullType = 0,
        eFirstType = 901,
        eRect = 901,
        eImage = 902,
        eText = 903,
        e3D = 904,
        eMenu = 905,
        eWindow = 907,
        eLastType = 907,
        eTemplate = 999,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumTrait
    {
        eNullTrait = 0,
        eNone = -1,
        eFirstTrait = 4001,
        eVisible = 4001,
        eClass = 4002,
        eListClip = 4003,
        eUser0 = 4014,
        eClipWindow = 4004,
        eStackingType = 4005,
        eLocus = 4006,
        eAlpha = 4007,
        eID = 4008,
        eDisableFade = 4009,
        eListIndex = 4010,
        eDepth = 4011,
        eY = 4012,
        eX = 4013,
        eClips = 4040,
        eUser14 = 4028,
        eUser8 = 4022,
        eTarget = 4041,
        eHeight = 4042,
        eWidth = 4043,
        eUser2 = 4016,
        eRed = 4044,
        eGreen = 4045,
        eBlue = 4046,
        eTile = 4047,
        eChildCount = 4048,
        eJustify = 4049,
        eZoom = 4050,
        eFont = 4051,
        eWrapWidth = 4052,
        eWrapLimit = 4053,
        eWrapLines = 4054,
        ePageNum = 4055,
        eIsHTML = 4056,
        eCropy = 4057,
        eCropx = 4058,
        eUser1 = 4015,
        eUser3 = 4017,
        eUser4 = 4018,
        eUser5 = 4019,
        eUser6 = 4020,
        eUser7 = 4021,
        eUser9 = 4023,
        eUser10 = 4024,
        eUser11 = 4025,
        eUser12 = 4026,
        eUser13 = 4027,
        eMenuFade = 4059,
        eExploreFade = 4060,
        eMouseOver = 4061,
        eString = 4062,
        eShiftClicked = 4063,
        eFocusInset = 4064,
        eClicked = 4065,
        eClickCountBefore = 4066,
        eClickCountAfter = 4067,
        eClickedFunc = 4068,
        eClickSound = 4069,
        eUser15 = 4029,
        eUser16 = 4030,
        eUser17 = 4031,
        eUser18 = 4032,
        eUser19 = 4033,
        eUser20 = 4034,
        eUser21 = 4035,
        eUser22 = 4036,
        eUser23 = 4037,
        eUser24 = 4038,
        eUser25 = 4039,
        eFilename = 4070,
        eFilewidth = 4071,
        eFileheight = 4072,
        eRepeatVertical = 4073,
        eRepeatHorizontal = 4074,
        eReturnValue = 4075,
        eAnimation = 4076,
        eDepth3D = 4077,
        eLineCount = 4078,
        ePageCount = 4079,
        eXDefault = 4080,
        eXUp = 4081,
        eXDown = 4082,
        eXLeft = 4083,
        eXRight = 4084,
        eXScroll = 4085,
        eXList = 4086,
        eXButtonA = 4087,
        eXButtonB = 4088,
        eXButtonX = 4089,
        eXButtonY = 4090,
        eXButtonLT = 4091,
        eXButtonRT = 4092,
        eXButtonLB = 4093,
        eXButtonRB = 4094,
        eXButtonLS = 4095,
        eXButtonRS = 4096,
        eXButtonStart = 4097,
        eLastTrait = 4097,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumTag
    {
        eNullTag = 0,
        eFirstTag = 3001,
        eValue = 3001,
        eName = 3002,
        eSrc = 3003,
        eTrait = 3004,
        eLastTag = 3004,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumMisc
    {
        eFalse = 1,
        eTrue = 2,
        eDefault = 3,
        eXboxHintValue = -99,
        eXenon = 1,
        eXboxHint = 1,
        eLeftJustify = 1,
        eCenterJustify = 2,
        eRightJustify = 4,
        eScale = -1,
        eGeneric = -1,
        eClickPast = 101,
        eNoClickPast = 102,
        eMixedMenu = 103,
        ePrev = 104,
        eNext = 105,
        eFirst = 106,
        eLast = 107,
        eList = 108,
        eItem = 109,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumMenus
    {
        eNoMenu = 0,
        eMainFour = 1,
        eOtherRoot = 2,
        eConsoleMenu = 3,
        eFirstMenu = 1001,
        eMessageMenu = 1001,
        eInventoryMenu = 1002,
        eStatsMenu = 1003,
        eHUDMainMenu = 1004,
        eHUDInfoMenu = 1005,
        eHUDReticle = 1006,
        eLoadingMenu = 1007,
        eContainerMenu = 1008,
        eDialogMenu = 1009,
        eHUDSubtitleMenu = 1010,
        eGenericMenu = 1011,
        eSleepWaitMenu = 1012,
        ePauseMenu = 1013,
        eLockPickMenu = 1014,
        eOptionsMenu = 1015,
        eQuantityMenu = 1016,
        eAudioMenu = 1017,
        eVideoMenu = 1018,
        eVideoDisplayMenu = 1019,
        eGameplayMenu = 1020,
        eControlsMenu = 1021,
        eMagicMenu = 1022,
        eMapMenu = 1023,
        eMagicPopupMenu = 1024,
        eNegotiateMenu = 1025,
        eBookMenu = 1026,
        eLevelUpMenu = 1027,
        eTrainingMenu = 1028,
        eBirthSignMenu = 1029,
        eClassMenu = 1030,
        eSkillsMenu = 1032,
        ePersuasionMenu = 1034,
        eRepairMenu = 1035,
        eRaceSexMenu = 1036,
        eSpellPurchaseMenu = 1037,
        eLoadMenu = 1038,
        eSaveMenu = 1039,
        eAlchemyMenu = 1040,
        eSpellMakingMenu = 1041,
        eEnchantmentMenu = 1042,
        eEffectSettingMenu = 1043,
        eMainMenu = 1044,
        eBreathMenu = 1045,
        eQuickKeysMenu = 1046,
        eCreditsMenu = 1047,
        eSigilStoneMenu = 1048,
        eRechargeMenu = 1049,
        eDownloadsMenu = 1050,
        eTextEditMenu = 1051,
        eLastMenu = 1051,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumKeyword
    {
        eNullKeyword = 0,
        eParent = 5001,
        eMe = 5002,
        eSibling = 5004,
        eChild = 5005,
        eScreen = 5006,
        eStrings = 5007,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumInternal
    {
        eMenuLevel = 6001,
        eDeleteOnFade = 6002,
        eMenuThickness = 6003,
        eNoClickPastDone = 6006,
        eMixedMenuDone = 6007,
        eDoesNotStack = 6008,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumAction
    {
        eNullAction = 0,
        eGroupStart = 10,
        eGroupEnd = 15,
        eActionStart = 20,
        eActionEnd = 25,
        eTraitStart = 30,
        eTraitEnd = 35,
        eTileStart = 40,
        eTileEnd = 45,
        eSimpleTrait = 50,
        eSimpleAction = 55,
        eTraitLink = 60,
        eTop = 101,
        eCopy = 2001,
        eFirstAction = 2001,
        eAdd = 2002,
        eSub = 2003,
        eMult = 2004,
        eDiv = 2005,
        eRand = 2006,
        eUser = 2007,
        eGt = 2008,
        eGte = 2009,
        eEq = 2010,
        eLte = 2011,
        eLt = 2012,
        eMin = 2013,
        eMax = 2014,
        eAnd = 2015,
        eOr = 2016,
        eNeq = 2017,
        eMod = 2018,
        eTrunc = 2019,
        eAbs = 2020,
        eOnlyIf = 2021,
        eOnlyIfNot = 2022,
        eLn = 2023,
        eLog = 2024,
        eCeil = 2025,
        eNot = 2026,
        eRef = 2027,
        eLastAction = 2027,
    };
    class Extra;
    class TileTemplate;
    class BuildStorage;
    // GLOBAL PC1.2.1 0x00B3B0A8 XB1.2.1 0x82AF1554 PC1.2 0x00B3B0A8 PC1.1 0x00AFB658 PC1.0 0x00AE2108 XB1.0 ?. Name src: OR PDB
    static BuildStorage* pBuild;
    class StringListElement;
    // GLOBAL PC1.2.1 0x00B3B0B0 XB1.2.1 ? PC1.2 0x00B3B0B0 PC1.1 0x00AFB6B0 PC1.0 0x00AE2160 XB1.0 ?. Name src: OR PDB
    static NiTList<StringListElement*> xTextTable[28];
    // GLOBAL PC1.2.1 0x00B13BC4 XB1.2.1 0x82A74D4C PC1.2 0x00B13BC4 PC1.1 0x00AD4684 PC1.0 0x00ABF094 XB1.0 ?. Name src: OR PDB
    static NiTArray<StringListElement*> xTextTableUser;
    // GLOBAL PC1.2.1 0x00B13BC0 XB1.2.1 ? PC1.2 0x00B13BC0 PC1.1 0x00AD4680 PC1.0 0x00ABF090 XB1.0 ?. Name src: OR PDB
    static SInt32 iTextTableNextNew;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile()
    {
        pModel = 0;
        pParent = 0;
        bReleased = false;
        bManualUpdateTris = false;
    }
    // FUNCTION PC1.2.1 0x0058FAB0 XB1.2.1 0x822E7AA8 PC1.2 0x0058FA10 PC1.1 0x005822C0 PC1.0 0x00582470 XB1.0 ?.
    virtual ~Tile();                                                     // 00
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058DA00 XB1.2.1 0x822E7B88 PC1.2 0x0058D960 PC1.1 0x00580430 PC1.0 0x005805E0 XB1.0 ?.
    virtual void Init(Tile* apParent, const char* apName, Tile* apReplacedTile); // 01
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiNode* MakeNode() { return 0; }                             // 02
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetType() { return 0; }                               // 03
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005817E0 XB1.2.1 0x822E0F10 PC1.2 0x00581730 PC1.1 0x00573C20 PC1.0 0x00573DF0 XB1.0 ?.
    virtual const char* GetTypeName();                                   // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00592A60 XB1.2.1 ? PC1.2 0x00591CA0 PC1.1 0x00584CF0 PC1.0 0x00573E00 XB1.0 ?.
    virtual Tile* PostParse(SInt32 aiTrait, float afValue, const char* apString); // 05
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0: not virtual (the vtable ends at 05) and takes an unused child flag.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x0057CF50 XB1.0 ?.
    void ForceTextureRelease(bool abChild);
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00589D60 XB1.2.1 0x822F0680 PC1.2 0x00589CE0 PC1.1 0x0057CD70 PC1.0 - XB1.0 -.
    virtual void ForceTextureRelease();                                  // 06
#endif

    // Returns the float value with the given id, or 0.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00588BD0 XB1.2.1 0x822D8860 PC1.2 0x00588B60 PC1.1 0x0057C4D0 PC1.0 0x0057C6B0 XB1.0 ?.
    float GetFloat(SInt32 aiTrait);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00588C50 XB1.2.1 0x822E9970 PC1.2 0x00588BE0 PC1.1 0x0057C550 PC1.0 0x0057C730 XB1.0 ?.
    float GetRealX();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00588CF0 XB1.2.1 0x822E9A58 PC1.2 0x00588C80 PC1.1 0x0057C5E0 PC1.0 0x0057C7C0 XB1.0 ?.
    float GetRealY();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00588D90 XB1.2.1 0x822E9B40 PC1.2 0x00588D20 PC1.1 0x0057C670 PC1.0 0x0057C850 XB1.0 ?.
    float GetRealDepth();
    // Sets the float value with the given id.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0058CEB0 XB1.2.1 ? PC1.2 0x0058CE10 PC1.1 0x0057FEF0 PC1.0 0x005800A0 XB1.0 ?.
    void Set(SInt32 aiTrait, float aiValue);
    // Sets a trait from an integer. Inline in OR Tile.h; the game keeps an out-of-line copy for callers past the inline budget.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00578ED0 XB1.2.1 0x822D88D8 PC1.2 0x00578DD0 PC1.1 0x0056C020 PC1.0 0x0056C220 XB1.0 ?.
    void Set(SInt32 aiTrait, SInt32 aiValue) { Set(aiTrait, (float)aiValue); }
    // Renames the tile.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058A020 XB1.2.1 ? PC1.2 0x00589FA0 PC1.1 0x0057D950 PC1.0 0x0057DAF0 XB1.0 ?.
    void SetName(const BSStringT<char> axName) { xName = axName; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetName(const char* axName) { xName = axName; }
    // Sets the float value with the given id.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058B2F0 XB1.2.1 0x822EB240 PC1.2 0x0058B250 PC1.1 0x0057CF20 PC1.0 0x0057D0C0 XB1.0 ?.
    Tile* FinalPostParse(SInt32 aiTrait, float afValue, const char* axString);
    // Sets a trait from an unsigned integer. Inline in OR Tile.h; the game keeps an out-of-line copy for callers past the inline budget.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D300 XB1.2.1 ? PC1.2 0x0057D230 PC1.1 0x00570130 PC1.0 0x00570330 XB1.0 ?.
    void Set(SInt32 aiTrait, UInt32 aiValue) { Set(aiTrait, (float)aiValue); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005898F0 XB1.2.1 0x822EB778 PC1.2 0x00589870 PC1.1 0x0057C9B0 PC1.0 0x0057CB90 XB1.0 ?.
    Menu* GetMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00589B70 XB1.2.1 0x822EEA40 PC1.2 0x00589AF0 PC1.1 0x0057CD30 PC1.0 0x0057CF10 XB1.0 ?.
    static Tile* GetMenuByClass(SInt32 aiClass);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00589390 XB1.2.1 ? PC1.2 0x00589320 PC1.1 0x0057BFB0 PC1.0 0x0057C190 XB1.0 ?.
    Tile* GetMenuTile();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00589930 XB1.2.1 0x822EB810 PC1.2 0x005898B0 PC1.1 0x0057C9F0 PC1.0 0x0057CBD0 XB1.0 ?.
    Tile* GetChildByName(const char* apName);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005894D0 XB1.2.1 ? PC1.2 0x00589460 PC1.1 0x0057C020 PC1.0 0x0057C200 XB1.0 ?.
    NiNode* GetParentModel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetParent() { return pParent; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetModel() { return pModel; }
    // Whether the tile is visible.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005893B0 XB1.2.1 0x822EC0C8 PC1.2 0x00589340 PC1.1 0x0057BFD0 PC1.0 0x0057C1B0 XB1.0 ?.
    bool IsVisible();
    // Fades the float value with the given id. Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00589980 XB1.2.1 0x822EE250 PC1.2 0x00589900 PC1.1 0x0057CAD0 PC1.0 0x0057CCB0 XB1.0 ?.
    void AddFadeControl(SInt32 aiTrait, float afStart, float afEnd, float afLength);
    // Sets the string value with the given id.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0058CED0 XB1.2.1 ? PC1.2 0x0058CE30 PC1.1 0x0057FF10 PC1.0 0x005800C0 XB1.0 ?.
    void Set(SInt32 aiTrait, const char* aiValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058E870 XB1.2.1 0x822EC4D0 PC1.2 0x0058E7D0 PC1.1 0x00580A80 PC1.0 0x00580C30 XB1.0 ?.
    bool UpdateTile();
    // Loads a menu file as a child tile.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00590420 XB1.2.1 0x822EA110 PC1.2 0x00590380 PC1.1 0x00583410 PC1.0 0x005835C0 XB1.0 ?.
    Tile* ReadFile(const char* apName);
#ifdef VIBLIVION
    // ReadFile for menu XML held in memory, <include>s and all (apName names it in warnings).
    Tile* ReadXMLText(const char* apName, const char* apText);
#endif
    // Creates and names the child tiles described by a template.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00590330 XB1.2.1 0x822EADD8 PC1.2 0x00590290 PC1.1 0x00583320 PC1.0 0x005834D0 XB1.0 ?.
    Tile* BuildAndNameTree(TileTemplate* apTemplate);
    // Creates a tile for a tile type trait.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005902A0 XB1.2.1 0x822E93E0 PC1.2 0x00590200 PC1.1 0x00583290 PC1.0 0x00583440 XB1.0 ?.
    static Tile* BuildTile(Tile* apParent, SInt32 aeType);

    bool bReleased;                 // 04. Name src: OR PDB
    bool bMenuDeleting;             // 05. Name src: OR PDB
    bool bManualUpdateTris;         // 06. Name src: OR PDB
    bool bScissorHidden;            // 07. Name src: OR PDB
protected:
    BSStringT<char> xName;              // 08. Name src: OR PDB
    Tile* pParent;                  // 10. Name src: OR PDB
public:
    // CLASS Value. Name src: OR PDB
    class Value;
    class TileTemplateItem;
    class Action;
    // Type location src: OR PDB.
    class Value
    {
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    public:
        Tile* pParent;              // 00. Name src: OR PDB
        float fValue;               // 04. Name src: OR PDB
        BSStringT<char> xString;          // 08. Name src: OR PDB
        Action* pActions;           // 10. Name src: OR PDB
        Action* pReactions;         // 14. Name src: OR PDB
    private:
        UInt16 iIndex;              // 18. Name src: OR PDB
        bool bIsNumber;             // 1A. Name src: OR PDB
    public:

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SInt32 GetIndex() { return iIndex; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool IsFloat() { return bIsNumber || fValue != 0.0f; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float GetFloat() { return fValue; }

        // FUNCTION PC1.2.1 0x00589DF0 XB1.2.1 0x822F0DF0 PC1.2 0x00589D70 PC1.1 0x0057D6F0 PC1.0 0x0057D890 XB1.0 ?.
        Value(SInt32 aiIndex);
        // Default constructor for arrays of values, with the trait 0x0FAE.
        // FUNCTION PC1.2.1 0x005A3E80 XB1.2.1 0x8230F908 PC1.2 0x005A3D30 PC1.1 0x00596500 PC1.0 0x00596700 XB1.0 ?.
        Value();
        // Links the value of another tile trait as an action and as a reaction of that value.
        // Name & args src: FNV PDB.
        // FUNCTION PC1.2.1 0x0058CC60 XB1.2.1 0x822EFC90 PC1.2 0x0058CBC0 PC1.1 0x0057FCD0 PC1.0 0x0057FE80 XB1.0 ?.
        Action* AddAction(Tile* apSourceTile, SInt32 aeSourceTrait, UInt32 aiActionType);
        // Name + args src: OR PDB
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x0058CB70 XB1.2.1 0x822E98C8 PC1.2 0x0058CAD0 PC1.1 0x0057FBF0 PC1.0 0x0057FDA0 XB1.0 ?.
        Action* Set(enumAction aeValue, enumAction aeAction);
        // Appends an action. Name + args src: OR PDB
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x0058CBE0 XB1.2.1 ? PC1.2 0x0058CB40 PC1.1 0x0057FC50 PC1.0 0x0057FE00 XB1.0 ?.
        Action* Set(float afValue, enumAction aeAction);
        // Sets a number value and refreshes the tile.
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x0058CA00 XB1.2.1 0x822EFAD0 PC1.2 0x0058C960 PC1.1 0x0057FAB0 PC1.0 0x0057FC60 XB1.0 ?.
        void Set(float afValue);
        // Sets a string value and refreshes the tile.
        // Name & args & locals src: OR PDB.
        // FUNCTION PC1.2.1 0x0058CA50 XB1.2.1 0x822EFB78 PC1.2 0x0058C9B0 PC1.1 0x0057FB00 PC1.0 0x0057FCB0 XB1.0 ?.
        void Set(const char* text);
        // FUNCTION PC1.2.1 0x00589BB0 XB1.2.1 0x822EEBA8 PC1.2 0x00589B30 PC1.1 0x0057ED30 PC1.0 0x0057EEE0 XB1.0 ?.
        ~Value();
        // Frees the action operators under the root; returns the root.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x00588930 XB1.2.1 ? PC1.2 0x00588900 PC1.1 0x0057C0D0 PC1.0 0x0057C2B0 XB1.0 ?.
        Action* ClearActions();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x00589770 XB1.2.1 0x822F0D88 PC1.2 0x005896F0 PC1.1 0x0057C340 PC1.0 0x0057C520 XB1.0 ?.
        bool IsString();
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x0058BEE0 XB1.2.1 0x822EEF18 PC1.2 0x0058BE40 PC1.1 0x0057EFF0 PC1.0 0x0057F1A0 XB1.0 ?.
        void DoAll(bool abFlag);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x0058BDD0 XB1.2.1 0x822EED50 PC1.2 0x0058BD30 PC1.1 0x0057EEA0 PC1.0 0x0057F050 XB1.0 ?.
        void OnChange();
    };
    // Type location src: OR PDB.
    // CLASS FadeControl. Name src: OR PDB
    class FadeControl
    {
        friend class Tile;
    private:
        Tile* pParent;              // 00. Name src: OR PDB
        SInt32 iTrait;              // 04. Name src: OR PDB
        float fStart;               // 08. Name src: OR PDB
        float fEnd;                 // 0C. Name src: OR PDB
        float fLen;                 // 10. Name src: OR PDB
        FadeControl* pNext;         // 14. Name src: OR PDB
    public:

        // Steps the fade; true once it reached the end.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x0058D960 XB1.2.1 ? PC1.2 0x0058D8C0 PC1.1 0x00580390 PC1.0 0x00580540 XB1.0 ?.
        bool UpdateFadeControl();
        // FUNCTION PC1.2.1 0x00588A70 XB1.2.1 INLINEE PC1.2 0x00588A00 PC1.1 0x0057C390 PC1.0 0x0057C570 XB1.0 ?.
        FadeControl(Tile* apParent, SInt32 aiTrait, float afStart, float afEnd, float afLen);
    public:
        // Starts the timer and links the fade into its parent's list.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void Init();
    public:
        // Unlinks and frees the fade; returns the next fade to visit.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x005895E0 XB1.2.1 0x822F05D8 PC1.2 0x00589570 PC1.1 0x0057C1D0 PC1.0 0x0057C3B0 XB1.0 ?.
        FadeControl* Terminate();
    };

    // A step in the action list of a value.
    // Type location src: OR PDB.
    // CLASS Action. Name src: OR PDB
    class Action
    {
    public:
        // FUNCTION PC1.2.1 0x005888C0 XB1.2.1 ? PC1.2 0x00588890 PC1.1 0x0057C060 PC1.0 0x0057C240 XB1.0 ?.
        Action(Value* apOwner);
        // Inline value action. Name src: FNV PDB. Args src: OR PDB
        // Name src: FNV PDB. Inline value action
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Action(Action* apPrevAction, Action* apNextAction, float afValue, enumAction aeAction, Action* apPrevReaction, Action* apNextReaction);
        // Unlinks the action from both lists.
        // FUNCTION PC1.2.1 0x005888E0 XB1.2.1 INLINEE PC1.2 0x005888B0 PC1.1 0x0057C080 PC1.0 0x0057C260 XB1.0 ?.
        ~Action();

        Action* pPrevAction;        // 00. Name src: OR PDB
        Action* pNextAction;        // 04. Name src: OR PDB
        union
        {
            float fValue;  // Name src: OR PDB
            Value* pValue;  // Name src: inferred
            SInt32 iValue;  // operator code of a stack (push/pop) action. Name src: inferred
        } uValue;                   // 08
        enumAction eAction;         // 0C. Name src: OR PDB
        Action* pPrevReaction;      // 10. Name src: OR PDB
        Action* pNextReaction;      // 14. Name src: OR PDB
    };

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00588B50 XB1.2.1 ? PC1.2 0x00588AE0 PC1.1 0x0057C440 PC1.0 0x0057C620 XB1.0 ?.
    Value* GetValue(SInt32 aiTrait);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005894F0 XB1.2.1 0x822EE978 PC1.2 0x00589480 PC1.1 0x0057CCE0 PC1.0 0x0057CEC0 XB1.0 ?.
    static Tile* SearchForTileByID(Tile* apTarget, SInt32 aiID);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00589B10 XB1.2.1 0x822EE8E8 PC1.2 0x00589A90 PC1.1 0x0057CC80 PC1.0 0x0057CE60 XB1.0 ?.
    static Tile* SearchForTileByName(Tile* apTarget, const char* apName);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00589430 XB1.2.1 0x822EE048 PC1.2 0x005893C0 PC1.1 0x0057CA70 PC1.0 0x0057CC50 XB1.0 ?.
    void UpdateClipwindows();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058B670 XB1.2.1 0x822EE0F0 PC1.2 0x0058B5D0 PC1.1 0x0057D280 PC1.0 0x0057D420 XB1.0 ?.
    void ReClipChildren(float afx, float afy, float afx2, float afy2);
    // Detaches the model from its parent node.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00589AA0 XB1.2.1 0x822EE560 PC1.2 0x00589A20 PC1.1 0x0057CC00 PC1.0 0x0057CDE0 XB1.0 ?.
    void DeleteModel();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00589890 XB1.2.1 0x822E9D68 PC1.2 0x00589810 PC1.1 0x0057C730 PC1.0 0x0057C910 XB1.0 ?.
    void SeverExtraData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058E3B0 XB1.2.1 0x822EB878 PC1.2 0x0058E310 PC1.1 0x00580610 PC1.0 0x005807C0 XB1.0 ?.
    Tile* GetFirstRefCopy(SInt32 aiTrait, SInt32& aiType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058E7D0 XB1.2.1 0x822EBFC8 PC1.2 0x0058E730 PC1.1 0x005809F0 PC1.0 0x00580BA0 XB1.0 ?.
    void ScrollToListItem();
    // Trait name registered at runtime.
    // Type location src: OR PDB.
    // CLASS StringListElement. Name src: OR PDB
    class StringListElement
    {
    public:
        // FUNCTION PC1.2.1 0x00589F20 XB1.2.1 ? PC1.2 0x00589EA0 PC1.1 0x0057D800 PC1.0 0x0057D9A0 XB1.0 ?.
        StringListElement(SInt32 aiIndex, BSStringT<char> asName);
        // FUNCTION PC1.2.1 0x00589EB0 XB1.2.1 ? PC1.2 0x00589E30 PC1.1 0x0057D7A0 PC1.0 0x0057D940 XB1.0 ?.
        StringListElement(SInt32 aiIndex, char* apName);

        SInt32 iIndex;             // 00. Name src: OR PDB
        SInt32 iAccessCount;          // 04. Name src: OR PDB
        BSStringT<char> pString;            // 08. Name src: OR PDB
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058B040 XB1.2.1 0x822E9198 PC1.2 0x0058AFA0 PC1.1 0x0057E940 PC1.0 0x0057EAE0 XB1.0 ?.
    static SInt32 AddNewTrait(const char* apString, SInt32 aiIndex);
    // Name of a trait id.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00589080 XB1.2.1 ? PC1.2 0x00589010 PC1.1 0x0057C920 PC1.0 0x0057CB00 XB1.0 ?.
    static const char* TraitToText(SInt32 aiTrait);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00588EF0 XB1.2.1 0x822E9E08 PC1.2 0x00588E80 PC1.1 0x0057C790 PC1.0 0x0057C970 XB1.0 ?.
    static SInt32 TextToTrait(const char* apText);
    // Bucket of the trait name table for the first character of a name.
    // Name src: inferred
    // Bucket index CharToTextTableIndex returns for user ("_") traits.
    enum { kTextTableUser = 28 };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline SInt32 CharToTextTableIndex(char acChar);
    // Splits "name(param)" into the trait id and the parameter text.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00588FC0 XB1.2.1 0x822E9F68 PC1.2 0x00588F50 PC1.1 0x0057C860 PC1.0 0x0057CA40 XB1.0 ?.
    static SInt32 TextToTraitAndParam(const char* apText, char* apParam);
    // The tile attached to a model node through its "Tileptr" extra data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00588E60 XB1.2.1 0x822E9C88 PC1.2 0x00588DF0 PC1.1 0x0057BC70 PC1.0 0x0057BE50 XB1.0 ?.
    static Tile* GetTileFromNode(NiNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058B220 XB1.2.1 0x822E96B0 PC1.2 0x0058B180 PC1.1 0x0057EB20 PC1.0 0x0057ECC0 XB1.0 ?.
    Value* GetOrCreateValue(SInt32 aiTrait);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058CF10 XB1.2.1 ? PC1.2 0x0058CE70 PC1.1 0x0057FF50 PC1.0 0x00580100 XB1.0 ?.
    void Set(SInt32 aiTrait, Tile* apTarget, SInt32 aiSourceTrait, UInt32 auiActionType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058CEF0 XB1.2.1 ? PC1.2 0x0058CE50 PC1.1 0x0057FF30 PC1.0 0x005800E0 XB1.0 ?.
    void Set(SInt32 aiTrait, enumAction aeValue, enumAction aeAction);
    // Applies the trait values of a template to the tiles made by BuildTile.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058CF40 XB1.2.1 0x822EAEA8 PC1.2 0x0058CEA0 PC1.1 0x0057FF80 PC1.0 0x00580130 XB1.0 ?.
    void ConnectTraitsToTree(TileTemplate* apTemplate);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00588C10 XB1.2.1 ? PC1.2 0x00588BA0 PC1.1 0x0057C510 PC1.0 0x0057C6F0 XB1.0 ?.
    const char* GetString(SInt32 aiTrait);
    // Whether the tile has a numeric value for the trait.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00588B80 XB1.2.1 ? PC1.2 0x00588B10 PC1.1 0x0057C470 PC1.0 0x0057C650 XB1.0 ?.
    bool IsFloat(SInt32 aiTrait);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005894A0 XB1.2.1 ? PC1.2 0x00589430 PC1.1 0x0057CBD0 PC1.0 0x0057CDB0 XB1.0 ?.
    float GetFadeEndFor(SInt32 aiTrait);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005893F0 XB1.2.1 0x822EC128 PC1.2 0x00589380 PC1.1 0x0057CA40 PC1.0 0x0057CC20 XB1.0 ?.
    void DeleteChildren();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00588B20 XB1.2.1 0x822E9378 PC1.2 0x00588AB0 PC1.1 0x0057C400 PC1.0 0x0057C5E0 XB1.0 ?.
    void SetMenuDeleting();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058FBA0 XB1.2.1 0x822EC208 PC1.2 0x0058FB00 PC1.1 0x00582BE0 PC1.0 0x00582D90 XB1.0 ?.
    void UpdateChildren(bool abParentWillUpdate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005903E0 XB1.2.1 0x822EC1A0 PC1.2 0x00590340 PC1.1 0x005833D0 PC1.0 0x00583580 XB1.0 ?.
    static void UpdateAll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005888A0 XB1.2.1 ? PC1.2 0x00588870 PC1.1 0x0057C040 PC1.0 0x0057C220 XB1.0 ?.
    static void ResetLoopDetector();
    // Pushes a value on the loop detector; on a loop prints it and clears the actions.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058BAD0 XB1.2.1 0x822EEA80 PC1.2 0x0058BA30 PC1.1 0x0057EBF0 PC1.0 0x0057ED90 XB1.0 ?.
    static bool IncLoop(Value* apValue);
    // Frees the tile's 3D data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058DA70 XB1.2.1 0x822E7C30 PC1.2 0x0058D9D0 PC1.1 0x005804A0 PC1.0 0x00580650 XB1.0 ?.
    void Release();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058D1C0 XB1.2.1 0x822EE370 PC1.2 0x0058D120 PC1.1 0x00580200 PC1.0 0x005803B0 XB1.0 ?.
    void SetParent(Tile* apParent, Tile* apReplacedChild);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058A1C0 XB1.2.1 0x822E8008 PC1.2 0x0058A120 PC1.1 0x0057DAC0 PC1.0 0x0057DC60 XB1.0 ?.
    void LoadTextTable();
    // Adds a trait name to the lookup tables.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058A0A0 XB1.2.1 0x822E7E68 PC1.2 0x0058A000 PC1.1 0x0057D9A0 PC1.0 0x0057DB40 XB1.0 ?.
    void AddToTable(char* apText, SInt32 aiIndex);

    // GLOBAL PC1.2.1 0x00B3AF10 XB1.2.1 ? PC1.2 0x00B3AF10 PC1.1 0x00AFACC0 PC1.0 0x00AE1770 XB1.0 ?. Name src: OR PDB
#ifdef VIBLIVION
    // Per thread: the render thread updates tile values while main does, and a shared count drifts below zero.
    static thread_local Value* pLoopDetector[100];
#else
    static Value* pLoopDetector[100];
#endif
    // GLOBAL PC1.2.1 0x00B3B0AC XB1.2.1 ? PC1.2 0x00B3B0AC PC1.1 0x00AFB65C PC1.0 0x00AE210C XB1.0 ?. Name src: OR PDB
#ifdef VIBLIVION
    static thread_local SInt32 iLoopDetectorEnd;
#else
    static SInt32 iLoopDetectorEnd;
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void DecLoop() { pLoopDetector[--iLoopDetectorEnd] = 0; }

protected:
    NiTList<Value*> xTraits;        // 14. Name src: OR PDB
    NiNode* pModel;                 // 24. Name src: OR PDB
    FadeControl* pFadeControls;     // 28. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetNeedsUpdate() { return bfNeedsUpdate; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNeedsUpdate(SInt32 aiFlag) { bfNeedsUpdate = aiFlag; }
protected:
    SInt32 bfNeedsUpdate;           // 2C. Name src: OR PDB
public:
    NiTList<Tile*> xChildren;       // 30. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00589110 XB1.2.1 0x822EAAE0 PC1.2 0x005890A0 PC1.1 0x0057BD10 PC1.0 0x0057BEF0 XB1.0 ?.
    static XMLStorage* AddIncludeDirectives(XMLStorage* apdata, bool abdelete);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0058DBD0 XB1.2.1 0x822EA3C0 PC1.2 0x0058DB30 PC1.1 0x005823C0 PC1.0 0x00582570 XB1.0 ?.
    static Tile::BuildStorage* ParseFile(const char* apName, char* apData, UInt32 apSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0058B800 XB1.2.1 0x822EE680 PC1.2 0x0058B760 PC1.1 0x0057D3C0 PC1.0 0x0057D560 XB1.0 ?.
    static Tile* GetTileByName(Tile* apTarget, const char* apName);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsMenuDeleting() const { return bMenuDeleting; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsReleased() const { return bReleased; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058BD50 XB1.2.1 ? PC1.2 0x0058BCB0 PC1.1 0x0057FE80 PC1.0 0x00580030 XB1.0 ?.
    static void FreeTraitList();
    typedef BSSimpleList<Tile::TileTemplate*> TemplateList;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetModel(NiNode* aModel) { pModel = aModel; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() { return xName; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00588890 XB1.2.1 ? PC1.2 0x00588860 PC1.1 0x0057BC60 PC1.0 0x0057BE40 XB1.0 ?.
    static float GetMaximumDepth();
};

// One template of a menu file: its name, its storage and its child templates.
// CLASS Tile::TileTemplate. Name src: OR PDB
class Tile::TileTemplate
{
public:
    TileTemplate(const char* apName, BuildStorage* apStorage);
    ~TileTemplate();
    // Deletes every queued template value.
    void Clear();
    // Adds one value read from a menu file.
    void AddPair(SInt32 aiType, const char* apText, SInt32 auiLine, bool abText);

    BSStringT<char> xName;                            // 00. Name src: OR PDB
    BuildStorage* pParent;                     // 08. Name src: OR PDB
    NiTList<TileTemplateItem*> xList;       // 0C. Name src: OR PDB
};

// One trait value read from a menu file template.
// CLASS Tile::TileTemplateItem. Name src: inferred
class Tile::TileTemplateItem
{
public:
    TileTemplateItem(SInt32 aiCmd, float afValue, const char* apString, SInt32 aiTA, SInt32 aiLine);

    SInt32 iCmd;                 // 00. Name src: OR PDB
    float fVal;                   // 04. Name src: OR PDB
    BSStringT<char> xStr;              // 08. Name src: OR PDB
    union
    {
        SInt32 iTA;  // Name src: OR PDB
        Tile* pTile;  // Name src: OR PDB
        TileTemplate* pTemplate;  // Name src: OR PDB
    } u;                            // 10. Name src: OR PDB
    SInt32 iLine;                   // 14. Name src: OR PDB
};

// The templates read from one menu file.
// CLASS Tile::BuildStorage. Name src: OR PDB
class Tile::BuildStorage
{
public:
    BuildStorage();
    ~BuildStorage();
    // Adds a named template.
    TileTemplate* NewSubTemplate(const char* apName);
    TileTemplate* GetSubTemplateByName(const char* apName);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TileTemplate* GetCurrentTemplate() { return pCurrentTemplate ? pCurrentTemplate : pTemplate; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTemplate(TileTemplate* apTemplate)
    {
        if (pTemplate)
            delete pTemplate;
        pTemplate = apTemplate;
    }

    TileTemplate* pTemplate;                    // 00. Name src: OR PDB
    BSSimpleList<TileTemplate*> xSubTemplates; // 04. Name src: OR PDB
    TileTemplate* pCurrentTemplate;             // 0C. Name src: OR PDB
    bool bDeleteTemplates;                      // 10. Name src: OR PDB
};

// Extra data linking a tile's node back to the tile.
// CLASS Tile::Extra. Name src: EXE
class Tile::Extra : public NiExtraData
{
public:
    Extra(Tile* apTile, NiNode* apNode);
    virtual ~Extra();

    Tile* pTile;                    // 0C. Name src: OR PDB
    NiNode* pNode;                  // 10. Name src: OR PDB
};

// Name src: inferred. Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline Tile* NiTPointerListBase<DFALL<Tile*>, Tile*>::Remove(Tile* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}

// FUNCTION PC1.2.1 0x005A3E80 XB1.2.1 0x8230F908 PC1.2 0x005A3D30 PC1.1 0x00596500 PC1.0 0x00596700 XB1.0 ?.
inline Tile::Value::Value()
{
    iIndex = 0xFAE;
    pParent = 0;
    fValue = 0.0f;
    pActions = new Action(this);
    pReactions = new Action(this);
    bIsNumber = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005817E0 XB1.2.1 0x822E0F10 PC1.2 0x00581730 PC1.1 0x00573C20 PC1.0 0x00573DF0 XB1.0 ?.
inline const char* Tile::GetTypeName()
{
    return "TILE";
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00589770 XB1.2.1 0x822F0D88 PC1.2 0x005896F0 PC1.1 0x0057C340 PC1.0 0x0057C520 XB1.0 ?.
inline bool Tile::Value::IsString()
{
    return iIndex == 0xFDE || xString.Length() > 0 || !bIsNumber || iIndex == 0xFE6;
}

// FUNCTION PC1.2.1 0x00589F20 XB1.2.1 ? PC1.2 0x00589EA0 PC1.1 0x0057D800 PC1.0 0x0057D9A0 XB1.0 ?.
inline Tile::StringListElement::StringListElement(SInt32 aiIndex, BSStringT<char> apString)
{
    iIndex = aiIndex;
    pString = apString;
}

// FUNCTION PC1.2.1 0x00589EB0 XB1.2.1 ? PC1.2 0x00589E30 PC1.1 0x0057D7A0 PC1.0 0x0057D940 XB1.0 ?.
inline Tile::StringListElement::StringListElement(SInt32 aiIndex, char* apString)
{
    iIndex = aiIndex;
    pString.Set(apString, 0);
}

// FUNCTION PC1.2.1 0x00589DF0 XB1.2.1 0x822F0DF0 PC1.2 0x00589D70 PC1.1 0x0057D6F0 PC1.0 0x0057D890 XB1.0 ?.
inline Tile::Value::Value(SInt32 aiIndex)
{
    iIndex = aiIndex;
    pParent = 0;
    fValue = 0.0f;
    pActions = new Action(this);
    pReactions = new Action(this);
    bIsNumber = true;
}

#endif
