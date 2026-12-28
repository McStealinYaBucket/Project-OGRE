import json,collections,re,sys
L=lambda p:{int(e['address'],16):e for e in json.load(open(p))['data']}
ok=lambda e:bool(e and(e['matching']>=1 or e.get('effective')))
a=L(sys.argv[1]);b=L(sys.argv[2])
lost=[x for x in a if ok(a[x]) and not ok(b.get(x))]; print('lost',len(lost),'gained',sum(ok(b[x]) and not ok(a.get(x)) for x in b),'gone',sum(x not in b for x in lost))
C=collections.Counter()
for x in lost:
    n=(b.get(x) or a[x])['name']; n=re.sub(r'<.*','<>',n) if '<' in n else n.rsplit('::',1)[0]
    C[(n[:70],'gone' if x not in b else round(b[x]['matching'],1))]+=1
for k,v in C.most_common(int(sys.argv[3])): print(v,*k)
