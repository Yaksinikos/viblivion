// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/controls.h).
#ifndef OBLIVION_MISC_CONTROLS_H
#define OBLIVION_MISC_CONTROLS_H

// Enum src: OR PDB.
// Type location src: inferred.
enum DEVICE
{
    DEVICE_NONE = 255,
    DEVICE_KEYBOARD = 0,
    DEVICE_MOUSE = 1,
    DEVICE_JOYSTICK = 2,
#ifdef VIBLIVION_SDL
    DEVICE_JOYRAW = 3,   // a pad SDL reports as a plain joystick, not a Game Controller
#endif
    DEVICE_COUNT = 3,   // the keyboard/mouse/controller layer: the 24-bit INI packing and menu
                        // shortcuts stop here; DEVICE_JOYRAW binds below the controller column
};

// Steps to the next input device, wrapping after the joystick.
// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline DEVICE& operator++(DEVICE& aeDevice)
{
    aeDevice = (DEVICE)(aeDevice + 1);
    if (aeDevice >= DEVICE_COUNT)
        aeDevice = DEVICE_KEYBOARD;
    return aeDevice;
}

// Steps to the previous input device, wrapping before the keyboard.
// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline DEVICE& operator--(DEVICE& aeDevice)
{
    if (aeDevice == DEVICE_KEYBOARD)
        aeDevice = (DEVICE)(DEVICE_COUNT - 1);
    else
        aeDevice = (DEVICE)(aeDevice - 1);
    return aeDevice;
}

extern const char* userActionKeys[0x1D];

#endif
