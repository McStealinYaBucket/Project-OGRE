/* RobloxStudio/RobloxIDEDoc.cpp -- October 2013. Written from the STUDIO bodies 0x004c5980-0x004cfc50: one Game,
   one view and one explorer per document. Class layout in RobloxIDEDoc.h. */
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

// Roblox Headers
#include "v8world/World.h"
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
#include "v8datamodel/ServerScriptService.h"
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
#include "util/Profiling.h"
#include "Util/RobloxGoogleAnalytics.h"
#include "util/ScopedAssign.h"
#include "Util/Hash.h"
#include "GfxBase/FrameRateManager.h"
#include "GfxBase/ViewBase.h"
#include "GfxBase/IAdornableCollector.h"
#include "RenderSettingsItem.h"
#include "Tool/ToolsArrow.h"
#include "v8datamodel/BasicPartInstance.h"
#include "v8datamodel/MegaCluster.h"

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
#include "RobloxScriptReview.h"
#include "CommonInsertWidget.h"
#include "RobloxToolBox.h"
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
#include "AuthenticationHelper.h"
#include "RobloxTextOutputWidget.h"
#include "FastLog.h"
#include "rbx/Log.h"
#include "V8DataModel/OverlayDataModel.h"
#include "v8xml/SerializerV2.h"
#include "V8DataModel/ChangeHistory.h"
#include "V8DataModel/RunService.h"
#include "security/SecurityContext.h"

#include <fstream>
#include <sstream>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QUrl>

FASTFLAG(LuaDebugger)
FASTFLAG(IsChangeHistoryRunAware)

// Defaults are the .bss values at 0x00fa5015-0x00fa501b.
FASTFLAGVARIABLE(PrefetchResourcesEnabled, false)
FASTFLAGVARIABLE(QtFindInExplorer, false)
FASTFLAGVARIABLE(StudioUseBinaryFormatForSave, false)
FASTFLAGVARIABLE(StudioPublishSaveSeparation, false)
FASTFLAGVARIABLE(CreateServerScriptServiceInStudio, false)
FASTFLAGVARIABLE(CreateServerStorageInStudio, false)
FASTFLAGVARIABLE(CreateReplicatedStorageInStudio, false)

static const char* GridModeSetting     = "GridMode";
static const char* StatsVerb           = "Stats";
static const char* RenderStatsVerb     = "RenderStats";
static const char* PhysicsStatsVerb    = "PhysicsStats";
static const char* NetworkStatsVerb    = "NetworkStats";
static const char* SummaryStatsVerb    = "SummaryStats";
static const char* CustomStatsVerb     = "CustomStats";
static const char* LastIDEDocOpen      = "LastIDEDocOpen";

#define RBX_MANUAL_JOINT_CREATION_KEY "RbxManualJointCreationMode"

int RobloxIDEDoc::sIDEDocCount = 1;

// STUB: STUDIO 0x004c5a00
QString RobloxIDEDoc::saveFileFilters()
{
	return FFlag::StudioUseBinaryFormatForSave
		? "Roblox Place Files (*.rbxl);;Roblox XML Place Files (*.rbxlx)"
		: "Roblox Place Files (*.rbxl)";
}

// STUB: STUDIO 0x004c5a30
RobloxIDEDoc::RobloxIDEDoc(RobloxMainWindow* pMainWindow)
	: m_pUndoVerb(NULL)
	, m_pRedoVerb(NULL)
	, m_WrapperWidget(NULL)
	, m_pQOgreWidget(NULL)
	, m_pDiagViewWidget(NULL)
	, m_pTreeWidget(NULL)
	, m_pMainWindow(NULL)
	, m_fileName("")
	, m_displayName(QString("Place%1").arg(sIDEDocCount, 0, 10, QLatin1Char(' ')))
	, m_titlePrefix("")
	, m_initializationScript("")
	, m_bIsLocalDocument(true)
	, m_IsAutoSaveLoad(false)
	, m_RequiresSave(false)
	, m_TestModeEnabled(true)
{
	m_pRobloxView.reset();
	m_pRecordToggle = NULL;

	InitializeDefaultsFromSettings();
}

// STUB: STUDIO 0x004c5c50
RobloxIDEDoc::~RobloxIDEDoc()
{
}

// STUB: STUDIO 0x004c5e00
void RobloxIDEDoc::applyScriptChanges()
{
	const tScriptDocs& openScriptDocs = RobloxDocManager::Instance().getOpenScriptDocs();
	for (tScriptDocs::const_iterator iter = openScriptDocs.begin(); iter != openScriptDocs.end(); ++iter)
		(*iter)->applyEditChanges();
}

// STUB: STUDIO 0x004c5e40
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

// Services a place need not have, made so that Studio shows them.
// STUB: STUDIO 0x004c5ec0
void RobloxIDEDoc::createOptionalDMServices()
{
	if (FFlag::CreateServerScriptServiceInStudio)
		RBX::ServiceProvider::create<RBX::ServerScriptService>(m_pGame->getDataModel().get());

	if (FFlag::CreateServerStorageInStudio)
		RBX::ServiceProvider::create<RBX::ServerStorage>(m_pGame->getDataModel().get());

	if (FFlag::CreateReplicatedStorageInStudio)
		RBX::ServiceProvider::create<RBX::ReplicatedStorage>(m_pGame->getDataModel().get());

	m_pGame->getDataModel()->activateExperimentalFeatures();
}

// The base plate and camera of a place that no file was opened for.
// STUB: STUDIO 0x004c6070
void RobloxIDEDoc::initializeNewPlace()
{
	shared_ptr<RBX::Instance> instance = RBX::Creatable<RBX::Instance>::createByName(*RBX::Name::lookup("Part"), RBX::EngineCreator);
	RBXASSERT(instance);
	instance->setName("BasePlate");

	RBX::PartInstance* part = static_cast<RBX::PartInstance*>(instance.get());
	part->setPartSizeUi(G3D::Vector3(512.0f, 1.2f, 512.0f));
	part->setAnchored(true);
	part->setPartLocked(true);
	part->setColor(RBX::BrickColor(199));
	part->setTranslationUi(G3D::Vector3(0.0f, -0.61f, 0.0f));

	RBX::DataModel::LegacyLock lock(m_pGame->getDataModel().get(), RBX::DataModelJob::Write);

	RBX::Instances instances;
	instances.push_back(instance);
	m_pGame->getDataModel()->getWorkspace()->insertInstances(instances, NULL, RBX::INSERT_TO_TREE, RBX::SUPPRESS_PROMPTS);

	createOptionalDMServices();

	const RBX::Extents extents(G3D::Vector3(-15.0f, -15.0f, -15.0f), G3D::Vector3(15.0f, 15.0f, 15.0f));
	RBX::Camera* camera = m_pGame->getDataModel()->getWorkspace()->getCamera();
	camera->zoomExtents(extents, RBX::Camera::ZOOM_IN_OR_OUT);

	const G3D::CoordinateFrame frame = camera->getCameraCoordinateFrame();
	camera->setCameraFocus(G3D::CoordinateFrame(frame.translation + frame.lookVector() * 2.0f));

	RBX::ServiceProvider::create<RBX::ChangeHistoryService>(m_pGame->getDataModel().get())->resetBaseWaypoint();
}

// STUB: STUDIO 0x004c65e0
bool RobloxIDEDoc::open(RobloxMainWindow* pMainWindow, const QString& fileName)
{
	QMutexLocker locker(&m_IOMutex);
	QProgressBar* progressBar = NULL;

	try
	{
		RBX::Log::current()->writeEntry(RBX::Log::Information, "RobloxIDEDoc::open - start");

		UpdateUIManager::Instance().setBusy(true);
		progressBar = UpdateUIManager::Instance().showProgress("Opening Place", 0, 7);

		m_pMainWindow = pMainWindow;

		const QString baseURL = RobloxSettings::getBaseURL() + "/";
		m_pGame.reset(new RBX::UnsecuredStudioGame(NULL, baseURL.toStdString().c_str(), false));

		RBX::Security::Impersonator impersonate(RBX::Security::LocalGUI_);

		RBX::Log::current()->writeEntry(RBX::Log::Information, "\tLocking DataModel");
		RBX::OverlayDataModel::DualLegacyLock lock(m_pGame->getOverlayDataModel(), m_pGame->getDataModel(), RBX::DataModelJob::Write);

		createOptionalDMServices();

		if (progressBar)
			UpdateUIManager::Instance().updateProgress(progressBar, 1);

		createActionIDVerbMap();
		m_pGame->getDataModel()->setName(displayName().toStdString());

		m_WrapperWidget = new QWidget(NULL, 0);

		QWidget* viewWidget;
		if (CRenderSettingsItem::singleton().getGraphicsMode() != RBX::CRenderSettings::NoGraphics)
		{
			RBX::Log::current()->writeEntry(RBX::Log::Information, "\tInitializing Ogre");
			m_pQOgreWidget = new QOgreWidget("QOgreWidget", m_WrapperWidget);

			m_WrapperWidget->setMinimumSize(m_pMainWindow->getBuildMode() == BM_BASIC ? QSize(800, 600) : m_pQOgreWidget->minimumSize());
			m_WrapperWidget->setMaximumSize(m_pQOgreWidget->maximumSize());
			if (m_pMainWindow->windowState() & Qt::WindowMinimized)
			{
				m_WrapperWidget->move(m_pMainWindow->width(), m_pMainWindow->height());
				m_WrapperWidget->setVisible(true);
			}

			RBX::Log::current()->writeEntry(RBX::Log::Information, "\tInitializing View");
			m_pRobloxView.reset(new RobloxView(m_pQOgreWidget, m_pGame));

			m_verbs.push_back(new ScreenshotVerb(m_pGame->getDataModel().get()));
			mapActionIDWithVerb("screenShotAction", m_verbs.back());

			// 2013 makes the verb unconditionally. The rendering library is not linked yet, so there may be no view to record.
			if (m_pRobloxView->getViewBase())
			{
				m_pRecordToggle = new RecordToggleVerb(m_pGame->getDataModel().get(), m_pRobloxView->getViewBase());
				m_verbs.push_back(m_pRecordToggle);
				mapActionIDWithVerb("toggleVideoRecordAction", m_pRecordToggle);
			}

			viewWidget = m_pQOgreWidget;
		}
		else
		{
			m_pDiagViewWidget = new RobloxDiagnosticsView(true);
			RBX::Profiling::setEnabled(true);
			viewWidget = m_pDiagViewWidget;
		}

		if (progressBar)
			UpdateUIManager::Instance().updateProgress(progressBar, 2);

		QVBoxLayout* layout = new QVBoxLayout(m_WrapperWidget);
		layout->setSpacing(0);
		layout->setContentsMargins(0, 0, 0, 0);
		layout->addWidget(viewWidget, 0, 0);
		m_WrapperWidget->setLayout(layout);

		RBX::Log::current()->writeEntry(RBX::Log::Information, "\tInitializing Explorer");
		m_pTreeWidget = new RobloxTreeWidget(m_pGame->getDataModel());
		pMainWindow->treeWidgetStack().addWidget(m_pTreeWidget);
		pMainWindow->treeWidgetStack().setCurrentWidget(m_pTreeWidget);

		if (RBX::GuiService* guiService = RBX::ServiceProvider::find<RBX::GuiService>(m_pGame->getDataModel().get()))
			m_openUrlConnection = guiService->openUrlWindow.connect(boost::bind(&RobloxIDEDoc::openUrl, this, _1));

		if (progressBar)
			UpdateUIManager::Instance().updateProgress(progressBar, 3);

		m_RequiresSave = false;

		RBX::Log::current()->writeEntry(RBX::Log::Information, RBX::format("\tLoading File : %s", qPrintable(QString(fileName))).c_str());

		bool success;
		loadFile(fileName, success);
		if (!success)
		{
			m_pGame->getDataModel()->setDirty(false);
			UpdateUIManager::Instance().hideProgress(progressBar);
			UpdateUIManager::Instance().setBusy(false);
			return false;
		}

		if (progressBar)
			UpdateUIManager::Instance().updateProgress(progressBar, 4);

		setDockViewsEnabled(true);

		if (m_bIsLocalDocument)
		{
			RBX::Log::current()->writeEntry(RBX::Log::Information, "\tInitializing Terrain");
			m_pGame->getDataModel()->getWorkspace()->createTerrain();

			RBX::Log::current()->writeEntry(RBX::Log::Information, "\tInitializing Undo");
			enableUndo(m_pMainWindow->getBuildMode() == BM_ADVANCED);

			if (fileName.isEmpty())
			{
				if (RBX::Lighting* lighting = RBX::ServiceProvider::create<RBX::Lighting>(m_pGame->getDataModel().get()))
				{
					lighting->setGlobalShadows(true);
					lighting->setGlobalAmbient(G3D::Color3(0.0f, 0.0f, 0.0f));
				}
			}
		}

		if (progressBar)
			UpdateUIManager::Instance().updateProgress(progressBar, 5);

		RBX::Log::current()->writeEntry(RBX::Log::Information, "\tLoading Plugins");
		if (RBX::DataModel::loaderFunc)	// main sets it in 2013 (RobloxPluginHost::loadPlugins); not yet, as plugins need a working Lua VM
			RBX::DataModel::loaderFunc(m_pGame->getDataModel().get());

		if (progressBar)
			UpdateUIManager::Instance().updateProgress(progressBar, 6);

		RobloxSettings settings;
		setStatsEnabled(StatsVerb, settings.value(StatsVerb, false).toBool());
		setStatsEnabled(RenderStatsVerb, settings.value(RenderStatsVerb, false).toBool());
		setStatsEnabled(PhysicsStatsVerb, settings.value(PhysicsStatsVerb, false).toBool());
		setStatsEnabled(NetworkStatsVerb, settings.value(NetworkStatsVerb, false).toBool());
		setStatsEnabled(SummaryStatsVerb, settings.value(SummaryStatsVerb, false).toBool());
		setStatsEnabled(CustomStatsVerb, settings.value(CustomStatsVerb, false).toBool());

		m_bInitialized = true;

		if (RBX::UserInputService* userInputService = RBX::ServiceProvider::find<RBX::UserInputService>(m_pGame->getDataModel().get()))
		{
			userInputService->setMouseEnabled(true);
			userInputService->setKeyboardEnabled(true);
		}

		// The help dock shows itself the first time a place is opened.
		const QDateTime lastOpen = settings.value(LastIDEDocOpen).toDateTime();
		if (lastOpen.isNull())
			UpdateUIManager::Instance().setDockVisibility(eDW_CONTEXTUAL_HELP, true);
		settings.setValue(LastIDEDocOpen, QDateTime::currentDateTime());

		if (FFlag::PrefetchResourcesEnabled)
		{
			RBX::Log::current()->writeEntry(RBX::Log::Information, "\tPrefetch Resources");
			preFetchResources();
		}

		if (progressBar)
			UpdateUIManager::Instance().updateProgress(progressBar, 7);

		RBX::Log::current()->writeEntry(RBX::Log::Information, "\tOpen Success");
	}
	catch (CreatePopupException& e)
	{
		RBX::Log::current()->writeEntry(RBX::Log::Information, RBX::format("\tPopup Exception : %s", qPrintable(QString(e.m_message))).c_str());
		QMessageBox::critical(m_pMainWindow, "Open File Failure", e.m_message);
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
	}

	if (progressBar)
	{
		UpdateUIManager::Instance().hideProgress(progressBar);
		UpdateUIManager::Instance().setBusy(false);
	}

	m_RequiresSave = false;
	return m_bInitialized && m_pGame && m_pGame->getDataModel();
}

// STUB: STUDIO 0x004c7ab0
void RobloxIDEDoc::enableUndo(bool enable)
{
	if (!m_bIsLocalDocument)
		return;

	RBX::ChangeHistoryService* chs = RBX::ServiceProvider::create<RBX::ChangeHistoryService>(m_pGame->getDataModel().get());
	chs->setEnabled(true);

	if (enable)
		m_ChangeHistoryConnection = chs->waypointChangedSignal.connect(boost::bind(&RobloxIDEDoc::onWaypointChanged, this));
	else
		m_ChangeHistoryConnection.disconnect();
}

// STUB: STUDIO 0x004c7c00
IRobloxDoc::RBXCloseRequest RobloxIDEDoc::requestClose()
{
	int result;
	{
		RBX::DataModel::LegacyLock lock(m_pGame->getDataModel(), RBX::DataModelJob::Write);
		result = m_pGame->getDataModel()->requestShutdown(m_pMainWindow->getBuildMode() == BM_BASIC);
	}

	switch (result)
	{
	case RBX::DataModel::CLOSE_REQUEST_HANDLED:
		return IRobloxDoc::REQUEST_HANDLED;
	case RBX::DataModel::CLOSE_LOCAL_SAVE:
		return IRobloxDoc::LOCAL_SAVE_NEEDED;
	case RBX::DataModel::CLOSE_NO_SAVE_NEEDED:
		return m_TestModeEnabled ? IRobloxDoc::NO_SAVE_NEEDED : IRobloxDoc::LOCAL_SAVE_NEEDED;
	case RBX::DataModel::CLOSE_NOT_HANDLED:
		if (FFlag::StudioPublishSaveSeparation && m_bIsLocalDocument)
			return IRobloxDoc::LOCAL_SAVE_NEEDED;
		break;
	}

	UploadDialog* dialog = new UploadDialog(m_pMainWindow, m_pGame->getDataModel().get());
	const int request = dialog->exec();
	delete dialog;

	switch (request)
	{
	case UploadDialog::OK:
		return IRobloxDoc::NO_SAVE_NEEDED;
	case UploadDialog::LOCAL_SAVE:
		return IRobloxDoc::LOCAL_SAVE_NEEDED;
	default:
		return IRobloxDoc::CLOSE_CANCELED;
	}
}

// STUB: STUDIO 0x004c7e30
bool RobloxIDEDoc::doClose()
{
	m_openUrlConnection.disconnect();
	m_ChangeHistoryConnection.disconnect();

	if (m_pGame && m_pGame->getDataModel())
	{
		setDockViewsEnabled(false);
		deActivate();

		RBX::DataModel::LegacyLock lock(m_pGame->getDataModel(), RBX::DataModelJob::Write);
		for (std::vector<RBX::Verb*>::iterator iter = m_verbs.begin(); iter != m_verbs.end(); ++iter)
			delete *iter;
	}
	m_verbs.clear();

	m_pRunState.reset();

	if (m_pTreeWidget)
	{
		m_pMainWindow->treeWidgetStack().removeWidget(m_pTreeWidget);
		m_pTreeWidget->requestDelete();
		m_pTreeWidget = NULL;
	}

	if (m_pQOgreWidget)
	{
		m_pQOgreWidget->setRobloxView(NULL);
		m_pQOgreWidget->deleteLater();
		m_pQOgreWidget = NULL;
	}

	if (m_pDiagViewWidget)
	{
		m_pDiagViewWidget->setDataModel(shared_ptr<RBX::DataModel>());
		m_pDiagViewWidget->deleteLater();
		m_pDiagViewWidget = NULL;
	}

	if (m_WrapperWidget)
	{
		m_WrapperWidget->deleteLater();
		m_WrapperWidget = NULL;
	}

	if (m_pGame && m_pGame->getDataModel())
	{
		{
			RBX::DataModel::LegacyLock lock(m_pGame->getDataModel().get(), RBX::DataModelJob::Write);
			RBX::PluginManager::singleton()->deleteStudioUI(m_pGame->getDataModel().get());
			RBX::PluginManager::singleton()->deletePlugins(m_pGame->getDataModel().get());
			if (m_pRobloxView)
				m_pRobloxView.reset();
		}

		m_bInitialized = false;
		m_pGame->shutdown();
		m_pGame.reset();
	}

	if (!m_AutoSaveName.isEmpty() && !m_IsAutoSaveLoad)
	{
		QFile::remove(m_AutoSaveName);
		m_AutoSaveName.clear();
		m_IsAutoSaveLoad = false;
	}

	delete this;
	return true;
}

// STUB: STUDIO 0x004c8370
bool RobloxIDEDoc::loadFile(const QString& fileName, bool& success)
{
	success = false;

	if (fileName.isEmpty() && m_initializationScript.isEmpty())
	{
		initializeDebuggerData(fileName);
		++sIDEDocCount;
		success = true;
		return true;
	}

	if (!fileName.isEmpty())
	{
		std::ifstream stream(fileName.toAscii(), std::ios_base::in | std::ios_base::binary);

		RBX::Security::Impersonator impersonate(RBX::Security::CmdLine_);
		RBX::DataModel::LegacyLock lock(m_pGame->getDataModel().get(), RBX::DataModelJob::Write);

		SerializerV2 serializer;
		serializer.load(stream, m_pGame->getDataModel().get());

		if (m_initializationScript.isEmpty() || m_initializationScript.contains("visit.ashx"))
			initializeDebuggerData(fileName);

		m_pGame->getDataModel()->getWorkspace()->getWorld()->joinAll();
		m_fileName = fileName;
	}

	if (!m_initializationScript.isEmpty())
	{
		++sIDEDocCount;
		m_bIsLocalDocument = false;
		if (m_initializationScript.contains("testmode=false"))
			m_TestModeEnabled = false;

		if (RBX::ContentProvider::isUrl(m_initializationScript.toStdString()))
			boost::thread(boost::bind(&StudioUtilities::executeURLScript, m_pGame->getDataModel(), m_initializationScript.toStdString()));
		else
			handleScriptCommand(m_initializationScript);
	}

	success = true;
	return true;
}

// STUB: STUDIO 0x004c8830
void RobloxIDEDoc::preFetchResources()
{
	tActionIDVerbMap::const_iterator iter = m_actionIDVerbMap.find("publishToRobloxAsAction");
	if (iter == m_actionIDVerbMap.end())
		return;

	RBX::Verb* verb = m_pGame->getDataModel()->getWorkspace()->getVerb(*iter->second);
	if (PublishToRobloxAsVerb* publishVerb = dynamic_cast<PublishToRobloxAsVerb*>(verb))
		publishVerb->initDialog();
}

// STUB: STUDIO 0x004c8960
void RobloxIDEDoc::openUrl(const std::string url)
{
	QDesktopServices::openUrl(QUrl(url.c_str()));
}

// FUNCTION: STUDIO 0x004c8a10
QString RobloxIDEDoc::displayName() const
{
	if (m_fileName.isEmpty())
		return m_displayName;

	return QFileInfo(m_fileName).fileName();
}

// FUNCTION: STUDIO 0x004c8ac0
QWidget* RobloxIDEDoc::getViewer()
{
	return m_WrapperWidget;
}

// STUB: STUDIO 0x004c8ad0
bool RobloxIDEDoc::isModified()
{
	applyScriptChanges();

	if (StudioUtilities::isTestMode())
		return false;

	if (m_RequiresSave)
		return true;

	if (m_pGame && m_pGame->getDataModel())
		return m_pGame->getDataModel()->isDirty();

	return false;
}

// STUB: STUDIO 0x004c8bd0
bool RobloxIDEDoc::isSimulating()
{
	if (!m_pGame || !m_pGame->getDataModel() || !RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get()))
		return false;

	return RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get())->getRunState() != RBX::RS_STOPPED;
}

// STUB: STUDIO 0x004c8d60
bool RobloxIDEDoc::save()
{
	const bool result = saveAs(m_fileName);
	m_pGame->getDataModel()->setDirty(!result);
	return result;
}

// STUB: STUDIO 0x004c8e20
bool RobloxIDEDoc::saveAs(const QString& fileName)
{
	QMutexLocker locker(&m_IOMutex);

	applyScriptChanges();

	const bool useBinaryFormat = FFlag::StudioUseBinaryFormatForSave && !fileName.endsWith(".rbxlx", Qt::CaseInsensitive);
	const bool isAutoSave = fileName == m_AutoSaveName;

	QString errorMessage;
	const bool result = StudioSerializerHelper::saveAs(
		fileName,
		isAutoSave ? "Auto-Saving" : "Saving",
		isAutoSave,
		useBinaryFormat,
		m_pGame->getDataModel().get(),
		errorMessage);

	if (!result)
	{
		QMessageBox::critical(m_pMainWindow, "Save File Failure", errorMessage);
		m_pMainWindow->statusBar()->showMessage("Save File Failure", 5000);
		return false;
	}

	if (m_bIsLocalDocument)
	{
		if (m_pGame->getDataModel()->isDirty())
			m_RequiresSave = fileName == m_AutoSaveName;
		m_pGame->getDataModel()->setDirty(false);
	}

	if (!(fileName == m_fileName) && !(fileName == m_AutoSaveName))
	{
		if (!m_AutoSaveName.isEmpty())
		{
			QFile::remove(m_AutoSaveName);
			m_AutoSaveName.clear();
			m_IsAutoSaveLoad = false;
		}

		m_fileName = fileName;
		RobloxDocManager::Instance().setDocTitle(*this, displayName(), m_fileName);
	}

	if (isAutoSave)
		m_pMainWindow->statusBar()->showMessage("Auto-Save Success", 3000);
	else
		m_pMainWindow->statusBar()->showMessage("Save File Success", 5000);

	return true;
}

// STUB: STUDIO 0x004c9260
void RobloxIDEDoc::activate()
{
	if (m_bActive)
		return;

	if (m_pQOgreWidget)
		m_pQOgreWidget->activate();

	if (m_pDiagViewWidget)
		m_pDiagViewWidget->setDataModel(m_pGame->getDataModel());

	RBX::PluginManager::singleton()->hideStudioUI(m_pGame->getDataModel().get(), false);
	RBX::PluginManager::singleton()->setCurrentDataModel(m_pGame->getDataModel().get());

	FindReplaceProvider::instance().setFindListener(m_pTreeWidget);

	if (m_pGame->getDataModel())
	{
		if (RBX::Workspace* workspace = m_pGame->getDataModel()->getWorkspace())
		{
			workspace->setShowAxisWidget(UpdateUIManager::Instance().get3DAxisEnabled());
			workspace->setShow3DGrid(UpdateUIManager::Instance().get3DGridEnabled());
		}
	}

	UpdateUIManager::Instance().updateToolBars();

	RobloxSettings settings;
	const int gridMode = settings.value(GridModeSetting, 0).toInt();
	if (gridMode == RBX::DRAG::ONE_STUD)
		m_pMainWindow->gridToOneAction->activate(QAction::Trigger);
	else if (gridMode == RBX::DRAG::QUARTER_STUD)
		m_pMainWindow->gridToOneFifthAction->activate(QAction::Trigger);
	else
		m_pMainWindow->gridToOffAction->activate(QAction::Trigger);

	updateUndoRedo();
	m_bActive = true;
}

// STUB: STUDIO 0x004c95f0
void RobloxIDEDoc::deActivate()
{
	if (!m_bActive)
		return;

	if (m_pRecordToggle && m_pRecordToggle->isRecording())
		m_pRecordToggle->stopRecording(false);

	if (m_pQOgreWidget)
		m_pQOgreWidget->deActivate();

	if (m_pDiagViewWidget)
		m_pDiagViewWidget->setDataModel(shared_ptr<RBX::DataModel>());

	RBX::PluginManager::singleton()->hideStudioUI(m_pGame->getDataModel().get(), true);

	FindReplaceProvider::instance().setFindListener(NULL);
	FindReplaceProvider::instance().getFindDialog()->hide();
	FindReplaceProvider::instance().getReplaceDialog()->hide();

	RobloxSettings settings;
	settings.setValue(GridModeSetting, (int)RBX::AdvArrowTool::advGridMode);

	// reset the tooltips for undo/redo
	m_pMainWindow->undoAction->setToolTip(tr("Undo"));
	QtUtilities::setActionShortcuts(*m_pMainWindow->undoAction, QKeySequence::keyBindings(QKeySequence::Undo));

	m_pMainWindow->redoAction->setToolTip(tr("Redo"));
	QtUtilities::setActionShortcuts(*m_pMainWindow->redoAction, QKeySequence::keyBindings(QKeySequence::Redo));

	m_bActive = false;
}

// STUB: STUDIO 0x004c98a0
void RobloxIDEDoc::setDockViewsEnabled(bool state)
{
	if (m_pTreeWidget)
	{
		if (state)
			m_pTreeWidget->activate();
		else
			m_pTreeWidget->deActivate();
	}

	shared_ptr<RBX::DataModel> dataModel = state ? m_pGame->getDataModel() : shared_ptr<RBX::DataModel>();

	UpdateUIManager& uiManager = UpdateUIManager::Instance();
	uiManager.getViewWidget<RobloxPropertyWidget>(eDW_PROPERTIES).setDataModel(dataModel);
	uiManager.getViewWidget<RobloxDiagnosticsView>(eDW_DIAGNOSTICS).setDataModel(dataModel);
	uiManager.getViewWidget<RobloxScriptReview>(eDW_SCRIPT_REVIEW).setDataModel(dataModel);
	uiManager.getViewWidget<RobloxToolBox>(eDW_TOOLBOX).setDataModel(dataModel);
	uiManager.getViewWidget<InsertObjectWidget>(eDW_BASIC_OBJECTS).setDataModel(dataModel);
}

// FUNCTION: STUDIO 0x004c9af0
void RobloxIDEDoc::onWaypointChanged()
{
	QMetaObject::invokeMethod(this, "updateUndoRedo", Qt::QueuedConnection);
}

// STUB: STUDIO 0x004c9b40
void RobloxIDEDoc::updateUndoRedo()
{
    RBXASSERT(m_pGame); 
    RBXASSERT(m_pGame->getDataModel());

    m_pMainWindow->undoAction->setEnabled(m_pUndoVerb->isEnabled());
    m_pMainWindow->redoAction->setEnabled(m_pRedoVerb->isEnabled());
    
    QString tooltip;
    QList<QKeySequence> shortcuts;
    
    shortcuts = m_pMainWindow->undoAction->shortcuts();
    tooltip = m_pUndoVerb->getText().c_str();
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
    tooltip = m_pRedoVerb->getText().c_str();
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

// STUB: STUDIO 0x004ca0f0
bool RobloxIDEDoc::handleDrop(const QString& fileName)
{
	if (fileName.isEmpty())
		return false;

	if (fileName.endsWith("rbxm", Qt::CaseInsensitive))
	{
		try
		{
			StudioUtilities::insertModel(fileName, false, m_pGame->getDataModel());
		}
		catch (std::exception& e)
		{
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
		}
	}

	return true;
}

// STUB: STUDIO 0x004ca200
bool RobloxIDEDoc::doHandleAction(const QString& actionID, bool isChecked)
{
	UpdateUIManager& uiManager = UpdateUIManager::Instance();

	if (actionID == "startPlayerAction" || actionID == "startServerAction" || actionID == "playSoloAction")
		applyScriptChanges();

	if (actionID == "viewDiagnosticsAction")
	{
		if (m_pGame->getDataModel())
			uiManager.getViewWidget<RobloxDiagnosticsView>(eDW_DIAGNOSTICS).setDataModel(m_pGame->getDataModel());
	}
	else if (actionID == "viewScriptPerformanceAction")
	{
		if (m_pGame->getDataModel())
			uiManager.getViewWidget<RobloxScriptReview>(eDW_SCRIPT_REVIEW).setDataModel(m_pGame->getDataModel());
	}
	else if (actionID == "actionUpdateStatusBar")
	{
		if (m_pGame->getDataModel())
		{
			char timeText[32];
			snprintf(timeText, sizeof(timeText), "t %.4g", m_pGame->getDataModel()->getGameTime());

			QString fpsText = "0fps";
			if (m_pRobloxView && m_pRobloxView->hasApplicationFocus())
			{
				char fps[32];
				snprintf(fps, sizeof(fps), "%.3gfps", m_pRobloxView->getMetricValue("Render FPS"));
				fpsText = fps;
			}
			uiManager.setStatusLabels(timeText, fpsText);
		}
	}
	else if (actionID == "viewToolboxAction")
	{
		if (m_pGame->getDataModel())
			uiManager.getViewWidget<RobloxToolBox>(eDW_TOOLBOX).setDataModel(m_pGame->getDataModel());
	}
	else if (actionID == "viewBasicObjectsAction")
	{
		if (m_pGame->getDataModel())
			uiManager.getViewWidget<InsertObjectWidget>(eDW_BASIC_OBJECTS).setDataModel(m_pGame->getDataModel());
	}
	else if (actionID == "actionUpdateInsertServiceDialog")
	{
		m_pMainWindow->insertServiceDialog().setDataModel(m_pGame->getDataModel());
	}
	else if (actionID == "findAction")
	{
		FindReplaceProvider::instance().getReplaceDialog()->hide();
		FindReplaceProvider::instance().getFindDialog()->show();
		FindReplaceProvider::instance().getFindDialog()->activateWindow();
		FindReplaceProvider::instance().getFindDialog()->setFocus();
	}
	else if (actionID == "replaceAction")
	{
		FindReplaceProvider::instance().getFindDialog()->hide();
		FindReplaceProvider::instance().getReplaceDialog()->show();
		FindReplaceProvider::instance().getReplaceDialog()->activateWindow();
		FindReplaceProvider::instance().getReplaceDialog()->setFocus();
	}
	else if (actionID == "findNextAction" || actionID == "findPreviousAction")
		FindReplaceProvider::instance().find(actionID == "findNextAction");
	else if (actionID == "testStatsAction")
		toggleStats(StatsVerb);
	else if (actionID == "testRenderStatsAction")
		toggleStats(RenderStatsVerb);
	else if (actionID == "testPhysicsStatsAction")
		toggleStats(PhysicsStatsVerb);
	else if (actionID == "testNetworkStatsAction")
		toggleStats(NetworkStatsVerb);
	else if (actionID == "testSummaryStatsAction")
		toggleStats(SummaryStatsVerb);
	else if (actionID == "testCustomStatsAction")
		toggleStats(CustomStatsVerb);
	else if (actionID == "testClearStatsAction")
	{
		setStatsEnabled(StatsVerb, false);
		setStatsEnabled(RenderStatsVerb, false);
		setStatsEnabled(PhysicsStatsVerb, false);
		setStatsEnabled(NetworkStatsVerb, false);
		setStatsEnabled(SummaryStatsVerb, false);
		setStatsEnabled(CustomStatsVerb, false);
	}
	else
	{
		try
		{
			applyScriptChanges();

			QString verbID = actionID;
			const QStringList tokens = actionID.split('_', QString::SkipEmptyParts);
			if (tokens.size() == 2)
			{
				preProcessVerb(tokens);
				verbID = tokens[0];
			}

			tActionIDVerbMap::const_iterator iter = m_actionIDVerbMap.find(verbID);
			if (iter == m_actionIDVerbMap.end())
				return false;

			// These show dialogs or start other processes, so they take the lock themselves.
			static const QString unlockedVerbs =
				"insertModelAction insertIntoFileAction selectionSaveToFileAction playSoloAction startServerAction "
				"startPlayerAction publishToRobloxAction publishToRobloxAsAction publishSelectionToRobloxAction "
				"saveToRobloxAction screenShotAction toggleVideoRecordAction ";

			if (unlockedVerbs.contains(actionID))
			{
				RBX::Verb* verb = m_pGame->getDataModel()->getWorkspace()->getVerb(*iter->second);
				if (verb && verb->isEnabled())
					verb->doIt(m_pGame->getDataModel().get());
			}
			else
			{
				RBX::DataModel::LegacyLock lock(m_pGame->getDataModel(), RBX::DataModelJob::Write);
				RBX::Verb* verb = m_pGame->getDataModel()->getWorkspace()->getVerb(*iter->second);
				if (verb && verb->isEnabled())
					verb->doIt(m_pGame->getDataModel().get());
			}

			if (actionID == "advanceJointCreationManualAction")
				RobloxSettings().setValue(RBX_MANUAL_JOINT_CREATION_KEY, isChecked);
		}
		catch (std::exception& e)
		{
			QtUtilities::RBXMessageBox messageBox;
			messageBox.setText(e.what());
			messageBox.exec();
			return false;
		}
	}

	return true;
}

// STUB: STUDIO 0x004cb230
bool RobloxIDEDoc::handlePluginAction(void* pNotifier, void* pAction)
{
	if (!pAction || !pNotifier)
		return false;
	static_cast<RBX::IHostNotifier*>(pNotifier)->buttonClick(m_pGame->getDataModel().get(), pAction);
	return true;
}

// STUB: STUDIO 0x004cb2f0
void RobloxIDEDoc::handleScriptCommand(const QString& execCommand)
{
	try
	{
		if (execCommand.isEmpty())
			return;

		std::string code = execCommand.toStdString();
		if (RBX::ContentProvider::isHttpUrl(code))
		{
			std::auto_ptr<std::istream> stream(
				RBX::ServiceProvider::create<RBX::ContentProvider>(m_pGame->getDataModel().get())->getContent(RBX::ContentId(code)));
			std::stringstream buffer;
			buffer << stream->rdbuf();
			code = buffer.str();
		}

		RBX::DataModel::LegacyLock lock(m_pGame->getDataModel(), RBX::DataModelJob::Write);
		shared_ptr<RBX::ScriptContext> context =
			RBX::shared_from(RBX::ServiceProvider::create<RBX::ScriptContext>(m_pGame->getDataModel().get()));
		if (context)
			context->executeInNewThread(RBX::Security::CmdLine_, RBX::ProtectedString::fromTrustedSource(code), code.c_str());
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
	}
}

// STUB: STUDIO 0x004cb600
bool RobloxIDEDoc::actionState(const QString& actionID, bool& enableState, bool& checkedState)
{
	static const QString alwaysEnabled =
		"fileSaveAction fileSaveAsAction fileCloseAction executeScriptAction insertServiceAction publishToRobloxAsAction testClearStatsAction ";
	if (alwaysEnabled.contains(actionID) || actionID.contains("actionMaterial_") || actionID.contains("actionFillColor_"))
	{
		enableState = true;
		checkedState = false;
		return true;
	}

	static const QString scriptOnly =
		"commentSelectionAction uncommentSelectionAction toggleCommentAction expandAllFoldsAction collapseAllFoldsAction replaceAction resetScriptZoomAction";
	if (scriptOnly.contains(actionID))
	{
		enableState = false;
		return true;
	}

	if (actionID == "findAction")
	{
		enableState = FFlag::QtFindInExplorer;
		return true;
	}

	if (actionID == "findNextAction" || actionID == "findPreviousAction")
	{
		enableState = FFlag::QtFindInExplorer && FindReplaceProvider::instance().isFindNextEnabled();
		return true;
	}

	if (UpdateUIManager::Instance().getDockActionNames().contains(actionID))
	{
		enableState = true;
		checkedState = UpdateUIManager::Instance().getAction(actionID)->isChecked();
		return true;
	}

	tActionIDVerbMap::const_iterator iter = m_actionIDVerbMap.find(actionID);
	if (iter == m_actionIDVerbMap.end())
		return false;

	RBX::DataModel::LegacyLock lock(m_pGame->getDataModel(), RBX::DataModelJob::Read);
	RBX::Verb* verb = m_pGame->getDataModel()->getWorkspace()->getVerb(*iter->second);
	if (!verb)
		return false;

	enableState = verb->isEnabled();
	checkedState = verb->isChecked();
	return true;
}

void RobloxIDEDoc::mapActionIDWithVerb(const QString& actionID, const RBX::Verb* pVerb)
{
	if (pVerb)
		mapActionIDWithVerb(actionID, pVerb->getName());
}

void RobloxIDEDoc::mapActionIDWithVerb(const QString& actionID, const char* verbName)
{
	mapActionIDWithVerb(actionID, *RBX::Name::lookup(verbName));
}

// STUB: STUDIO 0x004cb970
void RobloxIDEDoc::createActionIDVerbMap()
{
	mapFilesMenu();
	mapEditMenu();
	mapViewMenu();
	mapFormatMenu();
	mapToolMenu();
	mapInsertMenu();
	mapAdvToolsToolbar();
	mapRunToolbar();
	mapCameraToolbar();
	mapStandardToolbar();
	mapAdvanceBuildToolbar();

	m_verbs.push_back(new CutVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("cutAction", m_verbs.back());

	m_verbs.push_back(new CopyVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("copyAction", m_verbs.back());

	m_verbs.push_back(new PasteVerb(m_pGame->getDataModel().get(), false));
	mapActionIDWithVerb("pasteAction", m_verbs.back());

	m_verbs.push_back(new PasteVerb(m_pGame->getDataModel().get(), true));
	mapActionIDWithVerb("pasteIntoAction", m_verbs.back());

	m_verbs.push_back(new RBX::BoundVerb(m_pGame->getDataModel().get(), "renameObjectVerb",
		boost::bind(&RobloxIDEDoc::onObjectRename, this),
		boost::bind(&RobloxIDEDoc::isObjectRenameEnabled, this)));
	mapActionIDWithVerb("renameObjectAction", m_verbs.back());

	m_verbs.push_back(new InsertModelVerb(m_pGame->getDataModel().get(), true));
	mapActionIDWithVerb("insertIntoFileAction", m_verbs.back());

	m_verbs.push_back(new SelectionSaveToFileVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("selectionSaveToFileAction", m_verbs.back());

	m_verbs.push_back(new ShutdownClientVerb(m_pGame->getDataModel().get(), this));
	m_verbs.push_back(new ShutdownClientAndSaveVerb(m_pGame->getDataModel().get(), this));
	m_verbs.push_back(new LeaveGameVerb(m_pGame->getDataModel().get(), this));
	m_verbs.push_back(new ToggleFullscreenVerb(m_pGame->getDataModel().get()));
}

// STUB: STUDIO 0x004cc6e0
void RobloxIDEDoc::mapFilesMenu()
{
	m_verbs.push_back(new PublishToRobloxVerb(m_pGame->getDataModel().get(), m_pMainWindow));
	mapActionIDWithVerb("publishToRobloxAction", m_verbs.back());

	m_verbs.push_back(new PublishToRobloxAsVerb(m_pGame->getDataModel().get(), m_pMainWindow));
	mapActionIDWithVerb("publishToRobloxAsAction", m_verbs.back());

	m_verbs.push_back(new PublishSelectionToRobloxVerb(m_pGame->getDataModel().get(), m_pMainWindow));
	mapActionIDWithVerb("publishSelectionToRobloxAction", m_verbs.back());
	mapActionIDWithVerb("saveToRobloxAction", m_verbs.back());
}

// STUB: STUDIO 0x004ccaf0
void RobloxIDEDoc::mapEditMenu()
{
	mapActionIDWithVerb("selectAllAction", &m_pGame->commonVerbs->selectAllCommand);
	mapActionIDWithVerb("deleteSelectedAction", &m_pGame->commonVerbs->deleteSelectionVerb);
	mapActionIDWithVerb("lockAction", &m_pGame->commonVerbs->lockToolVerb);
	mapActionIDWithVerb("unlockAllAction", &m_pGame->commonVerbs->unlockAllVerb);

	m_pUndoVerb = new UndoVerb(m_pGame->getDataModel().get());
	m_verbs.push_back(m_pUndoVerb);
	mapActionIDWithVerb("undoAction", m_pUndoVerb);

	m_pRedoVerb = new RedoVerb(m_pGame->getDataModel().get());
	m_verbs.push_back(m_pRedoVerb);
	mapActionIDWithVerb("redoAction", m_pRedoVerb);
}

// STUB: STUDIO 0x004cce70
void RobloxIDEDoc::mapViewMenu()
{
	m_verbs.push_back(new ToggleAxisWidgetVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("toggleAxisWidgetAction", m_verbs.back());

	m_verbs.push_back(new Toggle3DGridVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("toggle3DGridAction", m_verbs.back());
}

// STUB: STUDIO 0x004cd0e0
void RobloxIDEDoc::mapFormatMenu()
{
	mapActionIDWithVerb("rotateSelectionAction", &m_pGame->commonVerbs->rotateSelectionVerb);
	mapActionIDWithVerb("tiltSelectionAction", &m_pGame->commonVerbs->tiltSelectionVerb);
	mapActionIDWithVerb("groupSelectionAction", &m_pGame->commonVerbs->groupSelectionVerb);
	mapActionIDWithVerb("ungroupSelectionAction", &m_pGame->commonVerbs->ungroupSelectionVerb);
	mapActionIDWithVerb("selectChildrenAction", &m_pGame->commonVerbs->selectChildrenVerb);
}

// STUB: STUDIO 0x004cd280
void RobloxIDEDoc::mapToolMenu()
{
	m_verbs.push_back(new PlaySoloVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("playSoloAction", m_verbs.back());

	m_verbs.push_back(new StartServerVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("startServerAction", m_verbs.back());

	m_verbs.push_back(new StartPlayerVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("startPlayerAction", m_verbs.back());

	mapActionIDWithVerb("testStatsAction", &m_pGame->commonVerbs->statsCommand);
	mapActionIDWithVerb("testRenderStatsAction", &m_pGame->commonVerbs->renderStatsCommand);
	mapActionIDWithVerb("testNetworkStatsAction", &m_pGame->commonVerbs->networkStatsCommand);
	mapActionIDWithVerb("testPhysicsStatsAction", &m_pGame->commonVerbs->physicsStatsCommand);
	mapActionIDWithVerb("testSummaryStatsAction", &m_pGame->commonVerbs->summaryStatsCommand);
	mapActionIDWithVerb("testCustomStatsAction", &m_pGame->commonVerbs->customStatsCommand);
}

// STUB: STUDIO 0x004cd7f0
void RobloxIDEDoc::mapInsertMenu()
{
	m_verbs.push_back(new InsertModelVerb(m_pGame->getDataModel().get(), false));
	mapActionIDWithVerb("insertModelAction", m_verbs.back());
}

// STUB: STUDIO 0x004cd950
void RobloxIDEDoc::mapAdvToolsToolbar()
{
	mapActionIDWithVerb("glueSurfaceAction", &m_pGame->commonVerbs->glueToolVerb);
	mapActionIDWithVerb("smoothSurfaceAction", &m_pGame->commonVerbs->flatToolVerb);
	mapActionIDWithVerb("weldSurfaceAction", &m_pGame->commonVerbs->weldToolVerb);
	mapActionIDWithVerb("studsAction", &m_pGame->commonVerbs->studsToolVerb);
	mapActionIDWithVerb("inletAction", &m_pGame->commonVerbs->inletToolVerb);
	mapActionIDWithVerb("universalsAction", &m_pGame->commonVerbs->universalToolVerb);
	mapActionIDWithVerb("hingeAction", &m_pGame->commonVerbs->hingeToolVerb);
	mapActionIDWithVerb("smoothNoOutlinesAction", &m_pGame->commonVerbs->smoothNoOutlinesToolVerb);
	mapActionIDWithVerb("anchorAction", &m_pGame->commonVerbs->anchorToolVerb);
	mapActionIDWithVerb("motorRightAction", &m_pGame->commonVerbs->rightMotorToolVerb);
	mapActionIDWithVerb("actionFillColor", &m_pGame->commonVerbs->fillToolVerb);
	mapActionIDWithVerb("actionMaterial", &m_pGame->commonVerbs->materialToolVerb);
	mapActionIDWithVerb("dropperAction", &m_pGame->commonVerbs->dropperToolVerb);
	mapActionIDWithVerb("advArrowToolAction", &m_pGame->commonVerbs->advArrowToolVerb);
}

// STUB: STUDIO 0x004cdda0
void RobloxIDEDoc::mapRunToolbar()
{
	m_verbs.push_back(new RBX::BoundVerb(m_pGame->getDataModel().get(), "IDE Run",
		boost::bind(&RobloxIDEDoc::onIdeRun, this),
		boost::bind(&RobloxIDEDoc::isIdeRunEnabled, this)));
	mapActionIDWithVerb("simulationRunAction", m_verbs.back());

	mapActionIDWithVerb("simulationStopAction", &m_pGame->commonVerbs->stopCommand);

	m_verbs.push_back(new RBX::BoundVerb(m_pGame->getDataModel().get(), "IDE Reset",
		boost::bind(&RobloxIDEDoc::onIdeReset, this),
		boost::bind(&RobloxIDEDoc::isIdeResetEnabled, this)));
	mapActionIDWithVerb("simulationResetAction", m_verbs.back());
}

// STUB: STUDIO 0x004ce1a0
void RobloxIDEDoc::mapCameraToolbar()
{
	mapActionIDWithVerb("zoomInAction", "CameraZoomIn");
	mapActionIDWithVerb("zoomOutAction", "CameraZoomOut");

	// The camera's tilt commands name the opposite direction.
	mapActionIDWithVerb("tiltUpAction", "CameraTiltDown");
	mapActionIDWithVerb("tiltDownAction", "CameraTiltUp");

	mapActionIDWithVerb("panRightAction", "CameraPanRight");
	mapActionIDWithVerb("panLeftAction", "CameraPanLeft");
	mapActionIDWithVerb("lookAtObjectAction", "CameraCenter");
	mapActionIDWithVerb("zoomExtentsAction", "CameraZoomExtents");
}

// STUB: STUDIO 0x004ce410
void RobloxIDEDoc::mapStandardToolbar()
{
	mapActionIDWithVerb("moveUpBrickAction", &m_pGame->commonVerbs->moveUpBrickVerb);
	mapActionIDWithVerb("moveDownBrickAction", &m_pGame->commonVerbs->moveDownSelectionVerb);
}

// STUB: STUDIO 0x004ce4e0
void RobloxIDEDoc::mapAdvanceBuildToolbar()
{
	RobloxSettings settings;
	RBX::AdvArrowToolBase::advManualJointMode = settings.value(RBX_MANUAL_JOINT_CREATION_KEY, false).toBool();

	mapActionIDWithVerb("advanceJointCreationManualAction", &m_pGame->commonVerbs->turnOnManualJointCreation);
	mapActionIDWithVerb("gridToOneAction", &m_pGame->commonVerbs->setGridToOne);
	mapActionIDWithVerb("gridToOneFifthAction", &m_pGame->commonVerbs->setGridToOneFifth);
	mapActionIDWithVerb("gridToOffAction", &m_pGame->commonVerbs->setGridToOff);
	mapActionIDWithVerb("advTranslateAction", &m_pGame->commonVerbs->advMoveToolVerb);
	mapActionIDWithVerb("advRotateAction", &m_pGame->commonVerbs->advRotateToolVerb);
	mapActionIDWithVerb("resizeAction", &m_pGame->commonVerbs->moveResizeJoinToolVerb);

	m_verbs.push_back(new ToggleCollisionCheckVerb(m_pGame->getDataModel().get()));
	mapActionIDWithVerb("toggleCollisionCheckAction", m_verbs.back());
}

// STUB: STUDIO 0x004ce8b0
std::auto_ptr<XmlElement> RobloxIDEDoc::saveRunState()
{
	std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
	RBX::DataModel::LegacyLock lock(m_pGame->getDataModel(), RBX::DataModelJob::Read);
	m_pGame->getDataModel()->writeChildren(root.get(), RBX::EngineCreator);
	return root;
}

// STUB: STUDIO 0x004ce9b0
void RobloxIDEDoc::onIdeRun()
{
	applyScriptChanges();

	if (!FFlag::IsChangeHistoryRunAware)
		if (RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get())->getRunState() == RBX::RS_STOPPED)
			m_pRunState.reset(saveRunState().release());

	RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get())->run();
}

// STUB: STUDIO 0x004ceaf0
bool RobloxIDEDoc::isIdeRunEnabled()
{
	return RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get())->getRunState() != RBX::RS_RUNNING
		&& !RBX::Network::Players::clientIsPresent(m_pGame->getDataModel().get());
}

// STUB: STUDIO 0x004cec10
void RobloxIDEDoc::onIdeReset()
{
	if (FFlag::IsChangeHistoryRunAware)
	{
		RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get())->stop();
		RBX::ServiceProvider::create<RBX::ChangeHistoryService>(m_pGame->getDataModel().get())->reset();
		return;
	}

	if (RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get())->getRunState() == RBX::RS_STOPPED)
		return;

	RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get())->stop();
	m_pGame->getDataModel()->clearContents(true);

	RBX::Security::Impersonator impersonate(RBX::Security::LocalGUI_);
	RBX::DataModel::LegacyLock lock(m_pGame->getDataModel().get(), RBX::DataModelJob::Write);

	SerializerV2::load(m_pRunState.get(), m_pGame->getDataModel().get());
	m_pRunState.reset();
	m_pGame->getDataModel()->getWorkspace()->getWorld()->joinAll();

	RBX::ChangeHistoryService* chs = RBX::ServiceProvider::create<RBX::ChangeHistoryService>(m_pGame->getDataModel().get());
	chs->setEnabled(true);
	chs->resetBaseWaypoint();
}

// STUB: STUDIO 0x004cf010
bool RobloxIDEDoc::isIdeResetEnabled()
{
	if (FFlag::IsChangeHistoryRunAware)
		return RBX::ServiceProvider::create<RBX::ChangeHistoryService>(m_pGame->getDataModel().get())->isResetEnabled();

	const RBX::RunState runState = RBX::ServiceProvider::create<RBX::RunService>(m_pGame->getDataModel().get())->getRunState();
	const bool hasLocalPlayer = RBX::Network::Players::findLocalPlayer(m_pGame->getDataModel().get()) != NULL;
	return runState != RBX::RS_STOPPED && !hasLocalPlayer;
}

// STUB: STUDIO 0x004cf1a0
bool RobloxIDEDoc::isObjectRenameEnabled()
{
	return m_pTreeWidget->selectedItems().size() == 1;
}

// FUNCTION: STUDIO 0x004cf240
void RobloxIDEDoc::onObjectRename()
{
	if (m_pTreeWidget->currentItem())
		m_pTreeWidget->editItem(m_pTreeWidget->currentItem());
}

// STUB: STUDIO 0x004cf270
RBX::Verb* RobloxIDEDoc::getVerb(const QString& name) const
{
	for (size_t i = 0; i < m_verbs.size(); ++i)
		if (m_verbs[i]->getName().str == name.toStdString())
			return m_verbs[i];

	return NULL;
}

// STUB: STUDIO 0x004cf360
bool RobloxIDEDoc::autoSave(bool force)
{
    // don't save while we're running
    if (isSimulating())
        return true;

	// don't save if running Play Solo, Start Server, Start Player
    if (StudioUtilities::isTestMode())
        return true;

	// don't save unless we need to

	if (!m_pGame || !m_pGame->getDataModel() || !m_pGame->getDataModel()->isDirty())
	{
		return true;
	}

    if (force)
    {
        // force wait for a lock - this can cause a lockup if we're already loading or saving
        m_IOMutex.lock();
    }
    else if (!force && !m_IOMutex.tryLock())
    {
        // if we're saving or loading, just skip this auto-save for now
        return true;
    }

    try
    {

        if (m_AutoSaveName.isEmpty())
        {
            QString fileName;
            if (m_fileName.isEmpty())
                fileName = "Place";
            else
                fileName = QFileInfo(m_fileName).baseName();


            QDir dir;
            QString autoSavePath = AuthoringSettings::singleton().autoSaveDir.absolutePath();
            if (!dir.mkpath(autoSavePath))
            {
                m_IOMutex.unlock();
                return false;
            }

            QString fullFileName = QString("%1/%2_AutoSave_%3.rbxl").
                arg(autoSavePath).
                arg(fileName);

            int count = 0;
            while (QFile::exists(fullFileName.arg(count)) && count < 100)
                ++count;


            RBXASSERT(count < 100);
            m_AutoSaveName = fullFileName.arg(count);
        }

        m_IOMutex.unlock();
    }
    catch(...)
    {
        m_IOMutex.unlock();
        return false;
    }

    try
    {
        RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO,"Auto-Saving...");
        return saveAs(m_AutoSaveName);
    }
    catch(...)
    {
    	return false;
    }
}

void RobloxIDEDoc::setAutoSaveLoad()
{
    m_AutoSaveName = m_fileName;
    m_fileName.clear();
    m_IsAutoSaveLoad = true;
}

// STUB: STUDIO 0x004cf7e0
void RobloxIDEDoc::toggleStats(const QString& stats)
{
	RBX::Verb* verb = m_pGame->getDataModel()->getVerb(stats.toStdString());
	setStatsEnabled(stats, !verb->isChecked());
}

// STUB: STUDIO 0x004cf8c0
void RobloxIDEDoc::setStatsEnabled(const QString& stats, bool enabled)
{
	RBX::Verb* verb = m_pGame->getDataModel()->getVerb(stats.toStdString());
	if (verb->isChecked() != enabled)
		verb->doIt(m_pGame->getDataModel().get());

	RobloxSettings settings;
	settings.setValue(stats, enabled);
}

// Binds the debugger to this place and reads its breakpoints. Behind a flag that is off in this build, so only
// the test is here; the rest of 0x004cfa60 waits for DebuggerManager and DebuggerClientManager.
// (0x004cfa60 has no marker: this empty body folds with every other empty function and takes their name.)
void RobloxIDEDoc::initializeDebuggerData(const QString& fileName)
{
	if (!FFlag::LuaDebugger)
		return;
}

void RobloxUser::currentUserReplied()
{
	STUB(0x7e000001);
}
