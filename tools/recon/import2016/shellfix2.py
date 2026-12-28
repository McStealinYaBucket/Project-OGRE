"""shellfix2.py DIR : hand corrections of the 2016 shell towards 2013"""
import re,sys,glob
D=sys.argv[1]+'/'
rd=lambda p:open(D+p,encoding='latin1',newline='').read()
def wr(p,t): open(D+p,'w',encoding='latin1',newline='').write(t)
def cut(t,a,b,incl=False):
    i=t.find(a)
    if i<0: print('no',a[:50]); return t
    j=t.find(b,i)
    if j<0: print('no end',b[:50]); return t
    return t[:i]+t[j+(len(b) if incl else 0):]
t=rd('RobloxMainWindow.h'); t=re.sub(r'class RobloxMainWindow\s*:\s*public QMainWindow(?!,)','class RobloxMainWindow: public QMainWindow, public Ui::RBXMainWindow',t); wr('RobloxMainWindow.h',t)
t=rd('RobloxMainWindow.cpp')
t=cut(t,'		RBX::HttpFuture settingsFuture','		AuthenticationHelper::Instance().authenticateUserAsync(urlArg')
t=cut(t,'		// set up external analytics reporting variables','        //initializing textOutputWidget early')
t=t.replace('RBX::Game::globalInit(true);','RBX::Game::globalInit();').replace('Roblox::globalInit(urlArg, ticketArg, settingsFuture);','Roblox::globalInit(urlArg, ticketArg);')
t=re.sub(r'(?m)^[^\n]*(?:reportGameStatus|RibbonStyle::setStyleVersion|setBrowserTrackerId|BrowserTrackerId|StudioDeviceEmulator|CSGMeshFactory|useDefaultTimeouts)[^\n]*\n','',t)
i=t.find('        \n		{\n#ifdef __APPLE__\n			int useCurlPercentage'); 
if i<0: i=t.find('		{\n#ifdef __APPLE__\n			int useCurlPercentage')
j=t.find('RBX::Http::SetUseCurl(useCurl);',i); j=t.find('\n',t.find('}',j))+1; t=t[:i]+t[j:] if i>0 else (print('no curl') or t)
t=re.sub(r'\n[ \t]*#ifdef _WIN32\s*\n\s*#endif','',t)
t=re.sub(r'RBX::RobloxGoogleAnalytics::lotteryInit\(googleAnalyticsAccountPropId,.*?\);','RBX::RobloxGoogleAnalytics::init(googleAnalyticsAccountPropId, 5, "studio");',t,flags=re.S)
t=t.replace('RBX::ClientAppSettings::singleton().GetValueGoogleAnalyticsAccountPropertyID()','"UA-43420590-3"')
t=re.sub(r'RobloxApplicationManager::instance\(\)\.getApplicationCount\(\) == 1 && ','',t)
t=t.replace('trackEventWithoutThrottling','trackEvent')
t=re.sub(r'\n[ \t]*if \(isRibbonStyle\(\)\)\s*\{\s*setupRibbonBar\(\);\s*\}\s*else\s*\{\s*setupViewMenu\(\);\s*\}','\n		setupViewMenu();',t)
t=re.sub(r'if \(AuthoringSettings::singleton\(\)\.getUIStyle\(\) == AuthoringSettings::Ribbon\)\s*\{[^}]*\}','',t)
wr('RobloxMainWindow.cpp',t)
t=rd('main.cpp')
t=re.sub(r'(?m)^[^\n]*(?:BrowserTrackerId|RBXPROFILER_\w+|RobloxApplicationManager::instance)[^\n]*\n','',t)
t=cut(t,'			boost::scoped_ptr<DumpErrorUploader> dumpErrorUploader;','			return retVal;')
t=re.sub(r'(?m)^[^\n]*EnableImmediateCrashUpload[^\n]*\n','',t); t=t.replace('vi.GetFileVersionAsDotString()','vi.GetFileVersionAsString()'); wr('main.cpp',t)
t=rd('Roblox.h'); t=re.sub(r'globalInit\(const QString& urlArg, const QString& ticketArg, RBX::HttpFuture& settingsFuture\)','globalInit(const QString& urlArg, const QString& ticketArg)',t); wr('Roblox.h',t)
t=rd('Roblox.cpp'); t=re.sub(r'globalInit\(const QString& urlArg, const QString& ticketArg, RBX::HttpFuture& settingsFuture\)','globalInit(const QString& urlArg, const QString& ticketArg)',t)
t=re.sub(r'(?m)^[^\n]*(?:SetUseStatistics|configureBasedOnFastFlags|RBX::Profiler::)[^\n]*\n','',t); i=t.find('    {\n        RBX::Reflection::ClassDescriptor* classDesc = &RBX::SurfaceLight'); j=t.find('\n}',i); t=t[:i]+t[j+1:] if i>0 else t; wr('Roblox.cpp',t)
