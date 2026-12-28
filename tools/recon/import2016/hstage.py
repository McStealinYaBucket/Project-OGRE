"""hstage.py CFG LIB dir : one tiny source per editable header -> CFG.h.json"""
import json,sys,os,shutil,re
W='/workspace/wave/Project-OGRE/'; c=json.load(open(sys.argv[1])); d=W+sys.argv[3]; shutil.rmtree(d,ignore_errors=True); os.makedirs(d); src=[]
for i,h in enumerate(sorted({x for x in c['edit']+c.get('region',[]) if x.endswith('.h')})):
    if '/stdafx' in h or '/ui_' in h: continue
    inc=re.sub(r'^Client/(App/include|Base/include|Network/include|RobloxStudio)/','',h); n=re.sub(r'\W','_',inc)[:-2]
    open(f'{d}/H_{n}.cpp','w').write(('#include "../stdafx.h"' if 'RobloxStudio' in sys.argv[3] else '#include "stdafx.h"')+f'\n#include "{inc}"\n'); src.append(f'{sys.argv[3]}/H_{n}.cpp')
json.dump(dict(c,src=src),open(sys.argv[1]+'.h.json','w')); print(len(src))
