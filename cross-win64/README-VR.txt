Shadps4_vr - shadPS4 with PlayStation VR emulation through OpenXR (Windows x64)
=================================================================================

EXPERIMENTAL. This is upstream shadPS4 with the PSVR emulation from AstroQuest
(bigmak94/AstroQuest) ported onto it. Built to run PSVR titles in any PC headset
that has an OpenXR runtime: SteamVR (Index, Vive, Bigscreen, ...), Meta Quest
Link / Air Link, Virtual Desktop (VDXR), Pimax, Windows Mixed Reality, etc.

No game files, firmware or keys are included. Use dumps of games you own.

Requirements
------------
- Windows 10/11 64-bit, a GPU with Vulkan 1.3
- Microsoft Visual C++ Redistributable 2015-2022 (x64):
  https://aka.ms/vs/17/release/vc_redist.x64.exe
- An OpenXR runtime set as the active one (e.g. SteamVR: Settings > OpenXR >
  "Set SteamVR as OpenXR Runtime"; Meta: Oculus app > Settings > General >
  OpenXR Runtime; Virtual Desktop: Streamer > Options > OpenXR runtime VDXR).
- A controller: DualSense / DualShock 4 on the PC works best (gyro, touchpad,
  light bar). Without one, the headset's own controllers play: left stick =
  left stick, right stick = finger on the touchpad, triggers = L2/R2, grips =
  L1/R1, left menu = OPTIONS. Touch/Index/Reverb G2: right A/B = cross/square,
  left X/Y = circle/triangle. Windows Mixed Reality (no face buttons): click the
  right trackpad at its top/right/bottom/left for triangle/circle/cross/square,
  the left trackpad for the D-pad; right menu = touchpad press. A small picture
  of each trackpad's layout floats on the controller. The log says which kind
  of controller the runtime reports ("bound as").
  Two buttons at once (a rhythm game's double notes), in vr.json:
    "trackpad_diagonals": true   WMR: click a trackpad between two parts
                                 (diagonally) for both, e.g. bottom-right on
                                 the right one = cross + circle
    "left_trackpad": "buttons"   WMR: the left trackpad is the face buttons too
                                 (as the right one) instead of the D-pad
    "blow_buttons": false        Touch/Index: left X+Y together are circle +
                                 triangle, not blowing into the microphone
  Even so, two buttons at once can be unreliable on the headset's controllers
  (a WMR trackpad clicks one part at a time). If a game has a setting that
  makes multi-button presses easier, turn it on. While a trackpad is held,
  the part it registered lights up on its picture.

Running
-------
1. Start your headset's software (SteamVR / Oculus / Virtual Desktop ...).
2. Drag the game's eboot.bin onto Start-VR.bat (or run:
   shadps4.exe "C:\path\to\CUSAxxxxx\eboot.bin").
   Start-VR.bat sets SHADPS4_VR=1, which connects the virtual PSVR even for
   games that only *support* PSVR. Without it, the headset is only connected
   for games that *require* PSVR (auto mode).
3. Recenter: press and release the PS button.
   Hold PS + D-pad/L1/R1 to move where an untracked gamepad is held in the game,
   PS + Triangle to switch to the default spot, PS + Square to "blow" into the mic.

A "user" folder next to shadps4.exe makes the install portable (settings, saves,
logs in it); otherwise they go to %APPDATA%\shadPS4.

Configuration (optional)
------------------------
vr.json in the user folder (see vr.json.example). That is "user" next to
shadps4.exe if that folder exists, otherwise %APPDATA%\shadPS4 (where launchers
usually run it). The log says which file it read: look for "VR settings:".
  "headset": "auto" | "on" | "off" | "virtual"
                               ("virtual": the game sees a headset but none is used and
                               the picture stays on the monitor; for debugging, e.g.
                               with RenderDoc, which cannot capture with a VR runtime)
  "fov": "headset" | "psvr"   the field of view the game is told of: your headset's
                               own (default; fills the view) or a PlayStation VR's
                               (about 100 x 103 degrees, black border on wider headsets)
  "fov_percent": 50..120        how much of that the game draws. Above 100 is overscan:
                               margin for the headset to turn the picture into while
                               the next frame comes, so no black edge shows when you
                               turn your head (try 110-120; costs some sharpness)
  "refresh_rate": 60..120 (what the game is told the PSVR refreshes at)
  "ipd_mm": interpupillary distance
  "pad_anchor": "head" | "seat"   where an untracked gamepad is placed

Environment variables (set before starting shadps4.exe):
  SHADPS4_VR=1/0               force the virtual headset on / off
  SHADPS4_VR_FOV=<50..120>     % of the field of view the game renders (fewer degrees
                               on the same pixels: sharper, with a border)
  SHADPS4_VR_FOV_OF=psvr       render for a PlayStation VR's field of view
  SHADPS4_VR_DESKTOP_VIEW=stereo|left|combined   what the desktop window shows
  SHADPS4_VR_WINDOW_FPS=<n>    limit the desktop mirror (default 60, 0 = never)
  SHADPS4_XR_HANDS=0           don't use hand tracking to place the gamepad
  SHADPS4_XR_CONTROLLER_CARDS=0  no trackpad pictures on WMR controllers (for one game
                               only: the setting below)

Per-game settings: shadPS4's own, in custom_configs\<SERIAL>.json in the user
folder (the general ones are in config.json). For the headset's controllers:
  "Input": { "vr_controller_cards": false }   no trackpad pictures in that game

Logs: user\log\shad_log-<version>.txt, the build's version in the name (look for
lines with "Core.Vr").

Known limits
------------
- Only the PSVR path from AstroQuest is ported. AstroQuest's game-specific
  fixes for ASTRO BOT Rescue Mission (timestep / resolution) are NOT included,
  so that game may run in slow motion when frames take longer than 1/60 s.
- PlayStation Move controllers are not emulated.
- Untested on most headsets/runtimes; please report what works.

Licenses
--------
shadPS4 and the AstroQuest code: GPL-2.0-or-later. Khronos OpenXR loader:
Apache-2.0 (statically linked; the combined program is therefore distributed
under GPL-3.0 terms). Third-party library licenses are in licenses\.
See PROJECT.md for details and credits.
Source: the Shadps4_vr git repository this build was made from.
