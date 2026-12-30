"""pair.py ADDR... : the other build's address for a function (STUDIO<->PLAYER), from markers, body matches and equal names. Prefix P for a PLAYER address."""
import sys,csv,re,glob
R='/workspace/Project-OGRE/'; sys.path.append('/workspace/ogretools')
S2P={}
for r in csv.reader(open(R+'ida/exports/STUDIO-PLAYER-bodymatch.csv')):
    h=[x for x in r if re.fullmatch(r'0x[0-9a-f]{8}',x)]
    if len(h)>=2: S2P.setdefault(int(h[0],16),(int(h[1],16),'body'))
nm={}
for T in('PLAYER','STUDIO'):
    d={}
    for r in csv.reader(open(R+f'ida/exports/{T}-names.csv',errors='replace')):
        if len(r)>3 and r[3]=='func': d.setdefault(r[1],[]).append(int(r[0],16))
    nm[T]=d
for n,a in nm['STUDIO'].items():
    b=nm['PLAYER'].get(n)
    if b and len(a)==len(b)==1: S2P.setdefault(a[0],(b[0],'name'))
import os
for root,_,fs in os.walk(R+'Client'):
    for f in fs:
        if f.endswith(('.h','.cpp')):
            t=open(os.path.join(root,f),encoding='latin1').read()
            for m in re.finditer(r'// \w+: PLAYER (0x[0-9a-f]+)[^\n]*\n\s*// \w+: STUDIO (0x[0-9a-f]+)',t): S2P[int(m[2],16)]=(int(m[1],16),'marker')
P2S={v[0]:(k,v[1]) for k,v in S2P.items()}
for a in sys.argv[1:]:
    p=a[0]=='P'; v=int(a.lstrip('P'),16); r=(P2S if p else S2P).get(v); print(a,'->',(hex(r[0])+' '+r[1]) if r else 'unknown')
