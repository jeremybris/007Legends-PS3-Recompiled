"""Do the menus' table (launcher/src/options.cpp) and the game's (src/controls.cpp) name the same keys? python tools/same_keys.py SETTINGS.INI   where the game itself wrote that file at a first start"""
import re, sys
t = open('launcher/src/options.cpp', encoding='utf8').read(); a = {m[0]: m[2] for m in re.findall(r'\{ "([^"]+)", "([^"]+)", "([^"]+)" \}', t)}; b = {}; part = ''
for l in open(sys.argv[1], encoding='utf8'):
    if l.startswith('['): part = l.strip()
    elif part == '[keys]' and (m := re.match(r'(\S+) += (.*?)\s*(;|$)', l)): b[m[1]] = m[2].strip()
same = lambda x: sorted(k.strip().lower() for k in x.split(','))
bad = [(k, v, b.get(k)) for k, v in a.items() if k not in b or same(b[k]) != same(v)]; print('keys: ' + (f'all {len(a)} the same' if a and not bad else f'WRONG {bad}')); sys.exit(bool(bad) or not a)
