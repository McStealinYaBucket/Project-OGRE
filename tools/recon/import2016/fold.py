import subprocess,re,glob
H=subprocess.run("git grep -h -E '// (FUNCTION|STUB): (PLAYER|STUDIO) 0x[0-9a-f]+ FOLDED' HEAD -- Client",shell=True,capture_output=True,text=True,errors='replace').stdout
K={(t,a):k for k,t,a in re.findall(r'// (FUNCTION|STUB): (PLAYER|STUDIO) (0x[0-9a-f]+) FOLDED',H)}; print('in HEAD',len(K)); n=0
for f in glob.glob('Client/**/*.*',recursive=True):
    if not f.endswith(('.h','.cpp')): continue
    t=open(f,encoding='latin1',newline='').read()
    def r(m):
        global n
        k=K.get((m[2],m[3]))
        if not k: return m[0]
        n+=1; return f'// {k}: {m[2]} {m[3]} FOLDED'
    t2=re.sub(r'// (FUNCTION|STUB): (PLAYER|STUDIO) (0x[0-9a-f]+)(?=[ \t]*\r?$)',r,t,flags=re.M)
    if t2!=t: open(f,'w',encoding='latin1',newline='').write(t2)
print('restored',n)
