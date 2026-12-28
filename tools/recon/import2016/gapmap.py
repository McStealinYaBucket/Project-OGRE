"""gapmap.py score.json : unpaired / partial STUDIO functions by source file (nearest assert-string owner in address order)"""
import json,csv,bisect,collections,re,sys,struct,pefile
D=json.load(open(sys.argv[1]))['data']; ok={int(x['address'],16) for x in D if x.get('matching')==1.0}; part={int(x['address'],16) for x in D}-ok
F={int(r['address'],16):int(r['size']) for r in csv.DictReader(open('ida/exports/STUDIO-functions.csv'))}; K=sorted(F)
pe=pefile.PE('bin/studio/RobloxStudioBeta.exe',fast_load=True); B=0x400000; M=bytes(pe.get_memory_mapped_image())
S={}
for m in re.finditer(rb'C:\\BuildAgent\\work\\fa0a2141fe3d2f4d\\(Client\\[ -~]*?\.(?:cpp|c|cxx))(?=[\0:])',M): S[B+m.start()]=m[1].decode()
own={}
lo,hi=0x1000,0x7a0000
for v,f in S.items():
    p=b'\x68'+struct.pack('<I',v); j=M.find(p)
    while j>=0:
        a=B+j; i=bisect.bisect(K,a)-1
        if K[i]<=a<K[i]+F[K[i]]: own[K[i]]=f
        j=M.find(p,j+1)
E=sorted(own); C=collections.defaultdict(lambda:[0,0,0,0])
for a in K:
    i=bisect.bisect(E,a)-1; f=own[E[i]] if i>=0 else '?'; g=own[E[i+1]] if i+1<len(E) else f
    k=f if f==g else f+' .. '+g.split('\\')[-1]
    c=C[k]; c[0]+=1; c[1]+=a in ok; c[2]+=a in part; c[3]+=(a not in ok and a not in part)
print(len(S),'files',len(own),'owners')
for k,c in sorted(C.items(),key=lambda x:-x[1][3])[:int(sys.argv[2]) if len(sys.argv)>2 else 60]: print(c,k)
