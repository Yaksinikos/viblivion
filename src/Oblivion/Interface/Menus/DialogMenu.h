// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/DialogMenu.h).
#ifndef OBLIVION_DIALOGMENU_H
#define OBLIVION_DIALOGMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "TESShared/BSString.h"
#include "Types.h"

class Actor;
class TESTopic;
class DialogueItem;

// Type location src: OR PDB.
// CLASS DialogMenu. Name src: EXE
class DialogMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eTopicsList = 1,
        eText = 2,
        eGoodbye = 3,
        eContinue = 4,
        eFocus = 5,
        eTopics = 6,
        ePersuade = 7,
        eBarter = 8,
        eTraining = 9,
        eXboxGoodbye = 10,
        eRepair = 12,
        eRecharge = 13,
        eScrollBar = 14,
        eScrollMarker = 15,
        eSpellBuy = 16,
        eTopicStart = 100,
    };
    // FUNCTION PC1.2.1 0x0059E660 XB1.2.1 0x82305328 PC1.2 0x0059E510 PC1.1 0x005913B0 PC1.0 0x005915B0 XB1.0 ?.
    DialogMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059D890 XB1.2.1 ? PC1.2 0x0059D7B0 PC1.1 0x005902D0 PC1.0 0x005904D0 XB1.0 ?.
    static void ClearTopicInfoPointer();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059E1D0 XB1.2.1 0x82307F28 PC1.2 0x0059DFB0 PC1.1 0x00590DD0 PC1.0 0x00590F00 XB1.0 ?.
    void SayRepairRechargeGoodBye(SInt32 aitype);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059EA10 XB1.2.1 0x82307288 PC1.2 0x0059E8C0 PC1.1 0x005913D0 PC1.0 0x005915D0 XB1.0 ?.
    bool UpdateTopics(bool abApplyCurrentTopic, bool abNoChoice);
    // Rebuilds the topic tiles.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059E680 XB1.2.1 0x823072F0 PC1.2 0x0059E530 PC1.1 0x00591030 PC1.0 0x00591230 XB1.0 ?.
    bool UpdateTopicsList();
    // Rebuilds the topic list for a topic.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059EA60 XB1.2.1 ? PC1.2 0x0059E910 PC1.1 0x00591420 PC1.0 0x00591620 XB1.0 ?.
    void InitializeTopics(TESTopic* apTopic);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059E2B0 XB1.2.1 0x82308088 PC1.2 0x0059E160 PC1.1 0x00590960 PC1.0 0x00590B60 XB1.0 ?.
    void EnableServiceButtons(bool abEnable);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059D8A0 XB1.2.1 ? PC1.2 0x0059D7C0 PC1.1 0x005902E0 PC1.0 0x005904E0 XB1.0 ?.
    bool IsWellFormedMenu();
    static void RefreshTopicList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059D8F0 XB1.2.1 0x82305988 PC1.2 0x0059D810 PC1.1 0x00590340 PC1.0 0x00590540 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059DAA0 XB1.2.1 0x82305B48 PC1.2 0x0059D950 PC1.1 0x00590490 PC1.0 0x00590690 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059E570 XB1.2.1 0x82308550 PC1.2 0x0059E420 PC1.1 0x00590F40 PC1.0 0x00591140 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x0059E580 XB1.2.1 0x82305388 PC1.2 0x0059E430 PC1.1 0x00590F50 PC1.0 0x00591150 XB1.0 ?.
    virtual ~DialogMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059DCA0 XB1.2.1 0x82306840 PC1.2 0x0059DB50 PC1.1 0x00590660 PC1.0 0x00590860 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059DB70 XB1.2.1 0x82306580 PC1.2 0x0059DA20 PC1.1 0x00590550 PC1.0 0x00590750 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059DCE0 XB1.2.1 0x823068C0 PC1.2 0x0059DB90 PC1.1 0x005906A0 PC1.0 0x005908A0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059D9D0 XB1.2.1 0x82306E50 PC1.2 0x0059D8F0 PC1.1 0x00590700 PC1.0 0x00590900 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059DA30 XB1.2.1 0x82305A68 PC1.2 F0x005BE140 PC1.1 0x00590420 PC1.0 0x00590620 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059F640 XB1.2.1 0x82306980 PC1.2 0x0059F4F0 PC1.1 0x00591F80 PC1.0 0x00592180 XB1.0 ?.
    virtual void DoIdle();
private:
    // Advances the conversation.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059EB90 XB1.2.1 0x82307948 PC1.2 0x0059EA40 PC1.1 0x00591530 PC1.0 0x00591730 XB1.0 ?.
    void UpdateText();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059F010 XB1.2.1 0x82305CA0 PC1.2 0x0059EEC0 PC1.1 0x00591960 PC1.0 0x00591B60 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
private:
    // Says a dialogue item.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059EAA0 XB1.2.1 0x82307838 PC1.2 0x0059E950 PC1.1 0x00591460 PC1.0 0x00591660 XB1.0 ?.
    void UpdateServiceRefusal(DialogueItem* pvoice);
public:
    // Says the greeting line.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059DF70 XB1.2.1 0x82307BA0 PC1.2 0x0059DE20 PC1.1 0x00590B80 PC1.0 0x00590D80 XB1.0 ?.
    void SayPersuasionGoodBye();
    // Says the goodbye line of the service topic.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059E030 XB1.2.1 0x82307CB8 PC1.2 0x0059E090 PC1.1 0x00590C30 PC1.0 0x00590FE0 XB1.0 ?.
    void SayBarterGoodBye();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x0059E030 XB1.2.1 ? PC1.2 F0x0059E090 PC1.1 F0x00590C30 PC1.0 F0x00590FE0 XB1.0 ?.
    void SaySpellBuyGoodbye();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059E100 XB1.2.1 0x82307DF0 PC1.2 0x0059DEE0 PC1.1 0x00590D00 PC1.0 0x00590E30 XB1.0 ?.
    void SayTrainingGoodBye();

private:
    Tile* pTopicsList; // 28. Name src: OR PDB
    Tile* pText; // 2C. Name src: OR PDB
    Tile* pGoodbye; // 30. Name src: OR PDB
    Tile* pContinue;                  // 0034. Name src: OR PDB
    Tile* pFocus;                  // 0038. Name src: OR PDB
    Tile* pTopics; // 3C. Name src: OR PDB
    Tile* pPersuade; // 40. Name src: OR PDB
    Tile* pScrollBar; // 44. Name src: OR PDB
    Tile* pScrollMarker;                  // 0048. Name src: OR PDB
    Tile* pBarter; // 4C. Name src: OR PDB
    Tile* pTraining; // 50. Name src: OR PDB
    Tile* pRecharge; // 54. Name src: OR PDB
    Tile* pRepair; // 58. Name src: OR PDB
    Tile* pSpellBuy; // 5C. Name src: OR PDB
    Actor* pSpeaker;                // 60. Name src: OR PDB
    bool bDialogActive;                     // 0064. Name src: OR PDB
public:
    UInt8 pad65[0x3];               // 65. Name src: inferred
private:
    float fElapsedTime;                // 68. Name src: OR PDB
    SInt32 iZooming;                // 6C. Name src: OR PDB
    SInt32 iTop;                   // 70. Name src: OR PDB
    SInt32 iBottom;                   // 74. Name src: OR PDB
    Tile* pBottomItem;                   // 78. Name src: OR PDB
    bool bIsIn3rdPerson;                     // 7C. Name src: OR PDB
public:
    UInt8 pad7D[0x3];               // 7D. Name src: inferred
private:
    SInt32 iSpeakingMode;             // 80. Name src: OR PDB
    float fSpeakingTimer;              // 84. Name src: OR PDB
    bool bForceGoodbye;                    // 88. Name src: OR PDB
public:
    UInt8 pad89[0x3];               // 89. Name src: inferred
private:
    BSStringT<char> xLastTopic;                // 8C. Name src: OR PDB
public:
    bool bPayfine;                     // 94. Name src: OR PDB
    bool bJailTime;                     // 95. Name src: OR PDB
    bool bServiceMenu;                     // 96. Name src: OR PDB
    bool IsDialogMenuVisibleOnScreen;                    // 97. Name src: OR PDB
#ifdef VIBLIVION
    bool bDisabledClosing;
#endif
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059ED30 XB1.2.1 0x82305460 PC1.2 0x0059EBE0 PC1.1 0x00591690 PC1.0 0x00591890 XB1.0 ?.
    static Tile* Create(Actor* apSpeaker, TESTopic* apGreetTopic);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059DD40 XB1.2.1 0x82306F10 PC1.2 0x0059DBF0 PC1.1 0x00590760 PC1.0 0x00590960 XB1.0 ?.
    static void Close();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetSpeaker() { return pSpeaker; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsDialogActive();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059E570 XB1.2.1 0x82308550 PC1.2 0x0059E420 PC1.1 0x00590F40 PC1.0 0x00591140 XB1.0 ?.
inline SInt32 DialogMenu::GetClass()
{
    return 0x3F1;
}

#ifdef XENON
#include "Oblivion/Dialogue/MenuTopic.h"
#include "Oblivion/Interface/Tile.h"
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x822614C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 0x822614C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
__forceinline void DialogMenu::RefreshTopicList()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
    MenuTopicManager* pList = MenuTopicManager::Instance();
    if (pTile && pList)
    {
        DialogMenu* pMenu = (DialogMenu*)pTile->GetMenu();
        if (pMenu)
        {
            pMenu->UpdateTopics(true, false);
            pMenu->EnableServiceButtons(true);
        }
    }
}
#endif

#endif
