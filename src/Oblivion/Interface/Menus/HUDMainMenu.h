// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/HUDMainMenu.h).
#ifndef OBLIVION_HUDMAINMENU_H
#define OBLIVION_HUDMAINMENU_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "TESShared/ActorValue.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum MENU_POSITION
{
    MENU_POSITION_NONE = -1,
    MENU_POSITION_A = 0,
    MENU_POSITION_B = 1,
    MENU_POSITION_C = 2,
    MENU_POSITION_D = 3,
    MENU_POSITION_COUNT = 4,
};

class TESQuestTarget;
struct HUDEffectIcon;
class ActiveEffect;

// Type location src: OR PDB.
// CLASS IconArray. Name src: EXE
class IconArray : public NiTLargeArray<HUDEffectIcon * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    IconArray() : NiTLargeArray<HUDEffectIcon * >(0, 1) { ucNumFading = 0; }
    // FUNCTION PC1.2.1 0x005A66E0 XB1.2.1 0x82314B60 PC1.2 0x005A65B0 PC1.1 0x00598CE0 PC1.0 0x00598EA0 XB1.0 ?.
    virtual ~IconArray();
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5810 XB1.2.1 0x82311090 PC1.2 0x005A56E0 PC1.1 0x00598870 PC1.0 0x00598A30 XB1.0 ?.
    virtual HUDEffectIcon* RemoveAt(UInt32 uiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncrementFadeCount();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DecrementFadeCount();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetFadeCount() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HUDEffectIcon* operator[](UInt32 auiIndex) { return m_pBase[auiIndex]; }
    // Name src: OR PDB
    const HUDEffectIcon* operator[](UInt32) const;

protected:
    UInt8 ucNumFading;              // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS HUDMainMenu. Name src: EXE
class HUDMainMenu : public Menu
{
#ifdef VIBLIVION
    friend void HUDApplyIconPending();   // RenderThreadSync: applies the effect icon times held while the render thread drew
#endif
public:
    // Region name shown in the HUD message area.
    // Type location src: inferred.
    // CLASS HUDMainMenu::HUDRegionData. Name src: OR PDB
    struct HUDRegionData
    {
        class TESRegion* pRegion;           // 00
        BSStringT<char> strDisplayText;     // 04. Name src: OR PDB
        bool bUpdateLastRegion;             // 0C. Name src: OR PDB
    };
    // Shows or fades out the region name.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A64B0 XB1.2.1 0x823146A8 PC1.2 0x005A6380 PC1.1 0x00598BC0 PC1.0 0x00598D80 XB1.0 ?.
    static void SetRegionText(const HUDRegionData& aRegionData);
    // Map marker the player is near.
    // Type location src: inferred.
    // CLASS HUDMainMenu::HUDTravelLocData. Name src: OR PDB
    struct HUDTravelLocData
    {
        TESObjectREFR* pMarker;             // 00. Name src: OR PDB
        bool bInRange;                      // 04. Name src: OR PDB
        bool bForceLastLocation;            // 05. Name src: OR PDB
    };
    // Shows the name of a map marker that comes into range.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A65B0 XB1.2.1 0x82314848 PC1.2 0x005A6480 PC1.1 0x00598740 PC1.0 0x00598900 XB1.0 ?.
    static void SetLocationText(const HUDTravelLocData& aLocationData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A63F0 XB1.2.1 0x82314570 PC1.2 0x005A62C0 PC1.1 0x00598670 PC1.0 0x00598830 XB1.0 ?.
    static SInt32 SortFunc(ActiveEffect* apA, ActiveEffect* apB);
private:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005A62D0 XB1.2.1 0x82313F80 PC1.2 0x005A61A0 PC1.1 0x005985A0 PC1.0 0x00598760 XB1.0 ?.
    static float HeadingBetweenLocations(const NiPoint3& aStart, const NiPoint3& aDest);
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eHealth = 2,
        eMagic = 3,
        eFatigue = 4,
        eWeapon = 5,
        eSpell = 6,
        eCompass = 7,
        eCompassFace = 14,
        eFrame = 8,
        eGoalMarker = 15,
        eBarCover = 9,
        eWeaponCover = 10,
        eMagicCover = 11,
        eCompassCover = 12,
        eActiveFXIcons = 16,
        eBrackets = 20,
        eIconTimer = 17,
        eLevelupIcon = 18,
        ePlayerGrab = 91,
    };
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5E00 XB1.2.1 0x82313688 PC1.2 0x005A5CD0 PC1.1 0x00598270 PC1.0 0x00598430 XB1.0 ?.
    static void SetBrackets(SInt32 aiPosition);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6040 XB1.2.1 0x82313B88 PC1.2 0x005A5F10 PC1.1 0x005982E0 PC1.0 0x005984A0 XB1.0 ?.
    static void SetMenuMode(bool abInMenuMode, bool abForceFastFade);
    // FUNCTION PC1.2.1 0x005A6AE0 XB1.2.1 0x82311298 PC1.2 0x005A6980 PC1.1 0x00598F40 PC1.0 0x00599100 XB1.0 ?.
    HUDMainMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A55F0 XB1.2.1 0x82311718 PC1.2 0x005A5460 PC1.1 0x00597C40 PC1.0 0x00597E00 XB1.0 ?.
    virtual void AttachTileByID(SInt32 aiID, Tile* apTile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6840 XB1.2.1 0x82314B58 PC1.2 0x005A6710 PC1.1 0x00598E20 PC1.0 0x00598FE0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005A6850 XB1.2.1 ? PC1.2 0x005A6720 PC1.1 0x00598E30 PC1.0 0x00598FF0 XB1.0 ?.
    virtual ~HUDMainMenu();

    // Refreshes the HUD meter of an actor value.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5B50 XB1.2.1 0x82313368 PC1.2 0x005A5A20 PC1.1 0x00597F50 PC1.0 0x00598110 XB1.0 ?.
    void UpdateActorValue(ActorValue::Index aeActorValue);
    // Whether every required tile was found.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A55A0 XB1.2.1 ? PC1.2 0x005A5410 PC1.1 0x00597BF0 PC1.0 0x00597DB0 XB1.0 ?.
    bool IsWellFormedMenu();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A66A0 XB1.2.1 0x823149C0 PC1.2 0x005A6570 PC1.1 0x00598CA0 PC1.0 0x00598E60 XB1.0 ?.
    void DeleteActiveEffectIcons();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A7CD0 XB1.2.1 0x82314098 PC1.2 0x005A7B70 PC1.1 0x00599230 PC1.0 0x005993F0 XB1.0 ?.
    void UpdateActiveEffectIconList(ActiveEffect* apEffect, bool abDelete);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6220 XB1.2.1 0x82313E88 PC1.2 0x005A60F0 PC1.1 0x005984F0 PC1.0 0x005986B0 XB1.0 ?.
    void UpdateWeaponStatus(SInt32 aiWeaponEquipped);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A62B0 XB1.2.1 ? PC1.2 0x005A6180 PC1.1 0x00598580 PC1.0 0x00598740 XB1.0 ?.
    void SetMagicIcon(const char* apPathname);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6A40 XB1.2.1 ? PC1.2 0x005A6910 PC1.1 0x00598B80 PC1.0 0x00598D40 XB1.0 ?.
    void SetWeaponIcon(const char* apPathname);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6A80 XB1.2.1 ? PC1.2 0x005A6950 PC1.1 0x00598F10 PC1.0 0x005990D0 XB1.0 ?.
    static void DeleteActiveEffectHUDIcons();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A56C0 XB1.2.1 ? PC1.2 0x005A5530 PC1.1 0x005984C0 PC1.0 0x00598680 XB1.0 ?.
    bool IsLevelUpIconVisible();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5890 XB1.2.1 0x823118F8 PC1.2 0x005A5760 PC1.1 0x00597D10 PC1.0 0x00597ED0 XB1.0 ?.
    virtual void DoDownClick(SInt32 aiID, Tile* apTarget);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6940 XB1.2.1 0x823119A8 PC1.2 0x005A6810 PC1.1 0x005988F0 PC1.0 0x00598AB0 XB1.0 ?.
    virtual void DoStillDown(SInt32 aiID, Tile* apTarget);
    // Scrolls the quest list by a mouse drag.
    // Turns and zooms the player model of the menu.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5900 XB1.2.1 0x82311AE8 PC1.2 0x005A57D0 PC1.1 0x00597D80 PC1.0 0x00597F40 XB1.0 ?.
    static void GrabPlayer(float afXDelta, float afYDelta);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A68C0 XB1.2.1 0x823117E8 PC1.2 0x005A6790 PC1.1 0x00598E90 PC1.0 0x00599050 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6DE0 XB1.2.1 0x82311D00 PC1.2 0x005A6C80 PC1.1 0x00599530 PC1.0 0x005996F0 XB1.0 ?.
    virtual void DoIdle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5E80 XB1.2.1 0x823137A8 PC1.2 0x005A5D50 PC1.1 0x005989C0 PC1.0 0x00598B80 XB1.0 ?.
    static void ClickBars();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void PlayBracketSound();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5EF0 XB1.2.1 0x823138A0 PC1.2 0x005A5DC0 PC1.1 0x00598A30 PC1.0 0x00598BF0 XB1.0 ?.
    static void ClickWeapon();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5F60 XB1.2.1 0x82313998 PC1.2 0x005A5E30 PC1.1 0x00598AA0 PC1.0 0x00598C60 XB1.0 ?.
    static void ClickSpell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5FD0 XB1.2.1 0x82313A90 PC1.2 0x005A5EA0 PC1.1 0x00598B10 PC1.0 0x00598CD0 XB1.0 ?.
    static void ClickCompass();

private:
    Tile* pBackground;              // 0028. Name src: OR PDB
    Tile* pHealth;                  // 002C. Name src: OR PDB
    Tile* pMagic;                   // 0030. Name src: OR PDB
    Tile* pFatigue;                 // 0034. Name src: OR PDB
    Tile* pWeapon;                  // 0038. Name src: OR PDB
    Tile* pSpell;                   // 003C. Name src: OR PDB
    Tile* pCompass;                 // 0040. Name src: OR PDB
    Tile* pCompassFace;             // 0044. Name src: OR PDB
    Tile* pFrame;                   // 0048. Name src: OR PDB
    Tile* pPlayerGrab;              // 004C. Name src: OR PDB
    Tile* pActiveFXIcons;           // 0050. Name src: OR PDB
    Tile* pLevelupIcon;             // 0054. Name src: OR PDB
    Tile* pBrackets;                // 0058. Name src: OR PDB
    MENU_POSITION eCurrentLoc;             // 005C. Name src: OR PDB
    MENU_POSITION eDestLoc;                // 0060. Name src: OR PDB
    BSSimpleList<TESQuestTarget*>* pQuestList;               // 0064. Name src: OR PDB
    float fMouseDownX;              // 0068. Name src: OR PDB
    float fMouseDownY;              // 006C. Name src: OR PDB
    float fZoomPos;                 // 0070. Name src: OR PDB
    UInt32 uiKillRegionDisplay;     // 0074 tick count. Name src: OR PDB
    IconArray activeFX;             // 0078. Name src: OR PDB
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6B00 XB1.2.1 0x82311310 PC1.2 0x005A69A0 PC1.1 0x00598F60 PC1.0 0x00599120 XB1.0 ?.
    static Tile* Create();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A6840 XB1.2.1 0x82314B58 PC1.2 0x005A6710 PC1.1 0x00598E20 PC1.0 0x00598FE0 XB1.0 ?.
inline SInt32 HUDMainMenu::GetClass()
{
    return 0x3EC;
}

// FUNCTION PC1.2.1 0x005A66E0 XB1.2.1 0x82314B60 PC1.2 0x005A65B0 PC1.1 0x00598CE0 PC1.0 0x00598EA0 XB1.0 ?.
inline IconArray::~IconArray()
{
    for (UInt32 i = 0; i < m_uiSize;)
        delete RemoveAt(i++);
}

#endif
