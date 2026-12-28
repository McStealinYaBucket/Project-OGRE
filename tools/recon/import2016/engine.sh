#!/bin/bash
# engine.sh : rebuild the engine import from clean files -> /tmp/eng.json, then start the repair stages in the background
set -e; W=/workspace/wave/Project-OGRE; cd $W; T=/workspace/ogretools
rsync -a --checksum --delete --exclude zz_hdr /workspace/bak_1130/App/ Client/App/
rsync -a /workspace/hand/App/ Client/App/
L=$(cat /workspace/hand/files.txt)
python3 $T/import16.py /tmp/eng.json $L
python3 - <<'P'
import json,os,glob
W='/workspace/wave/Project-OGRE/'; I=W+'Client/App/include/'; R='/workspace/ref2016/App/include/'; c=json.load(open('/tmp/eng.json'))
F={'humanoid/Humanoid.h':'V8DataModel/Humanoid.h','humanoid/StatusInstance.h':'V8DataModel/Status.h','Util/ContentFilter.h':'V8DataModel/ContentFilter.h','Util/SteppedInstance.h':'Util/IStepped.h','V8DataModel/ChangeHistory.h':'V8DataModel/ChangeHistoryService.h','V8DataModel/LuaDragger.h':'Tool/LuaDragger.h','V8DataModel/AdvLuaDragger.h':'Tool/AdvLuaDragger.h'}
for a,b in F.items(): os.makedirs(os.path.dirname(I+a),exist_ok=True); open(I+a,'w').write(f'// {a}: 2016 spelling of {b}.\n#pragma once\n#include "{b}"\n')
for x in('LuaDragger','AdvLuaDragger'):
    p=W+f'Client/App/v8datamodel/{x}.cpp'
    if os.path.exists(p): os.remove(p)
c['edit']=[e for e in c['edit'] if e[len('Client/App/include/'):] not in F]
RI={f[len(R):].lower():f for f in glob.glob(R+'**/*.h',recursive=True)}
# Rendering/GfxBase/Part.h is an empty placeholder; the type is needed here
os.makedirs(I+'GfxBase',exist_ok=True); open(I+'GfxBase/Part.h','w',encoding='latin1',newline='').write('/* GfxBase/Part.h -- October 2013. Starts from the March 2016 source (wave 25); Client/Rendering has only an empty file. */\n'+open('/workspace/ref2016/Rendering/GfxBase/include/GfxBase/Part.h',encoding='latin1',newline='').read().replace('\r\n','\n')); c['edit'].append(I[len(W):]+'GfxBase/Part.h')
# APPDRAW: Rendering's AppDraw headers, kept under App/include (Client/Rendering is the other contributor's)
for d,names in(('/workspace/ref2016/Rendering/AppDraw/include/appdraw/',('Draw.h','DrawAdorn.h','HandleType.h','HitTest.h')),('/workspace/ref2016/App/include/v8datamodel/',('ManualJointHelper.h',)),('/workspace/ref2016/App/include/v8world/',('Controller.h',))):
    q={'appdraw':'AppDraw','v8datamodel':'V8DataModel','v8world':'V8World'}[d.rstrip('/').split('/')[-1]]; os.makedirs(I+q,exist_ok=True); fs={x.lower():x for x in os.listdir(d)}
    for h in names:
        if h.lower() in fs: open(I+q+'/'+h,'w',encoding='latin1',newline='').write(f'/* {h} -- October 2013. Starts from the March 2016 source (wave 25). */\n'+open(d+fs[h.lower()],encoding='latin1',newline='').read().replace('\r\n','\n')); c['edit'].append(I[len(W):]+q+'/'+h)
        else: print('absent',h)
hand={os.path.relpath(f,'/workspace/hand') for f in glob.glob('/workspace/hand/App/**/*.*',recursive=True)}
for h in('V8DataModel/MouseCommand.h','Tool/ToolsArrow.h','Tool/Dragger.h','V8DataModel/Surface.h','Voxel/CellChangeListener.h'):
    t=open(RI[h.lower()],encoding='latin1',newline='').read().replace('\r\n','\n'); open(I+h,'w',encoding='latin1',newline='').write(f'/* {h.split("/")[-1]} -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */\n'+t)
    e=I[len(W):]+h
    if e not in c['edit']: c['edit'].append(e)
c['edit']=[e for e in c['edit'] if e[len('Client/'):] not in hand]
json.dump(c,open('/tmp/eng.json','w'))
P
python3 $T/to2013.py /tmp/eng.json; rsync -a /workspace/hand/App/ Client/App/
python3 $T/adopt.py /tmp/eng.json $(for x in $(cat /workspace/hand/adopt.txt); do echo v8datamodel/$x; done) humanoid/Humanoid:V8DataModel/Humanoid v8datamodel/ChangeHistoryService
python3 $T/needs.py /tmp/eng.json
python3 $T/to2013.py /tmp/eng.json
rsync -a /workspace/hand/App/ Client/App/
python3 - <<'P'
import os,json,re
exec(open('/workspace/hand/fold.py').read()); W='/workspace/wave/Project-OGRE/'; I=W+'Client/App/include/'; c=json.load(open('/tmp/eng.json'))
for a,b in FWD.items(): os.makedirs(os.path.dirname(I+a),exist_ok=True); open(I+a,'w').write(f'// {a}: 2016 spelling.\n#pragma once\n'+''.join(f'#include "{x}"\n' for x in b))
c['edit']=[e for e in c['edit'] if e[len('Client/App/include/'):] not in FWD]; json.dump(c,open('/tmp/eng.json','w'))
# Commands.h: the tools it stubbed are real classes now
p=I+'V8DataModel/Commands.h'; t=open(p,encoding='latin1',newline='').read()
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}").replace("LIB=sys.argv[1]; J=sys.argv[2]","LIB='';J='1'").replace("RN=int(sys.argv[4]) if len(sys.argv)>4 else 14","RN=1"))
t=t.replace('\r\n','\n'); n=0
for k in 'AdvArrowTool AdvMoveTool AdvRotateTool AxisRotateTool CloneTool FlatTool GameTool GlueTool GrabTool HammerTool HingeTool InletTool LeftMotorTool MoveResizeJoinTool OscillateMotorTool RightMotorTool SmoothNoOutlinesTool StudsTool UniversalTool WeldTool'.split():
    m,nd,st=parse(t); q=[x for x in nd if x[0]=='cls' and re.search(r'\bclass\s+(?:RBX\w+\s+)?'+k+r'\b',m[x[1]:x[2]])]
    if q:
        a,b=q[0][1],q[0][3]+1; b+=t[b:b+1]==';'; lead=len(t[a:b])-len(t[a:b].lstrip()); t=t[:a+lead]+re.sub(r'[^\n]','',t[a+lead:b])+t[b:]; n+=1
j=[m.end() for m in re.finditer(r'(?m)^#include[^\n]*\n',t)][-1]; t=t[:j]+''.join(f'#include "{x}"\n' for x in('Tool/ToolsArrow.h','Tool/AdvMoveTool.h','Tool/AdvRotateTool.h','Tool/AxisRotateTool.h','Tool/CloneTool.h','Tool/GameTool.h','Tool/GrabTool.h','Tool/HammerTool.h','Tool/MoveResizeJoinTool.h','V8DataModel/ToolsSurface.h'))+t[j:]
open(p,'w',encoding='latin1',newline='').write(t); print('Commands.h classes removed',n)
P
python3 /workspace/hand/post.py
python3 $T/premiss.py /tmp/eng.json | cut -c1-900
python3 $T/merge16.py /tmp/eng.json V8DataModel/{GameBasicSettings,DataModel,GuiObject,GuiService,Lighting,PlayerGui,InsertService,Selection,ScreenGui,UserInputService}.h V8World/{ContactManager,BasicSpatialHashPrimitive,IMoving,World,Assembly,Edge,Primitive,Contact,Joint,Clump}.h V8Kernel/{Connector,Kernel,Constants,SimBody,Body}.h Util/{Math,Face,NormalId,Extents,Quaternion}.h
python3 $T/hstage.py /tmp/eng.json App Client/App/zz_hdr; cmake -S . -B build-studio | grep -i error || true
