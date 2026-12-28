"""hand corrections applied after adoption (wave tree); each cites its 2013 evidence"""
import re
I='/workspace/wave/Project-OGRE/Client/App/include/'; A='/workspace/wave/Project-OGRE/Client/App/'
def ed(p,*rs):
    t=open(p,encoding='latin1',newline='').read(); 
    for a,b in rs:
        t2=re.sub(a,b,t,flags=re.S) if isinstance(a,str) and a.startswith('re:') is False and False else (re.sub(a[3:],b,t,flags=re.S) if a.startswith('re:') else t.replace(a,b))
        if t2==t: print('no change',p.split('/')[-1],a[:60])
        t=t2
    open(p,'w',encoding='latin1',newline='').write(t)
# ModelInstance: no optional caches (model-layout.md; size 0x130)
ed(I+'V8DataModel/ModelInstance.h',('re:[ \\t]*boost::optional<CoordinateFrame> modelCoordinateFrame;[^\\n]*\\n',''),('re:[ \\t]*boost::optional<Extents> primaryPartSpaceExtents;[^\\n]*\\n',''))

def inc(p,*hs):
    t=open(p,encoding='latin1',newline='').read(); j=[m.end() for m in re.finditer(r'(?m)^[ \t]*#[ \t]*include[^\n]*\n',t)]; k=j[-1] if j else 0
    t=t[:k]+''.join(f'#include "{h}"\n' for h in hs if h.lower() not in t.lower())+t[k:]; open(p,'w',encoding='latin1',newline='').write(t)
inc(I+'V8DataModel/Hopper.h','Gui/GUI.h','Gui/RelativePanel.h'); inc(I+'V8DataModel/ToolsSurface.h','Util/InsertMode.h'); inc(I+'V8DataModel/PartInstance.h','GfxBase/Part.h','Util/PV.h'); inc(I+'V8DataModel/ModelInstance.h','GfxBase/Part.h')

# 2013's __FILE__ is ChangeHistory.cpp (rename keeps the assert strings)
import os,json
a,b=A+'v8datamodel/ChangeHistoryService.cpp',A+'v8datamodel/ChangeHistory.cpp'
if os.path.exists(a):
    os.replace(a,b); c=json.load(open('/tmp/eng.json'))
    for k in('src','edit'): c[k]=[x.replace('v8datamodel/ChangeHistoryService.cpp','v8datamodel/ChangeHistory.cpp') for x in c[k]]
    json.dump(c,open('/tmp/eng.json','w'))

_M=re.compile(r'"(?:\\.|[^"\\\n])*"|//[^\n]*|/\*.*?\*/',re.S)
MASKF=lambda t:_M.sub(lambda m:re.sub(r'[^\n]',' ',m[0]),t)
def add(p,cls,text):
    """members at the end of class cls"""
    t=open(p,encoding='latin1',newline='').read(); m=re.search(r'(?m)^[ \t]*class\s+(?:RBX\w+\s+)?'+cls+r'\b(?!\s*[;<>])',t); t=t.replace('\r\n','\n'); m_=MASKF(t); m=re.search(r'(?m)^[ \t]*class\s+(?:RBX\w+\s+)?'+cls+r'\b(?!\s*[;<>])',m_); i=m_.index('{',m.start()); d=0
    for j in range(i,len(t)):
        d+=(m_[j]=='{')-(m_[j]=='}')
        if d==0: break
    k=t.rfind('\n',0,j)+1; k=j if t[k:j].strip() else k; t=t[:k]+text+t[k:]; open(p,'w',encoding='latin1',newline='').write(t)
# PVInstance's third pure virtual, gone by 2016 (vtable+0x80 in both classes)
for f,c in(('ModelInstance','ModelInstance'),('PartInstance','PartInstance')):
    t=open(I+f'V8DataModel/{f}.h',encoding='latin1').read()
    if 'legacyTraverseState' not in t: add(I+f'V8DataModel/{f}.h',c,'\tpublic:\n\t\t/*override*/ virtual void legacyTraverseState(const G3D::CoordinateFrame& cf);\t// 2013 only\n')
ed(I+'V8DataModel/PartInstance.h',('re:onNetworkIsSleepingChanged\\s*\\([^)]*\\)','onNetworkIsSleepingChanged()'))
inc(I+'V8DataModel/TextBox.h','Util/KeyCode.h')
