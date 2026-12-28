"""fixret.py CFG... : a stub of a function that returns a value returns one"""
import re,sys,json,os,collections
sys.argv,av=['x','App','1','/tmp/none.json'],sys.argv
exec(open('/workspace/ogretools/repair.py').read().split('# --- where each')[0].replace("cfg=json.load(open(sys.argv[3]))","cfg={'edit':[],'src':[]}"))
n=0; F=set()
for a in av[1:]:
    c=json.load(open(a)); F|=set(c['src'])|set(c['edit'])|set(c.get('region',[]))
for e in sorted(F):
    if not os.path.exists(W+e): continue
    raw=open(W+e,encoding='latin1',newline='').read(); crlf='\r\n' in raw; t=raw.replace('\r\n','\n')
    if 'STUB(' not in t: continue
    m,nodes,st=parse(t); E=[]
    for k,s,o,cl,d in nodes:
        if k!='fn': continue
        b=m[o+1:cl]
        if not re.fullmatch(r'\s*STUB\(0x[0-9a-fA-F]+\);\s*',b): continue
        sig=re.sub(r'(?m)^[ \t]*#[^\n]*','',m[s:o]); q=re.search(r'((?:\w+(?:<[^(){};]*?>)?\s*::\s*)*(?:~?\w+|operator\s*[^\s(]+))\s*\(',sig)
        if not q: continue
        nm=q[1]; r=re.sub(r'(?:public|private|protected)\s*(?:Q_SLOTS|slots)?\s*:(?!:)','',sig[:q.start()]); r=re.sub(r'\b(virtual|static|inline|explicit|__forceinline|friend|extern|RBX_\w+)\b','',r); r=re.sub(r'template\s*<.*?>\s*(?=[\w:])','',r,flags=re.S); r=' '.join(r.split())
        parts=[x.strip() for x in nm.split('::')]
        if not r or r=='void' or '~' in nm or (len(parts)>1 and re.sub('<.*','',parts[-2])==parts[-1]): continue
        if r.endswith('&'): y=re.sub(r'^const | const$','',r[:-1].strip()).strip(); x=f'static {y} value; return value;'
        elif r.endswith('*') or r in('HRESULT','LRESULT','HWND','HINSTANCE'): x='return 0;'
        else: x=f'return {re.sub("^const ","",r)}();' if ' ' not in re.sub('^const ','',r) or '<' in r else 'return 0;'
        E.append((cl,'	'+x+'\n'))
    for p,x in reversed(E): 
        k=t.rfind('\n',0,p)+1; t=t[:k]+x+t[k:] if not t[k:p].strip() else t[:p]+' '+x.strip()+' '+t[p:]
    if E: n+=len(E); open(W+e,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if crlf else t)
print('returns added',n)
