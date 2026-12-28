"""sym.py addr... : nearest symbol in /tmp/studio.map"""
import sys,re,bisect,pickle,os
P='/tmp/studio.map.pkl'
if not os.path.exists(P) or os.path.getmtime(P)<os.path.getmtime('/tmp/studio.map'):
    S={}
    for l in open('/tmp/studio.map',errors='replace'):
        m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)?',l)
        if m: S.setdefault(int(m[2],16),(m[1],m[3] or ''))
    pickle.dump(sorted(S.items()),open(P,'wb'))
L=pickle.load(open(P,'rb')); K=[a for a,_ in L]
for x in sys.argv[1:]:
    a=int(x,16); i=bisect.bisect(K,a)-1; print(x,hex(a-K[i]) if i>=0 else '',L[i][1][0][:150],L[i][1][1])
