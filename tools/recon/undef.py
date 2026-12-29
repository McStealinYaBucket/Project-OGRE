"""undef.py BUILD : functions/data referenced by the exe's objects that no object, lib or stub defines (what /FORCE hides)"""
import sys,os,re,subprocess,glob,collections
R='/workspace/Project-OGRE/'; b=R+sys.argv[1]; x='studio' if 'studio' in b else 'player'
objs=[f for f in glob.glob(b+'/**/*.obj',recursive=True) if ('player_client' if x=='studio' else 'studio_client') not in f and ('player_stubs' if x=='studio' else 'studio_stubs') not in f and '/boost.dir/' not in f and '/Log.dir/' not in f]
D=set();U=collections.defaultdict(set);gl=[]
def nm(fs):
    p=subprocess.run(['llvm-nm','--no-sort']+fs,capture_output=True,text=True)
    if len(fs)>1: cur=None
    else: cur=fs[0]
    for l in p.stdout.split('\n'):
        if l.endswith(':'): cur=l[:-1]; continue
        m=re.match(r'^([0-9a-f]{8})? *([A-Za-z]) (\S+)$',l.strip() if l[:1]!=' ' else ' '*0+l.strip())
        if not m: continue
        if m[2]=='U': U[m[3]].add(os.path.basename(cur))
        else: D.add(m[3])
for i in range(0,len(objs),60): nm(objs[i:i+60])
libs=glob.glob(R+'toolchain/msvc9/**/*.[lL]ib',recursive=True)+glob.glob(R+'3rdparty/_downloads/qt-4.8.5/lib/*4.lib')+glob.glob(b+'/*.lib')
libs=[l for l in libs if re.search(r'(msvcrt|msvcprt|kernel32|user32|gdi32|advapi32|shell32|ole32|oleaut32|uuid|ws2_32|wininet|winmm|comctl32|shlwapi|version|dbghelp|psapi|atls|comsuppw|oldnames|iphlpapi|urlmon|crypt32|dxguid|d3d9|dsound|ddraw|strmiids|wbemuuid|winhttp|comdlg32|secur32|dnsapi|htmlhelp|Qt\w+4|tbb|boost|Log|VMProtect\w*|fmod\w*)\.lib$',l,re.I) and '/amd64' not in l.lower() and '/x64' not in l.lower() and '/ia64' not in l.lower()]
for l in libs:
    for n in re.findall(r' [A-Za-z] (\S+)$',subprocess.run(['llvm-nm',l],capture_output=True,text=True).stdout,re.M): D.add(n)
A=set(re.findall(r'/alternatename:(\S+?)=',open(glob.glob(R+f'Client/_generated/{x}/stubs_00.cpp')[0]).read()))
miss=[n for n in U if n not in D and not n.startswith(('__imp_',)) or (n.startswith('__imp_') and n not in D)]
N=sorted(n for n in miss if n not in A); un=subprocess.run(['llvm-undname']+N,capture_output=True,text=True).stdout.split('\n\n') if N else []
dn={}
for k in un:
    k=k.strip().split('\n')
    if len(k)>1: dn[k[0]]=k[1]
for n in N: print(dn.get(n,n)[:190],'<-',','.join(sorted(U[n]))[:80])
print(len(N),'undefined;',len([a for a in A if a in U and a not in D]),'live stubs')
