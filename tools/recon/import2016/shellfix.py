"""shellfix.py DIR : 2013 bases of the shell classes whose 2016 base came later"""
import re,glob,sys
D=sys.argv[1]+'/'
rd=lambda p:open(p,encoding='latin1',newline='').read()
for f in glob.glob(D+'*.h')+glob.glob(D+'*.cpp'):
    t=rd(f); o=t
    t=re.sub(r'(class RobloxMainWindow\s*:\s*public )RobloxRibbonMainWindow',r'\1QMainWindow',t); t=re.sub(r'RobloxRibbonMainWindow\(this\)','QMainWindow()',t)
    t=re.sub(r'\bRobloxRibbonMainWindow::','QMainWindow::',t)
    t=re.sub(r'(class WebDialog\s*:\s*public )RobloxSavingStateDialog<QDialog>',r'\1QDialog',t); t=re.sub(r'RobloxSavingStateDialog<QDialog>\(\s*(\w+)[^)]*\)',r'QDialog(\1)',t)
    t=re.sub(r'\bRobloxSavingStateDialog<QDialog>::','QDialog::',t); t=re.sub(r'typedef RobloxSavingStateDialog<QDialog> (\w+);',r'typedef QDialog \1;',t)
    if t!=o: open(f,'w',encoding='latin1',newline='').write(t); print(f.split('/')[-1])
