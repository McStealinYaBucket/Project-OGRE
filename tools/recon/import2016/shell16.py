import re,os,json,struct,subprocess,shutil,glob,pefile,sys
W='/workspace/wave/Project-OGRE/'; S=W+'Client/RobloxStudio/'; R='/workspace/ref2016/RobloxStudio/'; Q=W+'3rdparty/_downloads/qt-4.8.5/'
rd=lambda p:open(p,encoding='latin1',newline='').read().replace('\r\n','\n')
def wr(p,t): open(p,'w',encoding='latin1',newline='').write(t)
moc=json.load(open('/workspace/snap/moc.json'))
pe=pefile.PE('/workspace/Project-OGRE/bin/studio/RobloxStudioBeta.exe',fast_load=True); B=pe.OPTIONAL_HEADER.ImageBase; M=bytes(pe.get_memory_mapped_image()); pe.parse_data_directories(directories=[1])
imp={i.address:(i.name or b'').decode() for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
byobj={x['obj']:x for x in moc}
for x in moc:
    j=M.find(b'\xa3'+struct.pack('<I',x['obj'])); x['base']=None
    if j>0 and M[j-5]==0xa1: v=struct.unpack_from('<I',M,j-4)[0]; m=re.match(r'\?staticMetaObject@(\w+)@@',imp.get(v,'')); x['base']=m and m[1]
    if not x['base']:
        v=struct.unpack_from('<I',M,x['obj']-B)[0]
        if v in byobj: x['base']=byobj[v]['cls']
FILES='AuthenticationHelper AuthoringSettings AutoSaveDialog CommonInsertWidget DebuggerClient DebuggerWidgets DocDockManager DocDockWidget DocTabManager FindDialog InsertObjectListWidget InsertObjectListWidgetItem InsertServiceDialog MachineConfig PropertyItems RbxContent RbxWorkspace RenderStatsItem Roblox RobloxBasicDoc RobloxBrowser RobloxCookieJar RobloxCustomWidgets RobloxDiagnosticsView RobloxDocManager RobloxIDEDoc RobloxMainWindow RobloxNetworkAccessManager RobloxNetworkReply RobloxObjectBrowserDoc RobloxPluginHost RobloxPropertyWidget RobloxReportView RobloxScriptDoc RobloxScriptReview RobloxSettings RobloxSettingsDialog RobloxStudioVerbs RobloxTaskScheduler RobloxTextOutputWidget RobloxToolBox RobloxTreeWidget RobloxUser RobloxView RobloxWebDoc RobloxWebPage ScriptSideWidget ScriptSyntaxHighlighter ScriptTextEditor ShortcutHelpDialog UpdateUIManager UserInput WebDialog ogrewidget QtUtilities FunctionMarshaller RobloxPrizeAwarder StudioUtilities StudioSerializerHelper main'.split()
HD='/* RobloxStudio/%s -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */\n'
edit=[];src=[];hdr={}
os.makedirs(S,exist_ok=True)
RH={f.lower():f for f in os.listdir(R)}
for f in FILES:
    if f+'.cpp' in os.listdir(R): wr(S+f+'.cpp',HD%(f+'.cpp')+rd(R+f+'.cpp')); src.append('Client/RobloxStudio/'+f+'.cpp'); edit.append(src[-1])
# headers: every one our files include and 2016 has (transitively)
todo=[rd(S+os.path.basename(s)) for s in src]; seen=set()
while todo:
    t=todo.pop()
    for inc in re.findall(r'^\s*#\s*include\s*["<]([^">]+)[">]',t,re.M):
        k=os.path.basename(inc.replace('\\','/')).lower()
        if '/' in inc or k in seen or k not in RH: continue
        seen.add(k); f=RH[k]; x=rd(R+f)
        if k!='stdafx.h': hdr[f]=x
        wr(S+f,HD%f+x); edit.append('Client/RobloxStudio/'+f); todo.append(x)
print(len(src),'sources',len(edit)-len(src),'headers',sorted(set(hdr)-{f+'.h' for f in FILES}))
# --- moc from the exe
C={x['cls']:x for x in moc}; where={}
for f,t in hdr.items():
    for m in re.finditer(r'^[ \t]*class\s+(?:\w+_API\s+)?(\w+)\s*(?::|\n|\{)(?!\s*;)',t,re.M):
        if m[1] in C or 'QtUtilities::'+m[1] in C: where.setdefault(m[1] if m[1] in C else 'QtUtilities::'+m[1],(f,m.start()))
print('moc classes without a header:',[c for c in C if c not in where],'bases unknown',[c for c in C if not C[c]['base']])
g={}
for c,(f,p) in where.items(): g.setdefault(f,[]).append((p,c))
extra={}
os.makedirs('/tmp/moc',exist_ok=True); env=dict(os.environ,WINEDEBUG='-all',WINEPREFIX=W+'toolchain/wineprefix')
for f,L in sorted(g.items()):
    h=''
    for p,c in sorted(L):
        x=C[c]; b=x['base'] or 'QObject'; ns=c.split('::')[:-1]; n=c.split('::')[-1]; body=''
        for m in x['methods']:
            kind={0:'method',4:'signal',8:'slot'}[m['flags']&0xc]; acc={0:'private',1:'protected',2:'public'}[m['flags']&3]
            args=m['sig'][m['sig'].index('(')+1:-1]; nm=m['sig'][:m['sig'].index('(')]; pn=m['params'].split(',') if m['params'] else []
            ty=[]; d=0; cur=''
            for ch in args:
                d+=(ch=='<')-(ch=='>')
                if ch==',' and d==0: ty.append(cur); cur=''
                else: cur+=ch
            if cur: ty.append(cur)
            a=', '.join((t+' '+(pn[i] if i<len(pn) else '')).strip() for i,t in enumerate(ty)); r=m['ret'] or 'void'
            body+=('signals:' if kind=='signal' else f'{acc} slots:' if kind=='slot' else f'{acc}:')+f'\n    {"Q_INVOKABLE " if kind=="method" else ""}{r} {nm}({a});\n'
            extra.setdefault(f,[]).append((c,nm,r,a,kind,acc))
        h+=''.join(f'namespace {q} {{\n' for q in ns)+f'class {n} : public {b}\n{{\n    Q_OBJECT\n{body}}};\n'+'}\n'*len(ns)
    wr('/tmp/moc/'+f,h); o=subprocess.run(['wine',Q+'bin/moc.exe','-nw','Z:\\tmp\\moc\\'+f],capture_output=True,env=env); t=o.stdout.decode('latin1').replace('\r\n','\n')
    if 'staticMetaObject' not in t: print('moc failed',f,o.stderr[-200:]); continue
    t=re.sub(r'#include "[^"]*'+re.escape(f)+'"',f'#include "{f}"',t); wr(S+'moc_'+f[:-2]+'.cpp',t); src.append('Client/RobloxStudio/moc_'+f[:-2]+'.cpp')
json.dump({'src':src,'edit':edit},open('/tmp/s1.json','w')); json.dump(extra,open('/tmp/mocdecl.json','w')); print('moc files',sum('moc_' in s for s in src))
# lines of the staticMetaObject.cast assert, ours against 2013's
s13={m[1].decode():int(m[2]) for m in re.finditer(rb'(moc_\w+)\.cpp:(\d+)',M)}
ok=bad=0
for f in glob.glob(S+'moc_*.cpp'):
    b=os.path.basename(f)[:-4]; l=[i+1 for i,x in enumerate(rd(f).split('\n')) if 'staticMetaObject.cast(_o)' in x]
    v=[int(m[2]) for m in re.finditer(rb'('+b.encode()+rb')\.cpp:(\d+)',M)]
    if sorted(l)==sorted(v): ok+=1
    else: bad+=1; print(b,'ours',l,'2013',v)
print('assert lines agree',ok,'differ',bad)
