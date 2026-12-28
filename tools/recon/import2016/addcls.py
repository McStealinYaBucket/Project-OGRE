"""addcls.py CFG : classes 2013's RTTI has, 2016 declares and our tree lacks -> appended to our header of the same name"""
import re,sys,glob,json,os,collections
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split("# --- where each class")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
n=collections.Counter(); exec(open('/workspace/ogretools/to2013.py').read().split('n=collections.Counter()\n')[1].split('for e in c')[0])
I=W+'Client/App/include/'; R='/workspace/ref2016/App/include/'; RT=set(x.strip()[4:] for x in open('/tmp/rtti.txt'))
O={f[len(I):].lower():f for f in glob.glob(I+'**/*.h',recursive=True)}; have=set()
for f in glob.glob(W+'Client/**/*.h',recursive=True)+glob.glob(W+'Client/**/*.cpp',recursive=True):
    if 'zz_hdr' in f: continue
    for m in re.finditer(r'\b(?:class|struct)\s+(?:RBX\w+\s+)?(\w+)\b(?!\s*[;<>])[^;{(]*\{',mask(rd(f))): have.add(m[1])
c=json.load(open(av[1])); tot=[]
for r in glob.glob(R+'**/*.h',recursive=True):
    t=rd(r); m,nodes,st=parse(t); L=[]
    for k,a,o,cl,d in nodes:
        if k!='cls': continue
        q=re.search(r'\b(?:class|struct)\s+(?:RBX\w+\s+)?(\w+)\b[^;]*$',m[a:o])
        if not q or q[1] in have or q[1] not in RT: continue
        ns=[z for z in nodes if z[0]=='ns' and z[2]<a<z[3]]; 
        if any(z[0]=='cls' and z[2]<a<z[3] for z in nodes): continue
        names=[re.search(r'namespace\s+(\w+)\s*$',m[z[1]:z[2]].strip()) for z in sorted(ns,key=lambda z:z[4])]; names=[x[1] for x in names if x]
        e=m.index(';',cl)+1; L.append((names,t[a:e].strip(),q[1])); have.add(q[1])
    if not L: continue
    k=r[len(R):].lower(); h=O.get(k); tot+=[x[2] for x in L]
    txt='\n// 2016 text of classes the 2013 RTTI also has (wave 25)\n'+''.join(' '.join(f'namespace {y} {{' for y in N)+'\n'+conv(x,r)+'\n'+'}'*len(N)+'\n' for N,x,_ in L)
    if h: wr(h,rd(h).rstrip()+'\n'+txt)
    else:
        d,b=k.split('/') if '/' in k else ('',k); print('no header',k,[x[2] for x in L]); continue
    e=h[len(W):]
    if e not in c['edit']: c['edit'].append(e)
json.dump(c,open(av[1],'w')); print(len(tot),tot)
