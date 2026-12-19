// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SpellPurchaseMenu.h).
#ifndef OBLIVION_SPELLPURCHASEMENU_H
#define OBLIVION_SPELLPURCHASEMENU_H

#include "Oblivion/Interface/Menu.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

class SpellItem;

// CLASS SpellPurchaseMenu. Name src: EXE
class Actor;
// Type location src: OR PDB.
class SpellPurchaseMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8FD0 XB1.2.1 0x8235E860 PC1.2 0x005D8DC0 PC1.1 0x005C9820 PC1.0 0x005C9990 XB1.0 ?.
    static SInt32 CompareFunc(SpellItem* apA, SpellItem* apB);
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005C9180 PC1.0 0x005C9310 XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumTabTypes
    {
        eTypeAll = 7,
        eTypeTarget = 1,
        eTypeTouch = 2,
        eTypeSelf = 4,
        eTypeActive = 8,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eExitButton = 2,
        eListofSpells = 3,
        eSpellScrollBar = 4,
        eSpellScrollMarker = 5,
        eNegotiateButton = 6,
        ePlayerGold = 7,
        eFocus = 8,
        eSortName = 9,
        eSortCol1 = 10,
        eSortCol2 = 11,
        eFirstSpell = 1000,
    };
    // FUNCTION PC1.2.1 0x005D8950 XB1.2.1 0x8235CFF0 PC1.2 0x005D8720 PC1.1 0x005C9580 PC1.0 0x005C96F0 XB1.0 ?.
    SpellPurchaseMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D90E0 XB1.2.1 0x8235E280 PC1.2 0x005D8ED0 PC1.1 0x005C9910 PC1.0 0x005C9A80 XB1.0 ?.
    void UpdateSpellList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D88F0 XB1.2.1 0x8235EB18 PC1.2 0x005D86C0 PC1.1 0x005C90C0 PC1.0 0x005C9250 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8D60 XB1.2.1 0x8235DEA0 PC1.2 0x005D8B50 PC1.1 0x005C92B0 PC1.0 0x005C9420 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005C90B0 PC1.0 0x005C9240 XB1.0 ? SpellPurchaseMenu::~SpellPurchaseMenu.
    virtual ~SpellPurchaseMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8860 XB1.2.1 0x8235D438 PC1.2 0x005D8630 PC1.1 0x005C91C0 PC1.0 0x005C9350 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8D10 XB1.2.1 0x8235DE00 PC1.2 0x005D8B00 PC1.1 0x005C9270 PC1.0 0x005C93E0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8F00 XB1.2.1 0x8235E0D8 PC1.2 0x005D8CF0 PC1.1 0x005C9460 PC1.0 0x005C95D0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9890 XB1.2.1 0x8235D6C0 PC1.2 0x005D9680 PC1.1 0x005CA050 PC1.0 0x005CA1C0 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8A40 XB1.2.1 0x8235D9A0 PC1.2 0x005D8810 PC1.1 0x005C95A0 PC1.0 0x005C9710 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8980 XB1.2.1 0x8235D330 PC1.2 0x005D8750 PC1.1 0x005C90D0 PC1.0 0x005C9260 XB1.0 ?.
    static void Close();
    // Buys the selected spell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9730 XB1.2.1 0x8235D4C0 PC1.2 0x005D9520 PC1.1 0x005C9F00 PC1.0 0x005CA070 XB1.0 ?.
    static void DoAction();

private:
#ifdef VIBLIVION
    void FinishPurchase(bool accepted);
#endif
    Tile* pBackground; // 28. Name src: OR PDB
    Tile* pListofSpells; // 2C. Name src: OR PDB
    Tile* pNegotiateButton; // 30. Name src: OR PDB
    Tile* pExitButton; // 34. Name src: OR PDB
    Tile* pSpellScrollBar; // 38. Name src: OR PDB
    Tile* pSpellScrollMarker; // 3C. Name src: OR PDB
    Tile* pPlayerGold; // 40. Name src: OR PDB
    Tile* pFocus; // 44. Name src: OR PDB
    Tile* pLastFocus;  // 48. Name src: OR PDB
    SInt32 iNextIndex;  // 4C. Name src: OR PDB
    Actor* pActor;  // 50. Name src: OR PDB
    SpellItem* pSpell; // 54. Name src: OR PDB
    SInt32 igoldamount;  // 58. Name src: OR PDB
    bool bBarterWasMade;   // 5C. Name src: OR PDB
public:
    UInt8 pad5D[3]; // 5D. Name src: inferred
private:
    BSSimpleList<SpellItem*> spellList; // 60. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x005CEB50 XB1.2.1 ? PC1.2 0x005D8AE0 PC1.1 0x005C9250 PC1.0 F0x005C15A0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9590 XB1.2.1 0x8235D058 PC1.2 0x005D9380 PC1.1 0x005C9D90 PC1.0 0x005C9F00 XB1.0 ?.
    static Tile* Create(Actor* apActor);
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005C9180 PC1.0 0x005C9310 XB1.0 ?.
inline bool SpellPurchaseMenu::IsWellFormedMenu()
{
    if (!pBackground || !pListofSpells || !pNegotiateButton || !pExitButton || !pSpellScrollBar || !pSpellScrollMarker || !pPlayerGold)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D88F0 XB1.2.1 0x8235EB18 PC1.2 0x005D86C0 PC1.1 0x005C90C0 PC1.0 0x005C9250 XB1.0 ?.
inline SInt32 SpellPurchaseMenu::GetClass()
{
    return 0x40D;
}

#endif
