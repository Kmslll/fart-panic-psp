FART PANIC: CLASSROOM CRISIS — PSP HOMEBREW SOURCE
==================================================

This is an original PSP homebrew source project intended for PPSSPP and real PSP hardware.
It uses PSP GU primitives to draw a simple perspective-inspired cartoon classroom scene.
It is not a commercial game or a prebuilt EBOOT.PBP.

CONTROLS
--------
D-pad LEFT / RIGHT : choose costume badge (Diaper / White Briefs / Pull-up)
X                  : hold in the pressure (pressure rises)
O                  : release a cartoon fart when pressure is above 55%
START              : restart after the 40-second round ends

RULES
-----
Keep the pressure meter low. Three releases trigger the exaggerated cartoon embarrassment
silhouette and stink-puff effect. The round lasts 40 seconds and then waits for START.
All characters are presented as adults; the visual treatment is nonsexual slapstick.

BUILDING A PSP EBOOT.PBP
------------------------
1. Install the PSPSDK toolchain (pspdev / PSPSDK) on Linux, macOS, or Windows via WSL.
2. Open a terminal in this folder.
3. Run: make
4. The toolchain should produce EBOOT.PBP in this folder.
5. Copy EBOOT.PBP to a folder such as /PSP/GAME/FARTPANIC/ on a PSP memory stick,
   or open it from the corresponding folder in PPSSPP.

IMPORTANT LIMITATION
--------------------
The current environment does not have the PSPSDK compiler installed, so I cannot compile
or test the binary here. The included files are the PSP source project and build recipe;
EBOOT.PBP must be built with PSPSDK before it can be launched as a PSP game.
