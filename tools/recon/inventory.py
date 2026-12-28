"""inventory.py P|S : every reflection descriptor initializer decoded -> /workspace/snap/desc_<T>.json"""
import sys,csv,re,struct,json,collections,pefile
from capstone import *
T=sys.argv[1]; R='/workspace/Project-OGRE/'; t={'P':'PLAYER','S':'STUDIO'}[T]
X=R+{'S':'bin/studio/RobloxStudioBeta.exe','P':'bin/player_1023/RobloxPlayerBeta.exe'}[T]
pe=pefile.PE(X,fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase; M=pe.get_memory_mapped_image(); N=len(M)
u=lambda a:struct.unpack_from('<I',M,a-B)[0] if B<=a<B+N-4 else 0
fs={int(r['address'],16):(int(r['size']),r['name']) for r in csv.DictReader(open(R+f'ida/exports/{t}-functions.csv'))}
txt=[s for s in pe.sections if s.Name.startswith(b'.text')][0]; TL,TH=B+txt.VirtualAddress,B+txt.VirtualAddress+txt.Misc_VirtualSize
md=Cs(CS_ARCH_X86,CS_MODE_32)
def st(a):
    if not TH<=a<B+N-300: return None
    s=M[a-B:a-B+300].split(b'\0')[0]
    try: s=s.decode('ascii')
    except: return None
    return s if s=='' or re.fullmatch(r'[ -~]+',s) else None
def rtti(v):
    c=u(v-4)
    if not TH<=c<B+N-20: return None
    d=u(c+12); s=st(d+8) if d else None
    return s if s and s.startswith('.?A') else None
cache={}
def ctor(f,dep=0):
    if f in cache: return cache[f]
    cache[f]=None; r=None; sz=fs.get(f,(200,))[0]
    for i in md.disasm(M[f-B:f-B+min(sz,600)],f):
        m=re.match(r'dword ptr \[e\w\w\], (0x[0-9a-f]+)$',i.op_str)
        if i.mnemonic=='mov' and m:
            x=rtti(int(m[1],16))
            if x and 'Reflection' in x: r=x       # last vftable stored is the most derived
        if i.mnemonic=='call' and r is None and dep<2 and i.op_str.startswith('0x'):
            pass
    cache[f]=r; return r
out=[]
lo=0xa5b000 if T=='P' else 0xb06000
for f in sorted(fs):
    if not lo<=f<TH: continue
    L=list(md.disasm(M[f-B:f-B+fs[f][0]],f))
    if len(L)<6 or len(L)>90: continue
    S=[];P=[];K=[];C=[];g=None;last=None
    for i in L:
        if i.mnemonic=='call' and i.op_str.startswith('0x'): C.append((int(i.op_str,16),last)); continue
        for h in re.findall(r'(?<![\w+])(0x[0-9a-f]+|\b\d+)$',i.op_str):
            v=int(h,0)
            if i.mnemonic in('push','mov') and '[' not in i.op_str.split(',')[-1]:
                if TL<=v<TH: P.append(v)
                elif st(v) and len(st(v))>0 and i.mnemonic!='x' and not i.op_str.startswith('ecx'): S.append(st(v))
                elif v==0 or v<0x10000: K.append(v)
                if i.op_str.startswith('ecx') and v>=TH: last=v
    for c,ecx in C:
        ty=ctor(c)
        if ty and ecx: out.append(dict(init=f,size=fs[f][0],ctor=c,type=ty,obj=ecx,strs=S[::-1],funcs=[p for p in P if p in fs and p<lo],imm=K)); break
json.dump(out,open(f'/workspace/snap/desc_{T}.json','w'))
print(T,len(out)); print(collections.Counter(re.match(r'\.\?AV\?\$(\w+)',o['type'])[1] if re.match(r'\.\?AV\?\$(\w+)',o['type']) else o['type'][:40] for o in out))
