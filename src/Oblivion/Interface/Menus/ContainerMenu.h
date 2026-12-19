// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/ContainerMenu.h).
#ifndef OBLIVION_CONTAINERMENU_H
#define OBLIVION_CONTAINERMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class TESObjectREFR;

// Type location src: OR PDB.
// CLASS ContainerMenu. Name src: EXE
class ContainerMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumTypes
    {
        eTypeAll = 15,
        eTypeWeapon = 1,
        eTypeArmor = 2,
        eTypeAlchemy = 4,
        eTypeMisc = 8,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumSubTypes
    {
        eSubTypeAppa = 4,
        eSubTypePotion = 5,
        eSubTypeIngr = 6,
        eSubTypeBook = 8,
        eSubTypeKey = 9,
        eSubTypeStone = 10,
        eSubTypeMisc = 11,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eAllTab = 1,
        eWeaponTab = 2,
        eApparelTab = 3,
        eAlchemyTab = 4,
        eMiscTab = 5,
        eTabPrev = 7,
        eTabNext = 8,
        eScrollBar = 11,
        eScrollMarker = 12,
        eItemList = 13,
        eFocus = 14,
        eHeader = 15,
        eSortName = 16,
        eSortCol1 = 17,
        eSortCol2 = 18,
        eSortCol3 = 19,
        eSortCol4 = 20,
        eTakeAll = 32,
        eExit = 33,
        eNegotiate = 34,
        ePlayers = 42,
        eContainers = 43,
        eItem = 51,
    };
    // FUNCTION PC1.2.1 0x00597A90 XB1.2.1 ? PC1.2 0x005979F0 PC1.1 0x0058A620 PC1.0 0x0058A800 XB1.0 ?.
    ContainerMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00597A80 XB1.2.1 0x82302B40 PC1.2 0x005979E0 PC1.1 0x0058A680 PC1.0 0x0058A860 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00597BD0 XB1.2.1 0x822FD3A8 PC1.2 0x00597B30 PC1.1 0x0058A840 PC1.0 0x0058AA20 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // FUNCTION PC1.2.1 0x005978D0 XB1.2.1 ? PC1.2 0x00597830 PC1.1 0x0058A690 PC1.0 0x0058A870 XB1.0 ?.
    virtual ~ContainerMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00597940 XB1.2.1 0x822FD2C0 PC1.2 0x005978A0 PC1.1 0x0058A790 PC1.0 0x0058A970 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005981D0 XB1.2.1 0x822FF8E8 PC1.2 0x00598130 PC1.1 0x0058ADD0 PC1.0 0x0058AFB0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005979A0 XB1.2.1 0x822FFB08 PC1.2 0x00597900 PC1.1 0x0058AE90 PC1.0 0x0058B070 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059A400 XB1.2.1 0x822FD508 PC1.2 0x0059A320 PC1.1 0x0058CF70 PC1.0 0x0058D1D0 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00598190 XB1.2.1 0x822FF848 PC1.2 0x005980F0 PC1.1 0x0058AD90 PC1.0 0x0058AF70 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00597D00 XB1.2.1 0x822FF0A8 PC1.2 0x00597C60 PC1.1 0x0058A960 PC1.0 0x0058AB40 XB1.0 ?.
    virtual void DoEnter(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00597B80 XB1.2.1 0x822FD320 PC1.2 0x00597AE0 PC1.1 0x0058A7F0 PC1.0 0x0058A9D0 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00598640 XB1.2.1 ? PC1.2 0x005985A0 PC1.1 0x0058B280 PC1.0 0x0058B450 XB1.0 ?.
    static void QuantityDone();
private:
    // Clears the pending transfer quantity.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetQuantities();
#ifdef VIBLIVION
    void FinishBarter(Tile* target);
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00597B10 XB1.2.1 0x822FC9B8 PC1.2 0x00597A70 PC1.1 0x0058A6F0 PC1.0 0x0058A8D0 XB1.0 ?.
    static void SetAgreedTo();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005987D0 XB1.2.1 0x82301040 PC1.2 0x005986F0 PC1.1 0x0058BC80 PC1.0 0x0058BEE0 XB1.0 ?.
    Tile* InsertItem(const char* apIcon, const char* apName, SInt32 aiType, SInt32 aiY, SInt32 aiID);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00597CA0 XB1.2.1 0x822FEFE8 PC1.2 0x00597C00 PC1.1 0x0058A900 PC1.0 0x0058AAE0 XB1.0 ?.
    static void SetActorHaggle(SInt32 aiHaggleAmount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005992C0 XB1.2.1 0x822FFBE8 PC1.2 0x005991E0 PC1.1 0x0058BED0 PC1.0 0x0058C130 XB1.0 ?.
    static void UpdateList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005982A0 XB1.2.1 0x823024A0 PC1.2 0x00598200 PC1.1 0x0058AF10 PC1.0 0x0058B0E0 XB1.0 ?.
    static void Close();
    // Refreshes the item lists.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00599200 XB1.2.1 0x82301248 PC1.2 0x00599120 PC1.1 0x0058BCA0 PC1.0 0x0058BF00 XB1.0 ?.
    void SwitchTabs(SInt32 aiID, Tile* apTarget);
    // Refills the item list for a filter.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005987F0 XB1.2.1 0x823013E0 PC1.2 0x00598710 PC1.1 0x0058B3A0 PC1.0 0x0058B600 XB1.0 ?.
    void FilterFor(SInt32 aiID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00598710 XB1.2.1 0x822FFA80 PC1.2 0x00598630 PC1.1 0x0058B300 PC1.0 0x0058B560 XB1.0 ?.
    virtual void DoIdle();

private:
    Tile* pScrollBar;                  // 28. Name src: OR PDB
    Tile* pScrollMarker;                  // 2C. Name src: OR PDB
    Tile* pItemList;                  // 30. Name src: OR PDB
    Tile* pFocus;                  // 34. Name src: OR PDB
    Tile* pHeader;                  // 38. Name src: OR PDB
    Tile* pLastFocus;                   // 3C. Name src: OR PDB
    SInt32 iFilterFor;                   // 40 filter. Name src: OR PDB
    TESObjectREFR* pContainer;           // 44. Name src: OR PDB
    SInt32 iSavedPlayerScroll;                   // 48. Name src: OR PDB
    SInt32 iSavedContainerScroll;                   // 4C. Name src: OR PDB
    float fScrollOffset;              // 50. Name src: OR PDB
    bool bWaitingForQuantity;       // 54. Name src: OR PDB
    bool bBarterWasMade;            // 55. Name src: OR PDB
    bool bShowPlayersInv;           // 56. Name src: OR PDB
public:
    UInt8 pad57;                    // 57. Name src: inferred
private:
    SInt32 iPlayerListPos;                   // 58. Name src: OR PDB
    SInt32 iContainerListPos;                   // 5C. Name src: OR PDB
    MenuSort menuSorter;                 // 60. Name src: OR PDB
public:
    bool bIsBarter;                     // 61. Name src: OR PDB
    bool bIsDialogue;                     // 62. Name src: OR PDB
    bool bIsPickPocket;                     // 63. Name src: OR PDB
    bool bContainerShown;                     // 64. Name src: OR PDB
    UInt8 pad65[0x3];                    // 65. Name src: inferred
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00599EE0 XB1.2.1 0x822FCA98 PC1.2 0x00599E00 PC1.1 0x0058CAB0 PC1.0 0x0058CD10 XB1.0 ?.
    static Tile* Create(TESObjectREFR* apContainer, bool abBarter, bool abisDialogue, bool abPickpocket);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetContainer() { return pContainer; }
    // GLOBAL PC1.2.1 0x00B13E94 XB1.2.1 ? PC1.2 0x00B13E94 PC1.1 0x00AD4950 PC1.0 0x00ABF360 XB1.0 ?. Name src: OR PDB
    static SInt32 iNumberItemschoose;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool ContainerMenu::IsWellFormedMenu()
{
    return pScrollBar && pScrollMarker && pItemList && pFocus && pHeader;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00597A80 XB1.2.1 0x82302B40 PC1.2 0x005979E0 PC1.1 0x0058A680 PC1.0 0x0058A860 XB1.0 ?.
inline SInt32 ContainerMenu::GetClass()
{
    return 0x3F0;
}

extern bool bSendPickAlarmOnClose;
extern bool bAgreedtobuy;
extern bool bstealing;

#endif
