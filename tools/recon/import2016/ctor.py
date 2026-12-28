"""ctor.py Class... : STUDIO functions that store the class's own vftables; dumps the member initialisation of the constructor"""
import sys,re,struct,csv,subprocess
sys.argv,av=['x'],sys.argv; exec(open('/workspace/ogretools/sizes.py').read().split("# Creator vftables")[0])
FN={int(r['address'],16):int(r['size']) for r in csv.DictReader(open('/workspace/Project-OGRE/ida/exports/STUDIO-functions.csv'))}; import bisect; K=sorted(FN)
def owner(a):
    i=bisect.bisect(K,a)-1; return K[i] if i>=0 and K[i]<=a<K[i]+FN[K[i]] else None
for c in av[1:]:
    vt=set()
    for ns in(b'@RBX@@',b'@Network@RBX@@',b'@Reflection@RBX@@',b'@@'):
        i=M.find(b'.?AV'+c.encode()+ns+b'\0')
        if i<0: continue
        td=B+i-8; p=struct.pack('<I',td); j=M.find(p)
        while j>=0:
            if j>=12 and u(B+j-12)==0:
                q=struct.pack('<I',B+j-12); k=M.find(q)
                while k>=0: vt.add(B+k+4); k=M.find(q,k+1)
            j=M.find(p,j+1)
        break
    F={}
    for v in vt:
        p=struct.pack('<I',v); j=M.find(p,0x1000)
        while j>=0:
            o=owner(B+j)
            if o: F[o]=F.get(o,0)+1
            j=M.find(p,j+1)
    print('##',c,[(hex(f),FN[f],n) for f,n in sorted(F.items(),key=lambda x:-FN[x[0]])])
    if not F: continue
    def isd(f):
        t=subprocess.run(['/workspace/Project-OGRE/toolchain/venv/bin/python','/workspace/ogretools/ogredis.py','S',hex(f)],capture_output=True,text=True).stdout; return t
    best=None
    for f in sorted(F,key=lambda x:-FN[x]):
        t=isd(f); s=len(re.findall(r'mov\w*\s+[bdq]:\[e[sdb][ixp]\+0x[0-9a-f]+\],',t))
        if best is None or s>best[0]: best=(s,f,t)
    print(hex(best[1])); print('\n'.join(l[7:110] for l in best[2].split('\n') if not re.search(r'\bpush\b|fs:|\[esp|\bpop\b|test |cmp |\bje\b|\bjmp\b',l)))
