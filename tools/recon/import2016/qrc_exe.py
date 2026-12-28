"""qrc_exe.py : the Qt resources inside the 2013 Studio exe -> qrc_RobloxStudio.cpp (built locally like the originals, never committed)"""
import struct,re,pefile,capstone
pe=pefile.PE('/workspace/Project-OGRE/bin/studio/RobloxStudioBeta.exe'); B=pe.OPTIONAL_HEADER.ImageBase; M=bytes(pe.get_memory_mapped_image())
imp={i.address:(i.name or b'').decode() for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
reg=[a for a,n in imp.items() if 'qRegisterResourceData' in n]; print([hex(a) for a in reg],[imp[a] for a in reg])
hits=[]
for a in reg:
    p=b'\xff\x15'+struct.pack('<I',a); j=M.find(p)
    while j>=0: hits.append(B+j); j=M.find(p,j+1)
    p=b'\xff\x25'+struct.pack('<I',a); j=M.find(p)
    if j>=0:
        th=B+j
        for k in range(0x1000,len(M)-5):
            if M[k]==0xe8 and B+k+5+struct.unpack_from('<i',M,k+1)[0]==th: hits.append(B+k)
print([hex(h) for h in hits])
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); out=[]
for h in hits:
    w=M[h-B-24:h-B]; pu=re.findall(rb'\x68(....)',w,re.S); v=[struct.unpack('<I',x)[0] for x in pu]; print(hex(h),[hex(x) for x in v]); out.append(v[-3:] if len(v)>=3 else v)
data,names,tree=out[0]; u32=lambda a:struct.unpack_from('>I',M,a-B)[0]; u16=lambda a:struct.unpack_from('>H',M,a-B)[0]
# tree node: name offset(4) flags(2) then dir: count(4) child(4) | file: country(2) lang(2) data(4)
n=1;i=0;nmax=0;dmax=0;files=[]
def nm(o): l=u16(names+o); return M[names-B+o+6:names-B+o+6+2*l].decode('utf-16-be'),o+6+2*l
q=[(0,'')]; cnt=1
while q:
    k,path=q.pop(0); a=tree+14*k; no,fl=u32(a),u16(a+4)
    if k: s,e=nm(no); nmax=max(nmax,e); path=path+'/'+s
    if fl&2:
        c,ch=u32(a+6),u32(a+10); cnt=max(cnt,ch+c); q+=[(ch+x,path) for x in range(c)]
    else: d=u32(a+10); L=u32(data+d); dmax=max(dmax,d+4+L); files.append((path,L))
print(cnt,'nodes',len(files),'files, names',nmax,'data',dmax); print([f for f,_ in files][:60])
def arr(n,a,l):
    b=M[a-B:a-B+l]; return f'static const unsigned char {n}[] = {{\n'+'\n'.join(','.join(str(x) for x in b[i:i+32])+',' for i in range(0,l,32))+'\n};\n'
s='// generated from the original exe by qrc_exe.py; git-ignored\n#include <QtCore/qglobal.h>\n'+arr('qt_resource_data',data,dmax)+arr('qt_resource_name',names,nmax)+arr('qt_resource_struct',tree,14*cnt)+'''
QT_BEGIN_NAMESPACE
extern Q_CORE_EXPORT bool qRegisterResourceData(int, const unsigned char *, const unsigned char *, const unsigned char *);
extern Q_CORE_EXPORT bool qUnregisterResourceData(int, const unsigned char *, const unsigned char *, const unsigned char *);
QT_END_NAMESPACE
int QT_MANGLE_NAMESPACE(qInitResources_RobloxStudio)()
{
    QT_PREPEND_NAMESPACE(qRegisterResourceData)(0x01, qt_resource_struct, qt_resource_name, qt_resource_data);
    return 1;
}
Q_CONSTRUCTOR_FUNCTION(QT_MANGLE_NAMESPACE(qInitResources_RobloxStudio))
'''
open('/workspace/snap/qrc_RobloxStudio.cpp','w').write(s); print(len(s))
