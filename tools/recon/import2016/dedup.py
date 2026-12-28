import re
S={}
for f in('/tmp/bp3.log','/tmp/s5.txt'):
    for l in open(f,errors='replace'):
        m=re.match(r'(\S+?)\.obj : error LNK2005: .*\((\?\S+)\) already defined in (\S+)',l)
        if m: S[m[2]]=(m[1],m[3])
p='Client/App/v8tree/EnumDescs.cpp'
L=open(p,encoding='latin1',newline='').read().replace('\r\n','\n').split('\n')
B=[];i=0
while i<len(L):
    if L[i].strip()=='template<>':
        o=i
        while L[o].strip()!='{': o+=1
        c=o
        while not(L[c].strip()=='}' and L[c].index('}')==L[o].index('{')): c+=1
        s=i
        while re.match(r'\s*// (FUNCTION|STUB|SYNTHETIC|TEMPLATE): ',L[s-1]): s-=1
        B.append((s,c,' '.join(x.strip() for x in L[i+1:o]))); i=c
    elif L[i].startswith('template<> ') and 'convert<' in L[i]: B.append((i,i,L[i]))
    i+=1
rm=set();miss=0
for s,(o,other) in S.items():
    if o!='EnumDescs.cpp': continue
    m=re.match(r'\?\?(0\?\$EnumDesc|\$convert)@W4([\w@]+?)@@',s); w=[x for x in m[2].split('@') if x!='RBX']
    k='::EnumDesc(' if m[1][0]=='0' else 'Variant::convert<'
    h=[b for b in B if k in b[2] and re.search(r'(EnumDesc|convert)<\s*(?:enum )?(?:[\w]+::)*?'+(r'(?:'+w[1]+'::)?' if len(w)>1 else '')+w[0]+r'\s*>',b[2])]
    if len(h)!=1: miss+=1; print(len(h),s[:90],[x[2][:80] for x in h])
    for x in h: rm|=set(range(x[0],x[1]+1)); 
open(p,'w',encoding='latin1',newline='').write('\n'.join(l for i,l in enumerate(L) if i not in rm)); print('lines removed',len(rm),'miss',miss)
