"""A copy of the player's saves and settings for a test: SAVE=FOLDER, else `user`. The game started by "007 Legends.exe" keeps its saves in Windows' folder Saved Games: without SAVE they are taken from there, as tools/resume.sh does it."""
import os, shutil, sys
def copy(to):
    given = os.environ.get('SAVE'); shutil.copytree(given or 'user', to); home = to + '/dev_hdd0/home/00000001'; own = os.path.join(os.environ['USERPROFILE'], 'Saved Games', '007 Legends')
    if not given and os.path.isdir(own + '/savedata'):
        for x in ('savedata', 'trophy'):
            if os.path.isdir(f'{own}/{x}'): shutil.rmtree(f'{home}/{x}', ignore_errors=True); shutil.copytree(f'{own}/{x}', f'{home}/{x}')
    if not os.path.exists(to + '/settings.ini'): sys.exit('no settings.ini in %s: start the game once, or SAVE=FOLDER' % (given or 'user'))
    return to
