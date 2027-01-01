# The guide for players. How a page is written: see the kit's launcher/packaging/guide/make_guide.py
NAME = '007 Legends'; LANGUAGE = 'English'; TITLE = '007 Legends on your PC: installation and first start'; HEAD = 'Installation and first start'; SKETCH = 'a sketch, not a photograph'
MENU = {}
COVER = '''<section class="cover"><img src="{icon}"><h1>007 Legends</h1><div class="sub">on your PC: installation and first start, step by step</div>
<div class="steps"><div><b>1</b>Unpack, put all into one folder</div><div><b>3</b>Install and play</div><div><b>2</b>Look at the list</div></div>
<div class="foot">Version {version}, an early version. A fan project: it has nothing to do with the makers of the game or with Sony and is not approved by them. You need your own copy of the game. The names belong to their owners.</div></section>'''
PAGES = [
 dict(title='What you need', lead='The setup recognises all of them by itself, whatever their names are.', html='''<div class="cards">
  <div class="card"><small>needed</small><h3>This download</h3><p>The zip file with the program in it. No game is inside: the PC version is made on your PC, from your copy.</p></div>
  <div class="card"><small>needed</small><h3>Your own copy of the game</h3><p>007 Legends for PlayStation 3, the disc for North America with the number BLUS30983. Decrypted: an <b>.iso</b> or <b>.chd</b> file, or a <b>folder</b> with PS3_GAME in it. This guide does not say where to download games.</p></div>
  <div class="card"><small>needed</small><h3>RPCS3</h3><p>A free program from <b>rpcs3.net</b>. The game's program on your disc is encrypted; RPCS3 decrypts it on your PC, once.</p></div>
  <div class="card"><small>needed</small><h3>PS3 system software</h3><p>A free file from Sony: on <b>playstation.com</b>, look for "PS3 system software update". It is called <b>PS3UPDAT.PUP</b>. If your RPCS3 has it installed already, you do not need the file.</p></div>
  <div class="card"><small>your PC</small><h3>Windows 10 or 11, 64 bit</h3><p>A processor with AVX2 (Intel from 2013, AMD from 2015), 8 GB of memory, a graphics card with Vulkan 1.3, and about 12 GB of free space.</p></div></div>'''),
 dict(step=1, title='Unpack, and put everything into one folder', lead='The program does not work from inside the zip file.', points=['Click on the zip file with the **right** mouse button and choose **Extract All...**.', 'Put your copy of the game and RPCS3 into the same folder, if you like. Folders inside it are fine too, and the order does not matter. Files that lie elsewhere can be chosen in the setup.', 'Open the unpacked folder and double click `007 Legends.exe`. The one with **Configuration** in its name is for the settings, later.'],
      note='Windows may say "Windows protected your PC", because the program is new and not signed. **More info** shows its name and a button to run it. Whether you do is your decision.'),
 dict(step=2, title='Look at the list', lead='The program looks through the folder by itself. Then it shows what it has found.', picture='setup_all.png', points=['**Green:** found, and right. The line below says what it is and where.', '**Change...** if you want another file than the one that was found.', '**RPCS3\'s hard disk** may stay as it is. If your RPCS3 has the update or DLC of this game installed, they are used from there.', '**Options...** if the game is to go to another place, or without shortcuts.', 'All needed lines are green? Press **INSTALL**. The game\'s program is translated and built for your PC. It can be stopped and goes on from there the next time.'], note='Your own files are not changed, neither the game nor RPCS3.'),
 dict(title='Something is missing', lead='A red sign: this is needed and was not found. The line says what it is.', picture='setup_missing.png', points=['Put the file into the folder and press **Look again**, or choose it with **Change...**.', '**This disc image is encrypted:** your copy has to be decrypted first. This program cannot do that for you: it has no keys.', '**Another edition:** only the disc for North America works, BLUS30983.']),
 dict(step=3, title='Play', lead='When the installation is done the game starts by itself. Next time, use the shortcut or `007 Legends.exe`.', table=[
  ('Settings', 'In the game: **Options**, then **Recomp**, in the main menu and the pause menu. Outside the game: `007 Legends Configuration.exe`.'), ('Whole screen or window', '[[Alt+Enter]] or [[F11]]'), ('Quit', '**Quit Game**, the last row of the main menu. In the pause menu it is beside **Back**. Or [[Alt+F4]]'), ('Saved games', 'In your Windows folder **Saved Games**, in **007 Legends**. They stay when you install a new version.'), ('The game does not start any more', 'Hold [[Shift]] while you start it. The setup opens again.')]),
 dict(title='Keyboard and mouse', lead='Controllers work as on the console. All keys can be changed in the Configuration program.', table=[
  ('W A S D', 'Move'),
  ('Mouse', 'Look and aim'),
  ('Left mouse button', 'Fire'),
  ('Right mouse button', 'Aim, peek'),
  ('G', 'Throw grenade (primary)'),
  ('F', 'Throw second item (multiplayer)'),
  ('Q, mouse wheel', 'Change weapon, gadget mode'),
  ('E, R', 'Use, reload'),
  ('Space', 'Jump, vault, climb'),
  ('C', 'Crouch'),
  ('Left Shift', 'Sprint, steady aim'),
  ('V', 'Melee, scope zoom'),
  ('1, Up arrow', 'Wristwatch'),
  ('2, Right arrow', 'Smartphone'),
  ('3, Down arrow', 'Dart gun'),
  ('4, Left arrow', 'Weapon attachment'),
  ('T', 'Smartwall, scores'),
  ('Esc', 'Objectives, pause menu'),
  ('In a car', 'G accelerates, F brakes, A and D steer, C fires, Space is the hand brake, Q looks back. The keys are made for the game\'s standard layouts, Havelock and Mr. Bullion.') ]),
 dict(title='The settings program', lead='The same settings outside the game. It helps when a setting has made the picture wrong.', wide=True, picture='config.png', size='width:140mm'),
 dict(title='What this version cannot do', lead='It is an early version, and only as good as what was tried.', points=['The game was not played to its end yet. Played by a person: the first mission and parts of "Infiltrate Auric Enterprises".', 'It was tried on one PC, with an Intel Arc graphics card, and played with a controller. Keyboard and mouse were not tried in a mission yet.', 'Online play does not work. The picture stays 16:9.', '**To tell somebody about a fault:** start the program with `--report`. It saves a file with logs and settings, without your name and folders. Nothing is sent.']),
]
