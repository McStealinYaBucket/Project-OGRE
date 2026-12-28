"""needs.py CFG.json : import 2016 App headers that editable files include and our tree lacks"""
import sys,json
src=open('/workspace/ogretools/import16.py').read().split("DIRS={")[0]; exec(src)
DIRS={d.lower():d for d in os.listdir(A+'include')}
def fix(rel):
    p=rel.split('/'); p[0]=DIRS.get(p[0].lower(),p[0]); return '/'.join(p)
BAD=re.compile(BAD.pattern+r'|httprbx|analytics|partoperation|partcookie|attachment|animationcontroller|physicalproperties|webchat|csg|solidmodel|colorsequence|numberseq|numberrange|datastore|surfacegui|scrolling|touchinput|gamepad|starterplayer|pathfinding|smoothcluster|adornbillboarder2d|adornsurface|animatableroot')
c=json.load(open(sys.argv[1])); 
for e in list(c['edit']): need(rd(W+e),W+e)
c['edit']=sorted(set(c['edit'])|set(edit)); json.dump(c,open(sys.argv[1],'w')); print('added',[os.path.basename(x) for x in edit])
