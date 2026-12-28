import re,os,json,sys,glob
W='/workspace/wave/Project-OGRE/'; c=json.load(open(sys.argv[1])); DL=W+'3rdparty/_downloads/'
D=[W+'Client/'+x for x in('RobloxStudio','ClientBase','Win','App/include','Base/include','Network/include','Network/raknet/Source','Rendering/g3d/include','Rendering/RbxG3D/include','Rendering/GfxBase/include','Log/include','App/Lua-5.1.4/src','Network')]+[W+'util',W+'2013 55% App/App/Lua-5.1.4/src',W+'toolchain/msvc9/VC/include',W+'toolchain/msvc9/VC/atlmfc/include',W+'toolchain/msvc9/SDK/Include',DL+'boost_1_53_0/boost_1_53_0',W+'3rdparty/tbb-2.1/include',W+'3rdparty/vc9compat']+[DL+'qt-4.8.5/include/'+x for x in('QtCore','QtGui','','QtWebKit','QtNetwork','QtXml')]
idx={}
def low(d):
    if d not in idx:
        try: idx[d]={x.lower():x for x in os.listdir(d)}
        except OSError: idx[d]={}
    return idx[d]
def find(base,inc):
    cur=base
    for p in inc.replace('\\','/').split('/'):
        if p in('','.'): continue
        if p=='..': cur=os.path.dirname(cur); continue
        q=low(cur).get(p.lower())
        if not q: return False
        cur=os.path.join(cur,q)
    return True
n={}
for e in c['edit']:
    p=W+e; t=open(p,encoding='latin1',newline='').read()
    def r(m):
        if any(find(d,m[2]) for d in [os.path.dirname(p)]+D): return m[0]
        n[m[2]]=n.get(m[2],0)+1; return '//- '+m[0].strip()
    t2=re.sub(r'(?m)^([ \t]*#[ \t]*include[ \t]*[<"]([^>"\n]+)[>"][^\n]*)',r,t)
    if t2!=t: open(p,'w',encoding='latin1',newline='').write(t2)
print(sum(n.values()),sorted(n,key=lambda k:-n[k]))
