"""gendesc.py [Class ...|all] [--write] : writes the 2013 reflection descriptors our classes miss (desc_S2.json) into the wave tree."""
import json,re,sys,glob,subprocess,collections,struct,csv,pefile
from capstone import *
W='/workspace/wave/Project-OGRE/'; G='/workspace/Project-OGRE/'
D=json.load(open('/workspace/snap/desc_S2.json'))
ok={int(e['address'],16) for e in json.load(open(G+'build/sweep29/T5.json'))['data'] if e['matching']>=0.999 or e.get('effective')}
rd=lambda p:open(p,encoding='latin1',newline='').read()
FS=[f for r in('App','Network','Base') for x in('h','cpp') for f in glob.glob(W+f'Client/{r}/**/*.'+x,recursive=True) if '/raknet/' not in f and '/Lua-5' not in f]
src={f:rd(f) for f in FS}
fs={int(r['address'],16):(int(r['size']),r['name']) for r in csv.DictReader(open(G+'ida/exports/STUDIO-functions.csv'))}
pe=pefile.PE(G+'bin/studio/RobloxStudioBeta.exe',fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase; M=pe.get_memory_mapped_image(); md=Cs(CS_ARCH_X86,CS_MODE_32)
marked={int(x,16) for t in src.values() for x in re.findall(r'// (?:FUNCTION|STUB|FOLDED|SYNTHETIC|TEMPLATE|LIBRARY): STUDIO 0x([0-9a-fA-F]+)',t)}
# --- demangle
def dem(ts):
    ts=[t for t in ts if t]; out=subprocess.run(['llvm-undname'],input='\n'.join('?x@@3'+t[3:]+'A' for t in ts),capture_output=True,text=True).stdout.split('\n\n'); m={}
    for b in out:
        L=b.strip().split('\n')
        if len(L)==2: m['.?A'+L[0][5:-1]]=L[1][:-2] if L[1].endswith(' x') else L[1]
    return m
DM=dem({o['type'] for o in D}|{o['getset'] for o in D})
def split(s):
    out=[];d=0;c=''
    for ch in s:
        if ch in '<(': d+=1
        if ch in '>)': d-=1
        if ch==',' and d==0: out.append(c.strip()); c=''
        else: c+=ch
    return out+[c.strip()] if c.strip() else out
def ty(s):
    s=re.sub(r'\b(class|struct|enum) ','',s); s=s.replace('__cdecl','').replace('__thiscall','')
    s=re.sub(r'std::basic_string<char, std::char_traits<char>, std::allocator<char>>','std::string',s)
    s=re.sub(r'std::vector<(RBX::Reflection::Variant), std::allocator<RBX::Reflection::Variant>>','std::vector<RBX::Reflection::Variant>',s)
    s=re.sub(r'(?<![\w:])([\w:]+) const\b(?=[ &*>,)]|$)',r'const \1',s)
    while '>>' in s: s=s.replace('>>','> >')
    s=re.sub(r'\s+([(,>&*])',r'\1',s) if 0 else s
    return re.sub(r'\s+',' ',s).strip().replace('(void)','()')
def inner(s): i=s.index('<'); return split(s[i+1:s.rindex('>')])
SIZE={'bool':1,'int':4,'float':4,'double':8,'std::string':28,'G3D::Vector3':12,'G3D::Color3':12,'G3D::CoordinateFrame':48,'RBX::BrickColor':4,'G3D::Vector2':8,'RBX::UDim2':16,'RBX::UDim':8,'unsigned int':4,'RBX::TextureId':28,'RBX::ContentId':28}
KNOWN={}
allh=''.join(t for f,t in src.items() if f.endswith('.h'))
defs={}
for f,t in src.items():
    if f.endswith('.h'):
        for m in re.finditer(r'^[ \t]*(?:class|struct)\s+(?:RBX\w+\s+)?(\w+)\b(?!\s*[;<])',t,re.M): defs.setdefault(m[1],[]).append(f)
def blank(t): return re.sub(r'//[^\n]*|/\*.*?\*/',lambda m:re.sub(r'[^\n]',' ',m[0]),t,flags=re.S)
BL={f:blank(t) for f,t in src.items() if f.endswith('.h')}
defs={}
for f,t in BL.items():
    for m in re.finditer(r'^[ \t]*(?:class|struct)\s+(?:RBX\w+\s+)?(\w+)\b(?!\s*[;<])',t,re.M): defs.setdefault(m[1],[]).append(f)
sig4=re.compile(r'^rbx::(remote_)?signal<')
def lc(n): return n[0].lower()+n[1:]
SEC=['Security::None','Security::RobloxPlace','Security::LocalUser','Security::WritePlayer','Security::RobloxScript','Security::Roblox']
FL={1:None}
flagname=dict(re.findall(r'^\s*([A-Z_]+)\s*=\s*((?:\d+|\(4\))(?:\s*\+\s*(?:\d+|\(4\)))*)\s*,',open(W+'Client/App/include/reflection/property.h',encoding='latin1').read(),re.M)); FL={}
for k,v in flagname.items(): FL.setdefault(eval(v),k)
def enums(t): return re.findall(r'\benum ([\w:]+)',t)
def body(cls):
    n=cls.split('::')[-1]; out=[]
    for f in defs.get(n,[]):
        t=BL[f]
        for m in re.finditer(r'^[ \t]*(?:class|struct)\s+(?:RBX\w+\s+)?'+n+r'\b(?!\s*[;<])',t,re.M):
            i=t.find('{',m.end()); sc=t.find(';',m.end())
            if i<0 or 0<=sc<i: continue
            d=0;j=i
            while j<len(t):
                if t[j]=='{': d+=1
                elif t[j]=='}':
                    d-=1
                    if d==0: break
                j+=1
            out.append((f,m.start(),i,j))
    return out
def trivial(a):
    """field offset a one-field getter returns, and whether by address"""
    L=list(md.disasm(M[a-B:a-B+min(fs.get(a,(0,))[0],80)],a))
    if not L: return None
    if len(L)==2 and L[1].mnemonic=='ret':
        m=re.search(r'\[ecx(?: \+ (0x[0-9a-f]+|\d+))?\]',L[0].op_str)
        if m and L[0].mnemonic in('mov','fld','movzx','movss','lea'): return int(m[1] or '0',0),L[0].mnemonic=='lea'
    o=[int(x,0) for i in L for x in re.findall(r'\[ecx \+ (0x[0-9a-f]+|\d+)\]',i.op_str)]
    if o and len(L)<16 and not any(i.mnemonic in('jmp',) or i.mnemonic[0]=='j' for i in L) and (not any(i.mnemonic=='call' for i in L) or len(L)<=9): return min(o),False
want=[a for a in sys.argv[1:] if not a.startswith('--')]; write='--write' in sys.argv
by=collections.defaultdict(list); skip=collections.Counter(); used=collections.Counter(p for o in D for p in set(o['funcs']))
for o in D:
    if o['init'] in ok: continue
    t=DM.get(o['type'])
    if not t or not o['args']: skip['no type/args']+=1; continue
    tm=re.match(r'class RBX::Reflection::(\w+)<',t)
    if not tm: skip['other '+t[:40]]+=1; continue
    k=tm[1]
    if 'BoundPropGetSet' in t: k='BoundProp'; cls=re.search(r'BoundPropGetSet<class ([\w:]+)>$',t); V=inner(t[:t.index('>::BoundPropGetSet')+1])[0]; cls=cls and cls[1]
    else: cls=re.match(r'(?:class|struct) ([\w:]+)$',inner(t)[0]); cls=cls and cls[1]
    if not cls: skip['template class']+=1; continue
    by[cls].append((k,t,o))
NF=collections.Counter(); KM={}
allc=''.join(t for f,t in src.items() if f.endswith('.cpp'))
for m in re.finditer(r'\b(?:PropDescriptor|EnumPropDescriptor|RefPropDescriptor)<\s*(?:[\w:]+::)?(\w+)\s*,[^;\n]*?\(\s*"([^"]*)"\s*,\s*[^,]+,\s*&(?:[\w:]+::)?(\w+)::(\w+)\s*,\s*(?:&(?:[\w:]+::)?(\w+)::(\w+)|NULL)',allc): KM[m[1],m[2]]=(m[4],m[6])
AN={}
for o in D:
    c=re.search(r'Descriptor@V(\w+?)@',o['type']); 
    if c and o['args'] and o['strs'] and (c[1],o['strs'][0]) in KM:
        g_,s_=KM[c[1],o['strs'][0]]; w=[a for a in o['args'][2:-4] if 0x401000<=a<0xb4e000]
        if w: AN[w[0]]=g_
        if len(w)>1 and s_: AN[w[1]]=s_
print('known methods',len(AN)); report=[]; tot=0; HI=collections.defaultdict(set); edits_h=collections.defaultdict(list); edits_c=collections.defaultdict(list); needenum=collections.defaultdict(set)
for cls,L in sorted(by.items()):
    n=cls.split('::')[-1]; ns=cls.rsplit('::',1)[0]
    if want and 'all' not in want and n not in want: continue
    b=sorted(set(body(cls)))
    if len(b)>1: b=[x for x in b if 'Described' in BL[x[0]][x[1]:x[2]]] or b
    if len(b)!=1: skip[f'class header x{len(b)}']+=len(L); report.append((cls,'header',len(b))); continue
    hf,h0,hi,hj=b[0]; hb=src[hf][hi:hj]
    sv=re.search(r'Described\w*<\s*(?:[\w:]+)\s*,\s*[\w:<> ]+,\s*(?:\w+::)*(s\w+)',src[hf][h0:hi]); sv=sv[1] if sv else 's'+n
    cf=[f for f,t in src.items() if f.endswith('.cpp') and re.search(r'\b'+sv+r'\s*(?:\[\])?\s*=\s*"',t)]
    if len(cf)!=1: skip['cpp']+=len(L); report.append((cls,'cpp',len(cf),sv)); continue
    cf=cf[0]; ct=src[cf]; pad=re.search(r'^([ \t]*)char unk_([0-9a-f]+)\[0x([0-9a-f]+)\];[^\n]*\n',hb,re.M); fields={}; FN=set(); decl=[]; defn=[]; stat=[]; names=set(re.findall(r'\b(\w+)\s*\(',hb)); incs=set(); descname={}
    pre=set(re.findall(r'\b(\w+)\s*\(',hb)); cnt=0; names|=set(re.findall(r'\w+',BL[hf][hi:hj])); hinc=set(); pub=set()
    # namespace of our declaration must be 2013's
    if ns!='RBX' and not re.search(r'namespace\s+'+ns.split('::')[-1]+r'\b',BL[hf][:h0]): skip['namespace']+=len(L); report.append((cls,'namespace')); continue
    OF={int(b_,16):(a_,ln) for ln in hb.split('\n') for a_,b_ in re.findall(r'\b(\w+)\s*;\s*//\s*(?:2013 )?\+?(0x[0-9a-f]+)\b',ln)}; expose=set()
    def addfield(off,T,name):
        if off in OF: expose.add(OF[off]); names.discard(name); return OF[off][0]
        if not pad: return None
        p0=int(pad[2],16); p1=p0+int(pad[3],16); s=SIZE.get(T) or (4 if T in ENUM else 8 if T.startswith('boost::shared_ptr<') else SIG.get(T.split('<')[0]) if sig4.match(T) else None)
        if s is None or not(p0<=off and off+s<=p1): return None
        for q,(T2,n2,s2) in fields.items():
            if q==off: return n2 if T2==T else None
            if q<off+s and off<q+s2: return None
        while name in names and name not in FN: name+='_'
        names.add(name); FN.add(name); fields[off]=(T,name,s); return name
    SIG={'rbx::signal':4,'rbx::remote_signal':4}
    ENUM=set()
    for k,t,o in sorted(L,key=lambda x:x[2]['init']): ENUM|=set(enums(t))
    def argt(x): return x
    for k,t,o in sorted(L,key=lambda x:x[2]['init']):
        A=o['args']; S=o['argstr']; en=enums(t)
        # every named type must exist in our headers
        miss=[]
        for x in set(re.findall(r'(?:class|struct) ((?:RBX|G3D)::[\w:]+)',t+(DM.get(o['getset']) or ''))):
            y=x.split('::')[-1]
            if x.startswith('G3D') or 'Reflection' in x: continue
            if y not in defs and not re.search(r'\b(?:class|struct|typedef[^;]*)\s+(?:RBX\w+\s+)?'+y+r'\b',allh): miss.append(x)
        if miss: skip['missing type '+miss[0]]+=1; continue
        for x in en:
            if x.startswith('G3D') or x=='PacketPriority': continue
            y=x.split('::')
            if not re.search(r'\benum\s+'+y[-1]+r'\b|\}\s*'+y[-1]+r'\s*;',allh): miss.append(x)
        if miss:
            for x in miss: needenum[x].add(cls)
            skip['missing enum '+miss[0]]+=1; continue
        for x in set(re.findall(r'(?:class|struct|enum) (RBX::[\w:]+)',t)):
            for y in x.split('::')[::-1]:
                if y in defs and y!=n: incs.add(defs[y][0]); break
        for x in re.findall(r'(?:class|struct|enum) (RBX::[\w:]+)(?=[ ,)>]|$)(?!\*| \*)',t):
            ps_=x.split('::')
            for y in ps_[1:]:
                if y in defs and y not in(n,'Instance') and not defs[y][0].endswith('Reflection.h'): hinc.add(defs[y][0]); break
        nm=next((s for s in S if s),None)
        nm0=nm
        if nm is None or re.search(r'(?:Desc\w*|BoundProp)<[^;\n]*\(\s*(?:&[\w:]+,\s*)?"'+re.escape(nm)+'"',ct): skip['already declared']+=1; descname[o['obj']]=(re.search(r'(\w+)\(\s*(?:&[\w:]+,\s*)?"'+re.escape(nm)+'"',ct) or [0,''])[1]; continue
        nm=re.sub(r'\W','',nm); vb={'E':'event_','B':'func_'}.get(k[0],'prop_') if k!='BoundProp' else 'prop_'
        while vb+nm in names: nm+='_'
        names.add(vb+nm)
        V=None; sfx=''
        def uniq(x):
            y=x
            while y in names: y+='_2013' if y==x else '_'
            names.add(y); return y
        if k in('PropDescriptor','EnumPropDescriptor','RefPropDescriptor'):
            V=ty(inner(t)[1]); 
            if k=='RefPropDescriptor': V2=V+'*'
            else: V2=V
            w=A[2:-4]; dep,pref,fl,sec=A[-4]&0xff,A[-3],A[-2],A[-1]
            if len(w)<2: skip['prop args']+=1; continue
            tx=lambda a:0x401000<=a<0xb4e000
            if len(w)%2==1 and w[-1]==0: g=w[:-1]; s=None
            else: g=w[:len(w)//2]; s=w[len(w)//2:]
            if not tx(g[0]): skip['write-only']+=1; continue
            if s and not tx(s[0]): s=None if s==[0]*len(s) else s
            if any(g[1:]) or (s and any(s[1:])):
                gn=AN.get(g[0]); sn=AN.get(s[0]) if s else None
                if not gn or (s and not sn): skip['base adjust']+=1; NF['adj '+n]+=1; continue
                fn=FL.get(fl); fn='Reflection::PropertyDescriptor::'+fn if fn else f'(Reflection::PropertyDescriptor::Functionality){fl}'
                at=f", Reflection::PropertyDescriptor::Attributes::deprecated({descname[pref]+', ' if pref in descname else ''}{fn})" if dep else ', '+fn if fl!=31 or sec else ''
                if sec: at+=', '+SEC[sec]
                stat.append(f'static Reflection::{k}<{n}, {V}> prop_{nm}("{nm0}", "{S[1] or ""}", &{n}::{gn}, {"&"+n+"::"+sn if s else "NULL"}{at});'); descname[o['obj']]='prop_'+nm; cnt+=1; continue
            gs=DM.get(o['getset']); GR,SP=V2,V2; gcls=scls=cls; gconst=True
            if gs:
                q=inner(gs); m1=re.match(r'(.*?) ?\(__thiscall ([\w:]+)::\*\)\(void\)( const)?',q[0]); 
                if m1: GR=ty(m1[1]); gcls=m1[2]; gconst=bool(m1[3])
                m2=re.match(r'void \(__thiscall ([\w:]+)::\*\)\((.*)\)$',q[1]) if len(q)>1 else None
                if m2: scls=m2[1]; SP=ty(m2[2])
            if gcls!=cls or scls!=cls: skip['base method']+=1; continue
            key=nm[0].upper()+nm[1:]; gn='get'+key; sn='set'+key; f=trivial(g[0]); fld=None
            if dep and gn in names and gn not in pre: pass
            else:
                if gn in pre:
                    if not re.search(r'\b'+gn+r'\s*\(\s*(void)?\s*\)',hb): gn=uniq(gn+'Reflected'); 
                gdecl=gn not in names; names.add(gn)
                bT=re.sub(r'^const | const$','',GR.rstrip('& ')).strip(); 
                if f and gn not in pre: fld=addfield(f[0],bT,lc(nm))
                if gdecl:
                    decl.append(f'{GR} {gn}(){" const" if gconst else ""};')
                    mk=f'// STUB: STUDIO 0x{g[0]:08x}\n' if used[g[0]]==1 and g[0] not in marked else ''; marked.add(g[0])
                    if fld: bd=f'\treturn {fld};'
                    elif GR.endswith('&'): bd=f'\tstatic {bT} value; return value;'
                    else: bd=f'\treturn {"NULL" if GR.endswith("*") else GR+"()"};'
                    defn.append((mk,f'{GR} {n}::{gn}(){" const" if gconst else ""}\n{{\n{bd}\n}}\n'))
                if s:
                    sdecl=sn not in names; names.add(sn)
                    if sdecl:
                        decl.append(f'void {sn}({SP} value);'); mk=f'// STUB: STUDIO 0x{s[0]:08x}\n' if used[s[0]]==1 and s[0] not in marked else ''; marked.add(s[0])
                        bd=f'\tif ({fld} != value)\n\t{{\n\t\t{fld} = value;\n\t\traisePropertyChanged(prop_{nm});\n\t}}\n' if fld else ''
                        defn.append((mk,f'void {n}::{sn}({SP} value)\n{{\n{bd}}}\n'))
            at=''
            fn=FL.get(fl,f'(Reflection::PropertyDescriptor::Functionality){fl}'); fn='Reflection::PropertyDescriptor::'+fn if not fn.startswith('(') else fn
            if dep: at=f', Reflection::PropertyDescriptor::Attributes::deprecated({descname[pref]+", " if pref in descname else ""}{fn})'
            elif fl!=31 or sec: at=', '+fn
            if sec: at+=', '+SEC[sec]
            T1=V
            stat.append(f'static Reflection::{k}<{n}, {T1}> prop_{nm}("{nm0}", "{S[1] or ""}", &{n}::{gn}, {"&"+n+"::"+sn if s else "NULL"}{at});'); descname[o['obj']]='prop_'+nm
        elif k=='BoundProp':
            V=ty(V if V else inner(t[:t.index('>::BoundPropGetSet')+1])[0]); dep,pref,fl,sec=A[-4]&0xff,A[-3],A[-2],A[-1]; w=A[2:-4]; off=w[0]
            fld=addfield(off,V,lc(nm))
            if not fld:
                if re.search(r'\b'+lc(nm)+r'\s*;',hb) and False: fld=lc(nm)
                else: skip['no field']+=1; NF[n]+=1; continue
            ch=''
            if len(w)>1 and any(w[1:]):
                cn=uniq('on'+nm+'Changed') if not re.search(r'\bon\w*Changed',' '.join(decl)) or True else ''; decl.append(f'void {cn}(const Reflection::PropertyDescriptor&);'); mk=f'// STUB: STUDIO 0x{w[1]:08x}\n' if used[w[1]]==1 and w[1] not in marked and 0x401000<=w[1]<0xb4e000 else ''; marked.add(w[1])
                defn.append((mk,f'void {n}::{cn}(const Reflection::PropertyDescriptor&)\n{{\n}}\n')); ch=f', &{n}::{cn}'
            fn=FL.get(fl); at='' if (fl==31 and not sec) else ', '+('Reflection::PropertyDescriptor::'+fn if fn else f'(Reflection::PropertyDescriptor::Functionality){fl}')
            if sec: at+=', '+SEC[sec]
            stat.append(f'static Reflection::BoundProp<{V}> prop_{nm}("{nm0}", "{S[1] or ""}", &{n}::{fld}{ch}{at});'); descname[o['obj']]='prop_'+nm
        elif k=='EventDesc':
            q=inner(t); sg=ty(q[1]); ST=ty(q[2]); 
            if '(__thiscall' in q[3] or not sig4.match(ST): skip['signal getter']+=1; continue
            i=next(i for i,s in enumerate(S) if s); 
            ar=[]
            for q2 in S[i:]:
                if q2 is None: break
                ar.append(q2)
            j=i+len(ar); sec=A[j]
            if sec>5: skip['event args']+=1; continue
            off=A[0]; mem=lc(nm)+'Signal'
            if any(A[1:i]): skip['sig adjust']+=1; continue
            ex=None
            if mem in names and mem not in FN and off not in OF: skip['signal exists']+=1; continue
            mem=addfield(off,ST,mem)
            if not mem: skip['no field']+=1; NF[n]+=1; continue
            if o['post'] and len(o['post'])>=3 and ST.startswith('rbx::remote'):
                a1,a2=int(o['post'][-2][1],0) if o['post'][-2][1][0].isdigit() else 0,int(o['post'][-1][1],0) if o['post'][-1][1][0].isdigit() else 0
                rm=f', (Reflection::RemoteEventCommon::Functionality){a1}, (Reflection::RemoteEventCommon::Behavior){a2}'; kk='RemoteEventDesc'; 
                rm=rm.replace('(Reflection::RemoteEventCommon::Functionality)0','Reflection::RemoteEventCommon::SCRIPTING').replace('(Reflection::RemoteEventCommon::Behavior)1','Reflection::RemoteEventCommon::CLIENT_SERVER')
            else: rm=''; kk='EventDesc'
            extra=''
            if kk=='EventDesc' and ST.startswith('rbx::remote'): extra=f', {ST}'
            dep=A[j+1]&0xff if j+1<len(A) else 0
            stat.append(f'static Reflection::{kk}<{n}, {sg}{extra}> event_{nm}(&{n}::{mem}, '+', '.join(f'"{s}"' for s in ar)+f', {SEC[sec]}{rm});'); descname[o['obj']]='event_'+nm
        elif k in('BoundFuncDesc','BoundYieldFuncDesc'):
            q=inner(t); sg=q[1]; m=re.match(r'(.*?) ?__cdecl\((.*)\)$',sg)
            if not m: skip['sig']+=1; continue
            R=ty(m[1]); P=[ty(x) for x in split(m[2])] if m[2]!='void' else []
            i=next(i for i,s in enumerate(S) if s)
            if any(A[1:i]): skip['func adjust']+=1; continue
            rest=A[i+1:]; rs=S[i+1:]; so=o['strobjs']; ws=[]; p=0
            szs=[{'bool':1,'int':1,'float':1,'double':2,'std::string':7,'G3D::Vector3':3,'G3D::Vector2':2,'G3D::Color3':3,'G3D::CoordinateFrame':12,'RBX::BrickColor':1}.get(x,2 if x.startswith('boost::shared_ptr<') else 1 if x in ENUM else 99) for x in P]
            tail=len(rest)-len(P); nd=None
            for d in range(len(P)+1):
                e=sum(szs[len(P)-d:])
                if len(rest)==len(P)+e+3 or len(rest)==len(P)+e+1+2: nd=d; break
            if nd is None: skip['defaults']+=1; continue
            fa=[f'"{nm0}"']; p=i+1; good=True
            for ai,T in enumerate(P):
                if S[p] is None: good=False; break
                fa.append(f'"{S[p]}"'); p+=1
                if ai>=len(P)-nd:
                    v=A[p:p+szs[ai]]; T0=T
                    if T=='bool': d='true' if v[0]&0xff else 'false'
                    elif T=='int': d=str(struct.unpack('<i',struct.pack('<I',v[0]))[0])
                    elif T=='float': d=repr(struct.unpack('<f',struct.pack('<I',v[0]))[0])+'f'
                    elif T=='double': d=repr(struct.unpack('<d',struct.pack('<II',*v))[0])
                    elif T=='std::string': x=so.get(str(p)); d=f'std::string("{x or ""}")' if x is not None else 'std::string()'
                    elif T in ENUM: d=f'({T}){v[0]}'
                    elif T.startswith('boost::shared_ptr<'): d=T+'()'
                    else: good=False; break
                    if 'inf' in d or 'nan' in d: d='std::numeric_limits<%s>::infinity()'%T
                    fa.append(d); p+=szs[ai]
            if not good or p>=len(A) or A[p]>5: skip['func args']+=1; continue
            fa.append(SEC[A[p]]); fnm=lc(nm); a=A[0]; idn=re.match(r'(?:[\w ]+ )?'+re.escape(cls)+r'::(\w+)\(',re.sub(r'^(public|private|protected): (virtual )?.*?(?=RBX::)','',fs.get(a,(0,''))[1] or ''))
            if A[p+1]&0xff: fa.append('Reflection::Descriptor::Attributes::deprecated('+(descname.get(A[p+2],''))+')')
            if idn and used[a]==1: fnm=idn[1]
            if fnm in pre: fnm=uniq(fnm+'_reflected')
            else: fnm=uniq(fnm)
            ps=list(P)
            if k=='BoundYieldFuncDesc': ps+= [f'boost::function<void({R if R!="void" else ""})>','boost::function<void(std::string)>']; RR='void'
            else: RR=R
            pn=[f'{x} {"resumeFunction" if k[5]=="Y" and i2==len(P) else "errorFunction" if k[5]=="Y" and i2==len(P)+1 else "arg%d"%(i2+1)}' for i2,x in enumerate(ps)]
            decl.append(f'{RR} {fnm}({", ".join(pn)});'); mk=f'// STUB: STUDIO 0x{a:08x}\n' if used[a]==1 and a not in marked else ''; marked.add(a)
            defn.append((mk,f'{RR} {n}::{fnm}({", ".join(pn)})\n{{\n'+('' if RR=='void' else f'\treturn {RR}();\n')+'}\n'))
            stat.append(f'static Reflection::{k}<{n}, {R}({", ".join(P)})> func_{nm}(&{n}::{fnm}, {", ".join(fa)});'); descname[o['obj']]='func_'+nm
        else: skip['kind '+k]+=1; continue
        cnt+=1
    if not stat: continue
    tot+=cnt; report.append((cls,'ok',cnt,len(L)))
    # header text
    hs=src[hf]; nl='\r\n' if '\r\n' in hs else '\n'; ind='\t\t'
    if fields:
        p0=int(pad[2],16); p1=p0+int(pad[3],16); cur=p0; out=[]
        for off in sorted(fields):
            T,nme,s=fields[off]
            if off>cur: out.append(f'char unk_{cur:x}[0x{off-cur:x}];')
            out.append(f'{T} {nme};\t// +0x{off:x}'); cur=off+s
        if cur<p1 and 'SIZE OPEN' not in pad[0]: out.append(f'char unk_{cur:x}[0x{p1-cur:x}];')
        new=''.join(ind+x+nl for x in ['// Named from the reflection descriptors that bind them (offsets from the 2013 getters).']+out)
        hb2=hb.replace(pad[0],new).replace('\tprivate:'+nl+new,'\tpublic:'+nl+new)
    else: hb2=hb
    for a_,ln in expose:
        # keep the access of everything else and the line count
        acc=re.findall(r'\b(public|private|protected)\s*:',BL[hf][hi:hi+hb.index(ln)]); acc=acc[-1] if acc else 'private'
        if acc!='public': hb2=hb2.replace(ln,re.sub(r'^(\s*)(.*?\b'+a_+r'\s*;)',lambda m:f'{m[1]}public: {m[2]} {acc}:',ln),1)
    if decl: hb2=hb2.rstrip(' \t')+nl+'\tpublic:'+nl+''.join(ind+x+nl for x in decl)+'\t'
    edits_h[hf].append((hi,hj,hb2)); HI[hf]|=hinc
    I=''
    for x in sorted(incs):
        if '/reflection/' in x.lower(): continue
        r=re.sub(r'^.*Client/(?:App/include|Base/include|Network/include|Network)/','',x)
        if f'"{r}"'.lower() not in ct.lower(): I+=f'#include "{r}"\n'
    nss=ns.split('::'); body_c='\n// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are\n// the constructor arguments; signatures are the descriptors\' RTTI).\n'+I+''.join(f'namespace {x} {{ ' for x in nss).rstrip()+'\n'+'\n'.join(stat)+'\n\n'+'\n'.join(m+d for m,d in defn)+'}'*len(nss)+'\n'
    edits_c[cf].append(body_c)
for f,E in edits_h.items():
    t=src[f]
    for i,j,x in sorted(E,reverse=True): t=t[:i]+x+t[j:]
    add=''
    for x in sorted(HI[f]):
        r=re.sub(r'^.*Client/(?:App/include|Base/include|Network/include|Network)/','',x)
        if x!=f and '/'+r.split('/')[-1].lower() not in t.lower(): add+=f'#include "{r}"\n'
    if add:
        m=list(re.finditer(r'^#include[^\n]*\n',t,re.M)); k=m[-1].end() if m else 0
        t=t[:k]+add.replace('\n','\r\n' if '\r\n' in t else '\n')+t[k:]
    if write: open(f,'w',encoding='latin1',newline='').write(t)
for f,E in edits_c.items():
    t=src[f]; nl='\r\n' if '\r\n' in t else '\n'; t=t.rstrip()+nl+''.join(E).replace('\n',nl)
    if write: open(f,'w',encoding='latin1',newline='').write(t)
if write:
    for f in glob.glob(W+'Client/App/include/V8DataModel/*.h'):
        t=rd(f); t2=re.sub(r'^[ \t]*char unk_\w+\[0x\w+\];\t// SIZE OPEN\r?\n','',t,flags=re.M)
        if t!=t2: open(f,'w',encoding='latin1',newline='').write(t2)
print('generated',tot,'of',sum(map(len,by.values())),'files',len(edits_c)); print(skip.most_common(40)); print([r for r in report if r[1]!='ok'])
print(NF.most_common(40)); print('enums',dict(needenum)); json.dump(sorted(edits_c),open('/tmp/gen_files2.json','w'))
if not write and want and 'all' not in want: print(''.join(''.join(E) for E in edits_c.values())[:6000]); print([x[2][-1500:] for E in edits_h.values() for x in E][0] if edits_h else '')
