import json,sys
def ld(f): return {e['address']:(e.get('matching',0)>=1 or e.get('effective'),e.get('type',1),e.get('stub'),e['name'],e.get('matching',0)) for e in json.load(open(f))['data']}
a=ld(sys.argv[1]); f=lambda d:sum(1 for v in d.values() if v[0]); g=lambda d:sum(1 for v in d.values() if v[0] and v[1]==1)
print(sys.argv[1],'entries@100',f(a),'functions@100',g(a),'of',len(a))
if len(sys.argv)>2:
    b=ld(sys.argv[2]); print(sys.argv[2],'entries@100',f(b),'functions@100',g(b)); lost=[k for k in a if a[k][0] and not(k in b and b[k][0])]; gain=[k for k in b if b[k][0] and not(k in a and a[k][0])]; print('lost',len(lost),'gained',len(gain))
    for k in lost[:int(sys.argv[3]) if len(sys.argv)>3 else 15]: print('  lost',k,a[k][3][:80],b.get(k,('','','','',None))[4])
