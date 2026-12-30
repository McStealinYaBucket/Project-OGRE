"""fnrep.py FILE SPEC : replace function bodies, keeping every later line number.
SPEC blocks: a line '@@ <text the definition line contains>' then the new definition (signature + body). '@123|' at the start of a line pins it to line 123 (blank padding).
Blank lines after the function are used up or added so the rest of the file doesn't move; says so when it has to."""
import sys,re
p=sys.argv[1]; t=open(p,encoding='latin1',newline='').read(); n='\r\n' if '\r\n' in t else '\n'; L=t.replace('\r\n','\n').split('\n')
B=re.split(r'^@@ (.*)\n',open(sys.argv[2],encoding='latin1').read(),flags=re.M)[1:]
for sig,body in zip(B[::2],B[1::2]):
    c=[i for i,l in enumerate(L) if (l.rstrip().endswith(sig[:-1]) if sig[-1]=='$' else sig in l) and not l.strip().startswith(('//','/*','*')) and not l.rstrip().endswith(';')]
    if len(c)!=1: print('!!',sig,'found',len(c),c[:5]); continue
    s=c[0]; d=0; e=s; seen=0
    while 1:
        x=re.sub(r'//.*|"(\\.|[^"\\])*"|\'(\\.|[^\'\\])\'','',L[e]); d+=x.count('{')-x.count('}'); seen|='{' in x
        if seen and d<=0: break
        e+=1
    old=e-s+1; f=e+1
    while f<len(L) and not L[f].strip(): f+=1
    new=[]
    for l in body.rstrip('\n').split('\n'):
        m=re.match(r'@(\d+)\|(.*)',l)
        if m:
            w=int(m[1])-1-s
            if len(new)>w: print('!!',sig,'line',m[1],'is late by',len(new)-w)
            while len(new)<w: new.append('')
            l=m[2]
        new.append(l)
    room=f-s; blank=f-e-1
    if len(new)+(1 if blank else 0)<=room: new+=['']*(room-len(new)); note='kept'
    else: note=f'MOVED later lines by {len(new)+1-room}'; new.append('')
    L[s:f]=new; print(sig[:60],old,'->',len(body.split(chr(10))),note)
open(p,'w',encoding='latin1',newline='').write(n.join(L))
