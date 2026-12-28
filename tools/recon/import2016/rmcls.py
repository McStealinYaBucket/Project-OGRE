"""rmcls.py DIR : drop classes with no RTTI in the 2013 exe (post-2013 features), and their members"""
import re,json,glob,os,sys
D=sys.argv[1]; sys.argv=['x','App','1','/tmp/none.json']
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
RT=set(x.strip()[4:] for x in open('/tmp/rtti.txt')); KEEP={'AutoSave','RobloxApplication','StudioSerializerHelper','ProgressDialog','ScriptTraversalThread','WorkspaceAnnouncementTooltip'}
KEEP|={x['cls'] for x in json.load(open('/workspace/snap/moc.json'))}
fs=[f for f in glob.glob(D+'/*.cpp')+glob.glob(D+'/*.h') if '/moc_' not in f and '/ui_' not in f]; ab=set()
for f in fs:
    for q in re.finditer(r'^\s*class (\w+)\s*:',mask(rd(f)),re.M):
        if q[1] not in RT and q[1] not in KEEP: ab.add(q[1])
n=collections.Counter()
for f in fs:
    t=rd(f); o=t
    for _ in range(400):
        m,nodes,stm=parse(t); hit=None
        for k,a,b,c,d in nodes:
            s=m[a:b]
            if k=='cls' and any(re.search(r'\bclass\s+'+x+r'\s*:',s) for x in ab) or k=='fn' and any(re.search(r'\b'+x+r'::',s.split('(')[0]) for x in ab): hit=(a,c+1,k); break
        if not hit: break
        a,b,k=hit; lead=len(t[a:b])-len(t[a:b].lstrip()); a+=lead
        if k=='cls':
            z=re.match(r'\s*;',t[b:]); b+=z.end() if z else 0
        nm=re.search(r'\bclass\s+(\w+)\s*:',m[a:b]); fw=f'class {nm};' if False else ''
        if k=='cls' and nm: fw='class '+nm[1]+';'
        t=t[:a]+fw+'\n'.join(l if l.lstrip().startswith('#') else '' for l in t[a:b].split('\n'))+t[b:]; n[k]+=1
    if t!=o: wr(f,t); n['files']+=1
json.dump(sorted(ab),open('/workspace/snap/absent_shell.json','w')); print(len(ab),dict(n))
