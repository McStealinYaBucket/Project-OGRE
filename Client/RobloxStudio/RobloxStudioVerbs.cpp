/* RobloxStudio/RobloxStudioVerbs.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 *  RobloxStudioVerbs.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "decomp.h"
#include "stdafx.h"
#include "RobloxStudioVerbs.h"

// Qt Headers
#include <QByteArray>
#include <QDataStream>
#include <QClipboard>
#include <QApplication>
#include <QMimeData>
#include <QFileDialog>
#include <QMessageBox>
#include <QDesktopServices>
#include <QProcess>
#include <QTextStream>
#include <QImage>
#include <QFile>
#include <QUrl>
#include <QDialogButtonBox>
#include <QTime>
#include <QDockWidget>
#include <QDialog>

// 3rd Party Headers
#include "G3D/System.h"
#include <boost/unordered_map.hpp>

// Roblox Headers
#include "V8Datamodel/Animation.h"
#include "V8DataModel/BasicPartInstance.h"
#include "V8Datamodel/ChangeHistory.h"
#include "V8Datamodel/ContentProvider.h"
//- #include "V8DataModel/CSGDictionaryService.h"
#include "V8Datamodel/DataModel.h"
#include "V8Datamodel/Decal.h"
#include "V8Datamodel/GameBasicSettings.h"
#include "V8Datamodel/KeyframeSequence.h"
#include "V8Datamodel/KeyframeSequenceProvider.h"
//- #include "V8DataModel/NonReplicatedCSGDictionaryService.h"
//- #include "V8DataModel/PartOperation.h"
//- #include "V8DataModel/PartOperationAsset.h"
#include "V8Datamodel/PhysicsSettings.h"
#include "V8Datamodel/PlayerGui.h"
#include "V8Datamodel/SpecialMesh.h"
#include "V8Datamodel/Tool.h"
#include "V8Datamodel/Visit.h"
#include "v8DataModel/Workspace.h"
//- #include "v8datamodel/ToolsPart.h"
#include "V8Tree/Instance.h"
#include "V8Xml/SerializerBinary.h"
#include "V8Xml/WebParser.h"
#include "V8Xml/XmlSerializer.h"
#include "network/api.h"
#include "network/Players.h"
#include "tool/AdvMoveTool.h"
#include "tool/AdvRotateTool.h"
//- #include "util/Statistics.h"
#include "script/LuaSourceContainer.h"
#include "V8DataModel/ScriptContext.h"
#include "V8DataModel/Script.h"
#include "rbx/Log.h"
#include "tool/ToolsArrow.h"
#include "Util/RobloxGoogleAnalytics.h"
//- #include "GeometryGenerator.h"
//- #include "../CSG/CSGKernel.h"
//- #include "RobloxServicesTools.h"
#include "tool/MoveResizeJoinTool.h"

// Roblox Studio Headers
#include "StudioUtilities.h"
#include "WebDialog.h"
#include "RbxWorkspace.h"
#include "RobloxSettings.h"
#include "RobloxDocManager.h"
#include "CommonInsertWidget.h"
#include "RenderSettingsItem.h"
#include "QtUtilities.h"
#include "RobloxMainWindow.h"
#include "UpdateUIManager.h"
#include "RobloxApplicationManager.h"
#include "RobloxIDEDoc.h"
#include "StudioSerializerHelper.h"
#include "AuthenticationHelper.h"
#include "Roblox.h"
#include "NameValueStoreManager.h"
#include "RobloxUser.h"
#include "RobloxToolBox.h"
#include "RobloxContextualHelp.h"
#include "GfxBase/ViewBase.h"
#include "CSGOperations.h"
#include "RobloxGameExplorer.h"
#include "ScriptPickerDialog.h"

#include "v8xml/SerializerBinary.h"

//Video record related includes
#ifdef _WIN32
    #include "VideoControl.h"
//- #include "DSVideoCaptureEngine.h"
#endif
#include "ManageEmulationDeviceDialog.h"
#include "FastLog.h"
LOGGROUP(Verbs)

FASTFLAG(PrefetchResourcesEnabled)
FASTFLAG(LuaDebugger)
FASTFLAG(GoogleAnalyticsTrackingEnabled)

FASTFLAG(StudioCSGAssets)
FASTFLAG(StudioNewWiki)
FASTFLAG(GameExplorerUseV2AliasEndpoint)
FASTFLAG(StudioEnableGameAnimationsTab)
FASTFLAG(PhysicsAnalyzerEnabled)

DYNAMIC_FASTFLAG(DraggerUsesNewPartOnDuplicate)
DYNAMIC_FASTFLAG(RestoreTransparencyOnToolChange)

FASTFLAGVARIABLE(StudioMimeDataContainsInstancePath, false)
FASTFLAGVARIABLE(StudioOperationFailureHangFix, true)

FASTINTVARIABLE(StudioWebDialogMinimumWidth, 970)
FASTINTVARIABLE(StudioWebDialogMinimumHeight, 480)

DYNAMIC_FASTFLAG(UseRemoveTypeIDTricks)

static const char* sCollisionToggleModeSetting = "CollisionToggleMode";
static const char* sLocalTranslationModeSetting = "LocalTranslationMode";
static const char* sLocalRotationModeSetting = "LocalRotationMode";
static const char* sRibbonJointCreationMode = "rbxRibbonJointCreationMode";
static const char* sRibbonStartServerSetting = "rbxRibbonStartServer";
static const char* sRibbonNumPlayerSetting = "rbxRibbonNumPlayer";

static const char* sRobloxMimeType = "application/x-roblox-studio";

//- bool StudioMaterialVerb::sMaterialActionActAsTool = false;
//- bool StudioColorVerb::sColorActionActAsTool = false;

using namespace RBX;

//- GroupSelectionVerb::GroupSelectionVerb(DataModel* dataModel)
//- {
//- STUB(0x7d00017c);
//- }

//- bool GroupSelectionVerb::isEnabled() const
//- {
//- STUB(0x7d000068);
//- }

//- void GroupSelectionVerb::doIt(IDataState* dataState)
//- {
//- STUB(0x7d000067);
//- }

///////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////

namespace
{
static void operationFailed(const char* title, const char* msg)
{
    QMetaObject::invokeMethod(&UpdateUIManager::Instance(),
                              "showErrorMessage",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(QString, title),
                              Q_ARG(QString, msg));
}
} // anonymous namespace
///////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////

//- UngroupSelectionVerb::UngroupSelectionVerb(DataModel* dataModel)
//- {
//- STUB(0x7d00017b);
//- }

bool canUngroup(ModelInstance* wInstance)
{
	return (wInstance->numChildren() > 0);
}

//- bool UngroupSelectionVerb::isEnabled() const
//- {
//- STUB(0x7d000065);
//- }

class Ungroup
{
public:
	std::vector<Instance*>& ungroupedItems;
	bool& didSomething;
	Ungroup(std::vector<Instance*>& ungroupedItems, bool& didSomething)
		:ungroupedItems(ungroupedItems)
		,didSomething(didSomething)
	{
	}

	void operator()(const shared_ptr<Instance>& wInstance)
	{
		if (wInstance->numChildren() > 0) {
			for (size_t j = 0; j < wInstance->numChildren(); ++j) {
				ungroupedItems.push_back(wInstance->getChild(j));
			}
			wInstance->promoteChildren();
			wInstance->setParent(NULL);
			didSomething = true;
		}
	}
};

//- void UngroupSelectionVerb::doIt(IDataState* dataState)
//- {
//- STUB(0x7d000064);
//- }















































































































//- CutVerb::CutVerb(RBX::DataModel* dataModel)
//- {
//- STUB(0x7d00017a);
//- }

void CutVerb::doIt(RBX::IDataState* dataState)
{
	// First copy selection to clipboard
	RBX::Verb *pCopyVerb = getContainer()->getVerb("Copy");
	if (!pCopyVerb)
		return;

	pCopyVerb->doIt(dataState);

	//now call delete
	DeleteSelectionVerb::doIt(dataState);
}

CopyVerb::CopyVerb(RBX::DataModel* dataModel)
: EditSelectionVerb("Copy", dataModel)
{}

void CopyVerb::doIt(RBX::IDataState*)
{
	STUB(0x7d000062);
}

PasteVerb::PasteVerb(RBX::DataModel* dataModel, bool pasteInto)
: RBX::Verb(dataModel, pasteInto ? "PasteInto" : "Paste")
, m_pDataModel(dataModel)
, m_bPasteInto(pasteInto)
{}

bool PasteVerb::isEnabled() const
{
    if (!isPasteInfoAvailable())
		return false;

	if (!m_bPasteInto)
		return true;

	//for paste into (used in tree view contextual menu)
	RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
	return (pSelection && pSelection->size()==1);
}

void PasteVerb::onClipboardModified()
{	m_bIsPasteInfoAvailable = isPasteInfoAvailable(); }

bool PasteVerb::isPasteInfoAvailable() const
{
	QClipboard      *pClipboard = QApplication::clipboard();
	if (pClipboard)
	{
		const QMimeData *pMimeData  = pClipboard->mimeData();
		if (pMimeData && pMimeData->hasFormat(sRobloxMimeType))
			return true;
	}
	return false;
}

void PasteVerb::doIt(RBX::IDataState* dataState)
{
	shared_ptr<RBX::Instances> itemsToPaste(new Instances);
	createInstancesFromClipboard(itemsToPaste);

	if (itemsToPaste->empty())
		return;

	insertInstancesIntoParent(itemsToPaste);

	// Save Undo/Redo state
	{
		DataModel::LegacyLock lock(m_pDataModel, DataModelJob::Write);
		RBX::ChangeHistoryService::requestWaypoint(getName().c_str(), m_pDataModel);
	}

	dataState->setDirty(true);
}

void PasteVerb::createInstancesFromClipboard(shared_ptr<RBX::Instances> itemsToPaste)
{
	STUB(0x7d000061);
}

void PasteVerb::insertInstancesIntoParent(shared_ptr<RBX::Instances> itemsToPaste)
{
	RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
	if (!pSelection)
		return;

	shared_ptr<RBX::Instance> sel = pSelection->front();
	RBX::Instance* pParentInstance;

	bool isDecal = false;

	isDecal = itemsToPaste->size() == 1 && RBX::Instance::fastSharedDynamicCast<RBX::Decal>(*itemsToPaste->begin());

	if (pSelection->size()!=1 || (isDecal && !m_bPasteInto))
		pParentInstance = m_pDataModel->getWorkspace();
	else
		pParentInstance = m_bPasteInto || !sel->getParent() || !sel->getParent()->getParent() ? sel.get() : sel->getParent();

	if (!pParentInstance)
		return;

	//insert items into appropriate parent
	RBX::InsertMode insertMode = m_bPasteInto ? RBX::INSERT_TO_TREE : RBX::INSERT_TO_3D_VIEW;
	if (isDecal)
		insertMode = RBX::INSERT_TO_TREE;

	m_pDataModel->getWorkspace()->insertPasteInstances(*itemsToPaste, pParentInstance, insertMode, RBX::SUPPRESS_PROMPTS);
	pSelection->setSelection(itemsToPaste);
}

void PasteVerb::createInstancesFromClipboardDep(RBX::Instances& itemsToPaste)
{
	STUB(0x7d000060);
}

void PasteVerb::insertInstancesIntoParentDep(RBX::Instances& itemsToPaste)
{
	STUB(0x7d00005f);
}







































































UndoVerb::UndoVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "UndoVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{
	m_pChangeHistory = RBX::shared_from(m_pDataModel->create<RBX::ChangeHistoryService>());
	RBXASSERT(m_pChangeHistory);
}

void UndoVerb::doIt(RBX::IDataState*)
{
    UpdateUIManager::Instance().waitForLongProcess(
        "Undo",
		boost::bind(&RBX::ChangeHistoryService::unplay,m_pChangeHistory.get()) );
}

bool UndoVerb::isEnabled() const
{	return m_pChangeHistory->canUnplay(); }

std::string UndoVerb::getText() const
{
	std::string name;
	m_pChangeHistory->getUnplayWaypoint(name);

	return std::string("Undo " + name);
}

RedoVerb::RedoVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "RedoVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{
	m_pChangeHistory = RBX::shared_from(m_pDataModel->create<RBX::ChangeHistoryService>());
	RBXASSERT(m_pChangeHistory);
}

void RedoVerb::doIt(RBX::IDataState*)
{
    UpdateUIManager::Instance().waitForLongProcess(
        "Redo",
		boost::bind(&RBX::ChangeHistoryService::play,m_pChangeHistory.get()) );
}

bool RedoVerb::isEnabled() const
{	return m_pChangeHistory->canPlay(); }

std::string RedoVerb::getText() const
{
	std::string name;
	m_pChangeHistory->getPlayWaypoint(name);

	return std::string("Redo " + name);
}

InsertModelVerb::InsertModelVerb(RBX::VerbContainer* pVerbContainer, bool insertInto)
: Verb(pVerbContainer, insertInto ? "InsertIntoFromFileVerb" :"InsertModelVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
, m_bInsertInto(insertInto)
{}

void InsertModelVerb::doIt(RBX::IDataState*)
{
	insertModel();
}

void InsertModelVerb::insertModel()
{
	STUB(0x7d00005e);
}

SelectionSaveToFileVerb::SelectionSaveToFileVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "SelectionSaveToFile")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{}

void SelectionSaveToFileVerb::doIt(RBX::IDataState*)
{
	saveToFile();
}

void SelectionSaveToFileVerb::saveToFile()
{
	STUB(0x7d00005d);
}

bool SelectionSaveToFileVerb::isEnabled() const
{
	RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
	return (pSelection && (pSelection->size() > 0));
}

std::auto_ptr<XmlElement> SelectionSaveToFileVerb::writeSelection()
{
	STUB(0x7d00005c);
	return std::auto_ptr<XmlElement>();
}

PublishToRobloxAsVerb::PublishToRobloxAsVerb(RBX::VerbContainer* pVerbContainer, RobloxMainWindow* mainWnd)
: Verb(pVerbContainer, "PublishToRobloxAsVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
, m_pMainWindow(mainWnd)
, m_dlg(NULL)
{
}

PublishToRobloxAsVerb::~PublishToRobloxAsVerb()
{
	if (m_dlg)
        delete m_dlg;
}

bool PublishToRobloxAsVerb::isEnabled() const
{
	return true;
}

void PublishToRobloxAsVerb::initDialog()
{
	static QMutex mutex;

	mutex.lock();
	try
	{
		QString initialUrl = QString("%1/IDE/publishas").arg(RobloxSettings::getBaseURL());

		if (!m_dlg)
        {
			m_dlg = new WebDialog(m_pMainWindow, initialUrl, m_pDataModel);
            m_dlg->setMinimumSize(FInt::StudioWebDialogMinimumWidth, FInt::StudioWebDialogMinimumHeight);
        }
		else
			m_dlg->load(initialUrl);
	}
	catch(std::exception& e)
	{
		RBX::Log::current()->writeEntry(RBX::Log::Error, e.what());
	}
	mutex.unlock();
}

void PublishToRobloxAsVerb::doIt(RBX::IDataState*)
{
	// autosave before we publish just in case
    RobloxDocManager::Instance().getPlayDoc()->autoSave(true);

	RobloxMainWindow::sendCounterEvent("QTStudio_IntendPublish");

	if (!StudioUtilities::checkNetworkAndUserAuthentication())
		return;

	RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);

	if (FFlag::PrefetchResourcesEnabled)
		initDialog();
	else
	{
		// "http://www.roblox.com/IDE/Upload.aspx"
		QString initialUrl = QString("%1/IDE/Upload.aspx").arg(RobloxSettings::getBaseURL());

		if (!m_dlg)
        {
			m_dlg = new WebDialog(m_pMainWindow, initialUrl, m_pDataModel);
            m_dlg->setMinimumSize( FInt::StudioWebDialogMinimumWidth, FInt::StudioWebDialogMinimumHeight);
        }
		else
			m_dlg->load(initialUrl);
	}

	m_dlg->show();
	m_dlg->raise();
	m_dlg->activateWindow();
}

QDialog* PublishToRobloxAsVerb::getPublishDialog()
{ 
	return qobject_cast<QDialog*>(m_dlg); 
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Bind fn for Publish Selection to Roblox
static void AnimationResponse(std::string* response, std::exception*, shared_ptr<RBX::Animation> animation)
{
	STUB(0x7d00005b);
}

static void SaveDecalAssetId(shared_ptr<RBX::Decal> decal, std::string assetId)
{
	STUB(0x7d00005a);
}

static void SaveMeshMeshId(shared_ptr<RBX::SpecialShape> mesh, std::string assetId)
{
	STUB(0x7d000059);
}

static void SaveMeshTextureId(shared_ptr<RBX::SpecialShape> mesh, std::string assetId)
{
	STUB(0x7d000058);
}

static void PostSaveHelper(boost::function<void(std::string)> saveFunction, std::string assetId)
{
	saveFunction(assetId);
}

static void PostFromContentProvider(RBX::AsyncHttpQueue::RequestResult result, std::istream* stream,
									int type, std::string name, weak_ptr<RBX::DataModel> weakDataModel, boost::function<void(std::string)> saveFunction)
{
	STUB(0x7d000057);
}


/////////////////////////////////////////////////////////////////////////////////////////////////////

PublishSelectionToRobloxVerb::PublishSelectionToRobloxVerb(RBX::VerbContainer* pVerbContainer, RobloxMainWindow* mainWnd)
: Verb(pVerbContainer, "PublishSelectionToRobloxVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
, m_pMainWindow(mainWnd)
, m_dlg(NULL)
{
}

PublishSelectionToRobloxVerb::~PublishSelectionToRobloxVerb()
{
    if (m_dlg)
		delete m_dlg;
}

bool PublishSelectionToRobloxVerb::isEnabled() const
{
	RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
	return (pSelection && (pSelection->size() > 0));
}

void PublishSelectionToRobloxVerb::doIt(RBX::IDataState*)
{
	STUB(0x7d000056);
}












































































































































































































































































































PlaySoloVerb::PlaySoloVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "PlaySoloVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{
}

void PlaySoloVerb::doIt(RBX::IDataState*)
{
	// These should instead come from the Settings infra, once it is ready to go to the temp location
	QString fileSaveLocation = QString("%1/visit.rbxl").arg(RobloxSettings::getTempLocation());
	QString errorMessage;

	// Remove debug data file, before starting new process
	if (FFlag::LuaDebugger)
		QFile::remove(StudioUtilities::getDebugInfoFile(fileSaveLocation));

    if ( !StudioSerializerHelper::saveAs(fileSaveLocation,"Play Solo",false,true,m_pDataModel,errorMessage,true) )
    {
        QMessageBox::critical(
            &UpdateUIManager::Instance().getMainWindow(),
            "Play Solo - Save Failure",
            errorMessage );
        return;
    }

	// loadfile('http://www.roblox.com/game/visit.ashx')()
	QString script;
	script = QString("loadfile(\"%1/game/visit.ashx?IsPlaySolo=1&placeId=%2&universeId=%3\")()\n")
		.arg(RobloxSettings::getBaseURL())
		.arg(m_pDataModel->getPlaceID())
		.arg(m_pDataModel->getUniverseId());
	RobloxApplicationManager::instance().createNewStudioInstance(script, fileSaveLocation, true, true);
}




























































































StartServerVerb::StartServerVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "StartServerVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{
}

void StartServerVerb::doIt(RBX::IDataState*)
{
	// These should instead come from the Settings infra, once it is ready to go to the temp location
	QString fileSaveLocation = QString("%1/server.rbxl").arg(RobloxSettings::getTempLocation());
	QString errorMessage;

    if ( !StudioSerializerHelper::saveAs(fileSaveLocation,"Start Server",false,true,m_pDataModel,errorMessage,true) )
    {
        QMessageBox::critical(
            &UpdateUIManager::Instance().getMainWindow(),
            "Start Server Failure",
            errorMessage );
        return;
    }

	// loadfile('http://www.roblox.com/game/gameserver.ashx')(<placeid>, 53640)
	QString script;
	script = QString(
		"loadfile(\"%1/game/gameserver.ashx\")("
		"%2, 53640, nil, nil, nil, "
		"\"%1\", nil, nil, nil, nil, "
		"nil, nil, nil, nil, nil, "
		"nil, nil, %3)\n")
		.arg(::trim_trailing_slashes(RobloxSettings::getBaseURL().toStdString()).c_str())
		.arg(m_pDataModel->getPlaceID())
		.arg(m_pDataModel->getUniverseId());

	if (RobloxIDEDoc::isEditMode(m_pDataModel) || RobloxIDEDoc::getIsCloudEditSession())
		RobloxApplicationManager::instance().createNewStudioInstance(script, fileSaveLocation, true, false, NewInstanceMode_Server);
}


StartPlayerVerb::StartPlayerVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "StartPlayerVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{
}

void StartPlayerVerb::doIt(RBX::IDataState*)
{
    // loadfile('http://www.roblox.com//game/join.ashx?UserID=0&serverPort=53640')()
	QString script;
	script = QString("loadfile(\"%1/game/join.ashx?UserID=0&serverPort=53640&universeId=%2\")()\n")
		.arg(RobloxSettings::getBaseURL())
		.arg(m_pDataModel->getUniverseId());
	
	if (RobloxIDEDoc::getIsCloudEditSession() || (!RBX::Network::Players::clientIsPresent(m_pDataModel) && !RBX::Network::Players::findConstLocalPlayer(m_pDataModel)))
		RobloxApplicationManager::instance().createNewStudioInstance(script,QString::null,true,true,NewInstanceMode_Player);
}


ToggleFullscreenVerb::ToggleFullscreenVerb(RBX::VerbContainer* container) :
Verb(container, "ToggleFullScreen")
{
}

void ToggleFullscreenVerb::doIt(RBX::IDataState*)
{
	QAction& action = UpdateUIManager::Instance().getMainWindow().fullScreenAction();
	bool checkedState = action.isChecked();

	QMetaObject::invokeMethod(
        &action,
        "setChecked",
        Qt::QueuedConnection,
        Q_ARG(bool,!checkedState) );
}

bool ToggleFullscreenVerb::isEnabled() const
{
	return true;
}

ShutdownClientVerb::ShutdownClientVerb(RBX::VerbContainer* container, IRobloxDoc *pDoc)
: Verb(container, "ShutdownClient")
, m_pIDEDoc(pDoc)
{
}

void ShutdownClientVerb::doIt(RBX::IDataState*)
{
	RobloxMainWindow *pMainWindow = &UpdateUIManager::Instance().getMainWindow();
	if ( pMainWindow )
	{
		QMetaObject::invokeMethod(
            pMainWindow,
            "forceClose",
            Qt::QueuedConnection );
	}
}

ShutdownClientAndSaveVerb::ShutdownClientAndSaveVerb(RBX::VerbContainer* container, IRobloxDoc *pDoc)
    : Verb(container,"ShutdownClientAndSave"),
      m_pIDEDoc(pDoc)
{
}

void ShutdownClientAndSaveVerb::doIt(RBX::IDataState*)
{
	RobloxMainWindow* pMainWindow = &UpdateUIManager::Instance().getMainWindow();
	if ( pMainWindow )
	{
		QMetaObject::invokeMethod(
            pMainWindow,
            "saveAndClose",
            Qt::QueuedConnection );
	}
}

LeaveGameVerb::LeaveGameVerb(RBX::VerbContainer* container, IRobloxDoc *pDoc)
: Verb(container, "Exit")
, m_pIDEDoc(pDoc)
{
}

void LeaveGameVerb::doIt(RBX::IDataState*)
{
	if ( RobloxDocManager::Instance().getPlayDoc() )
	{
		RobloxMainWindow& mainWindow = UpdateUIManager::Instance().getMainWindow();
		QMetaObject::invokeMethod(&mainWindow,"closePlayDoc",Qt::QueuedConnection);
	}
}


ToggleAxisWidgetVerb::ToggleAxisWidgetVerb(RBX::DataModel* dataModel)
: RBX::Verb(dataModel,"ToggleAxisWidget")
, m_pDataModel(dataModel)
{
	RBX::Workspace* pWorkspace = m_pDataModel->getWorkspace();
	if (pWorkspace)
		pWorkspace->setShowAxisWidget(UpdateUIManager::Instance().get3DAxisEnabled());
}

void ToggleAxisWidgetVerb::doIt(RBX::IDataState*)
{
	RBX::Workspace* pWorkspace = m_pDataModel->getWorkspace();
	if (pWorkspace)
	{
		bool newValue = !pWorkspace->getShowAxisWidget();
		pWorkspace->setShowAxisWidget(newValue);
		UpdateUIManager::Instance().set3DAxisEnabled(newValue);
	}
}

bool ToggleAxisWidgetVerb::isChecked() const
{
	RBX::Workspace* pWorkspace = m_pDataModel->getWorkspace();
	if (pWorkspace)
		return pWorkspace->getShowAxisWidget();
	return false;
}

Toggle3DGridVerb::Toggle3DGridVerb(RBX::DataModel* dataModel)
: RBX::Verb(dataModel,"Toggle3DGrid")
, m_pDataModel(dataModel)
{
	RBX::Workspace* workspace = m_pDataModel->getWorkspace();
	if(workspace)
		workspace->setShow3DGrid(UpdateUIManager::Instance().get3DGridEnabled());
}

void Toggle3DGridVerb::doIt(RBX::IDataState*)
{
	RBX::Workspace* pWorkspace = m_pDataModel->getWorkspace();
	if (pWorkspace)
	{
		bool newValue = !pWorkspace->getShow3DGrid();
		pWorkspace->setShow3DGrid(newValue);
		UpdateUIManager::Instance().set3DGridEnabled(newValue);
	}
}

bool Toggle3DGridVerb::isEnabled() const
{
	RBX::Network::Player* pLocalPlayer = RBX::Network::Players::findLocalPlayer(m_pDataModel);
	return RobloxIDEDoc::getIsCloudEditSession() || (pLocalPlayer == NULL);
}

bool Toggle3DGridVerb::isChecked() const
{
	if (isEnabled())
	{
		RBX::Workspace* pWorkspace = m_pDataModel->getWorkspace();
		if (pWorkspace)
			return pWorkspace->getShow3DGrid();
	}
	return false;
}

ToggleCollisionCheckVerb::ToggleCollisionCheckVerb(RBX::DataModel* dataModel)
: RBX::Verb(dataModel,"ToggleCollisionCheckVerb")
{
	RobloxSettings settings;
	RBX::AdvArrowTool::advCollisionCheckMode = settings.value(sCollisionToggleModeSetting, true).toBool();
}

void ToggleCollisionCheckVerb::doIt(RBX::IDataState* dataState)
{
	RBX::AdvArrowTool::advCollisionCheckMode = !RBX::AdvArrowTool::advCollisionCheckMode;

	RobloxSettings settings;
	settings.setValue(sCollisionToggleModeSetting,RBX::AdvArrowTool::advCollisionCheckMode);
}

bool ToggleCollisionCheckVerb::isChecked() const
{ return RBX::AdvArrowTool::advCollisionCheckMode; }

























































ScreenshotVerb::ScreenshotVerb(RBX::DataModel* dataModel)
: RBX::Verb(dataModel,"Screenshot")
, m_spDataModel(shared_from(dataModel))
{
	reconnectScreenshotSignal();
	m_spDataModel->screenshotUploadSignal.connect(boost::bind(&ScreenshotVerb::onUploadSignal, this, _1));
}

void ScreenshotVerb::doIt(RBX::IDataState* dataState)
{
	if (m_spDataModel)
	{
		m_spDataModel->submitTask( boost::bind(&RBX::DataModel::TakeScreenshotTask, weak_ptr<RBX::DataModel>(m_spDataModel)),
								  RBX::DataModelJob::Write );
	}
}

bool ScreenshotVerb::isEnabled() const
{	return !StudioUtilities::isScreenShotUploading(); }

void ScreenshotVerb::onScreenshotFinished(const std::string &fileName)
{
    if (!m_spDataModel)
        return;

	RBXASSERT(!fileName.empty());

	showMessage(m_spDataModel, "Screenshot saved");
	m_fileToUpload = QString::fromStdString(fileName);

	// copy saved image to clipboard (so it can be used as Ctrl+V in Paint)
	QTimer::singleShot(0, this, SLOT(copyImageToClipboard()));

	switch (RBX::GameSettings::singleton().getPostImageSetting())
	{
		case RBX::GameSettings::ASK:
			QTimer::singleShot(0, this, SLOT(showPostImageWebDialog()));
			break;
		case RBX::GameSettings::ALWAYS:
			ScreenshotVerb::DoPostImage(m_spDataModel, m_fileToUpload, getSEOStr());
			break;
		case RBX::GameSettings::NEVER:
			break;
	}
}

void ScreenshotVerb::copyImageToClipboard()
{
	if (m_fileToUpload.isEmpty())
		return;

	QImage imageForClipboard(m_fileToUpload);
	if (!imageForClipboard.isNull() && QApplication::clipboard())
	{
		QMimeData *pMimeData = new QMimeData;
		pMimeData->setImageData(imageForClipboard);
		QApplication::clipboard()->setMimeData(pMimeData);
	}
}

void ScreenshotVerb::showPostImageWebDialog()
{
    if (!m_spDataModel)
        return;

	QString url = QString("%1/UploadMedia/PostImage.aspx?from=client&rand=%2&seostr=%3&filename=%4").arg(RobloxSettings::getBaseURL())
																									.arg(rand())
																									.arg(getSEOStr())
																									.arg(m_fileToUpload);

	WebDialog *pWebDialog = new WebDialog(&UpdateUIManager::Instance().getMainWindow(), url, m_spDataModel.get());
	pWebDialog->exec();
	pWebDialog->deleteLater();

	UpdateUIManager::Instance().updateToolBars();
}

void ScreenshotVerb::DoPostImage(shared_ptr<RBX::DataModel> spDataModel, const QString &fileName, const QString &seoStr)
{
	STUB(0x7d000055);
}

void ScreenshotVerb::PostImageFinished(std::string *pResponse, std::exception *pException, weak_ptr<RBX::DataModel> pWeakDataModel)
{
	STUB(0x7d0000e7);
}

void ScreenshotVerb::onUploadSignal(bool finished)
{
	StudioUtilities::setScreenShotUploading(!finished);
	if (finished)
		UpdateUIManager::Instance().updateToolBars();
}

QString ScreenshotVerb::getSEOStr()
{
	QString seo = QString::fromStdString(m_spDataModel->getScreenshotSEOInfo());
	if (seo.isEmpty())
		seo = tr("A screenshot from Roblox.  Learn more at http://www.roblox.com");
	return seo;
}

void ScreenshotVerb::showMessage(shared_ptr<RBX::DataModel> spDataModel, const char* message)
{
	if (spDataModel)
		spDataModel->submitTask( boost::bind(&RBX::DataModel::ShowMessage, weak_ptr<RBX::DataModel>(spDataModel), 1, message, 6), RBX::DataModelJob::Write );
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, message);
}

void ScreenshotVerb::reconnectScreenshotSignal()
{
    if (!m_spDataModel)
        return;

	m_spDataModel->screenshotReadySignal.connect(boost::bind(&ScreenshotVerb::onScreenshotFinished, this, _1));
}

//Video recording is currently supported on windows only
#ifdef _WIN32

RecordToggleVerb::RecordToggleVerb(RBX::DataModel* pDataModel, RBX::ViewBase* pViewGfx)
: RBX::Verb(pDataModel, "RecordToggle")
, m_pDataModel(pDataModel)
, m_jobWait(false)
, m_jobDone(false)
, m_threadDone(false)
, m_bStop(false)
, m_bIsBusy(false)
{
	STUB(0x7d00012d);
}

RecordToggleVerb::~RecordToggleVerb()
{
	m_bStop = true;
	m_jobWait.Set();
	m_threadDone.Wait();
}

bool RecordToggleVerb::isEnabled() const
{	return (RBX::GameSettings::singleton().videoCaptureEnabled && !StudioUtilities::isVideoUploading() && !m_bIsBusy); }

bool RecordToggleVerb::isChecked() const
{	return isRecording(); }

bool RecordToggleVerb::isSelected() const
{	return isRecording(); }

void RecordToggleVerb::startRecording()
{
	STUB(0x7d0001ae);
}

void RecordToggleVerb::stopRecording(bool showUploadDialog)
{
	m_pVideoControl->stopRecording();

	if (showUploadDialog && (RBX::GameBasicSettings::singleton().getUploadVideoSetting() != RBX::GameSettings::NEVER))
	{
		QTimer::singleShot(0, this, SLOT(uploadVideo()));
	}
	else
	{
		m_bIsBusy = false;
		UpdateUIManager::Instance().updateToolBars();
	}

	RBX::GameSettings::singleton().videoRecordingSignal(false);
}

bool RecordToggleVerb::isRecording() const
{ return m_pVideoControl->isVideoRecording(); }

void RecordToggleVerb::doIt(RBX::IDataState*)
{
	if (m_bIsBusy)
		return;
	m_bIsBusy = true;

	if (m_pVideoControl->isVideoRecording())
	{
		m_job = boost::bind(&RecordToggleVerb::stopRecording, this, true);
		m_jobWait.Set();
		m_jobDone.Wait();
	}
	else
	{
        m_job = boost::bind(&RecordToggleVerb::startRecording, this);
        m_jobWait.Set();
        m_jobDone.Wait();
    }
}

void RecordToggleVerb::uploadVideo()
{
	char n[16];
	itoa(rand(), n, 10);
	QString url = QString("%1/UploadMedia/UploadVideo.aspx?from=client&rand=").arg(RobloxSettings::getBaseURL());
	url.append(n);

	WebDialog *pWebDialog = new WebDialog(&UpdateUIManager::Instance().getMainWindow(), url, m_pDataModel);
	pWebDialog->exec();
	pWebDialog->deleteLater();

	m_bIsBusy = false;
	UpdateUIManager::Instance().updateToolBars();
}

void RecordToggleVerb::action()
{
	//RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO,  "Starting vid. rec. helper thread");
	CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	while(!m_bStop)
	{
		m_jobWait.Wait();
		if (!m_bStop)
		{
			m_job();
			m_jobDone.Set();
		}
	}
	CoUninitialize();
	//RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO,  "Exiting vid. rec. helper thread");
	m_threadDone.Set();
}

#endif




























PublishToRobloxVerb::PublishToRobloxVerb(RBX::VerbContainer* pVerbContainer, RobloxMainWindow* pMainWindow)
: Verb(pVerbContainer, "PublishToRobloxVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
, m_pMainWindow(pMainWindow)
, m_bIsPublishInProcess(false)
{
	// Hook up our signal from the datamodel
	m_pDataModel->saveFinishedSignal.connect(boost::bind(&PublishToRobloxVerb::onEventPublishingFinished, this));
}

void PublishToRobloxVerb::onEventPublishingFinished()
{
	m_bIsPublishInProcess = false;
}

void PublishToRobloxVerb::doIt(RBX::IDataState* dataState )
{
	STUB(0x7d00012c);
}

bool PublishToRobloxVerb::isEnabled() const
{
	return RobloxIDEDoc::getIsCloudEditSession() ||
		(!m_bIsPublishInProcess && m_pDataModel && RBX::ServiceProvider::find<RBX::Visit>(m_pDataModel) && RBX::DataModel::canSave(m_pDataModel));
}

void PublishToRobloxVerb::save(RBX::ContentId contentID,bool* outError,QString* outErrorTitle,QString* outErrorText)
{
	STUB(0x7d00012b);
}

void RecordToggleVerb::recordingNotSupported()
{
	STUB(0x7e000003);
}
