"""Adds args (stack dwords at the ctor), ctor ret size, GetSetImpl RTTI and writes after the ctor to desc_S.json -> desc_S2.json"""
import json,struct,pefile,re,sys
from unicorn import *; from unicorn.x86_const import *
from capstone import *
X='/workspace/Project-OGRE/bin/studio/RobloxStudioBeta.exe'
pe=pefile.PE(X,fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase; M=pe.get_memory_mapped_image(); N=len(M)
D=json.load(open('/workspace/snap/desc_S.json'))
md=Cs(CS_ARCH_X86,CS_MODE_32); u=lambda a:struct.unpack_from('<I',M,a-B)[0] if B<=a<B+N-4 else 0
pe.parse_data_directories(directories=[1]); imp={i.address:(i.name or b'').decode() for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
def rtti(v):
    c=u(v-4); d=u(c+12) if B<c<B+N-20 else 0
    if not B<d<B+N-300: return None
    s=M[d+8-B:d+8-B+1500].split(b'\0')[0]
    return s.decode('latin1') if s.startswith(b'.?A') else None
import csv
fs={int(r['address'],16):int(r['size']) for r in csv.DictReader(open('/workspace/Project-OGRE/ida/exports/STUDIO-functions.csv'))}
cc={}
def look(f,dep=0):
    if f in cc: return cc[f]
    g=None;ret=None;cs=[]
    for i in md.disasm(M[f-B:f-B+min(fs.get(f,200),700)],f):
        m=re.search(r', (0x[0-9a-f]{6,})$',i.op_str)
        if i.mnemonic=='mov' and m:
            x=rtti(int(m[1],16))
            if x and 'GetSetImpl' in x: g=x
        if i.mnemonic=='ret': ret=int(i.op_str or '0',0)
        if i.mnemonic=='call' and i.op_str.startswith('0x'): cs.append(int(i.op_str,16))
    if g is None and dep<2:
        for c in cs[:8]:
            if fs.get(c,9999)<250:
                g=look(c,dep+1)[0]
                if g: break
    cc[f]=(g,ret); return cc[f]
mu=Uc(UC_ARCH_X86,UC_MODE_32); mu.mem_map(B,(N+0xfffff)&~0xfffff); mu.mem_write(B,bytes(M)); mu.mem_map(0x10000000,0x100000); mu.mem_map(0,0x1000)
bad=0
for o in D:
    sp=0x10080000; mu.mem_write(sp-0x800,b'\xcc'*0x1000); mu.reg_write(UC_X86_REG_ESP,sp); st={}; objs={}
    def hook(uc,a,s,_):
        if a==o['ctor']: st['sp']=uc.reg_read(UC_X86_REG_ESP); uc.emu_stop(); return
        if M[a-B:a-B+2]==b'\xff\x15':
            n=imp.get(u(a+2),''); e=uc.reg_read(UC_X86_REG_ESP); cx=uc.reg_read(UC_X86_REG_ECX)
            if n.startswith('??0?$basic_string') and 'PBD' in n: objs[cx]=struct.unpack('<I',uc.mem_read(e,4))[0]; uc.reg_write(UC_X86_REG_ESP,e+4); uc.reg_write(UC_X86_REG_EAX,cx)
            uc.reg_write(UC_X86_REG_EIP,a+6)
    h=mu.hook_add(UC_HOOK_CODE,hook)
    try: mu.emu_start(o['init'],o['init']+o['size'],count=600)
    except UcError as e: st['err']=str(e)
    mu.hook_del(h); g,ret=look(o['ctor']); o['getset']=g; o['ret']=ret
    if 'sp' in st and ret is not None:
        n=max(ret//4,1); o['args']=list(struct.unpack(f'<{n}I',mu.mem_read(st['sp']+4,4*n)))
        o['strobj']={str((k-st['sp']-4)//4):v for k,v in objs.items()}
    else: bad+=1; o['args']=None
    post=[];seen=False
    for i in md.disasm(M[o['init']-B:o['init']-B+o['size']],o['init']):
        if i.mnemonic=='call' and i.op_str==hex(o['ctor']): seen=True
        elif seen and i.mnemonic=='mov' and i.op_str.startswith('dword ptr [0x'):
            m=re.match(r'dword ptr \[(0x\w+)\], (\w+)',i.op_str); post.append((int(m[1],16)-o['obj'],m[2]))
    o['post']=post
def st_(a):
    if not B<=a<B+N-300: return None
    s=M[a-B:a-B+300].split(b'\0')[0]
    return s.decode('latin1') if re.fullmatch(rb'[ -~]*',s) else None
for o in D:
    if o['args']: o['argstr']=[st_(a) if a>0xb4e000 else None for a in o['args']]; o['strobjs']={k:st_(v) for k,v in o['strobj'].items()}
json.dump(D,open('/workspace/snap/desc_S2.json','w')); print(len(D),'bad',bad,'with getset',sum(1 for o in D if o['getset']))
