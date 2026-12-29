# The pictures of the setup window in the guide, for the kit's make_pictures.py. W: the work folder, comes from there. The copy of the game in them is made up and empty
import made_up as m
m.ID = 'BLUS30983'; m.SOME = {'PS3_GAME/USRDIR/EBOOT.BIN': 20438920, 'PS3_GAME/USRDIR/DATA/FILELIST.BIN': 29440}
TITLE = '007 Legends'; EXE = '007 Legends.exe'
def image(d): m.image(d / 'My copy (USA).iso', title='007 Legends', id='BLUS30983', films=7)
def all_there(d): image(d); m.archive7(d / m.RPCS3_7Z); m.system(d / 'PS3UPDAT.PUP')
SNAP = 'snap guide; close'
PICTURES = {'setup_all': dict(exe=EXE, fill=all_there, script=SNAP), 'setup_missing': dict(exe=EXE, fill=image, script=SNAP)}
