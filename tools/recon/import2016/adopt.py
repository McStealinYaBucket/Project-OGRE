"""adopt.py CFG.json dir/Name[:HeaderDir/Header] ... : replace our partial class by the 2016 one in 2013 idiom, keeping our exact functions, markers, descriptors and fast variables."""
import re,sys,json,os,glob
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
n=collections.Counter(); exec(open('/workspace/ogretools/to2013.py').read().split('n=collections.Counter()\n')[1].split('for e in c')[0])
A=W+'Client/App/'; I=A+'include/'; R='/workspace/ref2016/App/'
RC={f[len(R):].lower():f for f in glob.glob(R+'**/*.cpp',recursive=True)}; RH={f[len(R+'include/'):].lower():f for f in glob.glob(R+'include/**/*.h',recursive=True)}
RH['v8datamodel/contentfilter.h']=RH['util/contentfilter.h']; RC['v8datamodel/contentfilter.cpp']=RC['util/contentfilter.cpp']; RH['v8datamodel/humanoid.h']=RH['humanoid/humanoid.h']; RH['v8datamodel/changehistoryservice.h']=RH['v8datamodel/changehistory.h']; RC['v8datamodel/changehistoryservice.cpp']=RC['v8datamodel/changehistory.cpp']
D=json.load(open('/workspace/snap/desc_S2.json')); S13={}
for o in D:
    m=re.search(r'@V(\w+)@(?:\w+@)*RBX@@',o['type'])
    if m and o['strs']: S13.setdefault(m[1],set()).add(o['strs'][0])
MK=re.compile(r'^[ \t]*// (?:FUNCTION|STUB): (?:PLAYER|STUDIO) 0x[0-9a-fA-F]+[^\n]*$')
STAT=re.compile(r'(?m)^[ \t]*(?:static[ \t]+)?(?:const[ \t]+)?(?:RBX::)?(?:Reflection::)?(?:\w*Desc|\w*Descriptor|BoundProp)<[^;{}]*?>\s*(?:\w+::)*(\w+)\s*\([^;]*?"([^"]*)"[^;]*;[^\n]*\n')
def fns(t):
    """[(name, arity, start incl. comment lines directly above, end, header text, marker lines, body)]"""
    m,nodes,stm=parse(t); out=[]
    for k,a,o,c,d in nodes:
        if k!='fn': continue
        q=re.search(r'((?:[\w]+(?:<[^(){};]*?>)?::)*(?:~?\w+|operator\s*[^\s(]+))\s*\(',m[a:o])
        if not q: continue
        d2=0;i=a+q.end()-1; ar=1; j=i; cur=''
        while j<o:
            if m[j] in '(<[': d2+=1
            elif m[j] in ')>]': d2-=1
            if d2==0 and m[j]==')': break
            if m[j]==',' and d2==1: ar+=1
            if d2>=1 and j>i: cur+=m[j]
            j+=1
        if not cur.strip() or cur.strip()=='void': ar=0
        s=a+len(t[a:o])-len(t[a:o].lstrip())
        mk=[l.strip() for l in t[a:o].split('\n') if MK.match(l)]
        out.append(dict(name=re.sub(r'<.*>','',q[1]) if 'EnumDesc' not in q[1] else q[1],ar=ar,s=s,e=c+1,mk=mk,txt=t[s:c+1],body=t[o:c+1]))
    return out
exec(open('/workspace/hand/fold.py').read())
cfg=json.load(open(av[1])) if os.path.exists(av[1]) else {'src':[],'edit':[]}; rep=[]
for arg in av[2:]:
    cp,_,hp=arg.partition(':'); rc=RC.get(cp.lower()+'.cpp'); d,b=cp.split('/')
    hp=hp or {'v8datamodel':'V8DataModel','v8world':'V8World','v8kernel':'V8Kernel','v8tree':'V8Tree','util':'Util','script':'script','humanoid':'humanoid','gui':'Gui','tool':'Tool'}[d.lower()]+'/'+b
    rh=RH.get(hp.lower()+'.h'); oc=A+cp+'.cpp'; oh=I+hp+'.h'
    if not rc or not rh: rep.append((cp,'no 2016',bool(rc),bool(rh))); continue
    # ---- header
    H=conv(rd(rh),rh); O=rd(oh) if os.path.exists(oh) else ''
    fold=FOLD.get(b,[]) if d.lower()=='v8datamodel' else []
    for x in fold:
        p=I+'V8DataModel/'+x+'.h'
        if os.path.exists(p): O+='\n'+rd(p); wr(p,f'// V8DataModel/{x}.h: this class is in V8DataModel/{b}.h, as in 2016 (wave 25).\n#pragma once\n#include "V8DataModel/{b}.h"\n')
    om=mask(O)
    cls=[m[1] for m in re.finditer(r'^[ \t]*class\s+(?:RBX\w+\s+)?(\w+)\b(?!\s*[;<>])[^;{]*\{',mask(H),re.M)]
    for m in re.finditer(r'(?m)((?:^[ \t]*// (?:VTABLE|SIZE)[^\n]*\n)+)[ \t]*class\s+(?:RBX\w+\s+)?(\w+)',O):
        H=re.sub(r'(?m)^([ \t]*class\s+(?:RBX\w+\s+)?'+m[2]+r'\b(?!\s*[;<>]))',lambda q:m[1]+q[1],H,1)
    tail=''.join(m[0] for m in re.finditer(r'(?m)^[ \t]*// (?:TEMPLATE|SYNTHETIC|LIBRARY): [^\n]*\n(?:[ \t]*// (?:TEMPLATE|SYNTHETIC|LIBRARY): [^\n]*\n)*[ \t]*//[ \t]*[^\s/][^\n]*\n',O))
    for f in fns(O):  # marked inline members
        if not f['mk'] or not any('FUNCTION' in x for x in f['mk']): continue
        g=[x for x in fns(H) if x['name'].split('::')[-1]==f['name'].split('::')[-1] and x['ar']==f['ar']]
        if len(g)==1: H=H[:g[0]['s']]+'\n\t\t'.join(f['mk'])+'\n\t\t'+(f['txt'].split('\n',f['txt'][:f['txt'].find('{')].count('// '))[-1] if False else H[g[0]['s']:g[0]['e']])+H[g[0]['e']:]; n['inline markers']+=1
    if tail: H=H.rstrip()+'\n\n// Template copies 2013 emitted for this class (kept from the earlier waves).\n// clang-format off\n'+tail+'// clang-format on\n'
    H=f'/* {os.path.basename(oh)} -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */\n'+H
    # ---- source
    C=conv(rd(rc),rc); OC=rd(oc) if os.path.exists(oc) else ''
    for x in fold:
        p=A+'v8datamodel/'+x+'.cpp'
        if os.path.exists(p):
            OC+='\n'+rd(p); os.remove(p); e_=p[len(W):]
            for k_ in('src','edit'): cfg[k_]=[q for q in cfg[k_] if q!=e_]
    of=fns(OC)
    ours13=[m for m in STAT.finditer(OC)]; oursn={m[2] for m in ours13}; names={m[1] for m in ours13}
    C=STAT.sub(lambda m:'' ,C)   # 2016's own descriptors: ours come from the exe
    C=re.sub(r'(?m)^[ \t]*(?:RBX_REGISTER_\w+|REFLECTION_(?:BEGIN|END)|(?:DYNAMIC_|SYNCHRONIZED_)?(?:FAST|LOG)\w*VARIABLE|FASTFLAGVARIABLE)\s*\([^\n]*\n','',C)
    keep=[]; used=set()
    cf=fns(C); reps=[]
    for f in of:
        g=[x for x in cf if x['name'].split('::')[-2:]==f['name'].split('::')[-2:] and x['ar']==f['ar']]
        exact=any('FUNCTION' in x for x in f['mk'])
        if len(g)==1 or (g and exact):
            g=g[0]
            if id(g) in used: continue
            used.add(id(g))
            if exact: reps.append((g['s'],g['e'],f['txt'] if f['mk'] and f['mk'][0] in f['txt'] else '\n'.join(f['mk'])+'\n'+f['txt'])); n['kept exact']+=1
            else:
                mk='\n'.join(f['mk'])+'\n' if f['mk'] else ''; reps.append((g['s'],g['e'],mk+C[g['s']:g['e']])); n['from 2016']+=1
        else: keep.append(f); n['ours only']+=1
    n['new 2016 functions']+=len(cf)-len(used)
    for a,b_,x in sorted(reps,reverse=True): C=C[:a]+x+C[b_:]
    # what else ours has at namespace level
    fast=[l for l in OC.split('\n') if re.match(r'\s*(?:DYNAMIC_|SYNCHRONIZED_)?(?:FAST|LOG)\w*VARIABLE\w*\s*\(',l)]
    regs=[l.strip() for l in OC.split('\n') if re.match(r'\s*template<> (?:Enum|Type)Registrar<',l)]
    strs=[m[0].strip() for m in re.finditer(r'(?m)^[ \t]*(?:extern )?const char\s*\*\s*const s\w+\s*=\s*"[^"]*";[^\n]*',OC) if not re.search(r'\b'+re.search(r'const (s\w+)\s*=',m[0])[1]+r'\s*=',C)]
    incs=[l for l in OC.split('\n') if re.match(r'\s*#\s*include',l) and l.strip().lower() not in C.lower() and 'stdafx' not in l]
    ns='namespace RBX {\n'
    pre='\n'.join(incs)+'\n#include "decomp.h"\n'+('#include "FastLog.h"\n' if fast else '')+'\n'.join(fast)+'\n\n// Reflection descriptors, from the 2013 initializers\n'+ns+''.join(x+'\n' for x in dict.fromkeys(strs))+''.join(m[0].lstrip() for m in ours13)+'}\n'
    k=[m.end() for m in re.finditer(r'(?m)^[ \t]*#[ \t]*include[^\n]*\n',C)]
    # after the last include that precedes the first function
    ff=min([x['s'] for x in fns(C)] or [len(C)]); k=[x for x in k if x<=ff]; k=k[-1] if k else 0
    # stay outside an open namespace or #if
    C=C[:k]+pre+C[k:]
    refd=set(re.findall(r'&\w+::(\w+)',''.join(m[0] for m in ours13)))
    extra=[f for f in keep if any('FUNCTION' in x for x in f['mk']) or f['name'].split('::')[-1] in refd or 'EnumDesc' in f['name'] or 'getSingleton' in f['name']]
    n['ours appended']+=len(extra)
    refl=[f for f in extra if 'EnumDesc' in f['name'] or 'getSingleton' in f['name']]; oth=[f for f in extra if f not in refl]
    fx=lambda f:(f['txt'] if (f['mk'] and f['mk'][0] in f['txt']) or not f['mk'] else '\n'.join(f['mk'])+'\n'+f['txt'])
    # template<> lines sit above the text fns() cut
    if oth: C=C.rstrip()+'\n\n// Ours only (not in the 2016 file)\n'+ns+'\n\n'.join(fx(f) for f in oth)+'\n}\n'
    if refl or regs: C=C.rstrip()+'\n\n#include "reflection/EnumConverter.h"\nnamespace RBX { namespace Reflection {\n'+'\n\n'.join(('' if fx(f).lstrip().startswith('template') or 'template<>' in fx(f)[:200] else 'template<>\n')+fx(f) for f in refl)+'\n'+'\n'.join(regs)+'\n} }\n'
    C=f'/* {os.path.basename(oc)} -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */\n'+C
    # methods the descriptors bind and the kept bodies define, absent from the 2016 class
    hf=set(re.findall(r'\w+',mask(H))); decl=[]
    for f in oth:
        nm=f['name'].split('::')
        if len(nm)<2 or nm[-1] in hf or nm[-2] not in cls: continue
        sg=re.sub(r'(?m)^\s*//[^\n]*\n?','',f['txt'][:f['txt'].find('{')]).strip(); sg=re.sub(r'\b(?:\w+::)*'+nm[-2]+r'::(?='+re.escape(nm[-1])+r'\s*\()','',sg,1); sg=re.sub(r'\)\s*:.*$',')',sg,flags=re.S)
        decl.append((nm[-2],'\t\t'+' '.join(sg.split())+';'))
    for c_ in dict.fromkeys(x for x,_ in decl):
        m,nodes,stm=parse(H); q=[x for x in nodes if x[0]=='cls' and re.search(r'\bclass\s+(?:RBX\w+\s+)?'+c_+r'\b',m[x[1]:x[2]])]
        if q: z=q[0][3]; H=H[:z].rstrip(' \t')+'\n\tpublic:	// 2013 has these too\n'+'\n'.join(l for x,l in decl if x==c_)+'\n\t'+H[z:]
    wr(oh,H); wr(oc,C)
    for p in(oh,oc):
        e=p[len(W):]
        if e not in cfg['edit']: cfg['edit'].append(e)
    if oc[len(W):] not in cfg['src']: cfg['src'].append(oc[len(W):])
    rep.append((cp,'ok'))
json.dump(cfg,open(av[1],'w')); print(dict(n)); print([r for r in rep if r[1]!='ok'],sum(r[1]=='ok' for r in rep))
