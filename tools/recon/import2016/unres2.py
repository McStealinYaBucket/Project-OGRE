"""unres2.py BUILD : RBX/shell externals no object of the link defines"""
import sys,struct,glob,collections
D=set(); U=collections.defaultdict(set)
for f in glob.glob(sys.argv[1]+'/CMakeFiles/*.dir/**/*.obj',recursive=True):
    if '/player' in f or 'zz_hdr' in f: continue
    fh=open(f,'rb'); b=fh.read(20); mach,ns,ts,ps,n,oh,ch=struct.unpack('<HHIIIHH',b); sz=18
    if mach==0 and ns==0xffff: b+=fh.read(36); ps,n=struct.unpack_from('<II',b,48); sz=20
    if n>3000000 or ps==0: continue
    fh.seek(ps); S=fh.read(n*sz); T=fh.read(); i=0
    while i<n:
        e=S[i*sz:(i+1)*sz]; v,sec,ty,cl,aux=struct.unpack_from('<IhHBB' if sz==18 else '<IiHBB',e,8)
        if cl in(2,105):
            nm=(e[:8].rstrip(b'\0') if e[:4]!=b'\0\0\0\0' else T[struct.unpack_from('<I',e,4)[0]:struct.unpack_from('<I',e,4)[0]+900].split(b'\0',1)[0]).decode('latin1')
            if sec!=0 or v!=0 or cl==105: D.add(nm)
            else: U[nm].add(f.split('/')[-1][:-4])
        i+=1+aux
R={k:v for k,v in U.items() if k not in D and not k.startswith('__imp_') and ('RBX' in k or '@@' in k) and not k.startswith('??_7type') and 'std@@' not in k[-60:]}
print(len(R))
for k,v in sorted(R.items(),key=lambda x:-len(x[1])): print(k[:230],sorted(v)[:3])
