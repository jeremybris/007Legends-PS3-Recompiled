# 007 Legends (PlayStation 3), native PC port

An unofficial Windows build of the PlayStation 3 game (North America, BLUS30983), made by static recompilation with the
[PS3 porting toolkit](https://github.com/jeremybris/ps3-porting-playbook). The game's own PowerPC and SPU code is
translated to C++ and built as 64-bit code; the console's system functions are written anew and the picture is drawn with
Vulkan. No emulator runs. **No game files are included: you need your own copy.**

This is an early version. The game has not been played to its end yet.

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

## State

Works: menus, films, sound, saving and loading, the first mission, and parts of the later "Infiltrate Auric Enterprises",
which is as far as a person has played. 30 to 144 frames a second with the game's right speed, resolutions up to 4K, HDR,
and a settings page inside the game's own Options.

Not tested: which controllers work (it was played with one) and vibration, keyboard and mouse in a mission, the other missions, the game from start to end, challenges and split screen in play, a graphics card other
than an Intel Arc B390, and DLC in play. Online play does not work. The picture stays 16:9.

## Play

You need Windows 10 or 11, a processor with AVX2, a graphics card with Vulkan 1.3, about 12 GB of free space, and:

- your own copy of **007 Legends, BLUS30983**, decrypted: a disc image (.iso, or packed as .chd), or a folder with `PS3_GAME` in it
- your own [RPCS3](https://rpcs3.net) with the PS3 system software. It is used once, to decrypt the game's program
- update 1.01 of the game, if you like. It is not needed, see below

Then:

1. Download the zip from [Releases](https://github.com/jeremybris/007Legends-PS3-Recompiled/releases) and unpack it into a
   new folder.
2. Start `007 Legends.exe`. It looks for your copy and RPCS3, and shows what is missing.
3. Press the button. The game's code is translated and built on your PC. This happens once and can be stopped and
   continued.

Your copy of the game is only read. Saved games lie in `Saved Games\007 Legends` of your Windows user.

### Update 1.01 and DLC

The game is made as it is on the disc, or with update 1.01 if you have it. The setup finds the update when RPCS3 has it
installed, or when it lies in the folder `updates or DLC` beside the program: the folder `BLUS30983`, or its package (.pkg).
A package has not been tried yet, a folder has.

**Installed in RPCS3 already? Then there is nothing to copy.** The setup looks for the folder `dev_hdd0` of your RPCS3 by itself
and shows it in the line "RPCS3's hard disk". If it has the update, DLC or licences of this game, they are used from there, also
those that you install later. "Change..." chooses another `dev_hdd0`, and "Leave out" does without; the update has its own
line with its own "Leave out". Your `dev_hdd0` is only read.

- **Already playing without it?** Put the update into `updates or DLC` and start the game. It asks once whether it shall be
  made again with the update. That takes several minutes, and your saved games and settings stay.
- **Back to the version of the disc:** hold Shift while you start `007 Legends.exe`, press "Leave out" beside the update, and
  install again.
- At 120 frames a second the version with the update is a little slower: about 105 instead of 115 on the PC it was made on.
  60 is reached with both.
- **DLC that was bought needs its licence files (.rap), one for each DLC.** Put them into `updates or DLC` too, beside the
  folder or the packages of the DLC, and keep their names (such as `UP0002-BLUS30983_00-....rap`). At the next start your
  own RPCS3 unlocks the DLC with them, once; this port has no keys. They can also be added later. Without its .rap file a
  DLC stays locked and is left out, because the game calls it damaged otherwise. Licences that RPCS3 has in its `dev_hdd0` are
  found there. With all six, Mission Select also lists Skyfall.
- **DLC that lies in the same folder as update 1.01** (`BLUS30983`) is only used together with the update. To play without the
  update and with that DLC, put the DLC into `updates or DLC`: its package, or a folder `BLUS30983` without the update's
  `USRDIR/EBOOT.BIN`.

### With RecompLauncher

The release carries a [recomplauncher.json](recomplauncher.json), so [RecompLauncher](https://recomplauncher.com) can do
steps 2 and 3, show the settings and keys on the game's page, and start the game directly. Everything then stays in the
launcher's folder for the game, saved games too (`recompdata/user`), because that is what it backs up. Saved games from
`Saved Games\007 Legends` are not taken over.

Update 1.01 is used if RPCS3 has it installed when the game is prepared for the first time. For a game that was made without it,
choose the update on the game's page or put it into `updates or DLC`, and let RecompLauncher prepare the game again. Another
`dev_hdd0` can be chosen there too. To go back to the version of the disc there: empty the field of the update, take it out of
`updates or DLC`, and if RPCS3 has it installed, remove it there or choose a `dev_hdd0` without it. Then prepare the game again.
Holding Shift does nothing under RecompLauncher.

### Settings

In the game: **Options, Recomp**, in the main menu and the pause menu. Resolution, frame rate, VSync, fullscreen, frame
rate display, HDR with paper white and peak brightness, internal resolution, sound, vibration and more. Changes work at
once. `007 Legends Configuration.exe` has the same settings outside the game, and the keys.

The game starts in borderless fullscreen without the company logos. Alt+Enter or F11 switches to a window. "Quit Game" is
the last row of the main menu; the square button beside "Back" does the same there and in the pause menu. With DLC the game
starts without its page "Additional content found."; the DLC is there all the same. The game does not pause when you switch to
another window: pause it first.

### Controls

A controller works as on the console. Keyboard and mouse:

| Key | Action | On the controller |
|---|---|---|
| W A S D | Move | left stick |
| Mouse | Look and aim | right stick |
| Left mouse button | Fire | R1 |
| Right mouse button | Aim, peek | L1 |
| G | Throw grenade (primary) | R2 |
| F | Throw second item (multiplayer) | L2 |
| Q, mouse wheel | Change weapon, gadget mode | Triangle |
| E, R | Use, reload | Square |
| Space | Jump, vault, climb | Cross |
| C | Crouch | Circle |
| Left Shift | Sprint, steady aim | L3 |
| V | Melee, scope zoom | R3 |
| 1, Up arrow | Wristwatch | Up |
| 2, Right arrow | Smartphone | Right |
| 3, Down arrow | Dart gun | Down |
| 4, Left arrow | Weapon attachment | Left |
| T | Smartwall, scores | SELECT |
| Esc | Objectives, pause menu | START |

In a car: G accelerates, F brakes, A and D steer, C fires, Space is the hand brake, Q looks back. The keys stand for the buttons of the game's standard layouts, Havelock and Mr. Bullion: with another one in Options, Controls, Control Layouts, other keys fire and aim. All keys can be changed in the Configuration program.

## Build it from source

See [docs/BUILDING.md](docs/BUILDING.md). What the port does and what is known about the game:
[docs/STATE.md](docs/STATE.md).

The game's code, the translated code and everything else made from the game never go into this repository or a release.

## Licence

GPL-3.0, with one additional permission for DLSS, XeSS and FSR, as the toolkit it is built with
([LICENSE](LICENSE), [LICENSE-ADDITIONAL-PERMISSION.txt](LICENSE-ADDITIONAL-PERMISSION.txt)). Toolkit: Copyright (C) 2026
Simon3Sarkis and contributors. The lettering `launcher/look/title.ttf` is a modified version of Anton, SIL Open Font
License 1.1 ([its text](launcher/look/title_licence.txt)). The rules quoted in `STANDARD.txt` are shortened from the
toolkit's `PLAYER_STANDARD.md`, Copyright (C) 2026 Simon3Sarkis, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

This project has nothing to do with the makers of the game or with Sony and is not approved by them. "007 Legends",
"James Bond" and "PlayStation" belong to their owners. Most of the code was written by an AI (Claude).
