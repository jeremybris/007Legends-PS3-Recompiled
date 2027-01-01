# How it works and what is known

Addresses are places in the program of the disc version BLUS30983 (`EBOOT.elf`). KIT is the folder that `kit.txt` names.

## What this repository adds to the toolkit
| File | What it does |
|---|---|
| `game.txt` | the program, the system libraries that are translated too, and their checksums |
| `hooks.txt`, `patches.txt`, `natives.txt` | places in the game's program where the port steps in |
| `states.inc` | states of the graphics chip learned by playing, so that pipelines are ready before they are needed. Numbers only, nothing of the game |
| `game_update.txt`, `hooks_101.txt`, `patches_101.txt`, `natives_101.txt` | the same for the game with update 1.01 |
| `src/places.h` | the places in the program that `src` uses, for both versions |
| `src/game.cpp` | tells the toolkit what this game needs |
| `src/framerate.cpp` | 30 to 144 pictures a second |
| `src/gamemenu.cpp` | "Recomp" in the game's own Options, and "Quit Game" |
| `src/controls.cpp`, `launcher/src/options.cpp` | keyboard and mouse; the same list for the settings program |
| `src/intro.cpp` | leaves out the three company logos and the page "Additional content found." (`TMX_CONTENT_PROMPT=1` brings it back; `tests/content_test.py`) |
| `src/waits.cpp` | waits of the raw SPUs that would keep processors busy |
| `launcher/` | look, texts and settings program of the package for players |
| `tests/`, `tools/` | hidden test runs with scripted buttons |

## The game with update 1.01
One program plays both: `game.txt` is the version of the disc, `game_update.txt` the one with the update, and the setup makes the one that fits the player's files (`TMX_GAME_VERSION` says it to the running program). The update brings a new `EBOOT.BIN`. Everything that the port hooks into was found again in it and lies elsewhere (`src/places.h`); `tests/places_test.py` compares both programs at each place. The version of the disc is translated byte for byte as in 0.1.2.

Measured at 120 in the same scene: 112 to 117 with the disc's program, 105 with the update's. The update's folder can hold DLC; files that need a bought licence are taken in only when their licence (.rap) lies in `updates or DLC`, and the player's RPCS3 unlocks them. Seen in short hidden runs with six licences: "Additional content found.", and Skyfall in Mission Select, with the padlock of a mission that is not reached yet. Skyfall itself has not been played here.

Both versions use the same saves: in one short run each, a mission saved with 1.01 went on in the version of the disc, and the reverse.

## Frame rate
The game moves on by the time that has passed, in steps of 1/60 s, and asks for its next picture when the display's signal comes. For another rate the signal, the game's frame timers and the steps of its physics follow. The thread that reads the controller pauses 16 ms after each look; above 30 pictures a second it looks twice a picture, or single presses get lost (at 60 about one shot in fifty did). A press that is shorter than one picture can still get lost, for example when the PC is so busy that a picture takes a fifth of a second.

Measured in the first mission on a quiet PC (Intel Arc B390, 1920x1080), with the game's time equal to the clock each time: 30 gives 29.9, 60 gives 59.9, 90 gives 90.0, 120 gives 119.5, and the display's 144 gives 120 to 136. With other programs at work on the PC 120 is not reached: 40 to 100 were seen.

## Control layouts
The game has seven for walking and four for driving (Options, Controls, Control Layouts); the choice is byte 26 of `66600001.DAT` in the save. "Defaults" gives Havelock (5): R1 fires, L1 aims. In Vesper (0), Aki (1) and Elektra (4) R2 fires, in Vida and Zora L2. In a car the standard is Mr. Bullion: R2 accelerates, L2 brakes. In the game's drawing the upper of two shoulder buttons is R2 or L2. The keys press the buttons of the standard layouts. `tests/fire_test.py` reads the layout from the save.

## White picture beside burning aircraft
The strength of a lamp's glow is the count of its visible pixels. The game gives the places for these counts to its lamps in turn, so an old count in place of a late one belongs to another lamp. The glow then made the whole picture white. `exact_counts` waits for the right count. Test: `tests/white_test.py`.

## HDR
The game draws its scene into 8 bits, cut off at white. With HDR it goes into floats beside that, and what lies above white is laid onto the finished picture (`scene_curve`). The game's own glow and colours stay as they are. Test: `tests/hdr_test.py`, with a recorded picture of your own.

## Stutter
The game packs its shaders into archives of its own, so they are looked at when the game opens them (A47A78) and prepared in the background. In a scripted run of 140 s into the first mission a first start had 4 to 7 pictures over 50 ms, later starts 0 or 1.

## Processors
Four raw SPUs watch a count of jobs without a pause. Here they sleep until the game raises it: 0.8 to 1.6 of 16 processors in use instead of 6.

## Errors in scripts
The missions run Lua 5.1. When a script fails, Lua jumps back to who called it (`setjmp`, `longjmp`), the game drops the message and plays on. Both places the game keeps for such jumps are reached over the linker's stubs, which the toolkit's translator did not know when 0.1.0 and 0.1.1 were made: they stopped with code 3 and "longjmp to ..., which this thread has not set" (issue 2). `src/scripts.cpp` writes the message into the log. Tests: `tests/errors_test.py` (the translation) and `tests/script_error_test.py` (three script calls fail in a mission); both fail with the old translator. Why a script failed for that player is not known.

## Not tested, not there
- The game from start to end. Played by a person: the first mission and parts of "Infiltrate Auric Enterprises".
- Which controllers work (played with one), and vibration.
- Keyboard and mouse in a mission: only their table, the menus and a controller's buttons were tested.
- Online play. Split screen (one match of two players) and one challenge were only seen in hidden runs of a minute or two.
- Graphics cards other than an Intel Arc B390. Some renderer tests of the toolkit fail on this one.
- A picture wider than 16:9, upscaling, a camera for photographs.
- Other editions of the game, other updates than 1.01, and DLC in play. The update as a package (.pkg): only tried with made-up ones.
- Comparison with a real console.
