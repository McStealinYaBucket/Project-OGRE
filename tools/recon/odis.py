"""odis.py [-p] [-n N] [-x] addr... : disassemble 2013 functions with names, strings, floats. -x lists xrefs. -p PLAYER."""
import sys,os,struct,csv,bisect,re,pickle
sys.path=[p for p in sys.path if p not in('/workspace/ogretools','')]
import pefile,capstone
R='/workspace/Project-OGRE/'
def load(T):
    c=f'/workspace/ogretools/{T}.pkl'
    if os.path.exists(c): return pickle.load(open(c,'rb'))
    exe=R+('bin/studio/RobloxStudioBeta.exe' if T=='STUDIO' else 'bin/player_1023/RobloxPlayerBeta.exe')
    pe=pefile.PE(exe); B=pe.OPTIONAL_HEADER.ImageBase; M=bytes(pe.get_memory_mapped_image())
    secs=[(s.Name.rstrip(b'\0').decode(),B+s.VirtualAddress,s.Misc_VirtualSize) for s in pe.sections]
    N={}
    for d in getattr(pe,'DIRECTORY_ENTRY_IMPORT',[]):
        for i in d.imports: N[i.address]='imp:'+(i.name or b'?').decode()
    F={}
    for r in csv.reader(open(R+f'ida/exports/{T}-functions.csv',errors='replace')):
        try: F[int(r[0],16)]=(int(r[1]),r[3])
        except Exception: pass
    for r in csv.reader(open(R+f'ida/exports/{T}-names.csv',errors='replace')):
        try: a=int(r[0],16); N.setdefault(a,r[2] or r[1])
        except Exception: pass
    # our own markers win: file and next code line
    mk={}
    for root,_,fs in os.walk(R+'Client'):
        for f in fs:
            if not f.endswith(('.h','.cpp','.inl')): continue
            L=open(os.path.join(root,f),encoding='latin1').read().split('\n')
            for i,l in enumerate(L):
                m=re.match(r'\s*// (FUNCTION|STUB|TEMPLATE|SYNTHETIC|LIBRARY): (\w+) (0x[0-9a-f]+)',l)
                if m and m[2]==T:
                    j=i+1
                    while j<len(L) and L[j].strip().startswith('//') and re.match(r'\s*// (FUNCTION|STUB|TEMPLATE|SYNTHETIC|LIBRARY):',L[j]): j+=1
                    mk[int(m[3],16)]=(m[1],os.path.join(root,f)[len(R):],j+1,L[j].strip() if j<len(L) else '')
    d=dict(B=B,M=M,secs=secs,N=N,F=F,mk=mk); pickle.dump(d,open(c,'wb')); return d
class Img:
    def __init__(s,T):
        s.__dict__.update(load(T)); s.K=sorted(s.F); s.T=T
        t=[x for x in s.secs if x[0]=='.text'][0]; s.t0,s.t1=t[1],t[1]+t[2]
    def fn(s,a):
        i=bisect.bisect_right(s.K,a)-1; k=s.K[i]; return k if a<k+max(s.F[k][0],1) else None
    def name(s,a):
        k=(' {'+s.mk[a][0][0]+'}') if a in s.mk else ''
        if a in s.N and not re.match(r'(sub_|nullsub)',s.N[a]): return s.N[a][:140]+k
        if a in s.mk: return s.mk[a][3][:110]+k
        if a in s.F: return s.F[a][1]
    def b(s,a,n): return s.M[a-s.B:a-s.B+n]
    def desc(s,a):
        n=s.name(a)
        if n and not re.match(r'(a[A-Z]|flt_|dbl_|dword_|byte_|unk_|off_|stru_|xmm)',n): return n
        if s.t1<=a<s.B+len(s.M)-8:
            b=s.b(a,200); z=b.find(b'\0')
            if z>1 and all(32<=c<127 or c in(9,10,13) for c in b[:z]): return repr(b[:z].decode())
            f=struct.unpack('<f',b[:4])[0]; dd=struct.unpack('<d',b[:8])[0]
            return (n or '')+f' f={f:.6g} d={dd:.6g}'
        return n
def main():
    A=sys.argv[1:]; T='STUDIO'; n=400; x=0; L=[]
    while A:
        a=A.pop(0)
        if a=='-p': T='PLAYER'
        elif a=='-n': n=int(A.pop(0))
        elif a=='-x': x=1
        else: L.append(int(a,16))
    I=Img(T); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
    if x:
        for a in L:
            print(f'xrefs to {a:#x} {I.desc(a)}'); 
            p=struct.pack('<I',a); j=I.M.find(p)
            while j>=0:
                q=I.B+j; f=I.fn(q) if I.t0<=q<I.t1 else None
                print(f'  {q:#x} imm in {f:#x} {I.name(f)}' if f else f'  {q:#x} data'); j=I.M.find(p,j+1)
            o=I.t0-I.B
            for op in(b'\xe8',b'\xe9'):
                j=I.M.find(op,o,I.t1-I.B)
                while j>=0:
                    if I.B+j+5+struct.unpack('<i',I.M[j+1:j+5])[0]==a:
                        f=I.fn(I.B+j); print(f"  {I.B+j:#x} {'call' if op==bytes([0xe8]) else 'jmp'} in {f and hex(f)} {f and I.name(f)}")
                    j=I.M.find(op,j+1,I.t1-I.B)
        return
    for a in L:
        sz=I.F.get(a,(400,))[0]; print(f'--- {T} {a:#010x} size {sz} {I.name(a)} {I.mk.get(a,("","","",""))[1:3]}'); k=0
        for i in md.disasm(I.b(a,sz),a):
            c=''
            for m in re.findall(r'0x[0-9a-f]{6,8}',i.op_str):
                v=int(m,16)
                if I.t0<=v<I.B+len(I.M): c+=' ; '+str(I.desc(v))
            print(f'{i.address:#x} {i.mnemonic} {i.op_str}{c[:170]}'); k+=1
            if k>=n: break
if __name__=='__main__': main()
