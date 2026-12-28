/* RobloxStudio/RobloxIDEDoc.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxIDEDoc.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "RobloxIDEDoc.h"

// Qt Headers
#include <QFileInfo>
#include <QDir>
#include <QDateTime>
#include <QMessageBox>
#include <QDesktopServices>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QFileDialog>
#include <QDomDocument>
#include <QDomElement>

// 3rd Party Headers
#include "boost/iostreams/copy.hpp"

// Roblox Headers
#include "v8world/World.h"
//- #include "v8datamodel/PartOperation.h"
#include "v8datamodel/Game.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/CommonVerbs.h"
#include "v8datamodel/ContentProvider.h"
#include "v8datamodel/PluginManager.h"
#include "v8datamodel/GuiService.h"
#include "v8datamodel/UserInputService.h"
#include "v8datamodel/GameBasicSettings.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Light.h"
//- #include "V8DataModel/NonReplicatedCSGDictionaryService.h"
#include "v8datamodel/ServerScriptService.h"
//- #include "v8datamodel/StarterPlayerService.h"
#include "v8datamodel/ServerStorage.h"
#include "v8datamodel/ReplicatedStorage.h"
#include "v8datamodel/Visit.h"
#include "v8xml/Serializer.h"
#include "v8xml/SerializerBinary.h"
#include "rbx/BaldPtr.h"
#include "AppDraw/Draw.h"
#include "V8DataModel/ScriptContext.h"
#include "script/LuaMemory.h"
#include "V8DataModel/DebuggerManager.h"
#include "script/ModuleScript.h"
#include "V8DataModel/Script.h"
#include "network/Players.h"
#include "util/ProtectedString.h"
//- #include "util/Statistics.h"
#include "util/Profiling.h"
#include "util/MD5Hasher.h"
#include "Util/RobloxGoogleAnalytics.h"
#include "util/ScopedAssign.h"
#include "Util/LuaWebService.h"
#include "Util/Hash.h"
#include "GfxBase/FrameRateManager.h"
#include "GfxBase/ViewBase.h"
#include "GfxBase/IAdornableCollector.h"
#include "RenderSettingsItem.h"
#include "Tool/ToolsArrow.h"
#include "V8Xml/WebParser.h"
#include "v8datamodel/BasicPartInstance.h"
//- #include "v8datamodel/HttpRbxApiService.h"
#include "v8datamodel/MegaCluster.h"
//- #include "StringConv.h"

//- #include "script/ScriptAnalyzer.h"

// Roblox Studio Headers
#include "RobloxView.h"
#include "RobloxTreeWidget.h"
#include "ogrewidget.h"
#include "RobloxMainWindow.h"
#include "RobloxStudioVerbs.h"
#include "RobloxPropertyWidget.h"
#include "RobloxSettings.h"
#include "StudioUtilities.h"
#include "RobloxDiagnosticsView.h"
#include "RobloxGameExplorer.h"
#include "RobloxScriptReview.h"
#include "CommonInsertWidget.h"
#include "RobloxToolBox.h"
#include "RobloxTutorials.h"
#include "RobloxDocManager.h"
#include "WebDialog.h"
#include "IExternalHandler.h"
#include "RobloxCustomWidgets.h"
#include "QtUtilities.h"
#include "RobloxScriptDoc.h"
#include "UpdateUIManager.h"
#include "AuthoringSettings.h"
#include "StudioSerializerHelper.h"
#include "InsertServiceDialog.h"
#include "DebuggerClient.h"
#include "RobloxPluginHost.h"
#include "PluginAction.h"
#include "RobloxUser.h"
#include "DebuggerWidgets.h"
#include "RobloxApplicationManager.h"
#include "ScriptAnalysisWidget.h"
#include "StudioDeviceEmulator.h"
#include "KeepSavedChangesDialog.h"
#include "AuthenticationHelper.h"
#include "RobloxTextOutputWidget.h"
#include "RobloxChatWidget.h"
#include "PlayersDataManager.h"
#include "RobloxTeamCreateWidget.h"
#include "FastLog.h"
#include "LogManagerExterns.h"
#include "V8DataModel/DebuggerBreakpoint.h"
#include "V8DataModel/ScriptDebugger.h"
FASTFLAG(LuaDebugger)
FASTFLAG(PrefetchResourcesEnabled)
LOGGROUP(AutoSave)

//- #include "RobloxServicesTools.h"

using namespace RBX;
using namespace boost;






































Q_DECLARE_METATYPE(boost::function<void(std::string)>);

static const char* DraggerGridModeSetting = "DraggerGridMode";
static const char* GridSizeSetting        = "GridSize";
static const char* StatsVerb            = "Stats";
static const char* RenderStatsVerb      = "RenderStats";
static const char* PhysicsStatsVerb     = "PhysicsStats";
static const char* NetworkStatsVerb     = "NetworkStats";
static const char* SummaryStatsVerb     = "SummaryStats";
static const char* CustomStatsVerb      = "CustomStats";
static const char* kMaterialPropertiesConvertDialogDisabled = "MaterialPropertiesConvertDialogDisabled";
static const char* kMaterialPropertiesConvertByDefault = "MaterialPropertiesConvertByDefault";

static const char* PlaySoloDebugFileExt = "_NPS"; // extension to be added to rdbg file for New Play Solo mode

static const char* kPublishedPlacePrefix = "Published as ";
static const char* kCloudEditPlacePrefix = "Team Create: ";
static const char* kNewPlaceWindowTitle  = "Untitled";

#define RBX_MANUAL_JOINT_CREATION_KEY "RbxManualJointCreationMode"

int RobloxIDEDoc::sIDEDocCount = 1;

RobloxIDEDoc::RobloxIDEDoc(RobloxMainWindow* pMainWindow)
{
	STUB(0x7d00012a);
}

RobloxIDEDoc::~RobloxIDEDoc()
{
    clearPlayModifiedScriptList();
}

void RobloxIDEDoc::applyScriptChanges()
{
	// Get all scripts and apply changes
	const tScriptDocs& openScriptDocs = RobloxDocManager::Instance().getOpenScriptDocs();
	tScriptDocs::const_iterator iter = openScriptDocs.begin();
	for (; iter != openScriptDocs.end() ; ++iter)
		(*iter)->applyEditChanges();
}

void RobloxIDEDoc::InitializeDefaultsFromSettings()
{
	RobloxSettings settings;

	// Set our default camera speeds
	RBX::Camera::CameraKeyMoveFactor = AuthoringSettings::singleton().getCameraKeyMoveSpeed();
	RBX::Camera::CameraShiftKeyMoveFactor = AuthoringSettings::singleton().getCameraShiftMoveSpeed();
	RBX::Camera::CameraMouseWheelMoveFactor = AuthoringSettings::singleton().getCameraMouseWheelMoveSpeed();

	// Turn on or off the dragger grid
	RBX::ArrowToolBase::showDraggerGrid = AuthoringSettings::singleton().getShowDraggerGrid();
    RBX::Draw::showHoverOver(AuthoringSettings::singleton().getShowHoverOver());
}

// services that don't necessarily exist in a game, but a user may want to put into their game, so we show them in studio
void RobloxIDEDoc::createOptionalDMServices()
{
	STUB(0x7d0000ca);
}

void RobloxIDEDoc::displayWorkspaceMessage()
{
	// Physical Properties Specific display of dialog.
	

	
}

void RobloxIDEDoc::initializeNewPlace()
{
	STUB(0x7d0000c9);
}

void RobloxIDEDoc::initializeDataModeHash()
{
	if (m_initialDataModelHash.isEmpty() && getDataModel())
	{
		RBX::DataModel::LegacyLock lock(getDataModel(), RBX::DataModelJob::Read);
		m_initialDataModelHash = StudioSerializerHelper::getDataModelHash(getDataModel());
	}
}

void RobloxIDEDoc::initializeRobloxView()
{
	STUB(0x7d0000c8);
}

bool RobloxIDEDoc::open(RobloxMainWindow *pMainWindow, const QString &fileName)
{
    m_pMainWindow = pMainWindow;
    return openFile(fileName, false);
}

bool RobloxIDEDoc::openFile(const QString& fileName, bool asNew)
{
	STUB(0x7d0000c7);
	return bool();
}

static void doCloudEditFetch(const QString& scriptArg, int placeId, shared_ptr<EntityProperties> config,
	bool* abort, QDialog* dialog)
{
	STUB(0x7d0000c6);
}

static boost::optional<int> parseUrlParameter(QString parameterName, QString url)
{
	QRegExp matcher(QString("%1=(\\d+)").arg(parameterName));
	matcher.setCaseSensitivity(Qt::CaseInsensitive);
	if (matcher.indexIn(url) != -1)
	{
		return matcher.cap(1).toInt();
	}
	return boost::optional<int>();
}

shared_ptr<EntityProperties> RobloxIDEDoc::cloudEditDetectionAndPlaceLaunch()
{
	STUB(0x7d0000c5);
	return shared_ptr<EntityProperties>();
}

bool RobloxIDEDoc::openStream(const QString& fileName, std::istream* stream, bool asNew)
{
	STUB(0x7d000129);
	return bool();
}

//- void RobloxIDEDoc::handleFileAction(FW::WatchID watchid, const FW::String& dir, const FW::String& filename, FW::Action action)
//- {
//- STUB(0x7d000161);
//- }

void RobloxIDEDoc::exportSelection(std::string filePath, ExporterSaveType exportType)
{
	RBX::ViewBase* pView = (&m_CurrentGame->m_View->getViewBase());

	QString fileName = filePath.c_str();

	if (fileName.isEmpty())
		fileName = QFileDialog::getSaveFileName(&UpdateUIManager::Instance().getMainWindow(), tr("Export Place"), "", "Object Model (*.obj)");

	if (!fileName.isEmpty())
	{
		QFileInfo fileInfo(fileName);

		if (fileInfo.suffix() == "obj")
		{
			QString exportAction = "Exporting Place";
			if (exportType == ExporterSaveType_Selection)
				exportAction = "Exporting Selection";

			UpdateUIManager::Instance().setBusy(true);
			RBX::BaldPtr<QProgressBar> progressBar = UpdateUIManager::Instance().showProgress(exportAction);
			UpdateUIManager::Instance().updateProgress(progressBar);
			pView->exportScene(fileInfo.absolutePath().toStdString() + "/" + fileInfo.baseName().toStdString(), exportType, ExporterFormat_Obj);
			UpdateUIManager::Instance().hideProgress(progressBar);
			UpdateUIManager::Instance().setBusy(false);
			
		}
		else
		{
			QMessageBox::critical(
				m_pMainWindow,
				"Export Failure",
				QString("Obj filetype expected. '%1' received.").arg(fileInfo.suffix()));
		}
	}
}

void RobloxIDEDoc::onDMItemChanged(shared_ptr<RBX::Instance> item, const RBX::Reflection::PropertyDescriptor* descriptor)
{
	STUB(0x7d000160);
}

void RobloxIDEDoc::enableUndo(bool enable)
{
    //undo redo manager.
	RBX::ChangeHistoryService* chs = m_CurrentGame->m_Game->getDataModel()->create<RBX::ChangeHistoryService>();
	chs->setEnabled(true);

    if (enable)
        m_CurrentGame->m_ChangeHistoryConnection = chs->waypointChangedSignal.connect(boost::bind(&RobloxIDEDoc::onWaypointChanged,this));
    else
        m_CurrentGame->m_ChangeHistoryConnection.disconnect();
}

IRobloxDoc::RBXCloseRequest RobloxIDEDoc::requestClose()
{
	STUB(0x7d00015f);
	return IRobloxDoc::RBXCloseRequest();
}

bool RobloxIDEDoc::doClose()
{
	STUB(0x7d00015e);
	return bool();
}

void RobloxIDEDoc::cleanupGameState(GameState& gameState)
{
	STUB(0x7d00015d);
}

bool RobloxIDEDoc::loadFromStream(std::istream* stream)
{
	STUB(0x7d00015c);
	return bool();
}

void RobloxIDEDoc::preFetchResources()
{
    RBX::Verb* verb = getVerb(m_EditGame,"publishToRobloxAsAction");
	if(verb) {
		PublishToRobloxAsVerb* publishVerb = static_cast<PublishToRobloxAsVerb*>(verb);
		publishVerb->initDialog();
	}
}

QString RobloxIDEDoc::displayName() const
{
	if (m_fileName.isEmpty())
		return m_displayName;

	if (StudioUtilities::isTestMode() && !StudioUtilities::isAvatarMode() && StudioUtilities::containsGameServerScript(m_initializationScript))		
		return "Server";

	return QFileInfo(m_fileName).fileName();
}

QString RobloxIDEDoc::windowTitle() const 
{
	if (m_windowTitlePrefix.isEmpty() && m_initializationScript.isEmpty())
	{
		// local file
		if (!m_fileName.isEmpty())
			return QDir::toNativeSeparators(m_fileName);

		// new file
		if (m_initializationScript.isEmpty())
			return kNewPlaceWindowTitle;
	}
	
	QString title = displayName();
	title.prepend(m_windowTitlePrefix);
	// remove appended time stamp if any from the title
	int index = title.lastIndexOf(" @ ");
	if (index > 0)
		title = title.left(index);
	return title;
}

QWidget* RobloxIDEDoc::getViewer()
{
	return m_WrapperWidget;
}

/**
 * Checks if the data model is dirty or if we require a save.
 *  The data model might not be dirty if we auto-saved.
 */
bool RobloxIDEDoc::isModified()
{
    applyScriptChanges();

	if (StudioUtilities::isTestMode())
		return false;
    else if (m_RequiresSave)
        return true;

	// do not show save as dialog for cloud edit
	if (isCloudEditSession())
		return false;

	shared_ptr<RBX::DataModel> dataModel = m_CurrentGame->m_Game->getDataModel();
	if (!dataModel)
	{
		RBXASSERT(false);
		return false;
	}

	RBX::DataModel::LegacyLock lock(dataModel, RBX::DataModelJob::Read);
	return dataModel->isDirty() && m_initialDataModelHash != StudioSerializerHelper::getDataModelHash(dataModel.get());
}

/**
 * Checks if the game is currently stopped.
 *  Paused is still considered "running".
 */
bool RobloxIDEDoc::isSimulating()
{
	if (!m_PlayGame.m_Game || !m_PlayGame.m_Game->getDataModel() || !m_PlayGame.m_Game->getDataModel()->create<RBX::RunService>())
		return false;

	RBX::RunState runState = m_PlayGame.m_Game->getDataModel()->create<RBX::RunService>()->getRunState();
	return runState != RBX::RS_STOPPED;
}

bool RobloxIDEDoc::save()
{
    bool result = saveAs(m_fileName);
    m_EditGame.m_Game->getDataModel()->setDirty(!result);
	return result;
}

void RobloxIDEDoc::createScriptMapping(shared_ptr<RBX::Instance> instance)
{
	if (RBX::Instance::fastSharedDynamicCast<RBX::Script>(instance) || RBX::Instance::fastSharedDynamicCast<RBX::ModuleScript>(instance))
	{
        addScriptMapping(instance, m_PlayGame.m_Game->getDataModel());
	}
}

void RobloxIDEDoc::restoreEditModelScripts()
{
    RBX::DataModel::LegacyLock lock(m_EditGame.m_Game->getDataModel(), RBX::DataModelJob::Write);

	// Copy the open script docs list because each script doc will have its script
	// reset, and resetting the script changes the master script doc list (mutating the list
	// while iterating through it).
	const tScriptDocs openScriptDocs = RobloxDocManager::Instance().getOpenScriptDocs();
    
	for (tScriptDocs::const_iterator iter = openScriptDocs.begin(); iter != openScriptDocs.end() ; ++iter)
	{
		shared_ptr<RBX::Instance> playInstance = (*iter)->getCurrentScript().toInstance();
		if (playInstance == NULL)
		{
			continue;
		}

		shared_ptr<RBX::Instance> instance = getEditScriptByPlayInstance(playInstance.get());
        
		if (instance && instance->isDescendantOf(m_EditGame.m_Game->getDataModel().get()))
		{
			LuaSourceBuffer buffer = LuaSourceBuffer::fromInstance(instance);
            
			(*iter)->setScript(m_EditGame.m_Game->getDataModel(), buffer);
		}
		else
		{
			// use RobloxDocManager::removeDoc for proper cleanup of documents
			if ((*iter) == RobloxDocManager::Instance().getCurrentDoc())
			{
				// if script doc is current then make sure we ignore IDE doc activate while removing script doc
				// IDE doc will be activated in RobloxIDEDoc::closePlayDataModel
				RBX::ScopedAssign<bool> ignoreDocActivate(m_bActive, true);
				RobloxDocManager::Instance().removeDoc(**iter);
			}
			else
			{
				RobloxDocManager::Instance().removeDoc(**iter);
			}
		}
	}
    
    clearScriptMap();
}

void RobloxIDEDoc::patchPlayModelScripts()
{
    // Build a script mapping for each script in the Edit Data Model.
    RBX::DataModel* dm = m_EditGame.m_Game->getDataModel().get();
    dm->visitDescendants(boost::bind(&RobloxIDEDoc::createScriptMapping, this, _1));
   
    // Replace Edit scripts with Play scripts.
	// Copy the open script docs list because each script doc will have its script
	// reset, and resetting the script changes the master script doc list (mutating the list
	// while iterating through it).
	const tScriptDocs openScriptDocs = RobloxDocManager::Instance().getOpenScriptDocs();

	for (tScriptDocs::const_iterator iter = openScriptDocs.begin(); iter != openScriptDocs.end() ; ++iter)
	{
		shared_ptr<RBX::Instance> backingInstance = (*iter)->getCurrentScript().toInstance();
		if (backingInstance == NULL)
		{
			continue;
		}

		std::vector<int> indexHierarchy;
		std::string serviceName = getScriptIndexHierarchy(backingInstance, indexHierarchy);
		shared_ptr<RBX::Instance> instance = getScriptByIndexHierarchy(m_PlayGame.m_Game->getDataModel(), indexHierarchy, serviceName);

		if (instance)
		{
			LuaSourceBuffer buffer = LuaSourceBuffer::fromInstance(instance);
			if (!buffer.empty())
				(*iter)->setScript(m_PlayGame.m_Game->getDataModel(), buffer);
		}
	}
}

bool RobloxIDEDoc::saveScriptsChangedWhileTesting()
{
	bool saveChanges = true;
    tPlayModifiedScriptList& playModifiedScriptList = getPlayModifiedScriptList();
    
    if (playModifiedScriptList.size() > 0 && !isCloudEditSession())
    {
		saveChanges = AuthoringSettings::singleton().alwaysSaveScriptChangesWhileRunning;
        
        if (!saveChanges)
        {
            UpdateUIManager::Instance().setBusy(true, false);
            QtUtilities::RBXMessageBox msgBox;
            msgBox.setIcon(QMessageBox::Question);
            msgBox.setText("You've made script changes while playing.  Would you like to keep these changes?");
            msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
            msgBox.setDefaultButton(QMessageBox::Yes);
            QPushButton *alwaysButton = msgBox.addButton(tr("Always Save"), QMessageBox::ActionRole);
            int ret = msgBox.exec();
            UpdateUIManager::Instance().setBusy(false, false);

            if (msgBox.clickedButton() == alwaysButton)
            {
                AuthoringSettings::singleton().alwaysSaveScriptChangesWhileRunning = true;
                RBX::GlobalAdvancedSettings::singleton()->saveState();
                RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_COUNTERS, "LiveCoding", "SaveDialogAlways", 1);
                saveChanges = true;
            }

            if (ret == QMessageBox::Yes)
            {
                RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_COUNTERS, "LiveCoding", "SaveDialogYes", 1);
                saveChanges = true;
            }
        }
        
        if (saveChanges)
        {
            RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_COUNTERS, "LiveCoding", "Saves", 1);
            applyScriptChanges();
            
            RBX::DataModel::LegacyLock editLock(m_EditGame.m_Game->getDataModel(), RBX::DataModelJob::Write);
            
            for (tPlayModifiedScriptList::iterator iter = playModifiedScriptList.begin(); iter != playModifiedScriptList.end(); ++iter)
            {
                shared_ptr<RBX::Instance> instance = getEditScriptByPlayInstance((*iter)->instance.get());
                
                if (!instance)
                    continue;
                
                LuaSourceBuffer sourceBuffer = LuaSourceBuffer::fromInstance((*iter)->instance);
                LuaSourceBuffer destBuffer = LuaSourceBuffer::fromInstance(instance);
                
                destBuffer.setScriptText(sourceBuffer.getScriptText());
            }
        }
        clearPlayModifiedScriptList();
    }

	return saveChanges;
}

bool RobloxIDEDoc::saveAs(const QString& fileName)
{
    QMutexLocker locker(&m_IOMutex);

    saveScriptsChangedWhileTesting();

	const bool useBinaryFormat = !(fileName.endsWith(".rbxlx", Qt::CaseInsensitive));

	const bool isAutoSave = fileName == m_AutoSaveName;
	if(isAutoSave)
	{
		FASTLOGS(FLog::AutoSave, "Saving AutoSave, filename: %s", fileName.toStdString());
	}

	shared_ptr<RBX::Game> game = m_EditGame.m_Game;

	QString errorMessage;
    bool result = StudioSerializerHelper::saveAs(
            fileName,
            isAutoSave ? "Auto-Saving" : "Saving",
            isAutoSave,
            useBinaryFormat,
            game->getDataModel().get(),
            errorMessage,
            !isAutoSave);

	if (result)
	{
		// modify dirty flag only for local document, we need to force saving in case of Build/Edit (DE4302)
		if (m_bIsLocalDocument)
        {
            if (game->getDataModel()->isDirty())
                m_RequiresSave = (fileName == m_AutoSaveName);

            {
                if (game->getDataModel()->isDirty() && (fileName != m_AutoSaveName))
                    resetDirty(game->getDataModel().get());
            }
        }
        
        

		// if we changed file names and it's not the autosave file name
		if (fileName != m_fileName && fileName != m_AutoSaveName && !isCloudEditSession())
        {
			FASTLOGS(FLog::AutoSave, "Filename changed, remove auto save. New file: %s", fileName.toStdString());
			FASTLOGS(FLog::AutoSave, "Old file: %s", m_fileName.toStdString());
			FASTLOGS(FLog::AutoSave, "Old autoSave file: %s", m_AutoSaveName.toStdString());

			// if we have an autosave, we can delete it now
            if (!m_AutoSaveName.isEmpty())
            {
				FASTLOG(FLog::AutoSave, "Removing old autosave");
                QFile::remove(m_AutoSaveName);
                m_AutoSaveName.clear();

				// if we loaded from an autosave, we have a real file name now and can delete the autosave at end
                m_IsAutoSaveLoad = false;
            }

            m_fileName = fileName;
            RobloxDocManager::Instance().setDocTitle(*this,displayName(),titleTooltip(),titleIcon());
        }

        if (isAutoSave)
            m_pMainWindow->statusBar()->showMessage("Auto-Save Success",3000);
        else
            m_pMainWindow->statusBar()->showMessage("Save File Success",5000);

		if (isAutoSave && m_pRSFHandler)
		{
			QString recentSaveFile = getRecentSaveFile();
			if (m_fileName == recentSaveFile)
				m_pRSFHandler->removeFile(recentSaveFile);
		}

        return true;
	}
    else
    {
        QMessageBox::critical(
            m_pMainWindow,
			"Save File Failure",
            errorMessage);

        m_pMainWindow->statusBar()->showMessage("Save File Failure",5000);
        return false;
    }
}

void RobloxIDEDoc::activate()
{
	STUB(0x7d00015b);
}

void RobloxIDEDoc::deActivate()
{
	if (!m_bActive)
		return;
	
#ifdef _WIN32
	if (m_CurrentGame->m_RecordToggleVerb && m_CurrentGame->m_RecordToggleVerb->isRecording())
		m_CurrentGame->m_RecordToggleVerb->stopRecording(false);
#endif
	
	if (m_pQOgreWidget)
        m_pQOgreWidget->deActivate();

	if (m_pDiagViewWidget)
		m_pDiagViewWidget->setDataModel(boost::shared_ptr<RBX::DataModel>());

	if (!m_pMainWindow->isRibbonStyle()) // We never hide the plugins on ribbon mode
	{
        RBX::PluginManager::singleton()->disableStudioUI(m_CurrentGame->m_Game->getDataModel().get(),true);
	}

	{
		FindReplaceProvider::instance().getFindDialog()->hide();
		FindReplaceProvider::instance().getReplaceDialog()->hide();
	}

	// save settings
    QSettings settings;
    settings.setValue(DraggerGridModeSetting,RBX::AdvArrowTool::advGridMode);
	settings.setValue(GridSizeSetting, (int)m_CurrentGame->m_Game->getDataModel()->getWorkspace()->gridSizeModifier);

    // reset the tooltips for undo/redo
    m_pMainWindow->undoAction->setToolTip(tr("Undo"));
    QtUtilities::setActionShortcuts(*m_pMainWindow->undoAction,QKeySequence::keyBindings(QKeySequence::Undo));

    m_pMainWindow->redoAction->setToolTip(tr("Redo"));
    QtUtilities::setActionShortcuts(*m_pMainWindow->redoAction,QKeySequence::keyBindings(QKeySequence::Redo));

	m_bActive = false;
}

void RobloxIDEDoc::setDockViewsEnabled(bool state)
{
	STUB(0x7d00015a);
}

void RobloxIDEDoc::onWaypointChanged()
{
    QMetaObject::invokeMethod(this,"updateUndoRedo",Qt::QueuedConnection);
}

void RobloxIDEDoc::updateUndoRedo()
{
    RBXASSERT(m_CurrentGame->m_Game); 
    RBXASSERT(m_CurrentGame->m_Game->getDataModel());

	if (!m_CurrentGame->m_UndoVerb || !m_CurrentGame->m_RedoVerb) // Possible on closing down Play Doc
		return;

    m_pMainWindow->undoAction->setEnabled(m_CurrentGame->m_UndoVerb->isEnabled());
    m_pMainWindow->redoAction->setEnabled(m_CurrentGame->m_RedoVerb->isEnabled());
    
    QString tooltip;
    QList<QKeySequence> shortcuts;
    
    shortcuts = m_pMainWindow->undoAction->shortcuts();
    tooltip = m_CurrentGame->m_UndoVerb->getText().c_str();
    tooltip += " (";
    for (int i = 0 ; i < shortcuts.size() ; ++i)
    {
        if (i > 0)
            tooltip += ", ";
        tooltip += shortcuts[i].toString(QKeySequence::NativeText);
    }
    tooltip += ")";
    m_pMainWindow->undoAction->setToolTip(tooltip);

    shortcuts = m_pMainWindow->redoAction->shortcuts();
    tooltip = m_CurrentGame->m_RedoVerb->getText().c_str();
    tooltip += " (";
    for (int i = 0 ; i < shortcuts.size() ; ++i)
    {
        if (i > 0)
            tooltip += ", ";
        tooltip += shortcuts[i].toString(QKeySequence::NativeText);
    }
    tooltip += ")";
    m_pMainWindow->redoAction->setToolTip(tooltip);
}

void RobloxIDEDoc::mapActionIDWithVerb(GameState& gameState,const QString &actionID, const RBX::Name &verbName)
{
	gameState.m_VerbMap[actionID] = &verbName;
}

void RobloxIDEDoc::mapActionIDWithVerb(GameState& gameState,const QString &actionID, const RBX::Verb *pVerb)
{
	if (pVerb)
		mapActionIDWithVerb(gameState, actionID, pVerb->getName());
}

void RobloxIDEDoc::mapActionIDWithVerb(GameState& gameState,const QString &actionID, const char *verbName)
{
	STUB(0x7d000159);
}

bool RobloxIDEDoc::handleDrop(const QString &fileName)
{
	if (fileName.isEmpty())
		return false;

	if (fileName.endsWith(".rbxm", Qt::CaseInsensitive) || fileName.endsWith(".rbxmx", Qt::CaseInsensitive))
	{
		try 
        {
			StudioUtilities::insertModel(m_CurrentGame->m_Game->getDataModel(), fileName, false);
		}
		catch (std::exception& e)
		{
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
		}
	}

	return true;
}

bool RobloxIDEDoc::doHandleAction(const QString& actionID, bool isChecked)
{
	STUB(0x7d000158);
	return bool();
}

void RobloxIDEDoc::preProcessVerb(const QStringList &tokens)
{
	STUB(0x7d000157);
}

bool RobloxIDEDoc::handlePluginAction(void *pNotifier, void *pAction) 
{
	if (!pAction || !pNotifier)
		return false;
	static_cast<RBX::IHostNotifier*>(pNotifier)->buttonClick(m_CurrentGame->m_Game->getDataModel().get(), pAction);
	return true;
}

RBX::Reflection::Variant RobloxIDEDoc::evaluateCommandBarItem(const char* itemToEvaluate, shared_ptr<RBX::LuaSourceContainer> script)
{
	STUB(0x7d000156);
	return RBX::Reflection::Variant();
}

void RobloxIDEDoc::handleScriptCommand(const QString &execCommand)
{
	STUB(0x7d000155);
}

bool RobloxIDEDoc::actionState(const QString &actionID, bool &enableState, bool &checkedState)
{
	STUB(0x7d00018f);
	return bool();
}

void RobloxIDEDoc::createActionIDVerbMap(GameState& gameState)
{
	STUB(0x7d00018e);
}

void RobloxIDEDoc::mapFilesMenu(GameState& gameState)
{
	STUB(0x7d00018d);
}

void RobloxIDEDoc::mapEditMenu(GameState& gameState)
{
	STUB(0x7d00018c);
}

void RobloxIDEDoc::mapViewMenu(GameState& gameState)
{
    shared_ptr<RBX::DataModel> dataModel = gameState.m_Game->getDataModel();
    QVector<RBX::Verb*>& verbs = gameState.m_Verbs;

	verbs.append(new ToggleAxisWidgetVerb(dataModel.get()));
	mapActionIDWithVerb(gameState,"toggleAxisWidgetAction",verbs.back());

	verbs.append(new Toggle3DGridVerb(dataModel.get()));
	mapActionIDWithVerb(gameState,"toggle3DGridAction",verbs.back());
}

void RobloxIDEDoc::mapFormatMenu(GameState& gameState)
{
	STUB(0x7d00018b);
}

void RobloxIDEDoc::mapToolMenu(GameState& gameState)
{
	STUB(0x7d00018a);
}

void RobloxIDEDoc::mapInsertMenu(GameState& gameState)
{
    shared_ptr<RBX::DataModel> dataModel = gameState.m_Game->getDataModel();
    QVector<RBX::Verb*>& verbs = gameState.m_Verbs;

	//insert
	verbs.append(new InsertModelVerb(dataModel.get(), false));
	mapActionIDWithVerb(gameState,"insertModelAction",verbs.back());
}

void RobloxIDEDoc::mapAdvToolsToolbar(GameState& gameState)
{
	STUB(0x7d000189);
}

void RobloxIDEDoc::mapRunToolbar(GameState& gameState)
{
	STUB(0x7d000188);
}

void RobloxIDEDoc::mapCameraToolbar(GameState& gameState)
{
	mapActionIDWithVerb(gameState,"zoomInAction", "CameraZoomIn");
	mapActionIDWithVerb(gameState,"zoomOutAction", "CameraZoomOut");

    // Camera Tilt Commands apparently use an inverted pitch.  We don't want 
    //  to change anything that relies on that behavior so in Studio we're 
    //  going to switch them.  Inverted pitch might make sense playing a 
    //  game but not when editing.
	mapActionIDWithVerb(gameState,"tiltUpAction", "CameraTiltDown");
	mapActionIDWithVerb(gameState,"tiltDownAction", "CameraTiltUp");

	mapActionIDWithVerb(gameState,"panRightAction", "CameraPanRight");
	mapActionIDWithVerb(gameState,"panLeftAction", "CameraPanLeft");
	mapActionIDWithVerb(gameState,"lookAtObjectAction", "CameraCenter");
	mapActionIDWithVerb(gameState,"zoomExtentsAction", "CameraZoomExtents"); // Only used in context menu on part
}

void RobloxIDEDoc::mapStandardToolbar(GameState& gameState)
{
	STUB(0x7d000187);
}

void RobloxIDEDoc::mapAdvanceBuildToolbar(GameState& gameState)
{
	STUB(0x7d000186);
}

void RobloxIDEDoc::onIdePause()
{
	if (m_PlayGame.m_Game)
	{
		shared_ptr<RBX::DataModel> playDataModel = m_PlayGame.m_Game->getDataModel();
		RBX::DataModel::LegacyLock lock(playDataModel,RBX::DataModelJob::Write);
		RBX::RunService* pRS = playDataModel->create<RBX::RunService>();
		pRS->pause();
	}
	else
	{
		shared_ptr<RBX::DataModel> dataModel = m_EditGame.m_Game->getDataModel();
		RBX::DataModel::LegacyLock lock(dataModel,RBX::DataModelJob::Write);
		RBX::RunService* pRS = dataModel->create<RBX::RunService>();
		pRS->pause();
	}
}

bool RobloxIDEDoc::isIdePauseEnabled()
{
	if (m_PlayGame.m_Game)
	{
		shared_ptr<RBX::DataModel> playDataModel = m_PlayGame.m_Game->getDataModel();
		RBX::RunService* pRS = playDataModel->create<RBX::RunService>();
		RBX::RunState runState = pRS->getRunState();
		return runState == RBX::RS_RUNNING;	
	}

	shared_ptr<RBX::DataModel> dataModel = m_EditGame.m_Game->getDataModel();
	RBX::RunService* pRS = dataModel->create<RBX::RunService>();
	RBX::RunState runState = pRS->getRunState();
	return (runState == RBX::RS_RUNNING);	

}

void RobloxIDEDoc::teleportToURL(QString url, bool play)
{
    if (StudioUtilities::isTestMode())
    {
        QtUtilities::RBXMessageBox msgBox;
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setDefaultButton(QMessageBox::Ok);
        msgBox.setText("Teleports not yet supported in Test Server or Create Player.");
        msgBox.exec();
        return;
    }
    
    closePlayDataModel();

    // Check to see if the url fetched returns anything at all.
    {
        shared_ptr<RBX::DataModel> dataModel = m_CurrentGame->m_Game->getDataModel();
		std::string command = url.toStdString();
        std::auto_ptr<std::istream> stream = RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get())->getContent(RBX::ContentId(command));
        std::string scriptStr(static_cast<std::stringstream const&>(std::stringstream() << stream->rdbuf()).str());
        if (scriptStr.empty())
        {
            QtUtilities::RBXMessageBox msgBox;
            msgBox.setIcon(QMessageBox::Warning);
            msgBox.setStandardButtons(QMessageBox::Ok);
            msgBox.setDefaultButton(QMessageBox::Ok);
            msgBox.setText("Could not teleport to place.");
            msgBox.exec();
            return;
        }
    }

    loadPlayDataModel(url, play, false, true);
}




void RobloxIDEDoc::loadPlayDataModel(QString url, bool play, bool cloneDataModel, bool isTeleport)
{
	STUB(0x7d000185);
}

void RobloxIDEDoc::closePlayDataModel()
{
    if (!m_PlayGame.m_Game.get())
        return;

    QString debugDataFile = getDebugInfoFile(false, PlaySoloDebugFileExt);

    applyScriptChanges();
    if (saveScriptsChangedWhileTesting() && FFlag::LuaDebugger)
        updateEditModelDebuggerData();
    restoreEditModelScripts();

	cleanupVideoRecording(m_PlayGame);
    deActivate();
    m_pQOgreWidget->setRobloxView(m_EditGame.m_View);
    
    if (FFlag::LuaDebugger)
		DebuggerClientManager::Instance().onRunTransition(RBX::RunTransition(RBX::RS_STOPPED, RBX::RS_STOPPED));
    
    cleanupGameState(m_PlayGame);
    
    {
        RBX::DataModel::LegacyLock lock(m_EditGame.m_Game->getDataModel(), RBX::DataModelJob::Write);
        
        RBXASSERT(!m_EditGame.m_View);
        m_EditGame.m_View = new RobloxView(m_pQOgreWidget,m_EditGame.m_Game, m_GameView);

		//since we are creating a new view we will be required to reinitialize video recording
		initializeVideoRecording(m_EditGame);
    }
    
    m_CurrentGame = &m_EditGame;
    
    setDockViewsEnabled(true);
    activate();
    
    // We never hide plugins in ribbon mode but it is requierd for NPS
    if (m_pMainWindow->isRibbonStyle())
    {
        RBX::PluginManager::singleton()->hideStudioUI(m_CurrentGame->m_Game->getDataModel().get(), false);
    }
    
    m_CurrentGame->m_View->requestUpdateView();
	if (isCloudEditSession())
	{
		m_CurrentGame->m_TreeWidget->requestUpdate();
	}
    
    StudioUtilities::setAvatarMode(false);
    
    {
        RBX::DataModel::LegacyLock lock(m_EditGame.m_Game->getDataModel(), RBX::DataModelJob::Write);
        
        RBX::GameBasicSettings::singleton().setStudioMode(true);
        
        // Turn off the frame rate manager when we're editing.
        CRenderSettingsItem::singleton().setEnableFRM(false);
    }
    
    // again reinitialize the data for original data model
    if (FFlag::LuaDebugger)
    {
		initializeDebuggerData("", m_EditGame.m_Game->getDataModel(), m_EditDebuggersMap);
		m_EditDebuggersMap.clear();
        
        if (RobloxDocManager::Instance().getCurrentDoc() != this)
            RobloxDocManager::Instance().getCurrentDoc()->activate();
    }
}

void RobloxIDEDoc::onIdeRun(bool play)
{
	shared_ptr<RBX::DataModel> dataModel = m_EditGame.m_Game->getDataModel();

	// We receive a crash down the stack with m_GameView equal to NULL. One explanation is somehow user pressed onIdeRun before first paint message made it
	// Lets try to catch it with assert

	RBXASSERT(m_GameView);
	if(m_GameView == NULL)
		return;
    
    QString scriptStr;
    {
        scriptStr = QString("loadfile(\"%1/game/visit.ashx?IsPlaySolo=1&UserID=%2&PlaceID=%3&universeId=%4\")()\n")
            .arg(RobloxSettings::getBaseURL())
            .arg(RobloxUser::singleton().getUserId())
            .arg(m_EditGame.m_Game->getDataModel()->getPlaceID())
            .arg(m_EditGame.m_Game->getDataModel()->getUniverseId());
    }
	loadPlayDataModel(scriptStr, play, true);
	
}

bool RobloxIDEDoc::isIdeRunEnabled(bool play)
{
	if (m_PlayGame.m_Game) 
	{
        if (play != StudioUtilities::isAvatarMode())
        {
            return false;
        }
        
		shared_ptr<RBX::DataModel> playDataModel = m_PlayGame.m_Game->getDataModel();
		RBX::RunService* pRS = playDataModel->create<RBX::RunService>();

		return pRS->getRunState() != RBX::RS_RUNNING;
	}
    else
    {
        shared_ptr<RBX::DataModel> dataModel = m_EditGame.m_Game->getDataModel();
        RBX::RunService* pRS = dataModel->create<RBX::RunService>();
		bool clientIsPresent = RBX::Network::Players::clientIsPresent(dataModel.get()) &&
			!isCloudEditSession();
	    return !clientIsPresent && (pRS->getRunState() != RBX::RS_RUNNING);
    }
}

void RobloxIDEDoc::onIdeReset()
{
	if (m_PlayGame.m_Game)
	{
		closePlayDataModel();
	}
	else
	{
		shared_ptr<RBX::DataModel> dataModel = m_EditGame.m_Game->getDataModel();
		RBX::DataModel::LegacyLock lock(dataModel, RBX::DataModelJob::Write);
		dataModel->create<RBX::RunService>()->stop();
		dataModel->create<RBX::ChangeHistoryService>()->reset();
	}

	updateOnSimulationStateChange(false);
}

bool RobloxIDEDoc::isIdeResetEnabled()
{
	return m_PlayGame.m_Game.get();
}

bool RobloxIDEDoc::isCloudEditSession()
{
	return m_IsCloudEditSession.get();
}

bool RobloxIDEDoc::getIsCloudEditSession()
{
	if (RobloxIDEDoc* ideDoc = RobloxDocManager::Instance().getPlayDoc())
	{
		return ideDoc->isCloudEditSession();
	}
	return false;
}

bool RobloxIDEDoc::isObjectRenameEnabled()
{
	QList<QTreeWidgetItem *> selectedItems = m_CurrentGame->m_TreeWidget->selectedItems();
	if (selectedItems.size() == 1)
		return true;

	return false;
}

void RobloxIDEDoc::onObjectRename()
{
	if (m_CurrentGame->m_TreeWidget->currentItem())
		m_CurrentGame->m_TreeWidget->editItem(m_CurrentGame->m_TreeWidget->currentItem());
}

RBX::Verb* RobloxIDEDoc::getVerb(const QString& name) const
{
	RBXASSERT(m_CurrentGame);
	return getVerb(*m_CurrentGame, name);
}

RBX::Verb* RobloxIDEDoc::getVerb(GameState& gameState,const QString& name) const
{
    std::string stdname = name.toStdString();
	for (int i = 0; i < gameState.m_Verbs.size() ; ++i)
	{
		if (gameState.m_Verbs[i]->getName().str == stdname)
			return gameState.m_Verbs[i];
	}

	return NULL;
}

bool RobloxIDEDoc::autoSave(bool force)
{
	FASTLOG1(FLog::AutoSave, "Auto-saving, force: %u", force);
    // don't save while we're running
    if (isSimulating())
        return true;

	// don't save if running Play Solo, Start Server, Start Player
    if (StudioUtilities::isTestMode())
        return true;

	// don't save unless we need to

	if (!m_EditGame.m_Game || !m_EditGame.m_Game->getDataModel() || !m_EditGame.m_Game->getDataModel()->isDirty())
	{
		FASTLOG(FLog::AutoSave, "DM is not dirty, skipping");
		return true;
	}

    if (force)
    {
        // force wait for a lock - this can cause a lockup if we're already loading or saving
		FASTLOG(FLog::AutoSave, "Locking mutex");
        m_IOMutex.lock();
    }
    else if (!force && !m_IOMutex.tryLock())
    {
        // if we're saving or loading, just skip this auto-save for now
		FASTLOG(FLog::AutoSave, "Mutex is locked, skipping");
        return true;
    }

	QByteArray currentDataModelHash;
    try
    {
		currentDataModelHash = StudioSerializerHelper::getDataModelHash(m_EditGame.m_Game->getDataModel().get());
		if (m_autoSaveDataModelHash == currentDataModelHash)
		{
			FASTLOG(FLog::AutoSave, "DM hash is same, skipping");
			m_IOMutex.unlock();
			return true;
		}			

        if (m_AutoSaveName.isEmpty())
        {
            QString fileName;
            if (m_fileName.isEmpty() || !QFile::exists(m_fileName))
                fileName = "Place";
            else
                fileName = QFileInfo(m_fileName).baseName();

			FASTLOGS(FLog::AutoSave, "AutoSave name is empty, constructing filename: %s", fileName.toStdString());

            QDir dir;
            QString autoSavePath = AuthoringSettings::singleton().autoSaveDir.absolutePath();
            if (!dir.mkpath(autoSavePath))
            {
				FASTLOGS(FLog::AutoSave, "Can't make path: %s", autoSavePath.toStdString());
                m_IOMutex.unlock();
                return false;
            }

            QString fullFileName = QString("%1/%2_AutoSave_%3.rbxl").
                arg(autoSavePath).
                arg(fileName);

            int count = 0;
            while (QFile::exists(fullFileName.arg(count)) && count < 100)
                ++count;

			FASTLOGS(FLog::AutoSave, "Full filename: %s", fullFileName.toStdString());

            RBXASSERT(count < 100);
            m_AutoSaveName = fullFileName.arg(count);
        }

        m_IOMutex.unlock();
    }
    catch(...)
    {
		FASTLOG(FLog::AutoSave, "Error on filename construction");
        m_IOMutex.unlock();
        return false;
    }

    try
    {
        RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO,"Auto-Saving...");
        bool result = saveAs(m_AutoSaveName);
		if (result)
			m_autoSaveDataModelHash = currentDataModelHash;
		return result;
    }
    catch(...)
    {
		FASTLOG(FLog::AutoSave, "Error on AutoSave");
    	return false;
    }
}

/**
 * Set flag indicating that this place was loaded from an autosave file.
 *  The autosave file will not be deleted at close unless the file is saved with a different
 *  file name than the autosave name.
 */
void RobloxIDEDoc::setAutoSaveLoad()
{
	FASTLOGS(FLog::AutoSave, "File was loaded from autosave, name: %s", m_fileName.toStdString());
    m_AutoSaveName = m_fileName;
    m_fileName.clear();
    m_IsAutoSaveLoad = true;
}

void RobloxIDEDoc::resetDirty(RBX::DataModel* dataModel)
{
	if (!dataModel)
		return;
	
	m_initialDataModelHash = StudioSerializerHelper::getDataModelHash(dataModel);
	dataModel->setDirty(false);
	m_RequiresSave = false;
}

/**
 * Return the list of file filters for Open/Save dialogs
 */

const char* RobloxIDEDoc::getOpenFileFilters()
{
	return "All Roblox Place Files (*rbxl *rbxlx);;Roblox Place Files (*.rbxl);;Roblox XML Place Files (*.rbxlx)";
}

const char* RobloxIDEDoc::getSaveFileFilters()
{
	return "Roblox Place Files (*.rbxl);;Roblox XML Place Files (*.rbxlx)";
}

/**
 * Toggle in-game stats.
 * 
 * @param   stat    stats verb name
 */
void RobloxIDEDoc::toggleStats(const QString& stats)
{
    RBX::Verb* verb = m_CurrentGame->m_Game->getDataModel()->getVerb(stats.toStdString());
    setStatsEnabled(stats,!verb->isChecked());
}

/**
 * Enable/disable in-game stats displays.
 * 
 * @param   stat        stats verb name
 * @param   enabled     true to show
 */
void RobloxIDEDoc::setStatsEnabled(const QString& stats, bool enabled, QAction* verbAction)
{
    RBX::Verb* verb = m_CurrentGame->m_Game->getDataModel()->getVerb(stats.toStdString());
    if (verb->isChecked() != enabled)
    {
        verb->doIt(m_CurrentGame->m_Game->getDataModel().get());
        if (verbAction)
            verbAction->setChecked(verb->isChecked());
    }

    QSettings settings;
    settings.setValue(stats,enabled);
}

bool RobloxIDEDoc::displayAskConvertPlaceToNewMaterialsIfInsertNewModel()
{
	STUB(0x7d000184);
	return bool();
}

void RobloxIDEDoc::onWorkspacePropertyChanged(const RBX::Reflection::PropertyDescriptor* pDescriptor)
{
	STUB(0x7d000183);
}

static void createDebuggerClient(shared_ptr<RBX::Instance> instance, RBX::Scripting::DebuggerManager* pDebuggerManager)
{
	STUB(0x7d000182);
}

void RobloxIDEDoc::initializeDebuggerData(const QString &debugFile, const shared_ptr<RBX::DataModel> dm, const tDebuggersMap& debuggersMap)
{
	STUB(0x7d000181);
}

/**
 * Sets the current grid snap mode.
 * 
 * @param   gridMode    new grid snap mode
 */
void RobloxIDEDoc::setDraggerGridMode(RBX::DRAG::DraggerGridMode gridMode)
{
	if ( gridMode == RBX::DRAG::ONE_STUD )
		m_pMainWindow->gridToOneAction->activate(QAction::Trigger);
	else if ( gridMode == RBX::DRAG::QUARTER_STUD )
		m_pMainWindow->gridToOneFifthAction->activate(QAction::Trigger);
	else
		m_pMainWindow->gridToOffAction->activate(QAction::Trigger);
}

/**
 * Sets the current 3d grid size.
 * 
 * @param   gridSize    new 3d grid size
 */
void RobloxIDEDoc::setGridSize(int gridSize)
{
	if ( gridSize == 2 )
		m_pMainWindow->gridSizeToTwoAction->activate(QAction::Trigger);
	else if ( gridSize == 16 )
		m_pMainWindow->gridSizeToSixteenAction->activate(QAction::Trigger);
	else
		m_pMainWindow->gridSizeToFourAction->activate(QAction::Trigger);
}

static void placeNameLoadedHelperSuccess(QPointer<RobloxIDEDoc> doc, std::string json)
{
	if (doc.isNull() || json.empty()) return;
	QMetaObject::invokeMethod(doc, "placeNameLoaded", Qt::QueuedConnection,
		Q_ARG(QString, QString::fromStdString(json)));
}

static void placeNameLoadedHelperError(QPointer<RobloxIDEDoc> doc, std::string error)
{
	// didn't get name, just do nothing for now
}

void RobloxIDEDoc::placeNameLoaded(QString json)
{
	STUB(0x7d000180);
}


void RobloxIDEDoc::searchToolboxByDefaultSearchString()
{
	RBXASSERT(m_EditGame.m_Game->getDataModel()->write_requested);

	
}

/**
 * Slot called on emit of "workspaceLoadedSignal" signal
 */
void RobloxIDEDoc::onContentDataLoaded()
{
	STUB(0x7d00017f);
}

/**
 * Slot called on emit of "saveFinishedSignal" signal
 */
void RobloxIDEDoc::onContentDataSaved()
{
	// save debugger data
	StudioSerializerHelper::saveDebuggerData(getDebugInfoFile());	
}

/**
 * Delayed initialization of debugger data
 */
void RobloxIDEDoc::onDelayedInitializeDebuggerData()
{
	shared_ptr<RBX::DataModel> dataModel = m_CurrentGame->m_Game->getDataModel();

	// initialize debugger data
	initializeDebuggerData(getDebugInfoFile(), dataModel);
	// connect with saved data signal, so we can save the debug data
	dataModel->saveFinishedSignal.connect(boost::bind(&RobloxIDEDoc::onContentDataSaved, this));
}

/**
 * Gets upload URL for current datamodel
 */
QString RobloxIDEDoc::getUploadURL()
{
	if (m_CurrentGame->m_Game && m_CurrentGame->m_Game->getDataModel())
	{
		if(RBX::Visit* pVisit = RBX::ServiceProvider::find<RBX::Visit>(m_CurrentGame->m_Game->getDataModel().get()))
			return pVisit->getUploadUrl().c_str();
	}
	return QString();
}

/**
 * Gets debug info file
 * 
 * @param   isAutoSaveFile    true, if we need debug info file corresponding to auto save file
 * @param   debuggerFileExt   extension to be added with the file name
 */
QString RobloxIDEDoc::getDebugInfoFile(bool isAutoSaveFile, const QString& debuggerFileExt)
{
	QString fileName;

	if (isAutoSaveFile)
	{
        // if we want to have autosave file name
		fileName = m_AutoSaveName;
	}
	else 
	{
		QString uploadURL = getUploadURL();
		if (!uploadURL.isEmpty())
		{
			// get name based on the URL and assetID (used in EDIT mode)
			fileName = uploadURL;
		}
		else if (m_fileName.isEmpty())
		{
			// if fileName is empty then get the display name
			fileName = displayName();
		}
		else
		{
			// local file on disk
			fileName = m_fileName;
		}
	}

	return StudioUtilities::getDebugInfoFile(fileName, debuggerFileExt);
}

void RobloxIDEDoc::notifyScriptEdited(shared_ptr<RBX::Instance> script)
{
	if (script)
	{
		m_playModifiedScriptList.push_back(new PlayModifiedScriptItem());
		PlayModifiedScriptItem& item = *m_playModifiedScriptList.back();
		item.instance = script;
		item.ancestryChangedConnection = script->ancestryChangedSignal.connect(
			boost::bind(&RobloxIDEDoc::onPlayModifiedAncestryChanged, this, script, _2));
	}
}

void RobloxIDEDoc::onPlayModifiedAncestryChanged(shared_ptr<RBX::Instance> script, shared_ptr<RBX::Instance> newParent)
{
	if (newParent==NULL)
	{
        for (tPlayModifiedScriptList::iterator iter = m_playModifiedScriptList.begin(); iter != m_playModifiedScriptList.end(); ++iter)
        {
            if ((*iter)->instance.get() == script.get())
            {
                delete (*iter);
                m_playModifiedScriptList.erase(iter);
                return;
            }
        }
    }
}

void RobloxIDEDoc::clearPlayModifiedScriptList()
{
    for (tPlayModifiedScriptList::iterator iter = m_playModifiedScriptList.begin(); iter != m_playModifiedScriptList.end(); ++iter)
    {
        delete (*iter);
    }
    
    m_playModifiedScriptList.clear();
}

void RobloxIDEDoc::addScriptMapping(shared_ptr<RBX::Instance> script, shared_ptr<RBX::DataModel> dataModel)
{
	if (!script)
		return;
    
    std::vector<int> indexHierarchy;
    std::string serviceName = getScriptIndexHierarchy(script, indexHierarchy);
    
    shared_ptr<RBX::Instance> instance = getScriptByIndexHierarchy(dataModel, indexHierarchy, serviceName);
	if (instance)
		m_scriptMap[instance.get()] = script;
}

std::string RobloxIDEDoc::getScriptIndexHierarchy(shared_ptr<RBX::Instance> script,  std::vector<int>& indexHierarchy)
{
	if (!script)
		return "";
    
    indexHierarchy.clear();
    
	const RBX::Instance* pParent = script->getParent();
	const RBX::Instance* pChild = script.get();
   
	while (pParent)
	{
		indexHierarchy.push_back(pParent->findChildIndex(pChild));

        // if this parent is a service and a child of the DataModel.
        if (pParent && dynamic_cast<const RBX::Service*>(pParent) &&
            pParent->getParent() &&
            pParent->getParent()->getParent() == NULL)
        {
            return pParent->getClassNameStr();
        }

		pChild = pParent;
		pParent = pChild->getParent();
	}

    return "";
}

shared_ptr<RBX::Instance> RobloxIDEDoc::getScriptByIndexHierarchy(shared_ptr<RBX::DataModel> dataModel, const std::vector<int>& indexHierarchy, const std::string& serviceName)
{
    if (serviceName == "")
        return shared_ptr<RBX::Instance>();

    shared_ptr<RBX::Instance> pParent = shared_from(dataModel->findFirstChildOfType(serviceName));
	shared_ptr<RBX::Instance> pChild;
    
    if (indexHierarchy.size() == 0)
        return shared_ptr<RBX::Instance>();
    
	for (int i = indexHierarchy.size() - 1; i >= 0; i--)
	{
		if (!pParent)
			return shared_ptr<RBX::Instance>();
        
        int childNum = indexHierarchy[i];
		if (childNum >= (int)pParent->numChildren())
			return shared_ptr<RBX::Instance>();
        
		pChild = shared_from(pParent->getChild(childNum));
		pParent = pChild;
	}

	if (pChild && (pChild->isA<RBX::Script>() || pChild->isA<RBX::ModuleScript>()))
		return pChild;
	return shared_ptr<RBX::Instance>();
}

boost::shared_ptr<RBX::Instance> RobloxIDEDoc::getEditScriptByPlayInstance(RBX::Instance* instance)
{
    tScriptMap::iterator iter = m_scriptMap.find(instance);
    
    if (iter != m_scriptMap.end())
        return iter->second;
    
    return boost::shared_ptr<RBX::Instance>();
}

void RobloxIDEDoc::initializeVideoRecording(GameState& gameState)
{
#ifdef _WIN32
	if (gameState.m_View && m_pQOgreWidget)
	{
		RBXASSERT(!gameState.m_RecordToggleVerb);

		gameState.m_RecordToggleVerb = new RecordToggleVerb(gameState.m_Game->getDataModel().get(), &gameState.m_View->getViewBase());
		gameState.m_Verbs.append(gameState.m_RecordToggleVerb);
		mapActionIDWithVerb(*m_CurrentGame, "toggleVideoRecordAction", gameState.m_RecordToggleVerb);
	}
#endif
}

void RobloxIDEDoc::cleanupVideoRecording(GameState& gameState)
{
#ifdef _WIN32
	if (gameState.m_RecordToggleVerb)
	{
		if (gameState.m_RecordToggleVerb->isRecording())
			gameState.m_RecordToggleVerb->stopRecording(false);

		gameState.m_Verbs.remove(gameState.m_Verbs.indexOf(gameState.m_RecordToggleVerb.get()));
		delete gameState.m_RecordToggleVerb;
		gameState.m_RecordToggleVerb = NULL;
	}
#endif
}

void RobloxIDEDoc::saveEditModelDebuggerData()
{
	if (m_EditGame.m_Game && m_EditGame.m_Game->getDataModel())
	{
		RBX::DataModel* dm = m_EditGame.m_Game->getDataModel().get();
		dm->visitDescendants(boost::bind(&RobloxIDEDoc::addToDebuggersMap, this, _1, boost::ref(m_EditDebuggersMap)));
	}
}

void RobloxIDEDoc::updateEditModelDebuggerData()
{
	if (m_PlayGame.m_Game && m_PlayGame.m_Game->getDataModel())
	{
		RBX::DataModel* dm = m_PlayGame.m_Game->getDataModel().get();
		dm->visitDescendants(boost::bind(&RobloxIDEDoc::updateDebuggersMap, this, _1, boost::ref(m_EditDebuggersMap)));
	}
}

void RobloxIDEDoc::updateDebuggerManager(const tDebuggersMap& debuggers)
{
	STUB(0x7d00017e);
}

void RobloxIDEDoc::addToDebuggersMap(shared_ptr<RBX::Instance> instance, tDebuggersMap& debuggersMap)
{
	STUB(0x7d0001ad);
}

void RobloxIDEDoc::updateDebuggersMap(shared_ptr<RBX::Instance> instance, tDebuggersMap& debuggersMap)
{
	STUB(0x7d0001ac);
}

RobloxIDEDoc::DebuggerData RobloxIDEDoc::getDebuggerData(RBX::Scripting::ScriptDebugger* debugger)
{
	STUB(0x7d0001ab);
	return RobloxIDEDoc::DebuggerData();
}

bool RobloxIDEDoc::isEditMode(const RBX::Instance* context)
{
	// serverIsPresent can return 'true' as soon as query for 'NetworkServer' service happens
	// so explictly checking if we've actually launched Studio in server mode?
	if (RobloxApplicationManager::instance().hasLocalServer())
		return false;
	return !RBX::Network::Players::clientIsPresent(context) && !RBX::Network::Players::findConstLocalPlayer(context);
}

void RobloxIDEDoc::forceViewSize(QSize viewSize)
{
	if (!m_pQOgreWidget)
		return;

	if (!viewSize.isNull())
		m_pQOgreWidget->setFixedSize(viewSize);
	else
	{
		m_pQOgreWidget->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);
		m_pQOgreWidget->setMinimumSize(100, 100);
		m_pQOgreWidget->setMaximumSize(20000, 20000);
	}

	m_WrapperWidget->setMinimumSize(m_pQOgreWidget->minimumSize());
}

void RobloxIDEDoc::updateDisplayName(const QString& newDisplayName)
{
	if (m_displayName == newDisplayName)
		return;

	m_displayName = newDisplayName;
	refreshDisplayName();
}

void RobloxIDEDoc::refreshDisplayName()
{
	RobloxDocManager::Instance().setDocTitle(*this, displayName(), titleTooltip(), titleIcon());
}

void RobloxIDEDoc::forceReloadImages(const QStringList& contentIds)
{
	STUB(0x7d0001aa);
}

const QIcon& RobloxIDEDoc::titleIcon() const
{
    static QIcon icon;
    if (icon.isNull())
        icon.addFile(QString::fromUtf8(":/images/onlinePlaceIcon.png"), QSize(), QIcon::Normal, QIcon::Off);
	
	if (DataModel* dm = getDataModel())
	{
		if (dm->getPlaceID() != 0)
		{
			return icon;
		}
	}

    return m_emptyIcon;
}

void RobloxIDEDoc::updateFromPlaceID(int placeId)
{
	STUB(0x7d0001a9);
}

const QString& RobloxIDEDoc::titleTooltip() const
{
    if (!m_fileName.isEmpty())
        return m_fileName;

    return m_displayName;
}

void RobloxIDEDoc::resetMouseCommand(const char* mouseCommandToReset)
{
	shared_ptr<RBX::DataModel> dataModel = m_CurrentGame->m_Game->getDataModel();
	if (dataModel)
	{
		RBX::Workspace* workspace = dataModel->getWorkspace();
		RBX::MouseCommand* mouseCommand = workspace->getCurrentMouseCommand();
		if (mouseCommand)
		{
			if (strcmp(mouseCommand->getName().c_str(), mouseCommandToReset) == 0)
				workspace->setDefaultMouseCommand();
		}
	}
}
void RobloxIDEDoc::setMuteAllSounds(bool mute)
{
	STUB(0x7d0001a8);
}

void RobloxIDEDoc::initServerAudioBehavior()
{
	STUB(0x7d0001a7);
}

void RobloxIDEDoc::promptForExistingAssetId(const std::string& assetType, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d0001b4);
}

void RobloxIDEDoc::showImportAssetDialog(QVariant resumeFunctionVar, QVariant errorFunctionVar)
{
	STUB(0x7d0001a6);
}

QString RobloxIDEDoc::getRecentSaveFile()
{
	QString fileToSave;
	QString recentSavesPath = AuthoringSettings::singleton().recentSavesDir.absolutePath();
	if (QDir().mkpath(recentSavesPath))
	{
		QFileInfo fileInfo(displayName());
		QString baseName = fileInfo.baseName();
		// make sure file name doesn't have invalid characters, replace them with '_'
		baseName.replace( QRegExp( "[" + QRegExp::escape( "\\/:*?\"<>|" ) + "]" ), QString( "_" ) );
		// differentiate between files with same name
		//    for local documents use hash created using file path 
		//    for online documents use place id
		if (m_bIsLocalDocument)
		{
			fileToSave = recentSavesPath+"/"+baseName+"_"+ QString::number(RBX::Hash::hash(QFileInfo(fileName()).absoluteFilePath().toStdString()))+".rbxl";	
		}
		else
		{
			fileToSave = recentSavesPath+"/"+baseName+"_"+QString::number(getDataModel()->getPlaceID())+".rbxl";
		}
	}
	return fileToSave;
}

void RobloxIDEDoc::clearOutputWidget()
{
	if (AuthoringSettings::singleton().clearOutputOnStart)
		m_pMainWindow->getOutputWidget()->clear();
}

void RobloxIDEDoc::onLocalPlayerAdded(shared_ptr<RBX::Instance> newPlayer)
{	
	m_localPlayerConnection = newPlayer->propertyChangedSignal.connect(boost::bind(&RobloxIDEDoc::onLocalPlayerNameChanged, this, _1));	
}

void RobloxIDEDoc::onLocalPlayerNameChanged(const RBX::Reflection::PropertyDescriptor* pDescriptor)
{
	if (*pDescriptor == RBX::Instance::desc_Name)
	{
		QMetaObject::invokeMethod(this, "syncPlayerName", Qt::QueuedConnection);
	}
}

void RobloxIDEDoc::syncPlayerName()
{
	RBX::DataModel* datamodel = getDataModel();
	if (!datamodel)
		return;

	{
		RBX::DataModel::LegacyLock lock(datamodel, RBX::DataModelJob::Read);
		if (RBX::Network::Player* localPlayer = RBX::Network::Players::findLocalPlayer(datamodel))
			m_displayName = localPlayer->getName().c_str();
	}

	// update window title and tab title
	m_pMainWindow->updateWindowTitle();
	refreshDisplayName();
}

void RobloxIDEDoc::appendTimeStampToDisplayName()
{
	QString updatedDisplayName = displayName();
	updatedDisplayName.append(" @ ");
	updatedDisplayName.append(QDateTime::currentDateTime().toString("dd MMM yyyy hh:mm"));
	updateDisplayName(updatedDisplayName);
}

void RobloxIDEDoc::removeTimeStampFromDisplayName()
{
	QString updatedDisplayName = displayName();
	int index = updatedDisplayName.lastIndexOf(" @ ");
	if (index > 0)
	{
		updatedDisplayName = updatedDisplayName.left(index);
		updateDisplayName(updatedDisplayName);
	}
}

void RobloxIDEDoc::updateOnSimulationStateChange(bool run)
{
	if (isCloudEditSession())
		run ? appendTimeStampToDisplayName() : removeTimeStampFromDisplayName();
}

void RobloxIDEDoc::setTeamCreateWidgetEnabled(bool enable)
{
	STUB(0x7d0001a5);
}

void RobloxIDEDoc::initCloudEditObjects()
{
	STUB(0x7d0001a4);
}

QString RobloxIDEDoc::downloadPlaceCopy()
{
	STUB(0x7d0001a3);
	return QString();
}

void RobloxIDEDoc::enableDownloadPlaceCopy(bool state)
{
	// show only downloadPlaceCopyAction, reset of the actions must be invisible for CloudEdit
	UpdateUIManager::Instance().getMainWindow().downloadPlaceCopyAction->setVisible(state);
	UpdateUIManager::Instance().getMainWindow().publishToRobloxAsAction->setVisible(!state);
	UpdateUIManager::Instance().getMainWindow().fileSaveAction->setVisible(!state);
	UpdateUIManager::Instance().getMainWindow().fileSaveAsAction->setVisible(!state);
	UpdateUIManager::Instance().getMainWindow().publishToRobloxAction->setVisible(!state);
}

static const int kMaxRecentlySavedFile = 5;

static QString recentlySavedFilesFile()
{
	QString xmlFilePath(AuthoringSettings::singleton().recentSavesDir.absolutePath());
	xmlFilePath.append("/");
    xmlFilePath.append("RecentSaves.xml");
	return xmlFilePath;
}

RecentlySavedFilesHandler::RecentlySavedFilesHandler()
{ readFileList(); }

RecentlySavedFilesHandler::~RecentlySavedFilesHandler()
{ saveFileList(); }

void RecentlySavedFilesHandler::addFile(const QString& fileName)
{
	removeFile(fileName);
	m_RecentlySavedFiles.prepend(fileName);
}

void RecentlySavedFilesHandler::removeFile(const QString& fileName)
{
	if (m_RecentlySavedFiles.contains(fileName))
		m_RecentlySavedFiles.removeAll(fileName);
}

void RecentlySavedFilesHandler::updateFileList()
{
	while (m_RecentlySavedFiles.size() > kMaxRecentlySavedFile)
	{
		QFile::remove(m_RecentlySavedFiles.last());
		m_RecentlySavedFiles.removeLast();
	}
}

void RecentlySavedFilesHandler::saveFileList()
{
	QFile file(recentlySavedFilesFile());
	if (file.open(QFile::WriteOnly | QFile::Text))
	{
		//update list
		updateFileList();

		// create dom document
		QDomDocument doc;
		QDomElement root = doc.createElement("RecentSaves");
		doc.appendChild(root);
		for (int ii = 0; ii < m_RecentlySavedFiles.size(); ii++)
		{
			QDomElement newElement = doc.createElement("file");
			newElement.setAttribute("name", m_RecentlySavedFiles.at(ii));
			root.appendChild(newElement);
		}
		// save dom document to file
		QTextStream out(&file);
		out << doc.toString();
		file.close();
	}
}

void RecentlySavedFilesHandler::readFileList()
{
	m_RecentlySavedFiles.clear();

	QFile file(recentlySavedFilesFile());
	if (file.open(QIODevice::ReadOnly))
	{
		QDomDocument doc;
		if (doc.setContent(&file)) 
		{
			QDomElement domElement = doc.documentElement();
			for (QDomElement iter = domElement.firstChildElement(); !iter.isNull(); iter = iter.nextSiblingElement()) 
			{
				if (iter.tagName().toLower() == "file")
				{
					QString fileName = iter.attribute("name");
					if (QFileInfo(fileName).exists())
						m_RecentlySavedFiles.append(fileName);
				}
			}
		}
	}
}

const char* attentionMessageStyleSheet = "QFrame{background:rgb(246, 136, 2);}:";
static const char* kWorkspaceNotificationMessageAlreadyClosed = "WorkspaceNotificationMessageAlreadyClosed";


std::string getNotificationId()
{
	STUB(0x7d0001a2);
	return std::string();
}

WorkspaceAnnouncementTooltip::WorkspaceAnnouncementTooltip(QWidget* parent)
{
	resize(QSize(1,1));
	setAttribute(Qt::WA_ShowWithoutActivating);
	setFocusPolicy(Qt::NoFocus);
	setWindowFlags(Qt::WindowStaysOnTopHint | Qt::ToolTip | Qt::FramelessWindowHint);
	QSize parentSize = parent->size();
	show();
	setVisible(false);
	resize(parentSize.width(), 50);

	QHBoxLayout* mainLayout   = new QHBoxLayout();

	toolTipLabel = new QLabel(this);
	toolTipLabel->setGeometry(4, 4, width(), 20);
	toolTipLabel->setOpenExternalLinks(true);
	toolTipLabel->setWordWrap(true);
	toolTipLabel->setAlignment(Qt::AlignCenter);
	toolTipLabel->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
	toolTipLabel->setTextFormat(Qt::RichText);
	toolTipLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);

	closeButton = new QPushButton(this);
	closeButton->setIcon(QIcon(":/RibbonBar/images/Studio 2.0 icons/32x32/x_white_32.png"));
	closeButton->setIconSize(QSize(32, 32));
	closeButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
	closeButton->setFlat(true);


	mainLayout->addWidget(toolTipLabel, 8);
	mainLayout->addWidget(closeButton, 1);

	setLayout(mainLayout);
	setMaximumHeight(50);
	setAutoFillBackground(true);
	setStyleSheet(attentionMessageStyleSheet);
	setParent(parent);

	setLastClosedMessage(RobloxSettings().value(kWorkspaceNotificationMessageAlreadyClosed, "").toString());
	connect(closeButton, SIGNAL (clicked()), this, SLOT (closeText()));
}

void WorkspaceAnnouncementTooltip::showText()
{
	STUB(0x7d0001b1);
}

void WorkspaceAnnouncementTooltip::hideText()
{
	if (isVisible())
	{
		setVisible(false);
	}
}

void WorkspaceAnnouncementTooltip::closeText()
{
	RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ACTION, "WorkspaceNotification - CloseText", getNotificationId().c_str());
	setVisible(false);
	RobloxSettings().setValue(kWorkspaceNotificationMessageAlreadyClosed, getNotificationId().c_str());
	setLastClosedMessage(getNotificationId().c_str());
}

void RobloxUser::currentUserReplied()
{
	STUB(0x7e000001);
}
