"""todo.py STUDIO|PLAYER LO HI : functions in the range not paired in the last score and with no marker (or a STUB marker) today"""
import sys,json,csv,re,os
sys.path.append('/workspace/ogretools'); from odis import Img
T=sys.argv[1]; lo,hi=int(sys.argv[2],16),int(sys.argv[3],16); R='/workspace/Project-OGRE/'
E={int(e['address'],16):e for e in json.load(open(R+f'build/scores/{T}-last.json'))['data']}
I=Img(T); mk=set()
for root,_,fs in os.walk(R+'Client'):
    if '_generated' in root: continue
    for f in fs:
        if f.endswith(('.h','.cpp')): mk|={int(x,16) for x in re.findall(r'// (?:FUNCTION|STUB|SYNTHETIC|TEMPLATE|LIBRARY): '+T+r' (0x[0-9a-f]+)',open(os.path.join(root,f),encoding='latin1').read())}
S=[]
for l in open(R+f'reccmp/{T.lower()}-function-size.csv'):
    m=re.match(r'(?:0x)?([0-9a-f]+)[|,]',l)
    if m: S.append(int(m[1],16))
for a in sorted(S):
    if lo<=a<=hi and (a not in E or E[a].get('stub')) : print(f"{a:#010x} {I.F.get(a,(0,))[0]:5} {'marked ' if a in mk else ''}{I.name(a)}")
