"""retry.py CFG.json : put the pristine 2016 body back in every function repair stubbed (headers have settled since), so the next repair run keeps what compiles now"""
import re,sys,json,os
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
s_=open('/workspace/ogretools/adopt.py').read(); exec(s_[s_.index("MK=re.compile"):s_.index("STAT=")]); exec(s_[s_.index("def fns(t):"):s_.index("exec(open('/workspace/hand/fold.py')")])
KN=set((a,b) for a,b,k in json.load(open('/tmp/stubs.json')) if k) if os.environ.get('KNOWN') else None
c=json.load(open(av[1])); n=collections.Counter()
for e in c['src']:
    q='/workspace/pristine/'+e[len('Client/'):]
    if not os.path.exists(q): n['no pristine']+=1; continue
    t=rd(W+e); p=rd(q); P=collections.defaultdict(list)
    for f in fns(p): P[(f['name'].split('::')[-2:].__str__(),f['ar'])].append(f)
    T=collections.defaultdict(list)
    for f in fns(t): T[(f['name'].split('::')[-2:].__str__(),f['ar'])].append(f)
    R=[]
    for k,v in T.items():
        if len(v)!=len(P.get(k,[])): continue
        for f,g in zip(v,P[k]):
            if re.search(r'STUB\(0x7d',f['body']) and 'STUB(0x7d' not in g['body'] and (KN is None or (e.split('/')[-1],f['name']) in KN): R.append((f['s'],f['e'],g['txt'])); n['restored']+=1
    for a,b,x in sorted(R,reverse=True): t=t[:a]+x+t[b:]
    if R: wr(W+e,t)
print(dict(n))
