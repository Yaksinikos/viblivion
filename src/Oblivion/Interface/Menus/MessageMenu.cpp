// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MessageMenu.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include <stdarg.h>
#include "TESShared/BSString.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x005BC450 XB1.2.1 ? PC1.2 0x005BC260 PC1.1 0x005AD820 PC1.0 0x005ADB30 XB1.0 ?.
MessageMenu::MessageMenu()
{
    pText = 0;
    pFocus = 0;
    pBackground = 0;
    pButton1 = 0;
    pButton2 = 0;
    pButton3 = 0;
    pButton4 = 0;
    pButton5 = 0;
    pButton6 = 0;
    pButton7 = 0;
    pButton8 = 0;
    pButton9 = 0;
    pButton10 = 0;
    fpResult = 0;
    cFirstButtonResult = 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BC510 XB1.2.1 0x82334668 PC1.2 0x005BC320 PC1.1 0x005AD990 PC1.0 0x005ADCA0 XB1.0 ?.
void MessageMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pBackground = apTile;
    else if (aiID == 2)
        pText = apTile;
    else if (aiID == 3)
        pFocus = apTile;
    else if (aiID == 4)
        pButton1 = apTile;
    else if (aiID == 5)
        pButton2 = apTile;
    else if (aiID == 6)
        pButton3 = apTile;
    else if (aiID == 7)
        pButton4 = apTile;
    else if (aiID == 8)
        pButton5 = apTile;
    else if (aiID == 9)
        pButton6 = apTile;
    else if (aiID == 10)
        pButton7 = apTile;
    else if (aiID == 11)
        pButton8 = apTile;
    else if (aiID == 12)
        pButton9 = apTile;
    else if (aiID == 13)
        pButton10 = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BC690 XB1.2.1 0x82333E68 PC1.2 0x005BC4A0 PC1.1 0x005ADC40 PC1.0 0x005ADF50 XB1.0 ?.
// FUNCTION PC1.2.1 0x005BC5E0 XB1.2.1 ? PC1.2 0x005BC3F0 PC1.1 0x005ADA60 PC1.0 0x005ADD70 XB1.0 ?.
Tile* MessageMenu::GetTileByID(SInt32 aiID)
{
    switch (aiID)
    {
    case 1: return pBackground;
    case 2: return pText;
    case 3: return pFocus;
    case 4: return pButton1;
    case 5: return pButton2;
    case 6: return pButton3;
    case 7: return pButton4;
    case 8: return pButton5;
    case 9: return pButton6;
    case 10: return pButton7;
    case 11: return pButton8;
    case 12: return pButton9;
    case 13: return pButton10;
    default: return 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BCDD0 XB1.2.1 0x82334738 PC1.2 0x005BCBE0 PC1.1 0x005AE160 PC1.0 0x005AE470 XB1.0 ?.
void MessageMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 2)
        ClickText();
    else if ((SInt32)aiID >= 4)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        pim->pOverTileTarget = 0;
        pim->pOverTileMenu = 0;
        pim->pDragOverTileTarget = 0;
        pim->pDragOverTileMenu = 0;
        pim->cLastMessageButtonClicked = cFirstButtonResult + aiID - 4;
        Close();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BC770 XB1.2.1 0x823347C8 PC1.2 0x005BC580 PC1.1 0x005ADB00 PC1.0 0x005ADE10 XB1.0 ?.
void MessageMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (pFocus && apTarget && apTarget->GetFloat(Tile::eID) >= 4.0f)
    {
        this->pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - apTarget->GetMenuTile()->GetFloat(Tile::eDepth) - 1.0f));
        this->pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth));
        this->pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight));
        this->pFocus->Set(Tile::eX, apTarget->GetFloat(Tile::eX));
        this->pFocus->Set(Tile::eY, apTarget->GetFloat(Tile::eY));
        this->pFocus->Set(Tile::eVisible, 2.0f);
    }
    else if (this->pFocus)
        this->pFocus->Set(Tile::eVisible, 1.0f);
}

// FUNCTION PC1.2.1 0x005BC4A0 XB1.2.1 ? PC1.2 0x005BC2B0 PC1.1 0x005AD880 PC1.0 0x005ADB90 XB1.0 ?.
MessageMenu::~MessageMenu()
{
    InterfaceManager::Instance(false, true)->fpResult = fpResult;
}

// Opens the message box and shows it at once, without the fade in.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BCC00 XB1.2.1 0x82334470 PC1.2 0x005BCA10 PC1.1 0x005ADFB0 PC1.0 0x005AE2C0 XB1.0 ?.
bool MessageMenu::CreateVisible(const char* axText, void (*afpResult)(), SInt32 aiFirstButtonResult, const char* axFirst, VaListPtr axList)
{
    bool bresult = Create(axText, afpResult, aiFirstButtonResult, axFirst, axList);
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMessageMenu);
    if (ptile)
    {
        InterfaceManager::Instance(false, true)->RecursiveFade(ptile->GetModel(), 1.0f, 0.0f);
        ptile->Set(Tile::eVisible, 2.0f);
        ptile->Set(0x1772, 2.0f);
        Menu* pmenu = ptile->GetMenu();
        pmenu->xFadeState = Menu::FADE_SHOWN;
        ptile->UpdateChildren(false);
    }
    return bresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BC890 XB1.2.1 0x82334AA8 PC1.2 0x005BC6A0 PC1.1 0x005ADC20 PC1.0 0x005ADF30 XB1.0 ?.
void MessageMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if (pFocus)
        this->pFocus->Set(Tile::eVisible, 1.0f);
}

// Set while a message box is closing.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BC6B0 XB1.2.1 0x82334558 PC1.2 0x005BC4C0 PC1.1 0x005AD8E0 PC1.0 0x005ADBF0 XB1.0 ?.
void MessageMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eMessageMenu);
    if (pTile)
    {
        MessageMenu* pMenu = (MessageMenu*)pTile->GetMenu();
        if (pMenu)
        {
            MessageMenu::bAllowPauseMenu = true;
            if (InterfaceManager::Instance(false, true)->cLastMessageButtonClicked == -1)
                InterfaceManager::Instance(false, true)->cLastMessageButtonClicked = pMenu->cFirstButtonResult;
            pTile->Set(0x1772, 2.0f);
            if (InterfaceManager::Instance(false, true)->GetPlayer3D() && !MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadMenu))
            {
                pMenu->StartFadeOut();
                return;
            }
            delete pMenu;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BCCB0 XB1.2.1 0x82334AF0 PC1.2 0x005BCAC0 PC1.1 0x005AE050 PC1.0 0x005AE360 XB1.0 ?.
void MessageMenu::ClickText()
{
    UInt32 ichar_hit = InterfaceManager::Instance(false, true)->GetCharHit();
    const char* pString = pText->GetString(Tile::eString);
    BSStringT<char> xtext;
    xtext.Set(pString, 0);
    BSStringT<char> xlink;
    BSStringT<char> xtemp;
    bool bin_link = false;
    UInt32 a = 0;
    do
    {
        if (a >= xtext.Length())
            break;
        char cChar = xtext[a];
        if (cChar == 2)
        {
            bin_link = true;
            xlink.Free();
        }
        else if (cChar == 3)
        {
            bin_link = false;
            xlink.Free();
        }
        else if (bin_link)
        {
            xlink[0u] = cChar;
            xlink[1u] = 0;
        }
        a++;
    }
    while (a <= ichar_hit);
}

// Prompt text used when a message box has no message.
// GLOBAL PC1.2.1 0x00B38E10 XB1.2.1 ? PC1.2 0x00B38E10 PC1.1 0x00AF8148 PC1.0 0x00ADEA38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDefaultMessage;

void (Error)(const char* format, ...);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BC8B0 XB1.2.1 0x82333EE8 PC1.2 0x005BC6C0 PC1.1 0x005ADC60 PC1.0 0x005ADF70 XB1.0 ?.
bool MessageMenu::Create(const char* axText, void (*afpResult)(), SInt32 aiFirstButtonResult, const char* axFirst, VaListPtr axList)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);  // render thread: its Swap updates and culls the menu tiles this replaces (scripts' message boxes)
#endif
    Tile* pold_menu_tile = Tile::GetMenuByClass(Interface::eMessageMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile::UpdateAll();
    Tile* ptile = pim->GetMenusRoot()->ReadFile("Data\\Menus\\message_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return false;
    if (pmenu->GetClass() == 0x3E9)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        MessageMenu* pme = dynamic_cast<MessageMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Error("Message Menu Creation Failed... Are your menu and art resources up to date?");
        }
        else
        {
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pim->cLastMessageButtonClicked = -1;
        pme->fpResult = afpResult;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (axFirst)
        {
            if (*axFirst)
                pme->pButton1->Set(Tile::eString, axFirst);
            else
                pme->pButton1->Set(Tile::eString, sOk.String());
        }
        else
            pme->pButton1->Set(Tile::eVisible, 1.0f);
#else
        Tile* pButton1 = pme->pButton1;
        if (axFirst)
        {
            if (*axFirst)
                pButton1->Set(Tile::eString, axFirst);
            else
                pButton1->Set(Tile::eString, sOk.String());
        }
        else
            pButton1->Set(Tile::eVisible, 1.0f);
#endif
        if (axList)
        {
            BSStringT<char> xnext_button_name(va_arg(*axList, const char*));
            SInt32 id = 4;
            while (xnext_button_name.Length())
            {
                ++id;
                Tile* pnew = pme->GetTileByID(id);
                if (pnew)
                {
                    pnew->Set(Tile::eString, xnext_button_name.String());
                    pnew->Set(Tile::eVisible, 2.0f);
                }
                else
                    Error("Missing MessageMenu button");
                xnext_button_name.Set(va_arg(*axList, const char*), 0);
            }
        }
        if (*axText)
            pme->pText->Set(Tile::eString, axText);
        else
            pme->pText->Set(Tile::eString, sDefaultMessage.String());
        pme->cFirstButtonResult = (UInt8)aiFirstButtonResult;
        ptile->Set(Tile::eUser0, (float)pim->IsInMenuMode());
        if (pFaderManager->IsFadingIn(FADER_TO_BLACK))
            appMain->RenderMenuBackground();
        InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
        ptile->UpdateChildren(false);
        ptile->UpdateChildren(false);
        pmenu->PrepForVisibility(0);
        ptile->Set(Tile::eVisible, 2.0f);
        return true;
        }
        return false;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return false;
}

// GLOBAL PC1.2.1 0x00B143AE XB1.2.1 0x82A66AF7 PC1.2 0x00B143AE PC1.1 0x00AD4DDE PC1.0 0x00ABF7EE XB1.0 ?. Name src: OR PDB
bool MessageMenu::bAllowPauseMenu = true;
