"""every QMetaObject in the 2013 STUDIO exe -> /workspace/snap/moc.json"""
import struct,re,json,pefile
pe=pefile.PE('/workspace/Project-OGRE/bin/studio/RobloxStudioBeta.exe',fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase; M=bytes(pe.get_memory_mapped_image()); N=len(M)
u=lambda a:struct.unpack_from('<I',M,a-B)[0]
def st(a):
    e=M.find(b'\0',a-B); return M[a-B:e].decode('latin1')
sec={s.Name.rstrip(b'\0').decode():(B+s.VirtualAddress,B+s.VirtualAddress+s.Misc_VirtualSize) for s in pe.sections}
R=sec['.rdata']; D=sec['.data']; out=[]
inr=lambda v:R[0]<=v<R[1] or D[0]<=v<D[1]
for a in range(R[0],R[1]-64,4):
    if u(a)!=6: continue
    d=[u(a+4*i) for i in range(14)]
    if d[1]!=0 or d[2]!=0 and d[3]!=14: continue
    if d[4]>400 or d[4] and d[5]!=14 or d[10]>40: continue
    # who points at this array: QMetaObjectPrivate data pointer
    p=struct.pack('<I',a); j=M.find(p)
    while j>=0:
        o=B+j-8
        if inr(o) and inr(u(o+4)):
            s0=u(o+4); nm=st(s0)
            if re.fullmatch(r'[A-Za-z_][\w:]{2,60}',nm):
                ms=[]
                for k in range(d[4]):
                    q=[u(a+4*(14+5*k+i)) for i in range(5)]; ms.append(dict(sig=st(s0+q[0]),params=st(s0+q[1]),ret=st(s0+q[2]),tag=st(s0+q[3]),flags=q[4]))
                pr=[[st(s0+u(a+4*(d[7]+3*k+i))) if i<2 else u(a+4*(d[7]+3*k+i)) for i in range(3)] for k in range(d[6])] if d[6]<50 else []
                out.append(dict(cls=nm,obj=o,data=a,sup=u(o),methods=ms,props=pr,enums=d[8],signals=d[13])); break
        j=M.find(p,j+1)
json.dump(out,open('/workspace/snap/moc.json','w')); print(len(out),sum(len(x['methods']) for x in out)); print([(x['cls'],len(x['methods'])) for x in out])
print([ (m['sig'],m['ret'],m['params'],hex(m['flags'])) for m in next(x for x in out if x['cls']=='AutoSaveDialog')['methods']] if any(x['cls']=='AutoSaveDialog' for x in out) else '')
