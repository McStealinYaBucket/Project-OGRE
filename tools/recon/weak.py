import json,re,os,collections,sys
sys.path.append('/workspace/ogretools'); R='/workspace/Project-OGRE/'
E={int(e['address'],16):e for e in json.load(open(R+'build/scores/STUDIO-last.json'))['data']}
F=collections.defaultdict(list)
for root,_,fs in os.walk(R+'Client'):
    if '_generated' in root: continue
    for f in fs:
        if not f.endswith(('.cpp','.h')): continue
        p=os.path.join(root,f)[len(R):]
        for a in re.findall(r'// STUB: STUDIO (0x[0-9a-f]+)',open(R+p,encoding='latin1').read()):
            e=E.get(int(a,16)); m=e.get('matching',0) if e else 0
            F[p].append((1-m,a,e['name'] if e else '?'))
G=sorted(((sum(x[0] for x in v),len(v),p) for p,v in F.items()),reverse=True)
for s,n,p in G[:int(sys.argv[1])]: print(f'{s:6.1f} {n:4} {p}')
