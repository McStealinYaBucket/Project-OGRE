"""selfinc.py CFG... : imported headers carry the includes the precompiled header had been hiding"""
import re,sys,json,os
W='/workspace/wave/Project-OGRE/'; I=W+'Client/App/include/'
rd=lambda p:open(p,encoding='latin1',newline='').read()
nc=lambda t:re.sub(r'//[^\n]*|/\*.*?\*/',' ',t,flags=re.S)
import glob
low={}
for r in('Client/App/include/','Client/Base/include/','Client/Rendering/GfxBase/include/','Client/Rendering/RbxG3D/include/','Client/Rendering/g3d/include/','Client/Network/include/'):
    for f in glob.glob(W+r+'**/*',recursive=True):
        if f.endswith(('.h','.hpp','.inl')): low.setdefault(f[len(W+r):].lower(),f)
def clo(h,S):
    f=low.get(h.lower().replace('\\','/'))
    if not f or f in S: return S
    S.add(f)
    for x in re.findall(r'(?m)^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)',rd(f)): clo(x,S)
    return S
CI=clo('V8Tree/Instance.h',set()); CG=clo('Util/G3DCore.h',set()); print(len(CI),len(CG))
H=[]; 
for a in sys.argv[1:]:
    c=json.load(open(a)); H+=[x for x in c['edit']+c.get('region',[]) if x.endswith('.h') and 'RobloxStudio' not in x]
n=0
for e in sorted(set(H)):
    p=W+e
    if not os.path.exists(p): continue
    t=rd(p); b=nc(t); add=[]
    has=lambda h:re.search(r'include\s*["<]'+re.escape(h)+'[">]',t,re.I)
    if p not in CG and re.search(r'\b(Vector[234]|Vector3int16|Vector3int32|Vector2int16|CoordinateFrame|Color[34]|Matrix3|Rect2D|G3D|AABox|Sphere|Plane|Ray)\b',b) and not has('Util/G3DCore.h'): add.append('Util/G3DCore.h')
    if p not in CI and re.search(r'\b(Instances?|shared_ptr|weak_ptr|scoped_ptr|DescribedCreatable|DescribedNonCreatable|signal|boost|Name|std)\b',b) and not has('V8Tree/Instance.h'): add.append('V8Tree/Instance.h')
    if p not in CI and re.search(r'\bpublic Service\b|ServiceProvider',b) and not has('V8Tree/Service.h'): add.append('V8Tree/Service.h')
    if re.search(r'\bNormalId\b',b) and p not in CG and p not in CI and not has('Util/NormalId.h'): add.append('Util/NormalId.h')
    if re.search(r'\bpublic Verb\b',b) and not has('V8Tree/Verb.h'): add.append('V8Tree/Verb.h')
    if re.search(r'\bBrickColor\b',b) and p not in CI and not has('Util/BrickColor.h') and not p.endswith('BrickColor.h'): add.append('Util/BrickColor.h')
    if re.search(r'\b(ContentId|TextureId)\b',b) and p not in CI and not has('Util/ContentId.h') and not p.endswith(('ContentId.h','TextureId.h')): add.append('Util/ContentId.h')
    if not add: continue
    x=''.join(f'#include "{h}"\n' for h in add); m=re.search(r'(?m)^[ \t]*#pragma once[^\n]*\n',t)
    if m: t=t[:m.end()]+x+t[m.end():]
    else:
        m=re.search(r'(?m)^[ \t]*#[ \t]*(?:define \w+_H\w*|include)[^\n]*\n',t); k=m.end() if m and 'define' in m[0] else (m.start() if m else 0); t='#pragma once\n'*(m is None or 'define' not in m[0])+t[:k]+x+t[k:] if not m or 'define' in m[0] else t[:k]+x+t[k:]
    open(p,'w',encoding='latin1',newline='').write(t); n+=1
print('headers',n)
