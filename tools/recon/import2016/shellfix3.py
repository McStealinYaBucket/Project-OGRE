"""shellfix3.py : after repair, the declarations moc needs"""
import re
S='/workspace/wave/Project-OGRE/Client/RobloxStudio/'
rd=lambda p:open(S+p,encoding='latin1',newline='').read()
def wr(p,t): open(S+p,'w',encoding='latin1',newline='').write(t)
t=rd('RobloxUser.h')
if not re.search(r'(?m)^\s*void currentUserReplied\(\);',t): t=t.replace('//- void currentUserReplied();','void currentUserReplied();',1); wr('RobloxUser.h',t)
t=rd('ScriptTextEditor.h'); t=re.sub(r'(?m)^[ \t]*//- (?:typedef RBX::DenseHashMap[^\n]*WikiLookup;)','	typedef boost::unordered_map<std::string, std::pair<int, std::string> > WikiLookup;',t); t=re.sub(r'(?m)^([ \t]*)//- (static WikiLookup)',r'\1\2',t)
if not re.search(r'(?m)^\s*(?:void|bool) showToolTip\(',t): t=re.sub(r'//- (void showToolTip\()',r'\1',t,1)
if not re.search(r'(?m)^\s*void showToolTip\(',t):
    i=t.rindex('};',0,t.index('#endif',len(t)//2) if '#endif' in t[len(t)//2:] else len(t)); print('no showToolTip decl')
wr('ScriptTextEditor.h',t)
t=rd('ScriptTextEditor.cpp'); t=t.replace('wikiLookup = WikiLookup("");','wikiLookup;')
if '//- static bool operator== (' in t:
    i=t.index('//- static bool operator== ('); L=t[i:].split('\n'); k=0
    while L[k].startswith('//-') or (not L[k].strip() and k<8): k+=1
    t=t[:i]+'bool operator== (const QTextEdit::ExtraSelection& lhs, const QTextEdit::ExtraSelection& rhs)\n{\n	return (lhs.cursor == rhs.cursor && lhs.format == rhs.format);\n}\n\n'+'\n'.join(L[k:])
elif 'static bool operator== (const QTextEdit' in t: t=t.replace('static bool operator== (const QTextEdit','bool operator== (const QTextEdit',1)
if 'bool operator== (const QTextEdit::ExtraSelection& lhs, const QTextEdit::ExtraSelection& rhs);' not in t: t=t.replace('#include "stdafx.h"','#include "stdafx.h"\n#include <QTextEdit>\nbool operator== (const QTextEdit::ExtraSelection& lhs, const QTextEdit::ExtraSelection& rhs);',1)
wr('ScriptTextEditor.cpp',t)
t=rd('moc_AuthenticationHelper.cpp'); i=t.index('void AuthenticationHelper::authenticationChanged('); j=t.index('\n}',i); b=t[i:j]
if ' const\n{' not in b: b2=b.replace(')\n{',') const\n{',1).replace('activate(this,','activate(const_cast<AuthenticationHelper *>(this),'); t=t[:i]+b2+t[j:]; wr('moc_AuthenticationHelper.cpp',t)
t=rd('moc_RbxContent.cpp'); t=t.replace('{ bool _r = _t->Upload','{ QString _r = _t->Upload').replace('*reinterpret_cast< bool*>(_a[0]) = _r','*reinterpret_cast< QString*>(_a[0]) = _r',1); wr('moc_RbxContent.cpp',t)
