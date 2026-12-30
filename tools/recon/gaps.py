"""gaps.py T : unpaired functions grouped into runs between paired ones; writes scores json from docs"""
import json,csv,sys,re,os
T=sys.argv[1]; R='/workspace/Project-OGRE/'; o=R+f'build/scores/{T}-last.json'
if not os.path.exists(o):
    h=open(R+f'docs/{T}PROGRESS.HTML',errors='replace').read(); i=h.index('{"file":"Roblox'); d,_=json.JSONDecoder().raw_decode(h[i:]); json.dump(d,open(o,'w'))
d=json.load(open(o)); E={int(e['address'],16):e for e in d['data']}
S={}
for r in csv.reader(l for l in open(R+f'reccmp/{T.lower()}-function-size.csv') if l[0]!='#'):
    q=re.split(r'\|',r[0]) if len(r)==1 else r
    try: S[int(q[0],16)]=q
    except Exception: pass
N={}
for r in csv.reader(open(R+f'ida/exports/{T}-names.csv',errors='replace')):
    try: N[int(r[0],16)]=(r[2] or r[1])
    except Exception: pass
F={}
for r in csv.reader(open(R+f'ida/exports/{T}-functions.csv')):
    try: F[int(r[0],16)]=int(r[1])
    except Exception: pass
im=lambda a:a in E and not E[a].get('stub')
K=sorted(S); miss=[a for a in K if not im(a)]
print(T,'total',len(K),'impl',len(K)-len(miss),'miss',len(miss),'miss bytes',sum(F.get(a,0) for a in miss),'named',sum(1 for a in miss if a in N), 'stub',sum(1 for a in miss if a in E))
runs=[];cur=[];gap=0
for a in K:
    if im(a): 
        gap+=1
        if gap>3 and cur: runs.append(cur); cur=[]
    else: cur.append(a); gap=0
runs.append(cur); runs.sort(key=len,reverse=True)
prev=lambda a:[E[k]['name'] for k in K if k<a and im(k)][-1:]
for r in runs[:int(sys.argv[2])]:
    i=K.index(r[0]); p=next((E[k]['name'] for k in reversed(K[:i]) if im(k)),'?'); nm=[N[a] for a in r if a in N][:2]
    print(f'{r[0]:#x}-{r[-1]:#x} n={len(r)} bytes={sum(F.get(a,0) for a in r)} after={p[:60]} | {[x[:90] for x in nm]}')
