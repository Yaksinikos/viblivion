#ifndef OBLIVION_MENUSHORTCUTS_H
#define OBLIVION_MENUSHORTCUTS_H

#include "Types.h"
#include "Oblivion/Misc/controls.h"

class Controls;
class Tile;

// Menu modifiers can share gameplay keys. Keep them out of the fixed-size USERACTIONS map.
namespace MenuShortcuts
{
    enum Action { TransferOne, TransferAll, DropOne, DropAll, Count };
    const char* Label(Action action);
    const char* ModifierName(UInt8 key);
    UInt8 Get(Action action, DEVICE device);
    bool Set(Controls* controls, Action action, DEVICE device, UInt8 button);

    // Same sentinel as the quantity menus. A manual selection takes precedence.
    SInt32 TransferCount(Controls* controls, SInt32 stack);
    SInt32 DropCount(Controls* controls, SInt32 stack);

#ifdef VIBLIVION_SDL
    enum class Hint { Drop, Store, Take, Sell, Buy, Spell };
    void UpdateHints(Tile* menu, Hint context);
#endif
}

#endif
