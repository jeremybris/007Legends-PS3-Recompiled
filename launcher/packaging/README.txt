007 Legends (PlayStation 3) - PC version
Version 0.4.0, an early version

WHAT THIS IS
This program makes a PC version of the game out of your own copy.
Nothing of the game is in this package. Without your own copy it does nothing.
It is not made or supported by the makers of the game.

WHAT YOU NEED
- Your own copy of 007 Legends for PlayStation 3, the North American edition.
  BLUS30983 stands on the disc and on the box. Other editions do not work.
  The copy has to be decrypted: a disc image (.iso, or packed as .chd), or a
  folder with PS3_GAME in it.
- RPCS3 with the PS3 system software. This version was made with system
  software 4.93. The setup uses RPCS3 once, to decrypt the program of the
  game. It works in a folder of its own and changes nothing in your RPCS3.
  Instead of RPCS3 you can choose a folder with the decrypted files EBOOT.elf,
  libsre.prx, libspurs_jq.prx and flashMP3.pic.
- Update 1.01 of the game, only if you like: see "UPDATE AND DLC" below.
- Windows 10 or 11, 64 bit.
- A processor with AVX2 and FMA (Intel from 2013, AMD from 2015).
- A graphics card with Vulkan 1.3 and a new driver.
- 8 GB of memory. With 16 GB the setup is faster.
- Free space: about 12 GB. If the game stays in your own folder and is played
  from there, about 4 GB.

This package has no keys and no game files. Please do not ask for them.

HOW TO SET IT UP
1. Unpack the whole package into a new folder. Do not start it from inside
   the zip file.
2. Put your copy of the game and RPCS3 into the same folder, if you like.
   Then the setup finds them by itself.
3. Start "007 Legends.exe".
4. The window shows what was found and what is missing. Press the button when
   everything is there.
5. Wait. The program of the game is translated and compiled on your PC. You
   can stop it. The next time it goes on from there.
Then the game starts. The next time it starts at once.

Your copy of the game is only read. Nothing in it is changed.

UPDATE AND DLC
- The game is made as it is on the disc, or with update 1.01 if you have it.
  The setup finds the update when RPCS3 has it installed, or when it lies in
  the folder "updates or DLC" beside the program: the folder BLUS30983, or its
  package (.pkg). A package has not been tried yet, a folder has.
- Installed in RPCS3 already? Then there is nothing to copy. The setup looks
  for the folder dev_hdd0 of your RPCS3 by itself and shows it in the line
  "RPCS3's hard disk". If it has the update, DLC or licences of this game,
  they are used from there, also those that you install later. "Change..."
  chooses another dev_hdd0, "Leave out" does without. The update has its own
  line with its own "Leave out". Your dev_hdd0 is only read.
- DLC that lies in the same folder as update 1.01 (BLUS30983) is only used
  together with the update. To play without the update and with that DLC, put
  the DLC into "updates or DLC": its package, or a folder BLUS30983 without the
  update's USRDIR\EBOOT.BIN.
- To add it later: put it into "updates or DLC" and start the game. You are
  asked once whether the game shall be made again with it. That takes several
  minutes. Your saved games and settings stay.
- To go back: hold Shift while you start "007 Legends.exe", press "Leave out"
  beside the update, and install again.
- With RecompLauncher: an update that RPCS3 has installed is used when the game
  is prepared for the first time. For a game that was made without it, choose
  the update on the game's page, or put it into "updates or DLC", and let
  RecompLauncher prepare the game again. Another dev_hdd0 can be chosen there
  too. To go back to the disc's version there: empty the field of the update,
  take it out of "updates or DLC", and if RPCS3 has it installed, remove it
  there or choose a dev_hdd0 without it. Then prepare the game again. Holding
  Shift does nothing under RecompLauncher.
- DLC that was bought needs its licence files (.rap), one for each DLC. Put
  them into "updates or DLC" too, beside the folder or the packages of the
  DLC, and keep their names. At the next start your own RPCS3 unlocks the DLC
  with them, once. They can also be added later. Without its .rap file a DLC
  stays locked. Licences that RPCS3 has in its dev_hdd0 are found there.

SETTINGS AND SAVED GAMES
- Settings: in the game under Options, Recomp (main menu and pause menu), or
  with "007 Legends Configuration.exe" beside the game. Both change the same
  settings.
- Saved games: in the Windows folder "Saved Games", in "007 Legends".
  With RecompLauncher: in its folder for the game, recompdata\user, which it
  can back up. Version 0.1.0 used "Saved Games" there too: those saves are
  still in it, but are not taken over.
  They stay when you install a new version.
- To quit: "Quit Game", the last row of the main menu, or the square button
  beside "Back" there and in the pause menu (F on the keyboard), or Alt+F4.

KEYBOARD AND MOUSE
  W A S D             Move
  Mouse               Look and aim
  Left mouse button   Fire
  Right mouse button  Aim, peek
  G                   Throw grenade (primary)
  F                   Throw second item (multiplayer)
  Q, mouse wheel      Change weapon, gadget mode
  E, R                Use, reload
  Space               Jump, vault, climb
  C                   Crouch
  Left Shift          Sprint, steady aim
  V                   Melee, scope zoom
  1, Up arrow         Wristwatch
  2, Right arrow      Smartphone
  3, Down arrow       Dart gun
  4, Left arrow       Weapon attachment
  T                   Smartwall, scores
  Esc                 Objectives, pause menu
  In a car: G accelerates, F brakes, A and D steer, C fires, Space is the
  hand brake, Q looks back.
  The keys are made for the game's standard control layouts, Havelock and
  Mr. Bullion. With another layout other keys fire and aim.
  All keys can be changed in the Configuration program.

WHAT WORKS AND WHAT DOES NOT
- This is an early version. The menus, saving, the first mission and parts of
  the later "Infiltrate Auric Enterprises" were played. The game was not
  played to its end yet, so there may be places where it stops.
- 30, 60, 90, 120 or 144 pictures a second. The game keeps its speed.
- Tested on one PC only, with an Intel Arc graphics card. It was played with a
  controller; no list of controllers was tried, and keyboard and mouse were
  not tried in a mission yet.
- The game does not pause when you switch to another window. Pause it first.
- Online play does not work: it needs servers that this port does not have.
- The first time you come to a new place the picture can stop for a moment.
  The second time it is smooth.

IF SOMETHING GOES WRONG
- "This disc image is encrypted": your copy has to be decrypted first.
- "The copy is damaged or not complete": copy your disc again.
- A virus scanner stops the setup: the setup makes a new program file on your
  PC, and some scanners do not like that. Read what the scanner says and
  decide for yourself.
- The game does not start any more: hold Shift while you start it. The setup
  opens again. Your saved games stay.
- To tell somebody about a fault: start the program with --report. It saves a
  file with logs and settings, without your name and folders. Nothing is sent.

TO REMOVE IT
Delete the folder of the game and the shortcuts. Your saved games are in
"Saved Games" and stay until you delete them yourself. With RecompLauncher they
lie in the folder of the game: use its own Uninstall, which can keep them.

LICENCES
See bin\licenses\READ-ME-FIRST.txt. The source code:
https://github.com/jeremybris/007Legends-PS3-Recompiled
