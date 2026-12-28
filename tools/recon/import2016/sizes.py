import json,re,csv,struct,pefile
from capstone import *
pe=pefile.PE('/workspace/Project-OGRE/bin/studio/RobloxStudioBeta.exe',fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase; M=bytes(pe.get_memory_mapped_image()); md=Cs(CS_ARCH_X86,CS_MODE_32); u=lambda a:struct.unpack_from('<I',M,a-B)[0]
# Creator vftables: slot 1/2 is create(); its class comes from RTTI  .?AVCreator@?$FactoryProduct@V<Class>@RBX@@...
S={}
F={int(r['address'],16):int(r['size']) for r in csv.DictReader(open('/workspace/Project-OGRE/ida/exports/STUDIO-functions.csv'))}
def pushes(a,dep=0):
    out=[]
    for i in md.disasm(M[a-B:a-B+min(F.get(a,0),400)],a):
        if i.mnemonic=='push' and re.fullmatch(r'0x[0-9a-f]+',i.op_str): out.append(int(i.op_str,16)); 
        if i.mnemonic=='call' and i.op_str.startswith('0x') and dep<2:
            v=int(i.op_str,16)
            if v in NEW and out: return out[-1]
            if v in F and F[v]<400:
                r=pushes(v,dep+1)
                if r: return r
    return None
N={int(r['address'],16):(r['demangled'] or r['name']) for r in csv.DictReader(open('/workspace/Project-OGRE/ida/exports/STUDIO-names.csv')) if r['kind']=='func'}
pe.parse_data_directories(directories=[1]); imp={i.address:(i.name or b'').decode() for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
NEW={a for a,n in N.items() if 'operator new' in n and 'operator new[]' not in n}
for m in re.finditer(rb'\.\?AVCreator@\?\$FactoryProduct@V(\w+)@(?:[^\0]*)\0',M):
    td=B+m.start()-8; p=struct.pack('<I',td); j=M.find(p)
    while j>=0:
        if j>=12 and u(B+j-12)==0:
            k=M.find(struct.pack('<I',B+j-12))
            if k>0:
                for sl in range(3):
                    f=u(B+k+4+4*sl)
                    if f in F:
                        r=pushes(f)
                        if r and 0x40<r<0x3000: S[m[1].decode()]=r
        j=M.find(p,j+1)
json.dump(S,open('/workspace/snap/sizes.json','w')); print(len(NEW),len(S)); print(' '.join(f'{k}:{v:x}' for k,v in sorted(S.items())))
