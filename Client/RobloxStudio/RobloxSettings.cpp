/* RobloxStudio/RobloxSettings.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxSettings.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "RobloxSettings.h"

// Qt Headers
#include <QDomDocument>
#include <QFile>
#include <QDir>
#include <QApplication>
#include <QDesktopServices>

// Roblox Headers
#include "v8datamodel/ContentProvider.h"
#include "v8datamodel/DebugSettings.h"
#include "V8DataModel/Script.h"
//- #include "util/Statistics.h"

// Roblox Studio Headers
#include "RbxWorkspace.h"

#ifdef _WIN32
    #include "RobloxStudioVersion.h"
#endif

AppSettings& AppSettings::instance()
{			
	static AppSettings singleton;
	return singleton;
}

AppSettings::AppSettings()
: m_bIsScriptAssetUploadEnabled(false)
, m_bIsAnimationAssetUploadEnabled(false)
, m_bIsImageModelAssetUploadEnabled(false)
{
	QString executableFolder = QApplication::applicationDirPath();
	QFile file(executableFolder + "/AppSettings.xml");
	if (file.open(QIODevice::ReadOnly))
	{
		QDomDocument doc("appSettings");
		if (doc.setContent(&file)) 
		{
			QDomElement docElem = doc.documentElement();
			if(docElem.tagName() == "Settings")
			{
				QDomElement content = docElem.firstChildElement("ContentFolder");
				QString dummy = content.text();
				m_contentFolder = executableFolder + "/" + dummy;

				dummy.replace("content", "BuiltInPlugins");
				m_builtInPluginsFolder = executableFolder + "/" + dummy;

				content = docElem.firstChildElement("BaseUrl");				
				m_baseURL = content.text();

				content = docElem.firstChildElement("IsScriptAssetUploadEnabled");				
				m_bIsScriptAssetUploadEnabled = content.text() == "1";
				
				content = docElem.firstChildElement("IsAnimationAssetUploadEnabled");				
				m_bIsAnimationAssetUploadEnabled = content.text() == "1";

				content = docElem.firstChildElement("IsImageModelAssetUploadEnabled");				
				m_bIsImageModelAssetUploadEnabled = content.text() == "1";

				content = docElem.firstChildElement("CrashMenu");				
				m_bShowStudioCrashMenu = content.text() == "1";
#ifdef STUDIO_ADMIN_BUILD
				content = docElem.firstChildElement("AdminKey");				
				m_adminKey = content.text();
#endif
			}
		}
		file.close();
	}

#ifdef _WIN32
	m_tempLocation = QDir::homePath() + "/AppData/Local/Roblox";
#else
	m_tempLocation = QDesktopServices::storageLocation(QDesktopServices::DocumentsLocation) + "/Roblox";
#endif
	if(!QFile::exists(m_tempLocation))
		QDir().mkpath(m_tempLocation);
}

RobloxSettings::RobloxSettings()
:QSettings()
{
}

void RobloxSettings::saveAssets()
{
	STUB(0x7d000053);
}

void RobloxSettings::recoverAssets()
{
	STUB(0x7d000052);
}

QString RobloxSettings::getAssetFolder()
{
	return AppSettings::instance().contentFolder();
}

QString RobloxSettings::getBuiltInPluginsFolder()
{
	return AppSettings::instance().builtInPluginsFolder();
}

QString RobloxSettings::getBaseURL()
{
	return AppSettings::instance().baseURL();
}

QString RobloxSettings::getApiBaseURL()
{
	STUB(0x7d000051);
	return QString();
}

#ifdef STUDIO_ADMIN_BUILD
QString RobloxSettings::getAdminKey()
{
	return AppSettings::instance().adminKey();
}
#endif

QString RobloxSettings::getVersionString()
{
	QString version;
#ifdef _WIN32
	version = VER_FILEVERSION_STR;
	version.replace(',','.');
#else
	QString plistPath = QApplication::applicationDirPath() + "/../info.plist";
	QSettings settings(plistPath, QSettings::NativeFormat);
	version = settings.value("CFBundleShortVersionString").toString();
#endif
	RBX::DebugSettings::robloxVersion = version.toStdString();
	return version;

}

QString RobloxSettings::getTempLocation()
{
	return AppSettings::instance().tempLocation();
}

QString RobloxSettings::getResourcesFolder()
{
	QString resourcesFolder = QApplication::applicationDirPath();
#ifdef Q_WS_MAC
	resourcesFolder += "/../Resources";
#endif
	return resourcesFolder;
}

void RobloxSettings::initWorkspaceSettings()
{
	RbxWorkspace::isScriptAssetUploadEnabled = AppSettings::instance().isScriptAssetUploadEnabled();
	RbxWorkspace::isAnimationAssetUploadEnabled = AppSettings::instance().isAnimationAssetUploadEnabled();
	RbxWorkspace::isImageModelAssetUploadEnabled = AppSettings::instance().isImageModelAssetUploadEnabled();
	
}

bool RobloxSettings::showCrashMenu()
{
	return AppSettings::instance().showCrashMenu();
}
