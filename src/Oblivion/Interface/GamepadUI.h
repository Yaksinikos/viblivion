// Pad-driven menus on the PC (VIBLIVION_SDL). The 360 code turned pad presses into InterfaceManager::DoGamepadEvent
// calls in a part the decomp lacks; this is a reconstruction of it, plus the helpers the pad menus share.
#ifndef OBLIVION_INTERFACE_GAMEPADUI_H
#define OBLIVION_INTERFACE_GAMEPADUI_H

#ifdef VIBLIVION_SDL
#include "Types.h"

class InterfaceManager;
class Tile;

namespace GamepadUI
{
    // Menu mode, each frame: the front menu's DoGamepad poll, then the pad's presses, with d-pad and left stick
    // repeat, as DoGamepadEvent calls. Does nothing while the keyboard and mouse were used last.
    void Dispatch(InterfaceManager* apManager);
    // SDL joystick button index to the corresponding XGamePad button.
    SInt32 PadButton(UInt8 button);
    // Spatial navigation for tiles without an xup/xdown/xleft/xright trait (mod and replacement menus, PC-only
    // layouts): the nearest focusable tile of apMenuTile in direction aeDir (the d-pad buttons), or 0.
    Tile* SpatialNext(Tile* apFrom, Tile* apMenuTile, SInt32 aeDir);
    // The 360 menus move things by the stick once per frame at 30 fps; this frame's share of that (0..2).
    float StickScale();
    // The on-screen keyboard is up (PadKeyboardMenu): Start finishes the text instead of pausing.
    bool KeyboardOpen();
    // "menu <id> <name> focus <name> id <n> '<text>'" for the harness log.
    void Describe(char* apBuffer, UInt32 auiSize);

    // Hints. &xbox;, &xboxhint; and &xbutton*; were parse-time constants; Tile::ParseFile now reads them as a copy of a
    // trait of the menus root (screen()), which follows the device in use, so open menus switch their hints too.
    // The trait name for an entity in file apFile, or 0 to keep the constant.
    const char* PadEntityTrait(const char* apEntity, const char* apFile);
    // Sets those traits on the menus root for the device in use; abForce right after the root is made.
    void UpdateHints(Tile* apRoot, bool abForce);
    // The pad hints are showing.
    bool HintsShown();

    // The last pad's family copy of a game glyph texture (same name and layout); false keeps the Xbox art.
    bool GlyphTexture(const char* apFile, char* apOut, UInt32 auiSize);
}
#endif

#endif
