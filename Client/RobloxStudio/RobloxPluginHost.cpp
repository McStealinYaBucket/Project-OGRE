/* RobloxStudio/RobloxPluginHost.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxPluginHost.cpp
 * Copyright (c) 2013 ROBLOX Corp. All rights reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "RobloxPluginHost.h"

// Qt Headers
#include <QDir>
#include <QFileInfo>
#include <QStringList>
#include <QTextStream>
#include <QThread>
#include <QToolBar>
#include <QIODevice>

// Roblox Headers
#include "GfxBase/ViewBase.h"
#include "V8DataModel/ScriptContext.h"
#include "Util/ProtectedString.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/PluginManager.h"
#include "V8DataModel/Stats.h"
#include "V8DataModel/Workspace.h"
#include "v8datamodel/ContentProvider.h"
#include "V8Xml/Serializer.h"
#include "V8Xml/WebParser.h"
#include "V8Xml/XmlSerializer.h"

// Roblox Studio Headers
#include "AuthoringSettings.h"
#include "RobloxCustomWidgets.h"
#include "RobloxDocManager.h"
#include "RobloxIDEDoc.h"
#include "RobloxMainWindow.h"
#include "RobloxSettings.h"
#include "RobloxUser.h"
#include "UpdateUIManager.h"
#include "RobloxQuickAccessConfig.h"
#include "RobloxContextualHelp.h"
#include "IRobloxDoc.h"
#include "QtUtilities.h"

#include "Util/RobloxGoogleAnalytics.h"
#include "PluginAction.h"

#include "CSGOperations.h"
//- #include "v8datamodel/PartOperation.h"
//- #include "V8DataModel/NonReplicatedCSGDictionaryService.h"
#include "V8DataModel/ChangeHistory.h"
#include "V8Xml/SerializerBinary.h"
#include "V8Tree/Service.h"

#include "rbx/make_shared.h"

Q_DECLARE_METATYPE(QList<int>);

FASTFLAG(StudioEnableGameAnimationsTab)

FASTFLAGVARIABLE(EnableCSGScripting, true)
FASTFLAGVARIABLE(StudioDisableToolbarUpdateOnButtonActive, false)

static const QString PluginToolbarName = "Plugins";
static const QString TerrainToolbarName = "Terrain";
static const QString TransformToolbarName = "Transform";
static const QString SmoothTerrainToolbarName = "Smooth Terrain";

int RobloxPluginHost::m_NextID = 1;
static const char* kFailedToLoadPluginIconIcon = "/textures/ui/CloseButton_dn.png";

FASTFLAG(GoogleAnalyticsTrackingEnabled)

static const char* kPluginFileName = "Plugin.rbxm";
static const char* kAssetVersionJsonKey = "AssetVersion";
static const char* kEnabledJsonKey = "Enabled";
static const char* kPluginSettingsFileName = "settings.json";

static const char* kIsChecked = "isChecked";
static const char* kIsVisible = "isVisible";

// STUB: STUDIO 0x0048e0d0
RobloxPluginHost::RobloxPluginHost(QObject* pParent)
    : QObject(pParent),
      m_PluginsToolbar(NULL),
      m_TerrainToolbar(NULL),
	  m_ConvertToSmoothID(0)
{
    RBX::PluginManager::singleton()->setStudioHost(this);

    installEventFilter(this);
}

// STUB: STUDIO 0x0048e250
RobloxPluginHost::~RobloxPluginHost()
{
}

// FUNCTION: STUDIO 0x0048e2f0
void RobloxPluginHost::setNotifier(RBX::IHostNotifier *notifier)
{ 
    m_pNotifier = notifier; 
}

// STUB: STUDIO 0x0048e300
void* RobloxPluginHost::createToolbar(const std::string& name)
{
    int toolbarID = m_NextID++;

    QMetaObject::invokeMethod(
        this,
        "onCreateToolbar",
		Qt::QueuedConnection,
        Q_ARG(int,toolbarID),
        Q_ARG(QString,name.c_str()) );

    return (void*)toolbarID;
}

// STUB: STUDIO 0x0048e3f0
void* RobloxPluginHost::createButton(
    void*       tbId, 
    const std::string& text, 
    const std::string& tooltip, 
    const std::string& iconFilePath )
{
    int toolbarID = (int)tbId;
    int actionID = m_NextID++;

    QMetaObject::invokeMethod(
        this,
        "onCreateButton",
        Qt::QueuedConnection,
        Q_ARG(int,toolbarID),
        Q_ARG(int,actionID),
        Q_ARG(QString,text.c_str()),
        Q_ARG(QString,tooltip.c_str()),
        Q_ARG(QString,iconFilePath.c_str()) );

    return (void*)actionID;
}

// STUB: STUDIO 0x0048e570
void RobloxPluginHost::setButtonActive(void *bId, bool active)
{
	int buttonID = (int)bId;
	if ( !m_ActionMap.contains(buttonID) )
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING,
			"Plugin attempting to set active state for missing button ID - %i", buttonID);
		return;
	}

	QMetaObject::invokeMethod(m_ActionMap[buttonID], "setChecked", Qt::QueuedConnection, Q_ARG(bool, active));
}

void RobloxPluginHost::setButtonIcon_deprecated(void* buttonId, const std::string& iconFilePath)
{
	QMetaObject::invokeMethod(this, "setButtonIconInternal_deprecated", Qt::QueuedConnection,
		Q_ARG(int, (int)(buttonId)), Q_ARG(QString, QString(iconFilePath.c_str())));
}

void RobloxPluginHost::setButtonIcon(void* buttonId, const std::string& imageContent)
{
	QImage image;
	image.loadFromData((const uchar*)imageContent.c_str(), imageContent.size());
	if (image.isNull())
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,
			"Unable to load plugin icon. Image may have an invalid or unknown format.");
		buttonIconFailedToLoad(buttonId);
	}
	else
	{
		QMetaObject::invokeMethod(this, "setButtonIconInternal", Qt::QueuedConnection,
			Q_ARG(int, (int)(buttonId)), Q_ARG(QImage, image));
	}
}

void RobloxPluginHost::buttonIconFailedToLoad(void* buttonId)
{
	QImage image;
	image.load(QString(AppSettings::instance().contentFolder() + kFailedToLoadPluginIconIcon));
	QMetaObject::invokeMethod(this, "setButtonIconInternal", Qt::QueuedConnection,
		Q_ARG(int, (int)(buttonId)), Q_ARG(QImage, image));
}

void RobloxPluginHost::setButtonIconInternal_deprecated(int actionId, QString iconFilePath)
{
    if (!m_ActionMap.contains(actionId))
    {
        // This can happen if it takes a long time to load an icon
        return;
    }
	
	QPixmap iconPixmap;
	if (!iconPixmap.load(iconFilePath))
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,
			"Unable to load plugin icon. Image may have an invalid or unknown format.");
		iconPixmap.load(AppSettings::instance().contentFolder() + kFailedToLoadPluginIconIcon);
	}

	QAction* action = m_ActionMap[actionId];

	QSize scale(16, 16); // default size of icons for SystemMenu UI 

	RobloxMainWindow& mainWindow = UpdateUIManager::Instance().getMainWindow();
	if ( mainWindow.isRibbonStyle() )
	{
		// max size ribbongroup can support is 32 x 32 so scale accordingly
		if (iconPixmap.width() >= 32 || iconPixmap.height() >= 32)
		{
			scale = QSize(32, 32);
		}
		else
		{
			int min = qMin(iconPixmap.width(), iconPixmap.height());
			scale = QSize(min, min);
		}
	}

	QIcon icon(iconPixmap.scaled(scale));
	action->setIcon(icon);
}

void RobloxPluginHost::setButtonIconInternal(int actionId, QImage image)
{
	if (!m_ActionMap.contains(actionId))
    {
        // This can happen if it takes a long time to load an icon
        return;
    }
	
	QAction* action = m_ActionMap[actionId];

	QSize scale(16, 16); // default size of icons for SystemMenu UI 

	RobloxMainWindow& mainWindow = UpdateUIManager::Instance().getMainWindow();
	if ( mainWindow.isRibbonStyle() )
	{
		// max size ribbongroup can support is 32 x 32 so scale accordingly
		if (image.width() >= 32 || image.height() >= 32)
		{
			scale = QSize(32, 32);
		}
		else
		{
			int min = qMin(image.width(), image.height());
			scale = QSize(min, min);
		}
	}

	QIcon icon(QPixmap::fromImage(image).scaled(scale));
	action->setIcon(icon);
}

// STUB: STUDIO 0x0048e690
void RobloxPluginHost::hideToolbars(const std::vector<void*>& toolbars, bool hide)
{
    RobloxMainWindow& main_window = UpdateUIManager::Instance().getMainWindow();
    if ( !hide && main_window.getBuildMode() == BM_BASIC )
        return;

	for ( size_t i = 0 ; i < toolbars.size( ); ++i )
	{
		QMetaObject::invokeMethod(
			this,
			"onShowToolbar",
			Qt::QueuedConnection,
			Q_ARG(int,(int)toolbars[i]),
			Q_ARG(bool,!hide) );
	}
}

void RobloxPluginHost::disableToolbars(const std::vector<void*>& toolbars, bool disable)
{
    RobloxMainWindow& main_window = UpdateUIManager::Instance().getMainWindow();
    if ( !disable && main_window.getBuildMode() == BM_BASIC )
        return;
    
    for ( size_t i = 0 ; i < toolbars.size( ); ++i )
    {
        int toolbarID = (int)toolbars[i];
        QMetaObject::invokeMethod(
                                  this,
                                  "onEnableToolbar",
                                  Qt::QueuedConnection,
                                  Q_ARG(int,toolbarID),
                                  Q_ARG(bool,!disable) );
    }
}

// STUB: STUDIO 0x0048e750
void RobloxPluginHost::onShowToolbar(int toolbarID, bool show)
{
	if ( !m_ToolBarMap.contains(toolbarID) )
	{
		if ( show )
			RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING,
				"Plugin attempting to show toolbar that does not exist - %i", toolbarID);
		return;
	}

	m_ToolBarMap[toolbarID]->setVisible(show);
}

void RobloxPluginHost::onShowToolbars(QVariant toolbarsVariant, bool show)
{
	QList<int> toolbars = toolbarsVariant.value<QList<int> >();

    QVector<bool> shows(toolbars.size(), show);

    if (show)
    {
        bool hasSmoothTerrainToolbar = false;

        for (int i = 0; i < toolbars.size(); ++i)
            if (getToolbarName(toolbars[i]) == SmoothTerrainToolbarName)
                hasSmoothTerrainToolbar = true;

        for (int i = 0; i < toolbars.size(); ++i)
            if (hasSmoothTerrainToolbar && getToolbarName(toolbars[i]) == TerrainToolbarName)
                shows[i] = false;
    }

    for (int i = 0; i < toolbars.size(); ++i)
    {
        onShowToolbar(toolbars[i], shows[i]);
    }
}

void RobloxPluginHost::onEnableToolbar(int toolbarID, bool enable)
{
	STUB(0x7d000018);
}

// STUB: STUDIO 0x0048e850
void RobloxPluginHost::deleteToolbars(const std::vector<void*>& toolbars)
{
	for ( size_t i = 0 ; i < toolbars.size( ); ++i )
	{
		int toolbarID = (int)toolbars[i];
		if ( !m_ToolBarMap.contains(toolbarID) )
		{
			RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING,
				"Plugin attempting to delete toolbar that does not exist - %i", toolbarID);
			continue;
		}

		QToolBar* pToolBar = m_ToolBarMap.take(toolbarID);
		removeActionsFromMap(pToolBar);

		QMetaObject::invokeMethod(pToolBar, "deleteLater", Qt::QueuedConnection);
	}
}

void RobloxPluginHost::setSetting(int assetId, const std::string& key,
	const RBX::Reflection::Variant& value)
{
    shared_ptr<RBX::Reflection::ValueTable> values(new RBX::Reflection::ValueTable());
	readPluginSettings(assetId, values);
	(*values)[key] = value;
	writePluginSettings(assetId, values);
}

void RobloxPluginHost::getSetting(int assetId, const std::string& key,
	RBX::Reflection::Variant* result)
{
	shared_ptr<RBX::Reflection::ValueTable> values(new RBX::Reflection::ValueTable());
	readPluginSettings(assetId, values);
	(*result) = (*values)[key];
}

bool RobloxPluginHost::getLoggedInUserId(int* userIdOut)
{
	int userId = RobloxUser::singleton().getUserId();
	if (userId > 0)
	{
		*userIdOut = userId;
		return true;
	}
	else
	{
		return false;
	}
}

// STUB: STUDIO 0x0048ea80
void RobloxPluginHost::handlePluginAction()
{
    QAction* pAction = qobject_cast<QAction*>(sender());
    if ( !pAction )
        return;    

    // revert the Qt's checked status (it will be taken care by the script code by calling "setButtonActive"
    pAction->setChecked(!pAction->isChecked());

    // action to be handled by the relevant document
    if ( RobloxDocManager::Instance().getCurrentDoc() )
    {
        int actionID = pAction->data().toInt();
        RobloxDocManager::Instance().getCurrentDoc()->handlePluginAction(m_pNotifier,(void*)(actionID));
    }

    // update toolbar status
    UpdateUIManager::Instance().updateToolBars();
}

// STUB: STUDIO 0x0048eb70
void RobloxPluginHost::onCreateToolbar(int toolbarID,QString name)
{
	RBXASSERT(!m_ToolBarMap.contains(toolbarID));

	QToolBar* pToolbar = UpdateUIManager::Instance().getMainWindow().addToolBar(name);
	RBXASSERT(pToolbar);

	pToolbar->setObjectName("Toolbar" + name);
	pToolbar->setIconSize(QSize(16, 16));
	pToolbar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
	pToolbar->setVisible(false);

	m_ToolBarMap[toolbarID] = pToolbar;
}

void RobloxPluginHost::uiAction(std::string uiActionName)
{
    QMetaObject::invokeMethod(
        this,
        "onUIAction",
        Qt::QueuedConnection,
        Q_ARG(QString,uiActionName.c_str()) );
}

void RobloxPluginHost::onUIAction(QString uiActionName)
{
    QObjectList objects = UpdateUIManager::Instance().getMainWindow().children();
    for (QObjectList::iterator iter = objects.begin();
         iter != objects.end();
         ++iter)
    {
        RBX::BaldPtr<QAction> action = dynamic_cast<QAction*>(*iter);
        if (action &&
            action->objectName() == uiActionName)
        {
            action->trigger();
            return;
        }
    }
}

// STUB: STUDIO 0x0048ed20
void RobloxPluginHost::onCreateButton(int toolbarID,int actionID,QString text,QString tooltip,QString iconName)
{
	if ( !m_ToolBarMap.contains(toolbarID) )
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING,
			"Plugin attempting to add button to toolbar that does not exist - %i, %i", toolbarID, actionID);
		return;
	}

	QToolBar* pToolbar = m_ToolBarMap[toolbarID];
	QAction* pAction = pToolbar->addAction(text, this, SLOT(handlePluginAction()));
	RBXASSERT(pAction);

	if (!iconName.isEmpty())
		pAction->setIcon(QIcon(iconName));

	if (text.isEmpty())
		pAction->setPriority(QAction::LowPriority);
	else
		pAction->setText(text);

	pAction->setToolTip(tooltip);
	pAction->setCheckable(true);
	pAction->setData(actionID);

	m_ActionMap[actionID] = pAction;
}

void RobloxPluginHost::onSetButtonActive(int buttonID, bool active)
{
	if ( !m_ActionMap.contains(buttonID) )
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO,
			"Plugin attempting to set active state for missing button ID - %i", buttonID);
		return;
	}

	QAction *pAction = m_ActionMap[buttonID];
	pAction->setChecked(active);
	//make sure we set the property so it can be used to correctly status in ribbon bar
	pAction->setProperty(kIsChecked, active);

	QTimer::singleShot(1, &UpdateUIManager::Instance(), SLOT(updateToolBars()));
}

// FUNCTION: STUDIO 0x0048ef40
bool RobloxPluginHost::event(QEvent* evt)
{
    if ( evt->type() != PLUGIN_LOAD )
        return QObject::event(evt);

    RobloxCustomEventWithArg *pCustomEvent = dynamic_cast<RobloxCustomEventWithArg*>(evt);
    if ( pCustomEvent )
    {
        boost::function<void()>* pFunctionObj = pCustomEvent->m_pEventArg;
        if ( pFunctionObj )
            (*pFunctionObj)();        
    }

    return true;
}

// STUB: STUDIO 0x0048ef90
void RobloxPluginHost::loadPlugins(RBX::DataModel* dataModel)
{
    if ( !dataModel )
        return;

	// Old style plugins
    loadPluginsFromPath(dataModel,RobloxPluginHost::builtInPluginPath());
    loadPluginsFromPath(dataModel,RobloxPluginHost::userPluginPath());

	findAndLoadModelPlugins(dataModel, builtInPluginPath());
	loadInstalledModelPlugins(dataModel);
	findAndLoadModelPlugins(dataModel, userPluginPath());

	RBX::PluginManager::singleton()->startModelPluginScripts(dataModel);
}

void RobloxPluginHost::loadPluginsFromPath(RBX::DataModel* dataModel,const QString &srcPath)
{
    if ( !dataModel || srcPath.isEmpty() )
        return;
    UpdateUIManager::Instance().getMainWindow().pluginHost().loadPluginsInternal(dataModel,srcPath);
}

// STUB: STUDIO 0x0048f060
void RobloxPluginHost::loadPluginsInternal(RBX::DataModel* dataModel,const QString& srcPath)
{
    QDir srcDir(srcPath);    
    QFileInfoList fileList = srcDir.entryInfoList(QStringList("*.lua"),QDir::AllDirs | QDir::Files | QDir::NoDotAndDotDot);

    QFileInfo fileInfo;
    for ( int ii = 0 ; ii < fileList.size() ; ++ii )    
    {        
        fileInfo = fileList.at(ii);

        if ( fileInfo.isSymLink() )
            continue;

        if ( fileInfo.isDir() )        
            loadPluginsInternal(dataModel, fileInfo.absoluteFilePath());
        else
            QApplication::postEvent(this, new RobloxCustomEventWithArg(PLUGIN_LOAD,boost::bind(&RobloxPluginHost::doLoadPlugin,dataModel,fileInfo.absoluteFilePath())));
    }
}

// STUB: STUDIO 0x0048f2f0
void RobloxPluginHost::doLoadPlugin(RBX::DataModel* dataModel, QString filename)
{
    boost::mutex::scoped_lock lock(RBX::PluginManager::singleton()->mutex);

    QFile file(filename);
    if ( !file.open(QIODevice::ReadOnly | QIODevice::Text) )
        return;

    QTextStream inStream(&file);
    QString toExecute = inStream.readAll();
    if ( toExecute.isEmpty() )
        return;

    QByteArray baToExe = toExecute.toAscii();
    const char* c_strToExe = baToExe.data();

    QByteArray baFileName = filename.toAscii();
    const char* c_strFileName = baFileName.data();

    RBX::PluginManager::singleton()->setLastPath(QFileInfo(filename).absoluteDir().absolutePath().toStdString());

    try
    {        
        RBX::DataModel::LegacyLock legacylock(dataModel, RBX::DataModelJob::Write);
        boost::shared_ptr<RBX::ScriptContext> pContext = RBX::shared_from(dataModel->create<RBX::ScriptContext>());
        if (pContext)    
            pContext->executeInNewThread(RBX::Security::StudioPlugin,
                RBX::ProtectedString::fromTrustedSource(c_strToExe), c_strFileName);
    }
    catch (std::exception &e)
    {
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,e.what());
    }
}

void RobloxPluginHost::findAndLoadModelPlugins(RBX::DataModel* dataModel, const QString& srcPath)
{
	QStringList extensions;
	extensions += "*.rbxm";
	extensions += "*.rbxmx";

	QDir srcDir(srcPath);    
	QFileInfoList fileList = srcDir.entryInfoList(extensions, QDir::Files | QDir::NoDotAndDotDot | QDir::NoSymLinks);

	QFileInfo fileInfo;
	for (int ii = 0 ; ii < fileList.size() ; ++ii)
	{        
		fileInfo = fileList.at(ii);
		if (!fileInfo.isDir())
		{
			doLoadModelPlugin(dataModel, fileInfo.absoluteFilePath(), -1);
		}
	}
}

void RobloxPluginHost::loadInstalledModelPlugins(RBX::DataModel* dataModel)
{
	STUB(0x7d000014);
}

void RobloxPluginHost::doLoadModelPlugin(RBX::DataModel* dataModel,
	const QString& filename, int assetId)
{
	STUB(0x7d000013);
}

QString RobloxPluginHost::builtInPluginPath()
{
    return RobloxSettings::getBuiltInPluginsFolder();
}

// FUNCTION: STUDIO 0x0048f740
QString RobloxPluginHost::userPluginPath()
{
	return AuthoringSettings::singleton().pluginsDir.absolutePath();
}

QString RobloxPluginHost::modelPluginsPath()
{
	return AuthoringSettings::singleton().modelPluginsDir.absolutePath();
}

void RobloxPluginHost::processInstallPluginFromWebsite(int assetId, int assetVersion,
	std::string* serialized, std::exception* error, boost::function<void(bool)> resultCallback)
{
	QString assetIdString = QString("%1").arg(assetId);
	// Track an event for each attempt to install a plugin
	if (FFlag::GoogleAnalyticsTrackingEnabled)
	{
		RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ACTION, "PluginInstall", assetIdString.toStdString().c_str());
	}

	if (error || !serialized || serialized->empty() || userPluginPath().isEmpty())
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,
			qPrintable(tr("Unable to download plugin at this time. Try again later.")));
		if (FFlag::GoogleAnalyticsTrackingEnabled)
		{
			RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ERROR, "PluginInstallFailed", assetIdString.toStdString().c_str());
		}
		resultCallback(false);
		return;
	}

	QDir pluginFolder = getSpecificPluginFolder(assetId);
	QFile pluginFile(pluginFolder.absoluteFilePath(kPluginFileName));
	if (!pluginFile.open(QIODevice::Truncate | QIODevice::WriteOnly) ||
		!pluginFile.write(QByteArray(serialized->c_str(), serialized->size())))
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,
			qPrintable(tr("Unable to create plugin file.")));
		if (FFlag::GoogleAnalyticsTrackingEnabled)
		{
			RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ERROR, "PluginInstallFailed", assetIdString.toStdString().c_str());
		}
		resultCallback(false);
		return;
	}
	pluginFile.flush();

	// Update Metadata
	{
		shared_ptr<RBX::Reflection::ValueTable> metadata(new RBX::Reflection::ValueTable);
		if (readPluginMetadata(metadata))
		{
			std::string assetIdStdString(qPrintable(assetIdString));
		
			RBX::Reflection::ValueTable::iterator pluginData = metadata->find(assetIdStdString);
			shared_ptr<RBX::Reflection::ValueTable> newData;
			if (pluginData == metadata->end())
			{
				newData.reset(new RBX::Reflection::ValueTable);
				(*newData)[kEnabledJsonKey] = true;
			}
			else
			{
				if (FFlag::GoogleAnalyticsTrackingEnabled)
				{
					RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ACTION, "PluginReInstall",
						assetIdString.toStdString().c_str());
				}

				newData.reset(new RBX::Reflection::ValueTable(
					*(pluginData->second.cast<shared_ptr<const RBX::Reflection::ValueTable> >())));
			}
			(*newData)[kAssetVersionJsonKey] = assetVersion;
			(*metadata)[assetIdStdString] = shared_ptr<const RBX::Reflection::ValueTable>(newData);

			writePluginMetadata(metadata);
		}
	}

	RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO,
		qPrintable(tr("Finished installing plugin. Open a new window to start using it.")));
	resultCallback(true);
}

QString RobloxPluginHost::getPluginMetadataJson()
{
	QFile pluginMetadataFile(getPluginMetadataFilePath());

	if (!pluginMetadataFile.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		return QString();
	}

	return QTextStream(&pluginMetadataFile).readAll();
}

void RobloxPluginHost::setPluginEnabled(int assetId, bool enabled)
{
	std::string assetIdString(qPrintable(QString("%1").arg(assetId)));

	if (FFlag::GoogleAnalyticsTrackingEnabled)
	{
		RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ACTION,
			enabled ? "EnablePlugin" : "DisablePlugin", QString::fromUtf8(assetIdString.c_str()).toStdString().c_str());
	}

	shared_ptr<RBX::Reflection::ValueTable> metadata(new RBX::Reflection::ValueTable);
	if (readPluginMetadata(metadata))
	{
		RBX::Reflection::ValueTable::iterator itr = metadata->find(assetIdString);
		if (itr == metadata->end())
		{
			RBX::StandardOut::singleton()->printf(RBX::MESSAGE_ERROR,
				qPrintable(tr("Unable to set enabled/disabled state for plugin: %d")),
				assetId);
			return;
		}

		shared_ptr<RBX::Reflection::ValueTable> newData(
			new RBX::Reflection::ValueTable(
				*(itr->second.cast<shared_ptr<const RBX::Reflection::ValueTable> >())));
		(*newData)[kEnabledJsonKey] = enabled;
		(*metadata)[assetIdString] = shared_ptr<const RBX::Reflection::ValueTable>(newData);

		writePluginMetadata(metadata);
	}
}

void RobloxPluginHost::uninstallPlugin(int assetId)
{
	if (modelPluginsPath().isEmpty())
	{
		// If we don't know where the model plugins should be, we can't delete.
		return;
	}

	QString assetIdString = QString("%1").arg(assetId);
	std::string assetIdStdString(qPrintable(assetIdString));

	if (FFlag::GoogleAnalyticsTrackingEnabled)
	{
		RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ACTION, "UninstallPlugin", assetIdString.toStdString().c_str());
	}

	{
		shared_ptr<RBX::Reflection::ValueTable> metadata(new RBX::Reflection::ValueTable);
		if (readPluginMetadata(metadata))
		{
			metadata->erase(assetIdStdString);
			writePluginMetadata(metadata);
		}
	}

	QDir removingPluginPath(getSpecificPluginFolder(assetId));
	
	bool cleanPluginFileSucceeded = 
		!removingPluginPath.exists(kPluginFileName) ||
		removingPluginPath.remove(kPluginFileName);
	bool cleanPluginSettingsSucceeded = 
		!removingPluginPath.exists(kPluginSettingsFileName) ||
		removingPluginPath.remove(kPluginSettingsFileName);
	bool removeDirectorySucceeded = false;
	removeDirectorySucceeded =
		!removingPluginPath.exists() ||
		(removingPluginPath.cdUp() && removingPluginPath.rmdir(assetIdString));

	if (!cleanPluginFileSucceeded || !cleanPluginSettingsSucceeded || !removeDirectorySucceeded)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_ERROR,
			qPrintable(tr("Unable to remove all of the plugin files in directory %s. "
			"Please clean this location manually")),
			qPrintable(removingPluginPath.absolutePath()));
	}
}

QDir RobloxPluginHost::getSpecificPluginFolder(int assetId)
{
	QString assetIdString = QString("%1").arg(assetId);
	QDir result(modelPluginsPath());
	result.mkpath(QString("%1").arg(assetIdString));
	result.cd(assetIdString);
	return result;
}

QString RobloxPluginHost::getPluginMetadataFilePath()
{
	static const char* kPluginMetadataFilename = "PluginMetadata.json";
	return QDir(modelPluginsPath()).absoluteFilePath(kPluginMetadataFilename);
}

bool RobloxPluginHost::readPluginMetadata(shared_ptr<RBX::Reflection::ValueTable>& values)
{
	STUB(0x7d000012);
	return bool();
}

void RobloxPluginHost::writePluginMetadata(const shared_ptr<RBX::Reflection::ValueTable>& values)
{
	STUB(0x7d000011);
}

void RobloxPluginHost::readPluginSettings(int assetId,
	boost::shared_ptr<RBX::Reflection::ValueTable>& settings)
{
	STUB(0x7d000010);
}

void RobloxPluginHost::writePluginSettings(int assetId,
	const boost::shared_ptr<RBX::Reflection::ValueTable>& settings)
{
	STUB(0x7d00000f);
}
void RobloxPluginHost::init()
{
	STUB(0x7d00000e);
}

void RobloxPluginHost::removeActionsFromMap(QObject* parent)
{
	QMap<int,QAction*>::iterator iter = m_ActionMap.begin();
	while ( iter != m_ActionMap.end() )
	{
		if ( iter.value()->parent() == parent )
			iter = m_ActionMap.erase(iter);
		else
			++iter;
	}
}

void RobloxPluginHost::handleTerrainRibbonGroupDeletion()
{
	STUB(0x7d00001f);
}

QString RobloxPluginHost::getToolbarName(int id) const
{
	STUB(0x7d00001e);
	return QString();
}

bool RobloxPluginHost::actionState(const QString &actionID, bool &enableState, bool &checkedState)
{
	QAction* pAction = NULL;
	QMapIterator<int,QAction*> iter(m_ActionMap);

	while (iter.hasNext()) 
	{
		iter.next();

		pAction = iter.value();
		if (pAction && ((pAction->objectName() == actionID) || (pAction->objectName() + "_proxyAct" == actionID)) && pAction->property(kIsVisible).toBool())
		{
			enableState = true;
			checkedState = pAction->property(kIsChecked).toBool();
			return true;
		}		
	}

	return false;
}

void RobloxPluginHost::openScriptDoc(shared_ptr<RBX::Instance> instance, int lineNumber)
{
	if (RBX::Instance::fastSharedDynamicCast<RBX::Script>(instance) ||
		RBX::Instance::fastSharedDynamicCast<RBX::ModuleScript>(instance))
		QMetaObject::invokeMethod(&RobloxDocManager::Instance(), "openDoc", Qt::QueuedConnection, Q_ARG(shared_ptr<RBX::Instance>, instance), Q_ARG(int, lineNumber));
}

void RobloxPluginHost::openWikiPage(const std::string& url)
{
	STUB(0x7d00001d);
}

void RobloxPluginHost::exportPlace(std::string filePath, RBX::ExporterSaveType exportType)
{
	RobloxIDEDoc* playDoc = RobloxDocManager::Instance().getPlayDoc();
	if (!playDoc)
		return;

}

void RobloxPluginHost::promptForExistingAssetId(const std::string& assetType, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	{
		errorFunction("Requested functionality is not available.");
	}
}

void operationFailed(const char* title, const char* msg)
{
    throw RBX::runtime_error("%s %s", title, msg);
}

shared_ptr<RBX::Instance> RobloxPluginHost::csgUnion(shared_ptr<const RBX::Instances> instances, RBX::DataModel* dataModel)
{
	STUB(0x7d00001c);
	return shared_ptr<RBX::Instance>();
}

shared_ptr<const RBX::Instances> RobloxPluginHost::csgNegate(shared_ptr<const RBX::Instances> instances, RBX::DataModel* dataModel)
{
	STUB(0x7d00001b);
	return shared_ptr<const RBX::Instances>();
}

shared_ptr<const RBX::Instances> RobloxPluginHost::csgSeparate(shared_ptr<const RBX::Instances> instances, RBX::DataModel* dataModel)
{
	STUB(0x7d00001a);
	return shared_ptr<const RBX::Instances>();
}

void RobloxPluginHost::handleDragEnterEvent(RBX::DataModel* dataModel, shared_ptr<const RBX::Instances> instances, RBX::Vector2 location)
{
	if (!m_pNotifier)
		return;
	m_pNotifier->fireDragEnterEvent(dataModel, instances, location);
}
