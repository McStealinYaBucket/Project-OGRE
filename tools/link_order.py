"""Recovers the 2013 object order of each exe into reccmp/link_order_<target>.txt (CMakeLists.txt links in it).

COMDAT functions (templates, inline members) come from the first object that has them, and the linker lays
functions out in that same order, so a file's own functions tell its place: here the densest 16 KB of the original
addresses of what our object holds, its `// FUNCTION:`/`// STUB:` lines counting five times.
(Initializers do not: both exes sort them by library member name.)

usage: python -P tools/link_order.py PLAYER|STUDIO --json SCORES.json --map OURS.map
"""
import argparse, bisect, collections, glob, json, os, re

ap = argparse.ArgumentParser(); ap.add_argument('target'); ap.add_argument('--json', required=True); ap.add_argument('--map', required=True)
a = ap.parse_args(); T = a.target
own = {}
for l in open(a.map, encoding='latin1'):
    m = re.match(r'\s[0-9a-f]{4}:[0-9a-f]{8}\s+\S+\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', l)
    if m: own.setdefault(int(m[1], 16), os.path.basename(m[2].split(':')[-1]).lower())
votes = collections.defaultdict(list)
for e in json.load(open(a.json))['data']:
    if e.get('recomp') and e.get('type', 1) == 1 and '??__' not in e['name']:
        o = own.get(int(e['recomp'], 16))
        # a template's address says who won it in 2013, not where this file is
        if o and '<' not in e['name'] and '?$' not in e['name']: votes[o].append((int(e['address'], 16), 1))
files = [f for r in ('App', 'Base', 'Network', 'ClientBase', 'Rendering', 'RobloxStudio', 'WindowsClient')
         for f in glob.glob(f'Client/{r}/**/*.c*', recursive=True) if os.path.getsize(f)]
base = collections.Counter(os.path.basename(f).lower() for f in files)
place = {}
for f in files:
    v = [(int(x, 16), 5) for x in re.findall(r'^\s*// (?:FUNCTION|STUB): ' + T + r' 0x([0-9a-f]+)', open(f, encoding='latin1').read(), re.M)]
    b = os.path.basename(f).lower()
    if base[b] == 1: v += votes.get(b + '.obj', [])
    if not v: continue
    v.sort(); best = (0, 0)
    for i, (x, _) in enumerate(v):
        w = [q for q in v[i:] if q[0] < x + 0x4000]; best = max(best, (sum(q[1] for q in w), -w[len(w) // 2][0]))
    if best[0] >= 2: place[f] = -best[1]
# registers classes only; its own run of classDescriptor copies tells its place
place['Client/App/v8datamodel/FactoryRegistration.cpp'] = {'PLAYER': 0x786d70, 'STUDIO': 0x7336c0}[T]
with open(f'reccmp/link_order_{T.lower()}.txt', 'w', newline='\n') as h:
    for f in sorted(place, key=lambda f: (place[f], f)): h.write(f'{f} {place[f]:08x}\n')
print(T, len(place), 'of', len(files), 'files placed')
