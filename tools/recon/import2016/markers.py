"""markers.py CFG.json : // STUB: markers for unmarked functions of the editable sources, from the oracle names of both exes"""
import re,sys,json,csv,collections
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
exec("def fns(t):"+open('/workspace/ogretools/adopt.py').read().split("def fns(t):")[1].split("cfg=json.load")[0].split("exec(open('/workspace/hand")[0]) if False else None
src=open('/workspace/ogretools/adopt.py').read(); exec(src[src.index("MK=re.compile"):src.index("STAT=re.compile")]); exec(src[src.index("def fns(t):"):src.index("exec(open('/workspace/hand/fold.py')")])
def split(s):
    out=[];d=0;q=''
    for ch in s:
        d+=(ch in '<(')-(ch in '>)')
        if ch==',' and d==0: out.append(q.strip()); q=''
        else: q+=ch
    return [x for x in out+[q.strip()] if x and x!='void']
def norm(p):
    p=re.sub(r'\b(class|struct|enum|const|RBX|G3D|boost|std|Network|HUMAN|DRAG|Reflection)\b(::)?','',p); p=p.replace('basic_string<char,char_traits<char>,allocator<char>>','string').replace('unsigned long','size_t').replace('unsigned int','size_t')
    p=re.sub(r'\b(\w+)\s*(=.*)?$',lambda m:m[1] if not re.search(r'[\s&*>]\s*$',p[:m.start()]) or not p[:m.start()].strip() else '',p) ; return re.sub(r'\s+','',p)
def load(T):
    d=collections.defaultdict(list)
    for r in csv.DictReader(open(f'/workspace/Project-OGRE/ida/exports/{T}-names.csv')):
        if r['kind']!='func': continue
        n=r['demangled'] or r['name']; m=re.search(r'([\w:]+(?:::~?\w+))\(',re.sub(r'`[^\']*\'','',n))
        if not m or '<' in m[1]: continue
        i=m.end()-1; d2=0
        for j in range(i,len(n)):
            d2+=(n[j]=='(')-(n[j]==')')
            if d2==0: break
        q=m[1].split('::')
        if len(q)<2: continue
        if '[D0' in n or 'thunk' in n.lower() or 'adjustor' in n.lower(): continue
        ps=split(n[i+1:j]); d[q[-2],q[-1],len(ps)].append((int(r['address'],16),[norm(x) for x in ps]))
    return d
N={T:load(T) for T in('PLAYER','STUDIO')}; c=json.load(open(av[1])); st=collections.Counter()
import glob
taken={T:set() for T in N}
for f in glob.glob(W+'Client/**/*.*',recursive=True):
    if f.endswith(('.h','.cpp')) and 'zz_hdr' not in f:
        for T,a in re.findall(r'// (?:FUNCTION|STUB|TEMPLATE|SYNTHETIC|LIBRARY): (PLAYER|STUDIO) 0x([0-9a-fA-F]+)',open(f,encoding='latin1').read()): taken[T].add(int(a,16))
for e in c['edit']:
    if not e.endswith('.cpp'): continue
    t=rd(W+e); F=fns(t); ins=[]
    for f in F:
        have={T for T in N if any(f': {T} ' in x for x in f['mk'])}
        q=f['name'].split('::')
        if len(q)<2: continue
        lines=[]
        for T in('PLAYER','STUDIO'):
            if T in have: continue
            v=[x for x in N[T].get((q[-2],q[-1],f['ar']),[]) if x[0] not in taken[T]]
            if len(v)>1:
                h=f['txt'][:f['txt'].find('{')]; i=h.index('(',h.index(q[-1])); ps=[norm(re.sub(r'\s*=.*','',x)) for x in split(h[i+1:h.rfind(')')])]
                w=[x for x in v if sum(a==b for a,b in zip(x[1],ps))==len(ps)]; v=w if len(w)==1 else v
            if len(v)==1: lines.append(f'// STUB: {T} 0x{v[0][0]:08x}'); taken[T].add(v[0][0]); st[T]+=1
        if lines:
            s=f['s']; b=f['txt']; m_=mask(b); k=len(b[:b.find('{')])-len(b[:b.find('{')].lstrip()); 
            # directly above the signature: after leading comments
            sig=re.search(r'\S',m_).start(); ls=t.rfind('\n',0,s+sig)+1; ind=re.match(r'[ \t]*',t[ls:])[0]
            ins.append((ls,''.join(ind+l+'\n' for l in lines)))
    for p,x in sorted(ins,reverse=True): t=t[:p]+x+t[p:]
    if ins: wr(W+e,t)
print(dict(st))
