"""repair.py LIB jobs files.json [rounds]: compile the listed sources (wave tree, STUDIO); stub or drop whatever fails, only in editable files.
files.json: {"src":[cpp relative paths], "edit":[relative paths of every imported file]}"""
import re,json,subprocess,sys,collections,os,bisect
W='/workspace/wave/Project-OGRE/'; LIB=sys.argv[1]; J=sys.argv[2]; cfg=json.load(open(sys.argv[3])); RN=int(sys.argv[4]) if len(sys.argv)>4 else 14
B=os.environ.get('RB','build-studio'); TAG=os.environ.get('TAG','repair'); edit={os.path.realpath(W+p).lower():W+p for p in cfg['edit']}
REG={os.path.realpath(W+p).lower():W+p for p in cfg.get('region',[])}; edit.update(REG)
BEG='--- 2016 members 2013 code calls'; END='--- end of 2016 members'
def inreg(p,n):
    if os.path.realpath(p).lower() not in REG: return True
    L=open(p,encoding='latin1').read().split('\n'); on=False
    for i,l in enumerate(L[:n]):
        if BEG in l: on=True
        elif END in l: on=False
    return on
def rd(p): return open(p,encoding='latin1',newline='').read().replace('\r\n','\n')
def wr(p,t): open(p,'w',encoding='latin1',newline='').write(t)
MASK=re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|^[ \t]*#(?:[^\n\\]|\\.|\\\n)*',re.S|re.M)
def mask(t): return MASK.sub(lambda m:re.sub(r'[^\n]',' ',m[0]) if m[0][0] in '/#' or m[0].lstrip()[:1]=='#' else m[0][0]+re.sub(r'[^\n]','_',m[0][1:-1])+m[0][-1],t)
def parse(t):
    """nodes: (kind,start,open,close,depth) kind fn|cls|ns|other ; statements at ns/cls level: (start,end)"""
    m=mask(t); nodes=[]; st=[]; stm=[]; s=0; par=0; i=0; n=len(m)
    while i<n:
        c=m[i]
        if c in '([': par+=1
        elif c in ')]': par=max(0,par-1)
        elif c=='{' and par==0 or c=='{' and par and not any(k[0]=='fn' for k in st):
            inner=any(k[0] in('fn','other') for k in st); pre=m[s:i]
            if inner: k='in'
            elif re.search(r'\bnamespace\b[^;=()]*$',pre) or re.search(r'\bextern\s+"_*"\s*$',pre): k='ns'
            elif re.search(r'\)\s*(const|throw\s*\([^)]*\)|volatile|\s)*$',pre) or re.search(r'\)\s*:[^:].*$',pre,re.S) and '(' in pre: k='fn'
            elif re.search(r'\b(class|struct|union)\b',pre) and '=' not in pre.split('class')[0]: k='cls'
            else: k='other'
            st.append([k,s,i,par]); par=0
            if k in('ns','cls'): s=i+1
        elif c=='}':
            if st:
                k,a,o,p=st.pop(); par=p
                if k!='in': nodes.append((k,a,o,i,len(st)))
                if k in('fn','ns'): s=i+1
                elif k=='cls': s=a
                elif k=='other': pass
        elif c==';' and par==0 and not any(k[0] in('fn','other') for k in st):
            stm.append((s,i+1)); s=i+1
        elif c==':' and par==0 and re.search(r'\b(public|private|protected|signals|slots|Q_SIGNALS|Q_SLOTS)\s*$',m[s:i]) and m[i+1:i+2]!=':' : s=i+1
        i+=1
    return m,nodes,stm
def retof(sig,name):
    sig=re.sub(r'(?m)^[ \t]*#[^\n]*','',sig); r=re.sub(r'\b(virtual|static|inline|explicit|__forceinline|friend|extern|template\s*<[^>]*>)\b','',sig[:sig.index(name)]) if name in sig else ''
    r=re.sub(r'template\s*<.*?>\s*','',r,flags=re.S); return ' '.join(re.sub(r'//[^\n]*|/\*.*?\*/','',r,flags=re.S).split())
uid=[0x7d000000]
def stub(t,m,nd,level=1):
    k,a,o,c,_=nd; sig=t[a:o]; ms=m[a:o]; q=re.search(r'((?:[\w<>, ]+::)*~?\w+|(?:[\w<>]+::)*operator\s*[^\s(]+)\s*\(',ms); name=q[1].strip() if q else ''; last=name.split('::')
    uid[0]+=1; b=f'\n\tSTUB(0x{uid[0]:08x});'
    ctor=len(last)>1 and last[-1].lstrip('~')==re.sub(r'<.*','',last[-2]) or (len(last)==1 and re.match(r'\s*(explicit\s+|virtual\s+|inline\s+)*~?\w+\s*\($',ms[:q.end()] if q else ''))
    if ctor:
        z0=None; d=0
        for z_ in range(q.end()-1,len(ms)):
            d+=(ms[z_]=='(')-(ms[z_]==')')
            if d==0: z0=z_; break
        if z0 is not None and level<3 and ':' in ms[z0:]:
            c0=ms.index(':',z0)
            if level==1: return t[:o]+'{'+b+'\n}'+t[c+1:]
            d=0; e0=len(ms)
            for z_ in range(c0+1,len(ms)):
                d+=(ms[z_] in '(')-(ms[z_] in ')')
                if ms[z_]==',' and d==0 and ms[c0+1:z_].count('<')<=ms[c0+1:z_].count('>'): e0=z_; break
            first=sig[c0+1:e0].strip()
            if re.match(r'(?:Described|Named|Super|Reflection|RBX::)|\w+<|[A-Z]\w+\(',first): return t[:a]+sig[:c0+1]+' '+first+'\n{'+b+'\n}'+t[c+1:]
        d=0
        for z in range(q.end()-1,len(ms)):
            d+=(ms[z]=='(')-(ms[z]==')')
            if d==0: break
        sig=sig[:z+1]+'\n'
        return t[:a]+sig+'{'+b+'\n}'+t[c+1:]
    r=retof(sig.replace(sig[:len(sig)-len(sig.lstrip())],'',1) if 0 else sig,name) if name else ''
    r=r.split('\n')[-1].strip()
    if r in('void','') or 'operator' in name and not r: x=''
    elif r.endswith('&'): y=re.sub(r'^const | const$','',r[:-1].strip()).strip(); x=f'\n\tstatic {y} value; return value;'
    elif r.endswith('*') or r in('HRESULT','LRESULT','HWND','HINSTANCE'): x='\n\treturn 0;'
    else: x=f'\n\treturn {re.sub("^const ","",r)}();'
    return t[:o]+'{'+b+x+'\n}'+t[c+1:]
# --- where each class is defined, to add an include before giving a function up
import glob
HDEF={}; ENUMV={}
for r in('App/include','Win','Base/include','Network/include','Rendering/GfxBase/include','Rendering/RbxG3D/include','RobloxStudio'):
    for f in glob.glob(W+f'Client/{r}/**/*.h',recursive=True):
        t_=mask(rd(f)); i_=f.split(f'Client/{r}/')[1]
        for m_ in re.finditer(r'(?m)^[ \t]*(?:class|struct)\s+(?:RBX\w+\s+)?(\w+)\b(?!\s*[;<>])[^;{(]*\{',t_): HDEF.setdefault(m_[1],[]).append(i_)
        for m_ in re.finditer(r'\benum\s*(\w*)\s*\{([^}]*)\}\s*(\w*)',t_):
            for n_ in(m_[1],m_[3]):
                if n_: HDEF.setdefault(n_,[]).append(i_)
for a_,b_ in(('Adorn','Gui/Adorn.h'),('DataModel','V8DataModel/DataModel.h'),('Workspace','V8DataModel/Workspace.h'),('Players','Network/Players.h'),('Player','Network/Player.h')): HDEF[a_]=[b_]
for k_ in('Item','Data','Node','Iterator','Edge','Face','Token','Impl','Info','State','Type','Mode'): HDEF.pop(k_,None)
tried=collections.defaultdict(set)
def addinc(f,blk):
    names=set(re.findall(r"C2027: use of undefined type '(?:\w+::)*(\w+)'|C2653: '(\w+)' : is not a class|C3083: '(\w+)': the symbol|C2065: '([A-Z]\w+)' : undeclared|C2039: '([A-Z]\w+)' : is not a member of 'RBX'",blk)); names={x for t in names for x in t if x}
    names|={m[1] for m in re.finditer(r"C2514: '(?:\w+::)*(\w+)' : class has no constructors|cannot convert from '(?:\w+::)*\w+ \*' to '(?:\w+::)*\w+ \*'",blk) if m[1]}
    t=rd(W+f); add=[]
    for x in sorted(names):
        for h in HDEF.get(x,[])[:1]:
            if h not in tried[f] and h.lower() not in t.lower(): tried[f].add(h); add.append(h)
    if not add: return False
    m=mask(t); fn=[q[1] for q in parse(t)[1] if q[0] in('fn','ns','cls')]; lim=min(fn) if fn else len(t)
    ks=[q.end() for q in re.finditer(r'(?m)^[ \t]*#[ \t]*include[^\n]*\n',t) if q.end()<=lim+400]; k=ks[-1] if ks else 0
    # never inside an #if block
    pre=t[:k]; 
    if len(re.findall(r'(?m)^[ \t]*#[ \t]*if',pre))!=len(re.findall(r'(?m)^[ \t]*#[ \t]*endif',pre)): k=ks[0] if ks else 0
    wr(W+f,t[:k]+''.join(f'#include "{h}"\n' for h in add)+t[k:]); return True
hist=collections.Counter(); stats=collections.Counter()
obj=lambda f:f'CMakeFiles/{LIB}.dir/{f}.obj'
todo=cfg['src']
PCH=os.environ.get('PCH')
def direct(files,_c={}):
    from concurrent.futures import ThreadPoolExecutor as TP
    if 'base' not in _c:
        c=subprocess.run(['ninja','-C',W+B,'-t','commands',obj(files[0])],capture_output=True,text=True).stdout.strip().split('\n')[-1]
        base=re.sub(r' /Fo\S+| /Fd\S+| -c \S+$| /showIncludes','',c); _c['base']=base+' -I/workspace/pch /Zm400'
        d=f'/workspace/pch/{LIB}'; os.makedirs(d,exist_ok=True)
        r=subprocess.run(['bash','-c',f'{_c["base"]} /Yc{PCH} /Fp{d}/a.pch /Fo{d}/pch.obj -c /workspace/pch/pch.cpp'.replace('pch.cpp',PCH.replace('.h','.cpp'))],cwd=W+B,capture_output=True,text=True,errors='replace')
        if r.returncode: print('PCH failed',(r.stdout+r.stderr)[-900:]); sys.exit(1)
        _c['d']=d
    def one(f):
        r=subprocess.run(['bash','-c',f'{_c["base"]} /Yu{PCH} /FI{PCH} /Fp{_c["d"]}/a.pch /Zs {W}{f}'],cwd=W+B,capture_output=True,text=True,errors='replace')
        return '' if r.returncode==0 else f'\n[1/1] x\nFAILED: {obj(f)}\n{r.stdout}{r.stderr}'
    with TP(int(J)) as p: return 'Building'+''.join(p.map(one,files))
for rnd in range(RN):
    if not todo: break
    out=direct(todo) if PCH else subprocess.run(['ninja','-C',W+B,'-k','0','-j'+J]+[obj(f) for f in todo],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,errors='replace').stdout
    open(f'/tmp/{TAG}{rnd}.log','w').write(out)
    if 'Building' not in out and 'no work' not in out: print(out[-600:]); sys.exit(1)
    fails=[]; act=collections.defaultdict(set)
    for blk in out.split('FAILED: ')[1:]:
        blk=re.split(r'\n\[\d+/',blk)[0]; f=next((f for f in todo if obj(f) in blk.split('\n')[0]),None)
        if not f: continue
        fails.append(f)
        z=re.search(r'(/workspace/\S+?)\((\d+)\) : fatal error C1083: Cannot open include file',blk)
        if z and os.path.exists(z[1]) and rnd<RN-1 and z[1][len(W):] in set(cfg['edit'])|set(cfg.get('region',[])):
            L_=rd(z[1]).split('\n'); i_=int(z[2])-1
            # every include the tree has nowhere goes at once
            for q_ in range(len(L_)):
                y_=re.match(r'\s*#\s*include\s*["<]([^">]+)[">]',L_[q_])
                if q_==i_ or (y_ and re.search(r'^(?:bt|solver/|Bullet|pthread|strings\.h|sys/)|MaterialProperties|DistributedPhysics|ScrollingFrame|Folder\.h|StarterPlayer|MovementHistory|BulletShape|PhysicalProp|PartOperation|CSG|SurfaceGui',y_[1])): L_[q_]=''
            wr(z[1],'\n'.join(L_)); stats['include gone']+=1; continue
        if rnd<6 and f.endswith('.cpp') and '/zz_hdr/' not in f and addinc(f,blk): stats['includes']+=1; continue
        L=[l for l in blk.split('\n') if not l.startswith('Note: inc')]
        got=0; hh=[]; cc=[]
        for i,l in enumerate(L):
            e=re.match(r'(\S.*?)\((\d+)\) : (?:fatal )?error (C\d+): (.*)',l)
            if not e: continue
            loc=[(e[1],int(e[2]))]
            for l2 in L[i+1:i+40]:
                if re.match(r'\S.*\(\d+\) : (?:fatal )?(error|warning)',l2): break
                z=re.match(r'\s+(\S.*?)\((\d+)\) : (?:see|while)',l2)
                if z: loc.append((z[1],int(z[2])))
            for p,n in loc:
                key=os.path.realpath(p).lower()
                if key in edit and inreg(edit[key],n): (hh if edit[key].endswith('.h') else cc).append((edit[key],n,e[3]+'|'+e[4])); got+=1; break
            if got and hh and os.path.realpath(hh[0][0]).lower() not in REG and len(hh)>=(3 if hh[0][2][:5] in('C2143','C2059','C2146','C2061','C4430') else 12): break
        # a broken header makes everything after it look broken: settle headers first, one at a time
        if hh:
            isr=lambda x:os.path.realpath(x[0]).lower() in REG
            cc=[x for x in hh if isr(x)] or [x for x in hh if x[0]==hh[0][0]]
            if not isr(hh[0]): cc+=[x for x in hh if x[0]==hh[0][0]]
        for a_,b_,c_ in cc: act[a_].add((b_,c_))
        if not got: print('  outside:',os.path.basename(f),[l[-170:] for l in L if re.search(r' : (?:fatal )?error',l)][:2],flush=True); stats['outside']+=1
    for p,es in act.items():
        t=rd(p); o=t; 
        m,nodes,stm=parse(t); off=[0]
        for x in t.split('\n'): off.append(off[-1]+len(x)+1)
        ed={}
        for n,code in sorted(es):
            if n>=len(off): n=len(off)-1
            a,b=off[n-1],off[n]-1; line=t[a:b]
            if re.match(r'\s*#\s*include',line): ed['L',a]=('line',a,b); continue
            z=a+len(line)-len(line.lstrip())
            hd=[x for x in nodes if x[0]=='cls' and x[1]<=z<=x[2] or x[0]=='cls' and a<=x[1]+len(t[x[1]:x[2]])-len(t[x[1]:x[2]].lstrip())<b]
            if hd:
                q_=re.search(r"C2504\|'(?:[\w:]+::)?(\w+)",code)
                if q_: ed['H',hd[-1][1],q_[1]]=('base',hd[-1],q_[1])
                continue
            fns=[x for x in nodes if x[0]=='fn' and x[1]<=max(z,a)<=x[3] or x[0]=='fn' and a<=x[1]<b]
            fns=[x for x in fns if not any(y is not x and y[0]=='fn' and y[1]<x[1] and x[3]<y[3] for y in fns)]
            fn=min(fns,key=lambda x:x[3]-x[1]) if fns else None
            if fn: ed['F',fn[1]]=('fn',fn); continue
            ss=[x for x in stm if x[0]<=z<x[1]]
            if ss: s=min(ss,key=lambda x:x[1]-x[0]); ed['S',s[0]]=('stm',s); continue
            oth=[x for x in nodes if x[0]=='other' and x[1]<=z<=x[3]]
            if oth: x=oth[0]; e2=x[3]+1; e2=e2+1 if m[e2:e2+1]==';' else e2; ed['S',x[1]]=('stm',(x[1],e2)); continue
            ed['L',a]=('line',a,b)
        def cm(s):  # blank out, keep line count, leave a trace
            return '\n'.join(('//- '+x.strip()) if x.strip() and not x.strip().startswith(('//','#')) else x for x in s.split('\n'))
        for k in sorted(ed,key=lambda k:-k[1]):
            q=ed[k]
            if q[0]=='base':
                nd=q[1]; H=t[nd[1]:nd[2]]; m_=re.search(r'([:,])\s*(?:public|private|protected)?\s*(?:virtual\s+)?(?:public\s+)?(?:[\w]+::)*'+q[2]+r'\b(?:<[^{]*?>)?(?=\s*(,|\{|$|/))',H)
                if m_:
                    r_=H[:m_.start()]+'/*- '+H[m_.start():m_.end()].replace('/*','').replace('*/','')+' */'+H[m_.end():]
                    if m_[1]==':': r_=r_[:m_.start()+4+len(m_[0])+3]+re.sub(r',',':',r_[m_.start()+4+len(m_[0])+3:],count=1)
                    t=t[:nd[1]]+r_+t[nd[2]:]; stats['base']+=1
                continue
            if q[0]=='line': t=t[:q[1]]+cm(t[q[1]:q[2]])+t[q[2]:]; stats['line']+=1
            elif q[0]=='stm':
                s,e_=q[1]; lead=len(t[s:e_])-len(t[s:e_].lstrip()); t=t[:s+lead]+cm(t[s+lead:e_])+t[e_:]; stats['stm']+=1
            else:
                nd=q[1]; h=(p,re.sub(r'\s+','',mask(t[nd[1]:nd[2]]).split(':(')[0])[:90]); hist[h]+=1
                isc=re.search(r'\b(\w+)::~?\1\s*\(',mask(t)[nd[1]:nd[2]]) is not None
                if hist[h]==1 and 'STUB(' not in t[nd[2]:nd[3]] or isc and hist[h]<=3: t=stub(t,mask(t),nd,hist[h]); stats['stub']+=hist[h]==1
                else: s=nd[1]; lead=len(t[s:nd[3]])-len(t[s:nd[3]].lstrip()); t=t[:s+lead]+cm(t[s+lead:nd[3]+1])+t[nd[3]+1:]; stats['dropped']+=1
        bal=lambda q:(lambda z:z.count('{')-z.count('}'))(mask(q))
        if bal(t)!=bal(o):
            print('  unbalanced edit refused:',os.path.basename(p),sorted(es)[:3],flush=True); t=o
        if t!=o:
            if 'STUB(' in t and 'decomp.h"' not in t:
                j=re.search(r'^#include[^\n]*\n',t,re.M); t=t[:j.end()]+'#include "decomp.h"\n'+t[j.end():] if j else '#include "decomp.h"\n'+t
            wr(p,t)
    print(f'round {rnd}: {len(fails)} of {len(todo)} fail; edits {dict(stats)}',flush=True)
    todo=fails
json.dump(todo,open(f'/tmp/{TAG}_left.json','w')); print('left',[os.path.basename(x) for x in todo])
