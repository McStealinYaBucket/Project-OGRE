#!/bin/bash
# shell.sh : rebuild the Qt shell import from 2016 over the current engine headers -> /tmp/s1.json
set -e; W=/workspace/wave/Project-OGRE; cd $W; T=/workspace/ogretools
rm -rf Client/RobloxStudio/*.cpp Client/RobloxStudio/*.h Client/RobloxStudio/zz_hdr; git -C /workspace/Project-OGRE show HEAD:Client/RobloxStudio/placeholder.cpp > Client/RobloxStudio/placeholder.cpp
toolchain/venv/bin/python $T/shell16.py | grep -v "2013 \[\]"
for u in RBXMainWindow AutoSave; do WINEDEBUG=-all WINEPREFIX=$W/toolchain/wineprefix wine 3rdparty/_downloads/qt-4.8.5/bin/uic.exe "Z:\\workspace\\ref2016\\RobloxStudio\\$u.ui" 2>/dev/null | tr -d '\r' > Client/RobloxStudio/ui_$u.h; done
python3 $T/to2013.py /tmp/s1.json
python3 - <<'P'
import json,re
W='/workspace/wave/Project-OGRE/'; c=json.load(open('/tmp/s1.json'))
MAP={'scriptcontext.h':'V8DataModel/ScriptContext.h','script.h':'V8DataModel/Script.h','debuggermanager.h':'V8DataModel/DebuggerManager.h','textbutton.h':'V8DataModel/GuiTextButton.h','imagebutton.h':'V8DataModel/GuiImageButton.h','ui_rbxmainwindow.h':'ui_RBXMainWindow.h','ui_autosave.h':'ui_AutoSave.h','studiopluginhost.h':'V8DataModel/PluginManager.h'}
for e in c['edit']:
    t=open(W+e,encoding='latin1',newline='').read()
    t2=re.sub(r'(?m)^([ \t]*#[ \t]*include[ \t]*)[<"]([^>"\n]+)[>"]',lambda m:m[1]+'"'+MAP[m[2].replace('\\','/').split('/')[-1].lower()]+'"' if m[2].replace('\\','/').split('/')[-1].lower() in MAP else m[0],t)
    if t2!=t: open(W+e,'w',encoding='latin1',newline='').write(t2)
P
python3 $T/premiss.py /tmp/s1.json | cut -c1-1500
python3 $T/hstage.py /tmp/s1.json studio_client Client/RobloxStudio/zz_hdr
