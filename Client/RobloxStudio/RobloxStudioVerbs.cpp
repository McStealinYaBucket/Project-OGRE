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
#include "V8DataModel/Commands.h"
#include "V8DataModel/Selection.h"
#include "Util/SoundService.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/TextXmlParser.h"
#include "v8xml/TextXmlWriter.h"
#include <QDir>
#include <QFileInfo>
#include <QMap>
#include <QTimer>
#include <fstream>
#include <sstream>
FASTFLAG(StudioPublishSaveSeparation)
FASTFLAGVARIABLE(StudioUseBinaryFormatForPlay, false)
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















































































































CutVerb::CutVerb(RBX::DataModel* dataModel)
: DeleteSelectionVerb(dataModel, "Cut")
{}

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

// STUB: STUDIO 0x004634a0
void CopyVerb::doIt(RBX::IDataState*)
{
	QClipboard* pClipboard = QApplication::clipboard();
	pClipboard->clear();

	RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(dataModel);
	XmlElement* pRoot = SerializerV2::newRootElement();
	if (!pSelection || !pRoot)
		return;

	RBX::AddSelectionToRoot(pRoot, pSelection, RBX::EngineCreator);

	std::ostringstream stream;
	TextXmlWriter machine(stream);
	machine.serialize(pRoot);
	delete pRoot;

	QMimeData* pMimeData = new QMimeData;
	pMimeData->setData(sRobloxMimeType, stream.str().c_str());
	pClipboard->setMimeData(pMimeData);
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

// STUB: STUDIO 0x00463950
void PasteVerb::doIt(RBX::IDataState* dataState)
{
	if (RBX::Network::Players::isNetworkClient(m_pDataModel))
		return;

	RBX::Instances itemsToPaste;
	createInstancesFromClipboard(itemsToPaste);
	if (itemsToPaste.empty())
		return;

	insertInstancesIntoParent(itemsToPaste);
	RBX::ChangeHistoryService::requestWaypoint(getName().c_str(), m_pDataModel);
	dataState->setDirty(true);
}

// STUB: STUDIO 0x00463a20
void PasteVerb::createInstancesFromClipboard(RBX::Instances& itemsToPaste)
{
	QClipboard* pClipboard = QApplication::clipboard();
	const QMimeData* pMimeData = pClipboard->mimeData();
	if (!pMimeData || !pMimeData->hasFormat(sRobloxMimeType))
		return;

	QString data(pMimeData->data(sRobloxMimeType));
	try
	{
		std::istringstream stream(data.toStdString());
		TextXmlParser machine(stream.rdbuf());
		std::auto_ptr<XmlElement> root(machine.parse());

		SerializerV2 serializer;
		serializer.loadInstancesFromText(root.get(), itemsToPaste);
	}
	catch (std::exception&)
	{
		pClipboard->clear();
	}
}

// STUB: STUDIO 0x00463c10
void PasteVerb::insertInstancesIntoParent(RBX::Instances& itemsToPaste)
{
	RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
	if (!pSelection)
		return;

	RBX::Instance* pParentInstance = (m_bPasteInto && pSelection->size() == 1)
		? pSelection->front().get()
		: m_pDataModel->getWorkspace();
	if (!pParentInstance)
		return;

	m_pDataModel->getWorkspace()->insertPasteInstances(
		itemsToPaste,
		pParentInstance,
		m_bPasteInto ? RBX::INSERT_TO_TREE : RBX::INSERT_TO_3D_VIEW,
		RBX::SUPPRESS_PROMPTS);
	pSelection->setSelection(itemsToPaste.begin(), itemsToPaste.end());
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

// Documents/ROBLOX, made if it is missing.
// STUB: STUDIO 0x0045e230
static QString getDefaultSavePath()
{
	const QString documents = QDesktopServices::storageLocation(QDesktopServices::DocumentsLocation);
	QDir(documents).mkdir("ROBLOX");
	return documents + "/ROBLOX";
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

// STUB: STUDIO 0x00464400
void InsertModelVerb::insertModel()
{
	RobloxSettings settings;
	QString lastDirectory = settings.value("rbxm_last_directory").toString();
	if (lastDirectory.isEmpty())
		lastDirectory = getDefaultSavePath();

	const QString title = m_bInsertInto ? QObject::tr("Open file to Insert") : QObject::tr("Open Roblox Model");
	const QString filters = m_bInsertInto
		? QObject::tr("Roblox Model Files (*.rbxm);;Scripts (*.rbxs *.lua *.txt)")
		: QObject::tr("Roblox Model Files (*.rbxm)");

	const QString fileName = QFileDialog::getOpenFileName(
		&UpdateUIManager::Instance().getMainWindow(), title, lastDirectory, filters);
	if (fileName.isEmpty())
		return;

	if (fileName.endsWith("rbxm", Qt::CaseInsensitive))
		StudioUtilities::insertModel(fileName, m_bInsertInto, RBX::shared_from(m_pDataModel));
	else
		StudioUtilities::insertScript(RBX::shared_from(m_pDataModel), fileName);

	settings.setValue("rbxm_last_directory", QFileInfo(fileName).absolutePath());
}

SelectionSaveToFileVerb::SelectionSaveToFileVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "SelectionSaveToFile")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{}

void SelectionSaveToFileVerb::doIt(RBX::IDataState*)
{
	saveToFile();
}

// STUB: STUDIO 0x004648f0
void SelectionSaveToFileVerb::saveToFile()
{
	RobloxSettings settings;
	QString lastDirectory = settings.value("rbxm_last_directory").toString();
	if (lastDirectory.isEmpty())
		lastDirectory = getDefaultSavePath();

	QString filters("Roblox Model Files (*.rbxm)");

	RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
	const bool isScript = pSelection && pSelection->size() == 1
		&& RBX::Instance::fastDynamicCast<RBX::Script>(pSelection->front().get());
	if (isScript)
	{
		lastDirectory.append("/");
		lastDirectory.append(pSelection->front()->getName().c_str());
		if (pSelection->front()->numChildren() == 0)
		{
			filters = "Roblox Files (*.lua *.rbxm)";
			lastDirectory.append(".lua");
		}
		else
		{
			filters = "Roblox Files (*.rbxm *.lua)";
			lastDirectory.append(".rbxm");
		}
	}

	const QString fileName = QFileDialog::getSaveFileName(
		&UpdateUIManager::Instance().getMainWindow(), "Save As", lastDirectory, filters);
	if (fileName.isEmpty())
		return;

	if (fileName.endsWith(".rbxm", Qt::CaseInsensitive))
	{
		std::ofstream stream;
		stream.open(fileName.toAscii(), std::ios_base::out | std::ios_base::binary);

		RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);
		TextXmlWriter machine(stream);
		std::auto_ptr<XmlElement> root(writeSelection());
		UpdateUIManager::Instance().waitForLongProcess(
			"Saving",
			boost::bind(&TextXmlWriter::serialize, &machine, root.get()));
	}
	else
	{
		QString code;
		{
			RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);
			if (shared_ptr<RBX::Script> script = RBX::Instance::fastSharedDynamicCast<RBX::Script>(pSelection->front()))
				code = script->getEmbeddedCodeSafe().getStringForImmediateUse().c_str();	// 2013 also reads linked code through ContentProvider
		}

		QFile file(fileName);
		if (!code.isEmpty() && file.open(QIODevice::WriteOnly | QIODevice::Text))
		{
			QTextStream stream(&file);
			stream << code;
		}
	}

	settings.setValue("rbxm_last_directory", QFileInfo(fileName).absolutePath());
}

bool SelectionSaveToFileVerb::isEnabled() const
{
	RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
	return (pSelection && (pSelection->size() > 0));
}

// STUB: STUDIO 0x00465270
std::auto_ptr<XmlElement> SelectionSaveToFileVerb::writeSelection()
{
	std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
	RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);
	RBX::AddSelectionToRoot(root.get(), RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel->getWorkspace()), RBX::EngineCreator);
	return root;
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
		QString initialUrl = QString("%1/IDE/Upload.aspx").arg(RobloxSettings::getBaseURL());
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
// STUB: STUDIO 0x004655f0
void PublishToRobloxAsVerb::doIt(RBX::IDataState*)
{
	// autosave before we publish just in case
	RobloxDocManager::Instance().getPlayDoc()->autoSave(true);

	RobloxMainWindow::sendCounterEvent("QTStudio_IntendPublish", true);

	if (!StudioUtilities::isConnectedToNetwork())
	{
		QMessageBox::information(
			m_pMainWindow,
			QObject::tr("Publish to Roblox"),
			QObject::tr("Feature not available in offline mode.\nPlease check internet connection and restart Roblox."),
			QMessageBox::Ok, QMessageBox::Ok);
		return;
	}

	RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);
	if (FFlag::PrefetchResourcesEnabled)
	{
		initDialog();
	}
	else
	{
		const QString initialUrl = QString("%1/IDE/Upload.aspx").arg(RobloxSettings::getBaseURL());
		if (!m_dlg)
		{
			m_dlg = new WebDialog(m_pMainWindow, initialUrl, m_pDataModel);
			m_dlg->setMinimumSize(FInt::StudioWebDialogMinimumWidth, FInt::StudioWebDialogMinimumHeight);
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
static bool isAnyInstance(RBX::Instance*)
{
	return true;
}
// STUB: STUDIO 0x00465810
static void AnimationResponse(std::string* response, std::exception*, shared_ptr<RBX::Animation> animation)
{
	if (response)
	{
		RBX::DataModel::LegacyLock lock(RBX::DataModel::get(animation.get()), RBX::DataModelJob::Write);
		std::stringstream stream(*response);
		int assetId;
		stream >> assetId;
		QString baseUrl = RobloxSettings::getBaseURL();
		animation->setAssetId(RBX::ContentId(RBX::format("%s/Asset?ID=%d", baseUrl.toLocal8Bit().constData(), assetId)));
	}
}
// STUB: STUDIO 0x004659f0
static void SaveDecalAssetId(shared_ptr<RBX::Decal> decal, std::string assetId)
{
	decal->setTexture(RBX::TextureId(assetId));
}
// STUB: STUDIO 0x00465a90
static void SaveMeshMeshId(shared_ptr<RBX::SpecialShape> mesh, std::string assetId)
{
	mesh->setMeshId(RBX::MeshId(assetId));
}
// STUB: STUDIO 0x00465b50
static void SaveMeshTextureId(shared_ptr<RBX::SpecialShape> mesh, std::string assetId)
{
	mesh->setTextureId(RBX::TextureId(assetId));
}
static void PostSaveHelper(boost::function<void(std::string)> saveFunction, std::string assetId)
{
	saveFunction(assetId);
}
// STUB: STUDIO 0x00465cb0
static void PostFromContentProvider(RBX::AsyncHttpQueue::RequestResult result, std::istream* stream,
									int type, std::string name, weak_ptr<RBX::DataModel> weakDataModel, boost::function<void(std::string)> saveFunction)
{
	QString baseUrl = RobloxSettings::getBaseURL();
	if (result == RBX::AsyncHttpQueue::Succeeded)
	{
		RBX::Http http(RBX::format("%s/Data/NewAsset.ashx?type=%d&Name=%s&Description=%s", baseUrl.toLocal8Bit().constData(), type, name.c_str(), name.c_str()));
		try
		{
			std::string response;
			http.post(*stream, true, response);

			std::stringstream responseStream(response);
			int assetId;
			responseStream >> assetId;

			if (shared_ptr<RBX::DataModel> dataModel = weakDataModel.lock())
				dataModel->submitTask(boost::bind(&PostSaveHelper, saveFunction, RBX::format("%s/Asset?ID=%d", baseUrl.toLocal8Bit().constData(), assetId)), RBX::DataModelJob::Write);
		}
		catch (std::exception&)
		{
		}
	}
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
// STUB: STUDIO 0x004661e0
void PublishSelectionToRobloxVerb::doIt(RBX::IDataState*)
{
	// autosave before we publish just in case
	RobloxDocManager::Instance().getPlayDoc()->autoSave(true);

	RobloxMainWindow::sendCounterEvent("QTStudio_IntendPublishSelection", true);

	if (!StudioUtilities::isConnectedToNetwork())
	{
		QMessageBox::information(
			m_pMainWindow,
			QObject::tr("Publish Selection to Roblox"),
			QObject::tr("Feature not available in offline mode.\nPlease check internet connection and restart Roblox."),
			QMessageBox::Ok, QMessageBox::Ok);
		return;
	}

	RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);

	bool isScript = false;
	if (RbxWorkspace::isScriptAssetUploadEnabled)
	{
		RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
		if (pSelection && pSelection->size() == 1)
		{
			if (dynamic_cast<RBX::BaseScript*>(pSelection->front().get()))
				isScript = true;
		}
	}

	if (RbxWorkspace::isImageModelAssetUploadEnabled)
	{
		RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
		if (pSelection && pSelection->size() == 1)
		{
			if (RBX::Decal* decal = dynamic_cast<RBX::Decal*>(pSelection->front().get()))
			{
				const std::string& texture = decal->getTexture().toString();
				if (texture.compare(0, 4, "http") != 0)
				{
					boost::function<void(std::string)> saveFunction = boost::bind(&SaveDecalAssetId, shared_from(decal), _1);
					RBX::ServiceProvider::create<RBX::ContentProvider>(m_pDataModel)->getContent(
						decal->getTexture(), RBX::ContentProvider::PRIORITY_MFC,
						boost::bind(&PostFromContentProvider, _1, _2, 1, decal->getName(), weak_ptr<RBX::DataModel>(shared_from(RBX::DataModel::get(decal))), saveFunction),
						RBX::AsyncHttpQueue::AsyncInline);
					return;
				}
			}
			if (RBX::SpecialShape* mesh = dynamic_cast<RBX::SpecialShape*>(pSelection->front().get()))
			{
				bool handled = false;
				if (mesh->getMeshId().toString().compare(0, 4, "http") != 0)
				{
					boost::function<void(std::string)> saveFunction = boost::bind(&SaveMeshMeshId, shared_from(mesh), _1);
					RBX::ServiceProvider::create<RBX::ContentProvider>(m_pDataModel)->getContent(
						mesh->getMeshId(), RBX::ContentProvider::PRIORITY_MFC,
						boost::bind(&PostFromContentProvider, _1, _2, 4, mesh->getName(), weak_ptr<RBX::DataModel>(shared_from(RBX::DataModel::get(mesh))), saveFunction),
						RBX::AsyncHttpQueue::AsyncInline);
					handled = true;
				}
				const std::string& texture = mesh->getTextureId().toString();
				if (texture.compare(0, 4, "http") != 0)
				{
					boost::function<void(std::string)> saveFunction = boost::bind(&SaveMeshTextureId, shared_from(mesh), _1);
					RBX::ServiceProvider::create<RBX::ContentProvider>(m_pDataModel)->getContent(
						mesh->getTextureId(), RBX::ContentProvider::PRIORITY_MFC,
						boost::bind(&PostFromContentProvider, _1, _2, 1, mesh->getName(), weak_ptr<RBX::DataModel>(shared_from(RBX::DataModel::get(mesh))), saveFunction),
						RBX::AsyncHttpQueue::AsyncInline);
					return;
				}
				if (handled)
					return;
			}
		}
	}

	if (RbxWorkspace::isAnimationAssetUploadEnabled)
	{
		RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel);
		if (pSelection && pSelection->size() == 1)
		{
			RBX::Animation* animation = dynamic_cast<RBX::Animation*>(pSelection->front().get());
			if (animation && animation->isEmbeddedAsset())
			{
				std::auto_ptr<XmlElement> root(SerializerV2::newRootElement("animation"));
				{
					shared_ptr<const RBX::KeyframeSequence> sequence = RBX::ServiceProvider::create<RBX::KeyframeSequenceProvider>(m_pDataModel)->getKeyframeSequence(animation->getAssetId(), animation);
					if (sequence)
						root->addChild(const_cast<RBX::KeyframeSequence*>(sequence.get())->writeXml(&isAnyInstance, RBX::EngineCreator));
				}

				std::ostringstream stream(std::ios_base::out);
				TextXmlWriter machine(stream);
				UpdateUIManager::Instance().waitForLongProcess(
					"Saving",
					boost::bind(&TextXmlWriter::serialize, &machine, root.get()));
				stream.flush();

				std::string response;
				QString baseUrl = RobloxSettings::getBaseURL();
				RBX::Http http(RBX::format("%s/Data/NewAsset.ashx?type=24&Name=%s&Description=%s", baseUrl.toLocal8Bit().constData(), animation->getName().c_str(), animation->getName().c_str()));
				boost::function<void(std::string*, std::exception*)> handler = boost::bind(&AnimationResponse, _1, _2, shared_from(animation));
				http.post(stream.str(), true, handler);
				return;
			}
		}
	}

	QString initialUrl;
	if (isScript)
		initialUrl = QString("%1/UI/Save.aspx?type=Lua").arg(RobloxSettings::getBaseURL());
	else
		initialUrl = QString("%1/UI/Save.aspx?type=Model").arg(RobloxSettings::getBaseURL());

	if (!m_dlg)
	{
		m_dlg = new WebDialog(m_pMainWindow, initialUrl, m_pDataModel);
		m_dlg->setMinimumSize(FInt::StudioWebDialogMinimumWidth, FInt::StudioWebDialogMinimumHeight);
	}
	else
		m_dlg->load(initialUrl);

	m_dlg->show();
	m_dlg->raise();
	m_dlg->activateWindow();
}
PlaySoloVerb::PlaySoloVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "PlaySoloVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{
}
// STUB: STUDIO 0x00467070
void PlaySoloVerb::doIt(RBX::IDataState*)
{
	const QString fileSaveLocation = QString("%1/visit.rbxl").arg(RobloxSettings::getTempLocation());

	QString errorMessage;
	if (!StudioSerializerHelper::saveAs(fileSaveLocation, "Play Solo", false, FFlag::StudioUseBinaryFormatForPlay, m_pDataModel, errorMessage))
	{
		QMessageBox::critical(&UpdateUIManager::Instance().getMainWindow(), "Play Solo - Save Failure", errorMessage);
		return;
	}

	const QString script = QString("loadfile(\"%1/game/visit.ashx\")()\n").arg(RobloxSettings::getBaseURL());
	RobloxApplicationManager::instance().createNewStudioInstance(script, fileSaveLocation, true, true);
}
StartServerVerb::StartServerVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "StartServerVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{
}
// STUB: STUDIO 0x00467310
void StartServerVerb::doIt(RBX::IDataState*)
{
	const QString fileSaveLocation = QString("%1/server.rbxl").arg(RobloxSettings::getTempLocation());

	QString errorMessage;
	if (!StudioSerializerHelper::saveAs(fileSaveLocation, "Start Server", false, FFlag::StudioUseBinaryFormatForPlay, m_pDataModel, errorMessage))
	{
		QMessageBox::critical(&UpdateUIManager::Instance().getMainWindow(), "Start Server Failure", errorMessage);
		return;
	}

	const QString script = QString("loadfile(\"%1/game/gameserver.ashx\")(0, 53640)\n").arg(RobloxSettings::getBaseURL());
	RobloxApplicationManager::instance().createNewStudioInstance(script, fileSaveLocation, true, false);
}
StartPlayerVerb::StartPlayerVerb(RBX::VerbContainer* pVerbContainer)
: Verb(pVerbContainer, "StartPlayerVerb")
, m_pDataModel(dynamic_cast<RBX::DataModel*>(pVerbContainer))
{
}
// FUNCTION: STUDIO 0x004675b0
void StartPlayerVerb::doIt(RBX::IDataState*)
{
	const QString script = QString("loadfile(\"%1/game/join.ashx?UserID=0&serverPort=53640\")()\n").arg(RobloxSettings::getBaseURL());
	RobloxApplicationManager::instance().createNewStudioInstance(script, QString::null, true, true);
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
	return (pLocalPlayer == NULL);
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
	// Partial: the video control and the thread that runs m_job are not made yet, so recording stays off.
}

RecordToggleVerb::~RecordToggleVerb()
{
	if (!m_helperThread)
		return;
	m_bStop = true;
	m_jobWait.Set();
	m_threadDone.Wait();
}

bool RecordToggleVerb::isEnabled() const
{	return (m_pVideoControl && RBX::GameSettings::singleton().videoCaptureEnabled && !StudioUtilities::isVideoUploading() && !m_bIsBusy); }

bool RecordToggleVerb::isChecked() const
{	return isRecording(); }

bool RecordToggleVerb::isSelected() const
{	return isRecording(); }

// STUB: STUDIO 0x00469310
void RecordToggleVerb::startRecording()
{
	RBX::Soundscape::SoundService* pSoundService = RBX::ServiceProvider::create<RBX::Soundscape::SoundService>(m_pDataModel);
	RBXASSERT(pSoundService);

	m_pVideoControl->startRecording(pSoundService);
	StudioUtilities::setVideoFileName(m_pVideoControl->getFileName());
	RBX::GameSettings::singleton().videoRecordingSignal(true);
	m_bIsBusy = false;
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
{ return m_pVideoControl && m_pVideoControl->isVideoRecording(); }

// STUB: STUDIO 0x00469460
void RecordToggleVerb::doIt(RBX::IDataState*)
{
	if (m_bIsBusy)
		return;
	m_bIsBusy = true;

	if (m_pVideoControl->isVideoRecording())
	{
		m_job = boost::bind(&RecordToggleVerb::stopRecording, this, true);
	}
	else
	{
		if (CRenderSettingsItem::singleton().getGraphicsMode() != RBX::CRenderSettings::AutoGraphicsMode
			&& CRenderSettingsItem::singleton().getGraphicsMode() != RBX::CRenderSettings::Direct3D9)
		{
			QTimer::singleShot(0, this, SLOT(recordingNotSupported()));
			return;
		}
		m_job = boost::bind(&RecordToggleVerb::startRecording, this);
	}

	m_jobWait.Set();
	m_jobDone.Wait();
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

// Partial: the log in check 2013 makes first (AuthenticationHelper, 10 s) and its failure message are not written.
// STUB: STUDIO 0x00469990
void PublishToRobloxVerb::doIt(RBX::IDataState* dataState)
{
	RobloxDocManager::Instance().getPlayDoc()->autoSave(true);

	RBX::Visit* pVisit = RBX::ServiceProvider::find<RBX::Visit>(m_pDataModel);
	if (!pVisit || pVisit->getUploadUrl().empty())
		throw RBX::runtime_error("Cannot publish without a visit script!");

	publishingMutex.lock();
	if (m_bIsPublishInProcess)
	{
		publishingMutex.unlock();
		return;
	}
	m_bIsPublishInProcess = true;
	publishingMutex.unlock();

	bool isError;
	QString errorTitle;
	QString errorText;
	UpdateUIManager::Instance().waitForLongProcess(
		"Publishing",
		boost::bind(&PublishToRobloxVerb::save, this, RBX::ContentId(pVisit->getUploadUrl()), &isError, &errorTitle, &errorText));

	if (isError)
	{
		QMessageBox::critical(m_pMainWindow, errorTitle, errorText);
		throw RBX::runtime_error(qPrintable(QString(errorText)));
	}

	if (FFlag::StudioPublishSaveSeparation && !RobloxDocManager::Instance().getPlayDoc()->isLocalDoc())
		m_pDataModel->setDirty(false);
}

bool PublishToRobloxVerb::isEnabled() const
{
	return (!m_bIsPublishInProcess && m_pDataModel && RBX::ServiceProvider::find<RBX::Visit>(m_pDataModel) && RBX::DataModel::canSave(m_pDataModel));
}

// The web site answers a refused upload with {title:...,error:...}; both reach the caller's message box.
// STUB: STUDIO 0x00469d60
void PublishToRobloxVerb::save(RBX::ContentId contentID,bool* outError,QString* outErrorTitle,QString* outErrorText)
{
	RBXASSERT(outError);
	RBXASSERT(outErrorTitle);
	RBXASSERT(outErrorText);

	*outError = true;
	*outErrorTitle = "Failed to Publish";
	*outErrorText = "Failed to publish place!";

	try
	{
		m_pDataModel->save(contentID);
		*outError = false;
	}
	catch (RBX::DataModel::SerializationException& e)
	{
		m_bIsPublishInProcess = false;

		QString message(e.what());
		if (!message.startsWith("{") && !message.endsWith("}"))
			throw;

		if (message.startsWith("{"))
			message = message.right(message.length() - 1);
		if (message.endsWith("}"))
			message = message.left(message.length() - 1);
		message = message.replace('"', "");

		QMap<QString, QString> values;
		const QStringList pairs = message.split(",");
		for (int i = 0; i < pairs.size(); ++i)
		{
			const QStringList pair = pairs[i].split(":");
			if (pair.size() == 2)
				values[pair[0]] = pair[1];
		}

		if (!values.contains("error") || !values.contains("title"))
			throw;

		*outErrorTitle = values["title"];
		*outErrorText = values["error"];
	}
	catch (...)
	{
		m_bIsPublishInProcess = false;
		throw;
	}
}

// STUB: STUDIO 0x00469550
void RecordToggleVerb::recordingNotSupported()
{
	QtUtilities::RBXMessageBox messageBox;
	messageBox.setText("Video recording doesn't support OpenGL mode yet,\nplease visit http://www.roblox.com/drivers for more information.");
	messageBox.setStandardButtons(QMessageBox::Ok);
	messageBox.setDefaultButton(QMessageBox::Ok);
	messageBox.exec();

	m_bIsBusy = false;
	UpdateUIManager::Instance().updateToolBars();
}
