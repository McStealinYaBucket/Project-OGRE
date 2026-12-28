"""fill16.py CFG.json LIBDIR ourfile.cpp ... : append to our verified sources the functions only the 2016 file has (marked block; the repair tool may edit nothing else there). LIBDIR App|Network|Base"""
import re,sys,json,os,glob
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
n=collections.Counter(); exec(open('/workspace/ogretools/to2013.py').read().split('n=collections.Counter()\n')[1].split('for e in c')[0])
s_=open('/workspace/ogretools/adopt.py').read(); exec(s_[s_.index("MK=re.compile"):s_.index("def fns(t):")]); exec(s_[s_.index("def fns(t):"):s_.index("exec(open('/workspace/hand/fold.py')")])
L=av[2]; O=W+f'Client/{L}/'; R=f'/workspace/ref2016/{L}/'; RC={f[len(R):].lower():f for f in glob.glob(R+'**/*.cpp',recursive=True)}
B1='// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---'; B2='// --- end of 2016 members ---'
have=set(); hdr=set()
nc=lambda t:re.sub(r'//[^\n]*|/\*.*?\*/',' ',t,flags=re.S)
for f in glob.glob(W+'Client/**/*.cpp',recursive=True):
    if '/raknet/' in f or 'zz_hdr' in f or '/g3d/' in f: continue
    for m in re.finditer(r'\b(\w+)::(~?\w+)\s*\(',nc(open(f,encoding='latin1').read())): have.add((m[1],m[2]))
cfg=json.load(open(av[1])) if os.path.exists(av[1]) else {'src':[],'edit':[]}; cfg.setdefault('region',[])
for a in av[3:]:
    p=O+a; r=RC.get(a.lower())
    if not os.path.exists(p) or not r: print('skip',a,bool(r)); continue
    t=rd(p); 
    if B1 in t: continue
    c=conv(rd(r),r); c=STAT.sub('',c); m6=mask(c); add=[]
    for f in fns(c):
        q=f['name'].split('::')
        if len(q)<2 or (q[-2],q[-1]) in have or 'EnumDesc' in f['name'] or 'operator' in q[-1]: continue
        # enclosing namespaces
        ns=[]; 
        for k,x,o,cl,d in parse(c)[1]:
            if k=='ns' and o<f['s']<cl: z=re.search(r'namespace\s+(\w+)\s*$',m6[x:o].strip()); 
            else: z=None
            if z: ns.append((d,z[1]))
        nss=[x for _,x in sorted(ns)] or (['RBX','Network'] if L=='Network' else ['RBX'])
        x=f['txt']; x=re.sub(r'^\s*(?://[^\n]*\n\s*)+','',x) if len(x)>6000 else x
        x=re.sub(r'(?m)^[ \t]*#[ \t]*(?:pragma|include)[^\n]*\n','',x)
        if x.count('#if')!=x.count('#endif'): x='\n'.join(l for l in x.split('\n') if not re.match(r'\s*#',l))
        add.append((tuple(nss),x)); have.add((q[-2],q[-1])); n['added']+=1
    if not add: continue
    inc=[l for l in c.split('\n') if re.match(r'\s*#\s*include',l) and 'stdafx' not in l and l.strip().lower() not in t.lower()]
    g=collections.OrderedDict()
    for k,x in add: g.setdefault(k,[]).append(x)
    s='\n\n'+B1+'\n'+'\n'.join(inc)+'\n#include "decomp.h"\n'+''.join(' '.join(f'namespace {y} {{' for y in k)+'\n'+'\n\n'.join(v)+'\n'+'}'*len(k)+'\n' for k,v in g.items())+B2+'\n'
    raw=open(p,encoding='latin1',newline='').read(); crlf='\r\n' in raw; u=t.rstrip()+s; wr(p,u.replace('\n','\r\n') if crlf else u)
    e=p[len(W):]
    if e not in cfg['region']: cfg['region'].append(e)
    if e not in cfg['src']: cfg['src'].append(e)
json.dump(cfg,open(av[1],'w')); print(dict(n),len(cfg['src']))
