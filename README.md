# viblivion

[![Download](https://img.shields.io/github/v/release/new-coke/viblivion?style=for-the-badge&label=Download&color=6E6E73)](https://github.com/new-coke/viblivion/releases/latest/)  [![Discord](https://img.shields.io/badge/Discord-Join-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://discord.gg/Uevs4psh8g)

A native 64-bit port of The Elder Scrolls IV: Oblivion (1.2.0416) for Windows, Linux, macOS and Nintendo Switch,
built from a source reconstruction of the original game.

Built on [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno). All
decompilation credit goes to that project.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered. No game data
included.

## Highlights

- Native on Windows, Linux and Mac on Vulkan, and a deko3d backend on Switch.
- 64-bit: big mod lists no longer run out of memory.
- Fewer open-world stutters.
- No frame cap, stable physics at any frame rate.
- Video settings apply live, with resolution scale, adaptive resolution and UI scale.
- HDR and anti-aliasing together.
- Controller support in every menu, with an on-screen keyboard and Xbox, PlayStation, Switch or Steam Deck button prompts.
- OBSE script mods work without OBSE. OBSE plugins (.dll) won't load because they patch the original 32-bit exe.
  I'll look to port over the most popular plugins' features.
- 45 to 60 fps handheld on Switch.

## Building

Build steps for every platform, plus debugging and lint, are in the wiki's
[Building the project](https://github.com/new-coke/viblivion/wiki/Building-the-project). Code conventions are in the
[Developer Style Guide](https://github.com/new-coke/viblivion/wiki/Developer-Style-Guide).

## Running

Download your platform's archive from [Releases](https://github.com/new-coke/viblivion/releases). Each has a
VIBLIVION-README.txt with the steps. Windows, Linux and macOS need Vulkan 1.2; the Switch renders on deko3d.

- Windows: extract into your Oblivion folder and run Oblivion64.exe.
- macOS 13.3 or newer: extract into a folder holding the game's Data, run xattr -dr com.apple.quarantine on that folder
  once, then double-click Oblivion64.
- Linux: extract into your Oblivion folder and run ./Oblivion64. Needs glibc 2.35 or newer (Ubuntu 22.04, Debian 12,
  Fedora 36).
- Switch: extract to the SD card root and copy your Data folder to /switch/oblivion/Data. Launch from the Homebrew
  Menu, opened by holding R while starting a game.

Saves, Oblivion.ini and Plugins.txt are the original game's: My Games\Oblivion on Windows, and on Linux the Steam Proton
prefix of a Steam install. Elsewhere they go in the game folder. A folder an earlier build made
(~/.local/share/viblivion, macOS ~/Library/Application Support/viblivion) is still used, and VIBLIVION_USER_DIR
overrides all of these.

The port's own start-up reports (the mod list, the archive list, the load order) go to the debugger on Windows and to
stderr elsewhere. VIBLIVION_PORT_LOG=1 also appends them to PortLog.txt in the folder the game runs from; the
variable can name another file instead, and 0 leaves the file out.

## Mods

On Linux, macOS, Windows and Switch every mod gets a folder of its own holding the game's folders (Meshes, Textures,
Sound, plugins as well). They go in a Mods folder next to Data; VIBLIVION_MODS points somewhere else instead. The mod
list picks the ones to load, one per line, in load order. It lives in a Modlist.ini next to Oblivion.ini, or in
Oblivion.ini itself while no Modlist.ini is there:

```ini
[Mods]
; one line per mod folder, later lines override earlier ones
Mod=my first mod
Mod=/home/me/mods/unfinished quest
```

Names without a slash are subfolders of that Mods folder; paths with a slash are relative to it unless they are
absolute (a drive or UNC path on Windows, / on POSIX, sdmc:/ on Switch, or ~/ for the home folder). A mod that is not
listed loads nothing, so uninstalling is deleting its folder and toggling is putting a ';' or a '#' in front of its
line. An empty Modlist.ini loads no mod even when Oblivion.ini names some. A listed mod folder wins over the game's own
loose files and over the .bsa archives, and it stays read-only: saves and INI files still go where they went before.
Reordering or adding a mod folder takes effect on the next start.

A mod folder also answers a search that asks for several files at once, the way the engine looks up a wildcard texture,
a sound folder or a plugin. Its files join the listing and a name it supplies hides the same name below Data, so a mod
adding to a random sound or a loose mesh folder works without touching the game's files.

| | Windows | Linux | macOS | Switch |
| --- | --- | --- | --- | --- |
| Mod folders over Data, for reads and listings | yes | yes | yes | yes |
| Modlist.ini, Loadorder.ini, Archives.ini | yes | yes | yes | yes |
| Absolute path in a mod line | C:\... or \\server\share | /... | /... | /... or sdmc:/... |
| Writes ever going into a mod folder | no | no | no | no |

Two further files sit next to Oblivion.ini, read once at startup and never written.

A Loadorder.ini replaces Plugins.txt. That file only switches plugins on - the game sorts them by hand, so the order of
its lines was never used. Here the order is the one on the page, top line loads first, and a plugin that is not listed
stays off:

```ini
[ESM]
; masters
Oblivion.esm
[ESP]
; plugins, top line loads first
Unofficial Oblivion Patch.esp
Order of Spellcraft - Legacy of Blue Sea.esp
```

Only a page that names a plugin replaces Plugins.txt. When both sections are empty the file is ignored and Plugins.txt
stays in charge, which the port reports, so the plugins and their archives always come from the same page.

A master stays ahead of the plugins that use it whatever the page says, and a listed name with no file behind it is
reported and skipped. Oblivion.esm is loaded first of the listed files: the player and the form it is built from are
read back from the IDs of that file, so a page starting with another master still loads Oblivion.esm before it, and
leaving it out is reported. If a listed file needs a master that is missing or not listed, that file is disabled with a
warning; an unlisted master is never switched on automatically. A dependency cycle names every file in it, and those
files stay in the plugin list, unchecked.

These load order lines are warnings, and a warning is dropped unless Oblivion.ini asks for it: [General]
bLogWarnings=1 writes each distinct one to Warnings.txt.

An Archives.ini replaces the [Archive] sArchiveList setting, one archive per line, where the last line is the one whose
files win. The one exception is the master type slot of an archive type: that belongs to the first line declaring the
type, so the vanilla archives keep serving the data the streaming paths read a type from:

```ini
[BSA]
; one archive per line, a later line wins a file two archives hold, an earlier line owns the type it declares
Oblivion - Meshes.bsa
my first mod - Textures.bsa
```

A name is read from Data or from the root of a mod folder that the mod list switches on, never from the mods root
itself. A line that reaches neither, or a file that does not open as an archive, is reported at start-up and dropped.

The archives named after the loaded plugins are still found on their own and are searched after these ones. They take a
type slot only if no listed archive wants it.

## Settings

Most settings change in-game, in the Video and Controls menus. Oblivion.ini keys added by the port:

- [Display] iMaxFPS=0: frame cap, 0 for none
- [Display] bShowFPS=0: show rolling FPS and average frame time in the top-right corner
- [Display] iRefreshRate=0: fullscreen refresh rate in Hz, 0 for the driver default
- [Display] bNativeResolution=1: render at the display's own resolution
- [Display] iSceneScale=100: resolution scale in percent
- [Display] bAdaptiveResolution=0: lower the resolution scale to hold the frame rate
- [Display] fAdaptiveTargetFPS=0: frame rate adaptive resolution holds, 0 for iMaxFPS or else 60
- [Display] iAdaptiveMinScale=60: lowest resolution scale adaptive resolution drops to
- [Display] iUIScale=100: interface size in percent, 75 to 150
- [Display] bShowStats=0: performance overlay, toggled with L + R + Minus on a pad
- [Display] bFSR=0: upscale a scaled scene with AMD FSR instead of bilinear filtering; Switch only, on in its preset
- [Display] iFSRQuality=0: FSR mode, 0 sharpening over a bilinear upscale (about 1 ms a frame), 1 FSR 1's
  edge-adaptive upscale too (about 5 ms, a little more detail); Switch only
- [Display] fFSRSharpness=0.2: FSR sharpening in stops, 0 the sharpest; Switch only
- [Controls] fJoystickLookSensitivity=0.002: stick look sensitivity, apart from the mouse's
- [Controls] fJoystickLookAccelStart=0.5, fJoystickLookAccelTime=0.4: stick look starts at half speed and reaches
  full speed after 0.4 seconds; a time of 0 turns it off
- [Controls] bSwapJoystickLookAxes=0: swap look axes on a joystick that reports them the other way round
- [Controls] bAnalogMovement=1: move at the stick's angle, 0 for the original 8 directions
- [Controls] iConsoleKey=41: the console's key as a DirectInput code (41 is the key left of 1)
- [Controls] MenuTransferOne=001DFF04, MenuTransferAll=002AFF05, MenuDropOne=001DFF08, MenuDropAll=0038FF05: the
  item shortcut modifiers as keyboard, mouse and controller bytes (FF unbound); set in Options > Controls
- [HAVOK] bPhysicsInterpolation=1: fixed-step physics drawn with interpolation, when iUpdateType=0

Controls bound to a raw joystick are stored in the same [Controls] values, in the first byte. Language packs can
translate the port's Controls menu texts in Data\Menus\strings.xml, under keys starting with an underscore.

On Switch, bNativeResolution is 0 and bAdaptiveResolution 1, plus:

- [Switch] bAutoResolution=1: 720p handheld, 1080p docked
- [Switch] iRenderScale=100: percent of that resolution
- [Switch] iHandheldGpuMHz=460: handheld GPU clock

Environment variables the port reads, apart from developer-only ones:

- VIBLIVION_USER_DIR: the folder holding saves, Oblivion.ini and Plugins.txt, in place of the one named above
- VIBLIVION_VOICE_DEBUG=1: log the voice files the lookup tries (DebugView on Windows, stderr on Linux and macOS,
  viblivion.log on Switch)

## Credits

- [gnarlyman](https://github.com/gnarlyman) and [EchoEclipseWolf](https://github.com/EchoEclipseWolf), the project's
  other main developers.
- Everyone else who has contributed a fix or reported a bug.
