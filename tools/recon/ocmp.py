"""ocmp.py [-p] [-d ADDR] [-q] [-n] file.cpp... : compile alone (own .obj, no ninja lock) and compare every marked function
with the 2013 bytes, relocations masked. -d prints one function's diff. -n skips the compile. -p PLAYER (default STUDIO).
Prints: % ADDRESS size ours/theirs symbol. 100 = identical instructions with masked operands (same thing reccmp calls exact, except callee names)."""
import sys,os,re,struct,subprocess,difflib,hashlib
sys.path=[p for p in sys.path if p not in('/workspace/ogretools','')]
import capstone
sys.path.append('/workspace/ogretools'); from odis import Img
R='/workspace/Project-OGRE'; os.chdir(R)
def compile_(src,T):
    B='build-studio' if T=='STUDIO' else 'build'
    c=None
    for l in subprocess.run(['ninja','-C',B,'-t','commands'],capture_output=True,text=True).stdout.split('\n') if not os.path.exists(f'/tmp/cmds-{T}') else open(f'/tmp/cmds-{T}').read().split('\n'):
        if l.endswith(' -c '+R+'/'+src) or (' '+R+'/'+src) in l and ' /c ' in l or l.endswith(R+'/'+src): c=l
    if not c: sys.exit('no compile command for '+src+' (refresh: rm /tmp/cmds-*; ninja -C build-studio -t commands > /tmp/cmds-STUDIO)')
    o='/workspace/ogretools/obj/'+T+'-'+hashlib.md5(src.encode()).hexdigest()[:8]+'.obj'; os.makedirs(os.path.dirname(o),exist_ok=True)
    c=re.sub(r'/Fo\S+','/Fo'+o,c); c=re.sub(r'/Fd\S+','/Fd'+o[:-4]+'.pdb',c); c=c.replace(' /GL ',' ').replace(' /GL ',' ').replace('/showIncludes','')
    return c,o,B
def objfns(p):
    d=open(p,'rb').read(); mach,ns,_,sp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+nsym*18
    def nm(r):
        if r[:4]==b'\0\0\0\0':
            o=struct.unpack('<I',r[4:])[0]+st; return d[o:d.index(b'\0',o)].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    S=[]
    for i in range(ns):
        h=struct.unpack_from('<8sIIIIIIHHI',d,20+opt+40*i); S.append(h)
    syms=[];i=0
    while i<nsym:
        r=d[sp+18*i:sp+18*i+18]; n=nm(r[:8]); v,sec,ty,cl,ax=struct.unpack('<IhHBB',r[8:]); syms.append((i,n,v,sec,ty,cl)); i+=1+ax
    byidx={s[0]:s[1] for s in syms}; F={}
    for idx,n,v,sec,ty,cl in syms:
        if sec>0 and ty==0x20 and not n.startswith('__catch$'):
            h=S[sec-1]; nx=[x[2] for x in syms if x[3]==sec and x[2]>v and x[4]==0x20 and not x[1].startswith(('__catch$','__unwind','$'))]; e=min(nx) if nx else h[3]
            raw=d[h[4]+v:h[4]+e]; nr=h[7]; rel={}
            for k in range(nr):
                a,si,rt=struct.unpack_from('<IIH',d,h[5]+10*k)
                if v<=a<e: rel[a-v]=(byidx.get(si,'?'),rt)
            F[n]=(raw,rel)
    return F
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def norm_o(raw,rel):
    out=[]
    for i in md.disasm(raw,0):
        r=[rel[k] for k in range(i.address,i.address+i.size) if k in rel]; s=i.op_str
        if r and i.mnemonic in('call','jmp') and '[' not in s: s='@'
        elif r:
            ks=[k-i.address for k in range(i.address,i.address+i.size) if k in rel]; e=i.encoding
            for k in ks:
                if e.disp_offset==k: s=re.sub(r'\[([^\]]*?)(?:(?: [+-] )?(?:0x[0-9a-f]+|\b\d+))?\]',lambda m:'['+(m[1]+' + @' if m[1] else '@')+']',s,count=1)
                else: s=re.sub(r'(?:0x[0-9a-f]+|(?<!\w)\d+)$','@',s)
        elif i.mnemonic[0]=='j' and s.startswith('0x'): s='L'+format(int(s,16)-i.address,'d') if 0 else 'L'
        out.append((i.mnemonic+' '+s,i.address,r[0][0] if r else ''))
    while out and out[-1][0].split()[0] in('int3','nop'): out.pop()
    return out
def norm_t(I,a,sz):
    out=[]
    for i in md.disasm(I.b(a,sz),a):
        s=i.op_str; c=''
        if i.mnemonic=='call' and s.startswith('0x'): c=str(I.desc(int(s,16))); s='@'
        elif i.mnemonic[0]=='j' and s.startswith('0x'):
            v=int(s,16)
            if not a<=v<a+sz: c=str(I.desc(v)); s='@'
            else: s='L'
        else:
            m=[x for x in re.findall(r'0x[0-9a-f]+',s) if I.B+0x1000<=int(x,16)<I.B+len(I.M)]
            if m: c=str(I.desc(int(m[-1],16))); s=s.replace(m[-1],'@')
        out.append((i.mnemonic+' '+s,i.address,c))
    while out and out[-1][0].split()[0] in('int3','nop'): out.pop()
    return out
def main():
    A=sys.argv[1:]; T='STUDIO'; dd=[]; files=[]; nc=0;q=0
    while A:
        a=A.pop(0)
        if a=='-p': T='PLAYER'
        elif a=='-d': dd.append(int(A.pop(0),16))
        elif a=='-n': nc=1
        elif a=='-q': q=1
        else: files.append(os.path.relpath(os.path.join(R,a),R))
    I=Img(T)
    for src in files:
        c,o,B=compile_(src,T)
        if not nc or not os.path.exists(o):
            r=subprocess.run(c,shell=True,cwd=B,capture_output=True,text=True); out='\n'.join(l for l in (r.stdout+r.stderr).split('\n') if re.search(r'error|: warning C4(7|0)',l) or (r.returncode and l.strip().startswith(('with','see','while','could'))))
            print(src,'exit',r.returncode); 
            if r.returncode: print('\n'.join(out.replace(R+'/','').split('\n')[:40])); continue
        F=objfns(o); L=open(src,encoding='latin1').read().split('\n'); tot=ex=0
        for i,l in enumerate(L):
            m=re.match(r'\s*// (FUNCTION|STUB|TEMPLATE|SYNTHETIC): '+T+r' (0x[0-9a-f]+)',l)
            if not m: continue
            a=int(m[2],16); j=i+1
            while j<len(L) and L[j].strip().startswith('//') and re.match(r'\s*// (FUNCTION|STUB|TEMPLATE|SYNTHETIC|LIBRARY):',L[j]): j+=1
            if not L[j].strip().startswith('//') or 1:
                inb=0
                while j<len(L) and (inb or not L[j].strip() or L[j].strip().startswith(('/*','* ','*/')) or (L[j].strip().startswith('//') and m[1] in('FUNCTION','STUB') and not re.match(r'\s*// (TEMPLATE|SYNTHETIC)',L[j]))):
                    if '/*' in L[j]: inb=1
                    if '*/' in L[j]: inb=0
                    j+=1
            t=' '.join(x.strip() for x in L[j:j+4]); h=re.split(r'[({]',t.split('//',1)[-1] if t.startswith('//') else t)[0]
            if 'operator' in t: ids=['']
            else: ids=re.findall(r'~?\w+',h)[-2:]
            nmz=ids[-1] if ids else ''
            pat=('??1' if nmz.startswith('~') else '??0' if len(ids)>1 and ids[0]==ids[1] else '?'+nmz+'@')
            cls=ids[0] if len(ids)>1 and '::' in h else ''
            cand=[n for n in F if n.startswith((pat,'_'+nmz)) and (cls in n)] or [n for n in F if nmz.strip('~') and nmz.strip('~') in n and n[0]!='$'] or list(F)
            tn=norm_t(I,a,I.F.get(a,(0,))[0]); ts=[x[0] for x in tn]; best=(-1,None,None)
            for n in cand[:400]:
                on=norm_o(*F[n]); os_=[x[0] for x in on]; sm=difflib.SequenceMatcher(None,ts,os_,False)
                if len(cand)>12 and sm.quick_ratio()<best[0]: continue
                r=sm.ratio()
                if r>best[0]: best=(r,n,on)
            r,n,on=best; tot+=1; ex+=r==1
            if n is None: print('  --- no symbol',m[2],h); continue
            if not q or r<1: print(f'{r*100:6.1f} {m[2]} {len(on)}/{len(tn)} {m[1][0]} {h.strip()[-60:]}  [{n[:70]}]')
            if a in dd:
                for k in difflib.SequenceMatcher(None,ts,[x[0] for x in on],False).get_opcodes():
                    if k[0]=='equal':
                        z=tn[k[1]:k[2]]
                        for x in (z if len(z)<7 else z[:3]+[('...',0,'')]+z[-3:]): print(f'      {x[1]:x} {x[0]} ; {x[2][:80]}')
                    else:
                        for x in tn[k[1]:k[2]]: print(f'  2013 {x[1]:x} {x[0]} ; {x[2][:100]}')
                        for x in on[k[3]:k[4]]: print(f'  ours {x[1]:x} {x[0]} ; {x[2][:100]}')
        print(f'{src}: {ex}/{tot} identical')
if __name__=='__main__': main()
