"""to2013.py CFG.json : rewrite pristine 2016 text of the editable files into 2013 idiom, before repair."""
import re,json,sys
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
c=json.load(open(av[1])); n=collections.Counter()
EV={'isLeftMouseDownEvent':'MOUSE_LEFT_BUTTON_DOWN','isLeftMouseUpEvent':'MOUSE_LEFT_BUTTON_UP','isRightMouseDownEvent':'MOUSE_RIGHT_BUTTON_DOWN','isRightMouseUpEvent':'MOUSE_RIGHT_BUTTON_UP','isKeyDownEvent':'KEY_DOWN','isKeyUpEvent':'KEY_UP','isMouseWheelForward':'MOUSE_WHEEL_FORWARD','isMouseWheelBackward':'MOUSE_WHEEL_BACKWARD'}
INC={'studiopluginhost.h':'V8DataModel/StudioPluginHost.h','util/textureid.h':'Util/ContentId.h','util/meshid.h':'Util/ContentId.h','util/animationid.h':'Util/ContentId.h','v8datamodel/inputobject.h':'Util/UIEvent.h','util/navkeys.h':'Util/NavKeys.h','script/scriptcontext.h':'V8DataModel/ScriptContext.h','script/script.h':'V8DataModel/Script.h','gfxbase/adorn.h':'Gui/Adorn.h','v8datamodel/gyro.h':'V8DataModel/BodyMover.h','util/runstateowner.h':'V8DataModel/RunService.h'}
def conv(t,p):
    names=set(re.findall(r'shared_ptr<(?:RBX::)?InputObject>\s*&\s*(\w+)',t))|{'inputObject'}
    t,k=re.subn(r'const\s+(?:boost::)?shared_ptr<(?:RBX::)?InputObject>\s*&\s*\w*',lambda m:'const UIEvent& uiEvent',t); n['event']+=k
    for a in names:
        if a=='uiEvent': continue
        def r(m):
            f=m[1]
            if f in EV: return f'(uiEvent.eventType == UIEvent::{EV[f]})'
            return {'getKeyCode':'uiEvent.key','get2DPosition':'uiEvent.mousePosition','getRawPosition':'uiEvent.mousePosition','getPosition':'uiEvent.mousePosition','getDelta':'uiEvent.mousePosition','getWindowSize':'uiEvent.windowSize'}.get(f,f'uiEvent.{f}()')
        t=re.sub(r'\b'+a+r'->(\w+)\(\)',r,t); t=re.sub(r'\b'+a+r'->(\w+)\b(?!\()',r'uiEvent.\1',t); t=re.sub(r'(?<![\w.>])'+a+r'\b(?!\s*(?:->|::))','uiEvent',t)
    t=re.sub(r'\bclass InputObject;','class UIEvent;',t)
    def inc(m):
        k=m[2].lower().replace('\\','/'); 
        if k in INC: n['inc']+=1; return m[1]+'"'+INC[k]+'"'
        return m[0]
    t=re.sub(r'(#\s*include\s*)["<]([^">]+)[">]',inc,t)
    t,k=re.subn(r'(\)\s*(?:const)?)\s+override\b(?!\s*\*/)',r'\1',t); n['override']+=k
    t=re.sub(r'\bconst (?=(?:G3D::)?(?:CoordinateFrame|Vector3) (?:\w+::)?(?:getLocation|getRenderLocation|getRenderSize)\s*\()','',t); t=re.sub(r'\bnullptr\b','NULL',t); t=re.sub(r'\bPartMaterial\s+_material','PartMaterial _material',t)
    t=re.sub(r'(?m)^[ \t]*[^\n;{}]*(?:setHackFlag|hackFlag\d|HATE_)[^\n;{}]*;','',t)
    t=re.sub(r'\bStatusInstance\b(?!\.h)','Status',t)
    # Bullet, CSG and smooth terrain came after 2013
    for _ in range(80):
        m,nodes,stm=parse(t); hit=None
        for x in nodes:
            if x[0]=='fn' and re.search(r'&&\s*\w*\s*[,)]|[Bb]ullet|\bbt[A-Z]|SmoothCluster|KDTree|PhysicalProperties|NetworkOwnership|PartOperation|CSG',m[x[1]:x[2]].split('{')[0]): hit=(x[1],x[3]+1); break
        if not hit:
            for a,b in stm:
                s=m[a:b]
                if re.search(r'[Bb]ullet|\bbt[A-Z]|PhysicalProperties|NetworkOwnership|\bPartOperation|\bCSG|SmoothCluster',s) and '{' not in s: hit=(a,b); break
        if not hit: break
        a,b=hit; lead=len(t[a:b])-len(t[a:b].lstrip()); a+=lead
        t=t[:a]+re.sub(r'[^\n]','',t[a:b])+t[b:]; n['bullet']+=1
    t=re.sub(r'(?m)^[^\n]*(?:updateBullet|[Bb]ulletCollision|setUpBullet)[^\n;{}]*;[^\n]*$','',t)
    return t
for e in c['edit']:
    p=W+e; t=rd(p); t2=conv(t,p)
    if t2!=t: wr(p,t2)
print(dict(n))
