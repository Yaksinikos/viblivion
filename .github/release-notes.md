A native 64-bit port of Oblivion for Windows, Linux and macOS on Vulkan, and for Switch on deko3d.

- Big mod lists no longer run out of memory.
- Fewer open-world stutters.
- No frame cap, stable physics at any frame rate.
- Video settings apply live, with resolution scale, adaptive resolution and UI scale.
- HDR and anti-aliasing together.
- Controller support in every menu, with an on-screen keyboard and Xbox, PlayStation, Switch or Steam Deck button prompts.
- OBSE script mods work without OBSE. OBSE plugins (.dll) won't load because they patch the original 32-bit exe. I'll look to port over the most popular plugins' features.
- 45 to 60 fps handheld on Switch.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered, and Vulkan 1.2 on Windows, Linux and macOS.

## What's new in 0.0.6

Happy holidays! Barring game-breaking bugs or high-impact crashes, this is the last release until early January, and the code is frozen until then.

### @new-coke
- Switch: renders on deko3d, the native GPU API, instead of NVK. Saves load in 7 s instead of 12, with 120 MB less memory, no post-load stall and fewer dropped frames in heavy scenes. Expect some graphical glitches from the new backend.
- Switch: FSR Fast mode beside FSR 1 ([Display] iFSRQuality). bFSR=1 now means Fast; iFSRQuality=1 for FSR 1.
- Switch: logs no longer write on the main thread.
- Rendering on its own thread, putting multi-core CPUs to work: 40-50% higher frame rates on PC, and Switch fights up from 40 to 53 fps.
- Fewer hitches while cells stream in; music no longer stalls on slow reads.
- Controllers: A sets the lockpick pin; X skips a custom class's specialization, attribute and skill screens.
- Joysticks keep their binds from older inis.
- Plugins.txt with Windows line endings loads on Switch, Linux and macOS.
- Non-ASCII save names work on Switch and macOS.
- Crashes: OBSE inventory events on Switch, custom map markers on Linux.
- Original-game bugs: crash on quit with some plugin orders; lost Mercantile XP after a declined give-away; wrong pickpocket quantity after a refused placement.

### @gnarlyman
- Console: repro replays a bug report's steps.
- Mod textures without mipmaps (eyes, jewelry) no longer render black.
- Darkness effects no longer get lit by point lights.
- Crashes: saves with an arrow in a removed mod's object; quitting as a summon fades.
- Original-game bugs: doors, animations, clouds and trees hitching or freezing in long sessions (saving once fixes a save); a loading screen stuck after back-to-back loads; freed sound handles read after lockpicking.
- Original-game crashes: an NPC disabled mid-conversation; lights attaching during loads; quitting while waiting, after a travelling NPC was in a city, or after a script moved an object between worldspaces (which no longer vanishes in interiors).

### @Yaksinikos
- Controls: joysticks get their own binding column, menu cursor control and right-stick look ([Controls] bSwapJoystickLookAxes).
- Controls: shows the controller type; port texts translatable (Data\Menus\strings.xml).
- Translated games: a missing voice file falls back to one that exists.
- Missing data or broken menu files name the file instead of crashing; missing prefabs and unloaded base objects no longer crash.
- Saves with a bad item count no longer hang the load.
- OBSE: GetOblivionDir and config path on Linux, macOS and Switch; no crash when items leave the inventory on Linux and macOS.
- Crash at the quit confirmation on Linux.

### @EchoEclipseWolf
- Ctrl+click moves one item, Shift+click the stack, no quantity prompt. Controller equivalents; rebind in Options > Controls.
- No head stutter in dialogue at high frame rates.
- No flicker or gray objects in some fog (Kvatch Castle's Great Hall).
- Memory corruption after a resolution change near trees.

Thanks to @Yaksinikos for their first contributions.


### Windows

Extract into your Oblivion folder and run Oblivion64.exe.

### macOS (Apple silicon)

Needs macOS 13.3 or newer. Extract into a folder holding the game's Data, run this once in Terminal, then double-click Oblivion64.

```
xattr -dr com.apple.quarantine /path/to/that/folder
```

### Linux

Extract into your Oblivion folder and run ./Oblivion64. Needs glibc 2.35 or newer: Ubuntu 22.04, Debian 12, Fedora 36 or later.

### Switch (Atmosphere)

Extract to the SD card root and copy your Data folder to /switch/oblivion/Data. Launch from the Homebrew Menu, opened by holding R while starting a game. The VkShaders and VkShaderCache folders from 0.0.5 are no longer used and can be deleted.
