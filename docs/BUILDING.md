# Building from source

For playing you do not need this: the release does everything itself.

You need Windows 10 or 11, Visual Studio 2022 Build Tools with C++ and Clang, Python 3.12 from python.org, MSYS2 with `mingw-w64-ucrt-x86_64-shaderc`, and your own decrypted copy of the game (BLUS30983). The toolkit's `README.md`, "What you need", says more about each. Python also needs `python -m pip install numpy capstone pillow`.

1. Put the toolkit beside this folder, at the version this port was built with:

       git clone https://github.com/jeremybris/ps3-porting-playbook
       git -C ps3-porting-playbook checkout bf40e7265a60185c97bc5821b8bb36cd03dcab7f
       git clone https://github.com/jeremybris/007Legends-PS3-Recompiled

   `kit.txt` names the way to it. The way must not contain a space.
2. Put the files of the disc into `game/disc` (with `PS3_GAME` in it). Then, in the folder of the port, with your own RPCS3 and its system software 4.93:
   - decrypt (`rpcs3 --decrypt FILE`) `PS3_GAME/USRDIR/EBOOT.BIN` of the disc to `exe/game/EBOOT.elf`, and from RPCS3's `dev_flash/sys/external` `libsre.sprx` to `exe/system/libsre.prx` and `libspurs_jq.sprx` to `exe/system/libspurs_jq.prx`
   - copy `flashMP3.pic` from the same folder to `exe/system/flashMP3.pic`. It is not encrypted, and RPCS3 does not answer for it

   `game.txt` has the SHA-1 of each. Other files were not tried.
   For the version with update 1.01 as well: decrypt the `USRDIR/EBOOT.BIN` of the installed update to `exe/update/EBOOT.elf`. The package for players does not need it. `PORT_UPDATE=1` before the commands of step 3 makes that version instead of the disc's; `game/update` holds the installed update then.
3. Translate and build, in Git Bash:

       K=$(cat kit.txt); export PORT_GAME="$(cygpath -m "$PWD")"
       bash $K/build_tools.sh
       python $K/tools/translate_game.py
       python $K/tools/build_game.py
       python $K/tools/build_spu.py
       bash tools/build.sh
       python $K/tools/make_exe.py

   `007 Legends.exe` then starts the game.
4. The package for players: `bash tools/release.sh`. It needs LLVM's own release for Windows, 23.1.5 (another one: `LLVM=FOLDER`, and its number in `launcher/packaging/LICENCES.txt`), and Python 3.12 (`PYTHON=FOLDER`, else the folder of python.org's setup for one user). The guide for players is made with `python $K/launcher/packaging/guide/make_guide.py launcher/packaging/guide`; the finished one lies in `launcher/packaging`.

`exe/`, `generated/`, `build/` and `game/` hold the game or what was made from it. They must never be passed on, and `.gitignore` leaves them out.

## Tests
`PICTURES=5 bash tools/run.sh NAME SECONDS` runs the game hidden with a picture every 5 seconds, `python tools/sheet.py NAME` puts them on one sheet. Tests that go on in the mission need a saved game. Without more they take a copy of yours from Windows' `Saved Games\007 Legends`, and the settings from `user`; `SAVE=FOLDER` names another folder, with `settings.ini` and `dev_hdd0/home/00000001/savedata` in it. `tests/*.py` say at their top what they do and how each is made to fail.
