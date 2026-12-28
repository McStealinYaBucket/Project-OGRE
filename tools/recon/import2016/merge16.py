"""merge16.py CFG.json header.h ... : add the 2016 members our classes lack (methods, enums, typedefs; never data, never virtual slots) to a marked block."""
import re,sys,json,os,glob
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
n=collections.Counter(); exec(open('/workspace/ogretools/to2013.py').read().split('n=collections.Counter()\n')[1].split('for e in c')[0])
R='/workspace/ref2016/App/include/'; I=W+'Client/App/include/'
RI={f[len(R):].lower():f for f in glob.glob(R+'**/*.h',recursive=True)}
RI['v8datamodel/humanoid.h']=RI['humanoid/humanoid.h']; RI['v8datamodel/changehistoryservice.h']=RI['v8datamodel/changehistory.h']; RI['v8datamodel/status.h']=RI.get('humanoid/statusinstance.h') or RI['humanoid/humanoid.h']
cfg=json.load(open(av[1])); tot=0
# NETDIRS: Network/... names
NR='/workspace/ref2016/Network/'
for f in glob.glob(NR+'include/network/*.h'): RI['network/'+os.path.basename(f).lower()]=f
for f in glob.glob(NR+'*.h'): RI['net:'+os.path.basename(f).lower()]=f
def where(h):
    if h.startswith('net:'): return W+'Client/Network/'+h[4:]
    if h.startswith('Network/'): return W+'Client/Network/include/'+h
    return I+h
BEG='	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---'; END='	// --- end of 2016 members ---'
def members(t,m,nodes,stm,cl):
    """(text, names, kind) of each direct member of class node cl"""
    out=[]
    dep=cl[4]
    for x in nodes:
        if x[0]=='fn' and x[4]==dep+1 and cl[2]<x[1]<cl[3]: out.append((x[1],x[3]+1,'fn'))
    fn=[(a,b) for a,b,_ in out]
    for a,b in stm:
        if cl[2]<a<cl[3] and not any(p<=a<q for p,q in fn):
            inner=[y for y in nodes if y[0]=='cls' and y is not cl and y[2]<a<y[3] and cl[2]<y[1] and y[3]<cl[3]]
            if not inner: out.append((a,b,'st'))
    return sorted(out)
def cls(nodes,m,name):
    return [x for x in nodes if x[0]=='cls' and re.search(r'\b(class|struct)\s+(?:RBX\w+\s+)?'+name+r'\b(?!\s*::)',m[x[1]:x[2]].split(':')[0]+' ')]
for h in av[2:]:
    f=where(h); r=RI.get(h.lower())
    if not r: print('no 2016',h); continue
    raw=open(f,encoding='latin1',newline='').read(); crlf='\r\n' in raw; t=raw.replace('\r\n','\n'); 
    if BEG in t: continue
    m,nd,st=parse(t); t6=conv(rd(r),r); m6,nd6,st6=parse(t6); add=[]
    for c6 in [x for x in nd6 if x[0]=='cls']:
        q=re.search(r'\b(?:class|struct)\s+(?:RBX\w+\s+)?(\w+)\b[^;]*$',m6[c6[1]:c6[2]]); 
        if not q: continue
        ours=cls(nd,m,q[1])
        if not ours: continue
        o=ours[0]; ob=m[o[2]:o[3]]; toks=set(re.findall(r'\w+',ob)); L=[]
        for a,b,k in members(t6,m6,nd6,st6,c6):
            s=t6[a:b]; ms=m6[a:b]; s=s.strip(); one=ms.strip()
            one=re.sub(r'^((public|private|protected)\s*:\s*)+','',one)
            if one.startswith(('class ','struct ','union ','friend','using','template','BOOST','RBX_','typedef DescribedC','typedef Described')): continue
            if re.match(r'(typedef|enum)\b',one):
                nm=re.search(r'(\w+)\s*;$',one) if one.startswith('typedef') else re.match(r'enum\s+(\w+)',one)
                if not nm or nm[1] in toks or nm[1]=='Super': continue
                L.append(s)
            elif '(' in one and not re.search(r'=\s*0\s*;$',one):
                nm=re.search(r'(~?\w+|operator\s*\S+)\s*\(',one)
                if not nm or nm[1] in toks or nm[1].startswith(('~','operator')) or nm[1]==q[1] or 'prop_' in nm[1] or 'desc_' in nm[1]: continue
                if re.search(r'Reflection::\w*(Desc|Prop)',one): continue
                s2=re.sub(r'^(\s*(?://[^\n]*\n|/\*.*?\*/)\s*)*','',s,flags=re.S); s2=re.sub(r'^((public|private|protected)\s*:\s*)+','',s2); s2=re.sub(r'\bvirtual\s+','',s2,1); s2=re.sub(r'\boverride\b(?!\s*\*/)','',s2)
                s2=re.sub(r'(?m)^[ \t]*#[^\n]*\n','',s2); L.append(s2)
        if L: add.append((o[3],L)); tot+=len(L)
    for pos,L in sorted(add,reverse=True):
        k=t.rfind('\n',0,pos)+1
        if t[k:pos].strip(): k=pos
        t=t[:k]+('\n' if k==pos else '')+BEG+'\n'+'\n'.join('\t\t'+re.sub(r'\n\s*','\n\t\t\t',x) for x in L)+'\n'+END+'\n'+t[k:]
    if add:
        ex=['Util/G3DCore.h','Util/NormalId.h']+{'V8World/Primitive.h':['V8World/Geometry.h','V8World/SurfaceData.h','Util/PartMaterial.h'],'V8World/Joint.h':['Util/SurfaceType.h'],'V8World/Contact.h':['Util/Math.h'],'V8World/IMoving.h':['Util/PV.h']}.get(h,[]); jj=[m_.end() for m_ in re.finditer(r'(?m)^#include[^\n]*\n',t[:t.find(BEG)])]
        if jj and not h.startswith('Util/'): t=t[:jj[-1]]+''.join(f'#include "{x}"\n' for x in ex if x.lower() not in t.lower())+t[jj[-1]:]
        open(f,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if crlf else t); cfg.setdefault('region',[]).append(f[len(W):])
json.dump(cfg,open(av[1],'w')); print('members added',tot,'headers',len(cfg.get('region',[])))
