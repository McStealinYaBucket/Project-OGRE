"""vt.py [-p] VTABLE_ADDR|ClassName [n] : dump vftables (slot, target, name)"""
import sys,struct,re
sys.path=[p for p in sys.path if p not in('/workspace/ogretools','')]
import capstone
sys.path.append('/workspace/ogretools'); from odis import Img
A=sys.argv[1:]; T='STUDIO'
if A[0]=='-p': T='PLAYER'; A.pop(0)
I=Img(T); n=int(A[1]) if len(A)>1 else 80
V=[int(A[0],16)] if re.fullmatch(r'(0x)?[0-9a-f]{6,8}',A[0]) else [a for a,s in I.N.items() if ('??_7'+A[0]+'@') in s or (A[0]+"::`vftable'") in s]
for v in V:
    print(hex(v),I.name(v))
    for k in range(n):
        t=struct.unpack('<I',I.b(v+4*k,4))[0]
        if not I.t0<=t<I.t1 or (k and (v+4*k) in I.N and 'vftable' in I.N[v+4*k]): break
        print(f'  {4*k:#05x} {t:#x} {I.F.get(t,(0,))[0]} {I.name(t)}')
