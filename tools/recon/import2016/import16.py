"""import16.py OUT.json dir/file.cpp ... : copy 2016 App sources over our empty ones in the wave tree, with every header they need that we lack (absent or < 60 bytes of code)."""
import re,os,glob,json,sys
W='/workspace/wave/Project-OGRE/'; A=W+'Client/App/'; R='/workspace/ref2016/App/'
def rd(p): return open(p,encoding='latin1',newline='').read().replace('\r\n','\n')
def idx(root):
    d={}
    for f in glob.glob(root+'**/*',recursive=True):
        if f.endswith(('.h','.cpp','.hpp','.inl')): d.setdefault(f[len(root):].lower(),f)
    return d
RI=idx(R+'include/'); RB=idx('/workspace/ref2016/Base/include/'); RG=idx('/workspace/ref2016/Rendering/GfxBase/include/'); RD=idx('/workspace/ref2016/Rendering/AppDraw/include/')
OI={}
for r in('App/include','Base/include','Network/include','Rendering/GfxBase/include','Rendering/AppDraw/include','Rendering/g3d/include','Rendering/RbxG3D/include','Log/include'):
    for k,v in idx(W+f'Client/{r}/').items(): OI.setdefault(k,v)
code=lambda t:len(re.sub(r'//[^\n]*|/\*.*?\*/|^\s*#[^\n]*|\s','',t,flags=re.S|re.M))
HD='/* %s -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */\n'
BAD=re.compile(r'solver/|bullet|voxel2|materialproperties|httpasync|httpaux|statistics\.h|runstateowner|hackdefines|/gyro\.h|smoothcluster|kdtree|trianglemesh|stdafx|csg|analytics')
edit=[];src=[];seen=set();missing=set()
def need(t,here):
    for inc in re.findall(r'^\s*#\s*include\s*["<]([^">]+)[">]',t,re.M):
        k=inc.lower().replace('\\','/')
        if k in seen: continue
        seen.add(k)
        o=OI.get(k)
        if o and (code(rd(o))>=60 or '#include' in rd(o)): continue
        if BAD.search(k): missing.add('(2016 only) '+inc); continue
        if os.path.exists(os.path.join(os.path.dirname(here),inc)): continue
        r=RI.get(k); dst=None
        if r: rel=r[len(R+'include/'):]; dst=o or A+'include/'+fix(rel)
        elif k in RG and o: r=None
        if not r:
            if '/' in k and not k.startswith(('boost','rapidjson')): missing.add(inc)
            continue
        t2=rd(r); os.makedirs(os.path.dirname(dst),exist_ok=True); open(dst,'w',encoding='latin1',newline='').write(HD%os.path.basename(dst)+t2); edit.append(dst[len(W):]); need(t2,r)
DIRS={d.lower():d for d in os.listdir(A+'include')}
def fix(rel):
    p=rel.split('/'); p[0]=DIRS.get(p[0].lower(),p[0]); return '/'.join(p)
R16={f[len(R):].lower():f for f in glob.glob(R+'**/*.cpp',recursive=True)}
for a in sys.argv[2:]:
    r=R16.get(a.lower())
    if not r: print('no 2016',a); continue
    dst=A+a
    t=rd(r); old=rd(dst) if os.path.exists(dst) else ''
    open(dst,'w',encoding='latin1',newline='').write(HD%os.path.basename(dst)+t); src.append(dst[len(W):]); edit.append(dst[len(W):]); need(t,r)
json.dump({'src':src,'edit':sorted(set(edit))},open(sys.argv[1],'w')); print(len(src),'sources',len(set(edit))-len(src),'headers'); print('headers',[os.path.basename(e) for e in edit if e.endswith('.h')]); print('missing',sorted(missing)[:40])
