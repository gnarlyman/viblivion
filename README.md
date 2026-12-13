# viblivion

[![Download](https://img.shields.io/github/v/release/new-coke/viblivion?style=for-the-badge&label=Download&color=6E6E73)](https://github.com/new-coke/viblivion/releases/latest/)  [![Discord](https://img.shields.io/badge/Discord-Join-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://discord.gg/Uevs4psh8g)

A native 64-bit port of The Elder Scrolls IV: Oblivion (1.2.0416) for Windows, Linux, macOS and Nintendo Switch,
built from a source reconstruction of the original game.

Built on [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno). All
decompilation credit goes to that project.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered. No game data
included.

## Highlights

- Native on Windows, Linux, Mac and Switch, on Vulkan.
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
VIBLIVION-README.txt with the steps. Every platform needs Vulkan 1.2.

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
- [Controls] fJoystickLookSensitivity=0.002: stick look sensitivity, apart from the mouse's
- [Controls] bAnalogMovement=1: move at the stick's angle, 0 for the original 8 directions
- [Controls] fJoystickLookAccelStart=0.5, fJoystickLookAccelTime=0.4: stick look starts at half speed and reaches
  full speed after 0.4 seconds; a time of 0 turns it off
- [Controls] iConsoleKey=41: the console's key as a DirectInput code (41 is the key left of 1)
- [HAVOK] bPhysicsInterpolation=1: fixed-step physics drawn with interpolation, when iUpdateType=0
- [HAVOK] iPhysicsClockMode=0 selects the experimental movement schedule described below.

### Experimental movement schedules

Set `iPhysicsClockMode` in the existing `[HAVOK]` section of a test profile and restart the game.
Leave it at 0 for normal play. Invalid values select 0.

| Mode | Local player | Other active actors and world | Frame corrections |
|---|---|---|---|
| 0 (A) | Per frame | Original schedule | On |
| 1 (B) | Per frame | Original schedule | Off |
| 2 (C) | 60 Hz | Shared 60 Hz | On |
| 3 (D) | 60 Hz | Shared 60 Hz | Off |
| 4 (E) | Per frame | Shared 60 Hz | On |
| 5 (F) | Per-frame input, timed controller updates | Shared 60 Hz | On |
| 6 (G) | Per frame | Active actors per frame, world at 60 Hz | On |

The switches cover air steering, jump integration, slope settling and continuous trap timing.
Other fixes, including contact checks, camera tuning and 64-bit fixes, stay enabled.
Modes 2 through 6 override `iUpdateType`, `fMaxTime` and `bPhysicsInterpolation` for the world schedule.
Each frame can run up to six ticks, with one tick of debt retained after a stall.
Scripts, calendar, menu input and drawing still run on the frame schedule.

Modes 2 and 3 buffer button transitions and smooth the camera between completed positions.
First-person mouse look previews pending motion between ticks. Movement can appear a tick
later, and repeated presses of the same button within a tick can merge. Mode 4 runs the
local player once per frame, so the player can move between world updates. These modes are
experimental. Use separate test saves.

Mode 5 keeps sampling player input and animation every frame. It combines animation
movement in world space and normally resolves it at the next 60 Hz boundary. When
movement starts, stops, changes direction or the controller changes state, it can
resolve the elapsed part immediately. The next tick consumes only the time left.
Slow frames are split across the scheduled ticks, up to the same catch-up limit.
If a full tick of animation movement would cover more than half the controller's
radius, the player also checks collisions on each available movement sample.
This is an experimental sampling rule. It does not add extra world steps.

Between updates the camera continues briefly at the last collision-resolved velocity.
This estimate is used only while drawing. It can overshoot on sharp turns or near a
wall. Scripts and collision queries use the last position resolved by the controller.
Compare against 4 for responsiveness and 2 or 3 for fixed-step motion.

Mode 6 updates the player and other active characters before each frame is drawn.
At 120 FPS a nearby runner can move on both frames of each 60 Hz world step.
On slower frames the scheduled steps share the elapsed time. Loose objects and
ragdolls keep the 60 Hz world schedule. Character positions come from completed
movement and collision checks, without predicting a future pose or waiting for
another frame. Short taps and pushing past another character can still cover
different distances from the original game. Test with a separate save.

### Switch settings

On Switch, bNativeResolution is 0 and bAdaptiveResolution 1, plus:

- [Switch] bAutoResolution=1: 720p handheld, 1080p docked
- [Switch] iRenderScale=100: percent of that resolution
- [Switch] iHandheldGpuMHz=460: handheld GPU clock
