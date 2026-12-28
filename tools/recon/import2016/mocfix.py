"""mocfix.py : every signal and slot in 2013's QMetaObjects is declared, slots have a body, moc files use the header's own argument types"""
import re,json,glob,os
exec(open('/workspace/ogretools/repair.py').read().split("hist=collections")[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}").replace("LIB=sys.argv[1]; J=sys.argv[2]","LIB='';J='1'").replace("RN=int(sys.argv[4]) if len(sys.argv)>4 else 14","RN=1"))
S=W+'Client/RobloxStudio/'; D=json.load(open('/tmp/mocdecl.json')); n=collections.Counter()
norm=lambda a:re.sub(r'\s+','',re.sub(r'\b(?:const|QTSTUB)\b|&','',a))
def args(s):
    out=[];d=0;k=''
    for ch in s:
        if ch in '(<': d+=1
        if ch in ')>': d-=1
        if ch==',' and d==0: out.append(k); k=''
        else: k+=ch
    if k.strip() and k.strip()!='void': out.append(k)
    return out
def ty(a):
    a=re.sub(r'=.*','',a).strip(); m=re.match(r'(.*[\s*&>])(\w+)$',a,re.S); return (m[1] if m and m[1].strip() not in('const','unsigned','struct','class') else a).strip()
HF={f:rd(f) for f in glob.glob(S+'*.h')}; CF={f:rd(f) for f in glob.glob(S+'*.cpp') if '/moc_' not in f}; allc='\n'.join(mask(t) for t in CF.values())
for h,L in D.items():
    for cls,name,ret,ar,kind,acc in L:
        for f,t in HF.items():
            m=mask(t); q=re.search(r'\b(?:class|struct)\s+(?:\w+\s+)?'+cls+r'\b(?!\s*[;<>])[^;{]*\{',m)
            if q: break
        else: n['no class']+=1; continue
        d=0
        for e in range(q.end()-1,len(m)):
            d+=(m[e]=='{')-(m[e]=='}')
            if d==0: break
        want=[norm(ty(a)) for a in args(ar)]; ok=None
        for z in re.finditer(r'(?<![\w:.>])'+name+r'\s*\(',m[q.end():e]):
            i=q.end()+z.end(); d=1; j=i
            while d: d+=(m[j]=='(')-(m[j]==')'); j+=1
            A=args(t[i:j-1])
            if [norm(ty(a)) for a in A[:len(want)]]==want and (len(A)==len(want) or '=' in A[len(want)]): ok=A; break
        if ok is None:
            decl=f'\n{"Q_SIGNALS" if kind=="signal" else acc+" Q_SLOTS" if kind=="slot" else acc}:\n\t{ret} {name}({ar});\t// 2013 QMetaObject\n'
            k=t.rfind('\n',0,e)+1; HF[f]=t[:k]+decl.lstrip('\n')+t[k:]; n['declared '+kind]+=1; ok=args(ar)
        if kind=='signal':
            g=S+'moc_'+h.replace('.h','.cpp')
            if not os.path.exists(g): g=next((x for x in glob.glob(S+'moc_*.cpp') if cls+'::'+name in rd(x)),None)
            if g:
                x=rd(g); 
                def rp(z):
                    if len(args(z[1]))!=len(want) or [norm(ty(a)) for a in args(z[1])]!=want: return z[0]
                    return f'void {cls}::{name}('+', '.join(f'{ty(a)} _t{i+1}' for i,a in enumerate(ok[:len(want)]))+')'
                y=re.sub(r'void '+cls+'::'+name+r'\(([^\n]*)\)(?=\n\{)',rp,x)
                if y!=x: wr(g,y); n['moc args']+=1
        else:
            have=[len(args(z)) for z in re.findall(r'\b'+cls+'::'+name+r'\s*\(([^{;]*?)\)\s*(?:const)?\s*\{',allc)]
            inl=re.search(r'\b'+name+r'\s*\([^;{}]*\)\s*(?:const)?\s*\{',m[q.end():e])
            if not inl and not any(a>=len(want) for a in have):
                c=next((x for x in CF if re.search(r'\b'+cls+'::',mask(CF[x]))),None) or next((x for x in CF if os.path.basename(x)==os.path.basename(f).replace('.h','.cpp')),None)
                if not c: n['no cpp']+=1; print('no cpp',cls,name); continue
                uid[0]+=1; r=ret.strip()
                CF[c]=CF[c].rstrip()+f'\n\n{ret} {cls}::{name}({re.sub("=[^,]*","",",".join(ok))})\n{{\n\tSTUB(0x7e{uid[0]&0xffffff:06x});'+('' if r in('','void') else f'\n\treturn {r}();' if not r.endswith("*") else '\n\treturn 0;')+'\n}\n'; n['body']+=1
                if 'decomp.h' not in CF[c]: CF[c]=CF[c].replace('\n#include','\n#include "decomp.h"\n#include',1)
for G in(HF,CF):
    for f,t in G.items():
        if t!=rd(f): wr(f,t)
print(dict(n))
