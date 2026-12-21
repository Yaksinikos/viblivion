// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/ControlsMenu.h).
#ifndef OBLIVION_CONTROLSMENU_H
#define OBLIVION_CONTROLSMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Misc/controls.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS ControlsMenu. Name src: EXE
class ControlsMenu : public Menu
{
public:
    // Whether every required tile was found.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu()
    {
        for (SInt32 i = 0; i < NUM_TILES; i++)
        {
            if (!pTiles[i])
                return false;
        }
        return true;
    }
    // Enum src: OR PDB.
#ifdef XENON  // the Xbox menu attaches 10 tiles; slot names not recovered
    // Type location src: OR PDB.
    enum TileIndex
    {
        NUM_TILES = 10,
    };
#else
    // Type location src: OR PDB.
    enum TileIndex
    {
        eReturnButton = 0,
        eVerticalScrollBar = 1,
        eVerticalScrollMarker = 2,
        eListRect = 3,
        eSensitivitySlider = 4,
        eSensitivityMarker = 5,
        eInvertY = 6,
        eSwapSticks = 7,
        eMore = 8,
        eDefaults = 9,
        eInstructions = 10,
        eDeviceLeft = 11,
        eDeviceRight = 12,
        NUM_TILES = 13,
    };
#endif
    // FUNCTION PC1.2.1 0x00587520 XB1.2.1 0x822E7988 PC1.2 0x005874F0 PC1.1 0x0057A950 PC1.0 0x0057AB20 XB1.0 ?.
    ControlsMenu();
    // Opens the menu.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059BA40 XB1.2.1 0x82302B48 PC1.2 0x0059B960 PC1.1 0x0058E4E0 PC1.0 0x0058E6E0 XB1.0 ?.
    static bool Create();
    // Whether a control can be remapped.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0059B670 XB1.2.1 ? PC1.2 0x0059B590 PC1.1 0x0058E110 PC1.0 0x0058E310 XB1.0 ?.
    static UInt32 IsRemappableControl(UInt32 auiControl);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005874F0 XB1.2.1 0x822E7A10 PC1.2 0x005874C0 PC1.1 0x0057A940 PC1.0 0x0057AB10 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0057A970 PC1.0 0x0057AB40 XB1.0 ? ControlsMenu::~ControlsMenu.
    virtual ~ControlsMenu() {}
#ifndef XENON  // Xbox keeps Menu's mouse handlers
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059B850 XB1.2.1 - PC1.2 0x0059B770 PC1.1 0x0058E300 PC1.0 0x0058E500 XB1.0 -.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005879A0 XB1.2.1 0x822E79F0 PC1.2 0x00587970 PC1.1 0x0057AC50 PC1.0 0x0057AE20 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Button index of a tile id, or the button count when out of range.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00587500 XB1.2.1 ? PC1.2 0x005874D0 PC1.1 0x0058E180 PC1.0 0x0058E380 XB1.0 ?.
    TileIndex GetIndex(SInt32 aiID);
#ifndef XENON  // Xbox keeps Menu's mouse handlers
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059B6E0 XB1.2.1 - PC1.2 0x0059B600 PC1.1 0x0058E1A0 PC1.0 0x0058E3A0 XB1.0 -.
    virtual void DoStillDown(SInt32 aiID, Tile* apTarget);
#endif
#ifndef XENON  // the Xbox menu keeps Menu's DoClick and handles the pad in DoGamepad
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059C5E0 XB1.2.1 - PC1.2 0x0059C500 PC1.1 0x0058EFF0 PC1.0 0x0058F1F0 XB1.0 -.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059BD80 XB1.2.1 0x823030F8 PC1.2 0x0059BCA0 PC1.1 0x0058E810 PC1.0 0x0058EA10 XB1.0 ?.
    virtual void DoIdle();
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82303828 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aeButton, float afValue);
#elif defined(VIBLIVION_SDL)
    // B back, X binding page or clear, Y defaults, d-pad walks the table; a waiting pad cell takes the press.
    virtual bool DoGamepad(Interface::enumGamepadButtons aeButton, float afValue);
    // One table row per action: keyboard and mouse cell (id action + CELL_KEYS), pad cell (action + CELL_PAD),
    // raw joystick cell (action + CELL_JOY, SDL only: ids stay below it for the pre-split layouts).
    enum { CELL_KEYS = 0xE, CELL_PAD = 0x40, CELL_JOY = 0x80 };
    void RefreshBindings();
    // The binding page's DoIdle: a waiting cell takes its device's next press; Delete clears the cell under the mouse.
    void IdleBindings();
    void BeginBinding(Tile* apCell);
    // Unbinds a cell's action from its device (the keyboard and the mouse for a keyboard cell).
    void ClearBinding(Tile* apCell);
    // The cell of row aiRow (list order), the requested column if enabled, else the closest enabled one.
    // Columns: 0 keys, 1 controller, 2 raw joystick (GetCell ignores 2 where the port has no joystick column).
    Tile* GetCell(SInt32 aiRow, SInt32 aiCol);
    void ScrollToRow(SInt32 aiRow);
    // Pad focus to a cell, scrolled into view.
    void FocusCell(Tile* apCell);
#endif
    // Rebinding helpers. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059B980 XB1.2.1 ? PC1.2 0x0059B8A0 PC1.1 0x0058E420 PC1.0 0x0058E620 XB1.0 ?.
    bool GetPrevActiveDevice();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059B920 XB1.2.1 ? PC1.2 0x0059B840 PC1.1 0x0058E3C0 PC1.0 0x0058E5C0 XB1.0 ?.
    bool GetNextActiveDevice();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059C3F0 XB1.2.1 0x823034B0 PC1.2 0x0059C310 PC1.1 0x0058EE30 PC1.0 0x0058F030 XB1.0 ?.
    void MakeActiveTile(Tile* apSelectedTile);
    // Applies the controls.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059B9E0 XB1.2.1 0x82303CC8 PC1.2 0x0059B900 PC1.1 0x0058E480 PC1.0 0x0058E680 XB1.0 ?.
    static void Close();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059B8C0 XB1.2.1 ? PC1.2 0x0059B7E0 PC1.1 0x0058E360 PC1.0 0x0058E560 XB1.0 ?.
    static void ConfirmResetToDefaults();

private:
#ifdef XENON  // the Xbox menu attaches 10 tiles and stores bUpdate after fSaveValue
    Tile* pTiles[10];               // 28 by id - 1. Name src: OR PDB
    DEVICE eCurrentDevice;                   // 50. Name src: OR PDB
    SInt32 nControlValues[34];               // 54. Name src: OR PDB
    Tile* pActive;                   // DC waiting for a button. Name src: OR PDB
    float fSaveValue[2];            // E0. Name src: OR PDB
    bool bUpdate;                    // E8 changed. Name src: OR PDB
    bool bSuppress;                    // E9. Name src: OR PDB
public:
    UInt8 padEA[0x2];               // EA. Name src: inferred
#else
    Tile* pTiles[13];               // 28 by id - 1. Name src: OR PDB
    DEVICE eCurrentDevice;                   // 5C selected control scheme. Name src: OR PDB
    SInt32 nControlValues[29];               // 60. Name src: OR PDB
    bool bUpdate;                    // D4 changed. Name src: OR PDB
public:
    UInt8 padD5[0x3];               // D5. Name src: inferred
private:
    Tile* pActive;                   // D8 waiting for a key. Name src: OR PDB
    float fSaveValue[2];            // DC. Name src: OR PDB
    bool bSuppress;                    // E4. Name src: OR PDB
#ifdef VIBLIVION_SDL
    Tile* pSwapLook;                // Built-in page-1 look-swap button (id 200); 0 in mod layouts.
#endif
#endif
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00587500 XB1.2.1 ? PC1.2 0x005874D0 PC1.1 0x0058E180 PC1.0 0x0058E380 XB1.0 ?.
inline ControlsMenu::TileIndex ControlsMenu::GetIndex(SInt32 aiID)
{
    if (aiID > 0 && aiID <= NUM_TILES)
        return (TileIndex)(aiID - 1);
    return NUM_TILES;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005879A0 XB1.2.1 0x822E79F0 PC1.2 0x00587970 PC1.1 0x0057AC50 PC1.0 0x0057AE20 XB1.0 ?.
inline void ControlsMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
#ifdef XENON
    if (aiID > 0 && aiID <= 10)
#else
    if (aiID > 0 && aiID <= 13)
#endif
        pTiles[aiID - 1] = apTile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005874F0 XB1.2.1 0x822E7A10 PC1.2 0x005874C0 PC1.1 0x0057A940 PC1.0 0x0057AB10 XB1.0 ?.
inline SInt32 ControlsMenu::GetClass()
{
    return 0x3FD;
}

#endif
