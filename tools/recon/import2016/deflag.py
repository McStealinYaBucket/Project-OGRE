"""deflag.py FILE... : a 2016 fast flag whose name is in neither 2013 exe came later, so 2013 has the branch it leaves off. Folds those conditions away."""
import re,sys,json,collections
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
AB=set(json.load(open('/workspace/snap/absent_flags.json'))); n=collections.Counter()
FL=re.compile(r'(?:::)?(?:RBX::)?\b((?:D|S)?FFlag)::(\w+)')
# state 2013 could not have: smooth terrain, new physical properties, cloud edit
ISF=re.compile(r'(?:\b\w+(?:\(\))?(?:->|\.))*\b(?:isSmooth|getUsingNewPhysicalProperties)\(\)|(?:\b\w+(?:->|\.|::))*\bisCloudEdit\((?:[^()]|\([^()]*\))*\)(?!\s*(?:const)?\s*\{)(?!\s*;)')
def close(m,i,o='(',c=')'):
    d=0
    for j in range(i,len(m)):
        if m[j]==o: d+=1
        elif m[j]==c:
            d-=1
            if d==0: return j
    return -1
def split(s,op):
    out=[];d=0;k=0;i=0
    while i<len(s):
        if s[i] in '([{': d+=1
        elif s[i] in ')]}': d-=1
        elif d==0 and s.startswith(op,i): out.append(s[k:i]); i+=2; k=i; continue
        i+=1
    out.append(s[k:]); return out
def simp(s):
    """-> 'T','F' or text"""
    q=s.strip()
    while q.startswith('(') and close(mask(q),0)==len(q)-1: q=q[1:-1].strip()
    if q=='false': return 'F'
    if q=='true': return 'T'
    if len(split(mask(q),'?'))>1 or '?' in mask(q) and split(mask(q),'?')!=[mask(q)]: return s
    for op,z,u in(('||','T','F'),('&&','F','T')):
        p=split(mask(q),op)
        if len(p)>1:
            r=[];k=0
            for x in p: r.append(q[k:k+len(x)]); k+=len(x)+2
            v=[simp(x) for x in r]
            if z in v: return z
            v=[x for x in v if x!=u]
            return u if not v else op.join(v) if len(v)>1 else v[0].strip()
    if q.startswith('!'):
        v=simp(q[1:]); return {'T':'F','F':'T'}.get(v,s)
    return s
def stmt(m,i):
    """end of the statement starting at i"""
    while i<len(m) and m[i].isspace(): i+=1
    if m[i]=='{': return close(m,i,'{','}')+1
    q=re.match(r'(if|for|while|switch)\s*\(',m[i:])
    if q:
        e=stmt(m,close(m,i+q.end()-1)+1); z=re.match(r'\s*else\b',m[e:])
        return stmt(m,e+z.end()) if q[1]=='if' and z else e
    d=0
    for j in range(i,len(m)):
        if m[j] in '([{': d+=1
        elif m[j] in ')]}': d-=1
        elif m[j]==';' and d==0: return j+1
    return len(m)
def nl(t): return re.sub(r'[^\n]','',t)
def body(t):
    """the kept branch without its braces when it declares nothing"""
    s=t.strip(); return t
for p in av[1:]:
    t=rd(p); m=mask(t)
    if not any(a+'::'+b in AB for a,b in FL.findall(m)) and not ISF.search(m): continue
    out=[];k=0
    for q in FL.finditer(m):
        if q[1]+'::'+q[2] in AB: out.append(t[k:q.start()]+'false'); k=q.end(); n['flags']+=1
    t=''.join(out)+t[k:]; m=mask(t); out=[]; k=0
    for q in ISF.finditer(m):
        ln=m[m.rfind('\n',0,q.start())+1:q.start()]
        if re.match(r'\s*(?:static |virtual )?bool\s+$',ln): continue
        out.append(t[k:q.start()]+'false'); k=q.end(); n['state']+=1
    t=''.join(out)+t[k:]
    pos=0
    while 1:
        m=mask(t); q=re.compile(r'\b(if|while)\s*\(').search(m,pos)
        if not q: break
        a=q.end()-1; b=close(m,a); cond=t[a+1:b]
        if b<0 or not re.search(r'\bfalse\b',mask(cond)): pos=q.end(); continue
        v=simp(cond)
        if v==cond or v.strip()==cond.strip(): pos=q.end(); continue
        n['conds']+=1
        if q[1]=='while':
            t=t[:a+1]+{'T':'true','F':'false'}.get(v,v)+t[b:]; pos=q.end(); continue
        e=stmt(m,b+1); z=re.match(r'\s*else\b',m[e:]); e2=stmt(m,e+z.end()) if z else e
        if v not in 'TF': t=t[:a+1]+v+t[b:]; pos=q.end(); continue
        A=t[b+1:e]; B=t[e+z.end():e2] if z else ''
        keep=(A if v=='T' else B); s0=q.start()
        pre=m[:s0].rstrip(); chained=pre.endswith('else')
        if not keep.strip():
            keep=';' if chained or re.search(r'[)]$',pre) else ''
            if chained and v=='F' and not z:   # drop "else if(false) x"
                j=pre.rfind('else'); t=t[:j]+nl(t[j:e2])+t[e2:]; pos=j; continue
        t=t[:s0]+keep.lstrip()+('' if v=='F' else nl(''))+t[e2:]; pos=s0
    # ternaries and plain expressions
    t,k=re.subn(r'\bfalse\s*\?\s*("(?:[^"\\\n]|\\.)*"|[\w.:>()-]+)\s*:\s*','',t); n['ternary']+=k
    wr(p,t); n['files']+=1
print(dict(n))
MC={'FFlag':'FASTFLAG','DFFlag':'DYNAMIC_FASTFLAG','FInt':'FASTINT','DFInt':'DYNAMIC_FASTINT','FLog':'LOGGROUP','DFLog':'DYNAMIC_LOGGROUP','FString':'FASTSTRING','DFString':'DYNAMIC_FASTSTRING'}
k=0
for p in av[1:]:
    t=rd(p)
    t2=re.sub(r'(?m)^[ \t]*FASTLOG\w*\([^;\n]*;[^\n]*\n',lambda m:'\n' if any(x in m[0] for x in AB) else m[0],t)
    if p.endswith('.cpp'):
        m=mask(t2); use={(a,b) for a,b in re.findall(r'\b(D?F(?:Flag|Int|Log|String))::(\w+)',m) if a+'::'+b not in AB}
        need=[f'{MC[a]}({b})' for a,b in sorted(use) if not re.search(r'\b'+MC[a]+r'(?:VARIABLE)?\s*\(\s*'+b+r'\b',m) and not re.search(r'\b'+{'FLog':'LOGVARIABLE','DFLog':'DYNAMIC_LOGVARIABLE'}.get(a,'@')+r'\s*\(\s*'+b+r'\b',m)]
        if need:
            nd=[x for x in parse(t2)[1] if x[0] in('fn','ns','cls')]; lim=min(x[1] for x in nd) if nd else len(t2)
            ks=[q.end() for q in re.finditer(r'(?m)^[ \t]*#[ \t]*include[^\n]*\n',t2) if q.end()<=lim+400]; i=0
            for z in reversed(ks):
                pre=t2[:z]
                if len(re.findall(r'(?m)^[ \t]*#[ \t]*if',pre))==len(re.findall(r'(?m)^[ \t]*#[ \t]*endif',pre)): i=z; break
            t2=t2[:i]+'#include "FastLog.h"\n'+''.join(x+'\n' for x in need)+t2[i:]; k+=len(need)
    if t2!=t: wr(p,t2)
print('declared',k)
