"""sym.py MAP ADDR.. | sym.py MAP -f file : resolve addresses in our exe"""
import sys,re,bisect,subprocess
S=[]
for l in open(sys.argv[1],errors='replace'):
    m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(.*)',l)
    if m: S.append((int(m[2],16),m[1],m[3].strip()))
S.sort(); K=[s[0] for s in S]
def r(a):
    i=bisect.bisect_right(K,a)-1; s=S[i]; n=subprocess.run(['llvm-undname',s[1]],capture_output=True,text=True).stdout.split('\n')
    return f'{a:08x} +{a-s[0]:#x} {(n[1] if len(n)>1 and n[1] else s[1])[:170]} | {s[2]}'
if sys.argv[2]=='-f':
    seen=set()
    for l in open(sys.argv[3],errors='replace'):
        for h in re.findall(r'\b0x(00[0-9a-f]{6})\b|\b(00[4-9a-f][0-9a-f]{5})\b',l):
            a=int(h[0] or h[1],16)
            if 0x401000<=a<K[-1] and a not in seen: seen.add(a); print(r(a))
else:
    for x in sys.argv[2:]: print(r(int(x,16)))
