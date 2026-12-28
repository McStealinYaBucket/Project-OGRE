"""sz.py [bak] : sizeof every creatable class against 2013's operator new sizes (STUDIO)"""
import json,re,os,glob,subprocess,sys
W='/workspace/wave/Project-OGRE/'; bak=len(sys.argv)>1; C='/workspace/bak_1130/' if bak else W+'Client/'; I=C+'App/include/'
L={k:int(v,16) if isinstance(v,str) else v for k,v in json.load(open('/workspace/snap/sizes.json')).items()}
H={}
for f in glob.glob(I+'**/*.h',recursive=True):
    t=open(f,encoding='latin1').read(); t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
    for m in re.finditer(r'\bclass\s+(?:RBX\w+\s+)?(\w+)\b(?!\s*[;<>])[^;{(]*\{',t): H.setdefault(m[1],f[len(I):])
L['PartInstance']=0x168 if 0 else 0; L.pop('PartInstance')
K=[k for k in L if k in H and k not in('Reflection','Class','Classes','Events','Functions','Properties','Member','Callbacks','YieldFunctions')]
o=['#include "stdafx.h"','#include "Network/Player.h"']+[f'#include "{h}"' for h in sorted({H[k] for k in K})]
o+=['template<int N,int M,class T> struct SZ { typedef char bad[-1]; }; template<int N,class T> struct SZ<N,N,T> { typedef char bad; };','using namespace RBX;']+[f'SZ<sizeof(RBX::{k}),{L[k]},RBX::{k}>::bad z_{k};' for k in K]
o+=[f'SZ<sizeof(RBX::{k}),1,RBX::{k}>::bad z_{k};' for k in('Instance','PVInstance','PartInstance','JointInstance','GuiBase','GuiBase2d','GuiObject','BaseScript','RootInstance','Workspace','DataModel','GuiLabel','GuiButton','FaceInstance','DataModelMesh','Mouse','Primitive','Body','SimBody','World','Assembly','Joint')]
p='/tmp/SZ_.cpp'; open(p,'w').write('\n'.join(o)+'\n')
cmd=subprocess.run(['ninja','-C',W+'build-studio','-t','commands','CMakeFiles/App.dir/Client/App/v8world/Primitive.cpp.obj'],capture_output=True,text=True).stdout.strip().split('\n')[-1]
cmd=re.sub(r' /Fo\S+| /Fd\S+| -c \S+$| /showIncludes','',cmd)+' /Zs '+p
if bak: cmd=cmd.replace(W+'Client',C.rstrip('/'))
r=subprocess.run(['bash','-c',cmd],cwd=W+'build-studio',capture_output=True,text=True,errors='replace'); t=r.stdout+r.stderr
a=re.findall(r'N=(\d+),\s*\n\s*M=(\d+),\s*\n\s*T=RBX::(\w+)',t); oth=[l for l in t.split('\n') if ' error ' in l and 'C2118' not in l]
print(len(K),'classes,',sum(y!='1' for _,y,_ in a),'wrong;',' '.join(f'{c}:{int(x):x}!={int(y):x}({int(x)-int(y):+d})' for x,y,c in a if y!='1')); print('bases',' '.join(f'{c}:{int(x):x}' for x,y,c in a if y=='1')); print(oth[:6])
