"""errs.py LOG [n] : error lines grouped by source line"""
import re,sys,collections
W='/workspace/wave/Project-OGRE/'; D=collections.OrderedDict()
for l in open(sys.argv[1],errors='replace'):
    m=re.search(r'(/workspace\S+?|\S+?)\((\d+)\) : (?:fatal )?error (C\d+): (.*)',l)
    if m and m[3] not in('C2784','C2780'): D.setdefault((m[1],int(m[2])),[]).append(m[3]+' '+m[4].strip()[:120])
last=None
for (f,n),e in D.items():
    if f!=last: print('##',f.split('/')[-1]); last=f
    try: s=open(f,encoding='latin1').read().split('\n')[n-1].strip()[:150]
    except Exception: s=''
    print(n,s,'|',list(dict.fromkeys(e))[0])
