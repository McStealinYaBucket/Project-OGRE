"""dropstubs.py : removes from Client/_generated/*/{stubs,safe}_00.cpp every stand-in whose address has a marker in hand-written code."""
import os,re
R=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))+'/Client/'
mk={'PLAYER':set(),'STUDIO':set()}
for root,_,fs in os.walk(R):
    if '_generated' in root: continue
    for f in fs:
        if f.endswith(('.h','.cpp')):
            for t,a in re.findall(r'// (?:FUNCTION|STUB): (PLAYER|STUDIO) (0x[0-9a-f]+)',open(os.path.join(root,f),encoding='latin1').read()): mk[t].add(a)
for T in mk:
    for f in('stubs_00.cpp','safe_00.cpp'):
        p=R+'_generated/'+T.lower()+'/'+f
        if not os.path.exists(p): continue
        t=open(p,encoding='latin1',newline='').read(); n=0
        parts=re.split(r'(?=^// [^\n]*\r?\n// STUB: )',t,flags=re.M); out=[parts[0]]
        for q in parts[1:]:
            a=re.search(r'// STUB: \w+ (0x[0-9a-f]+)',q)[1]
            if a in mk[T]: n+=1
            else: out.append(q)
        if n: open(p,'w',encoding='latin1',newline='').write(''.join(out))
        print(T,f,'dropped',n,'left',len(out)-1)
