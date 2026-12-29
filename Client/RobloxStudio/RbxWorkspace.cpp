/* RobloxStudio/RbxWorkspace.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RbxWorkspace.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "RbxWorkspace.h"

// Qt Headers
#include <QMessageBox>
#include <QDrag>
#include <QMimeData>
#include <QUrl>
#include <QDir>
#include <QDesktopServices>
#include <QStringList>
#include <QWebPage>

// Roblox Headers
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Commands.h"
#include "v8datamodel/ContentProvider.h"
#include "v8datamodel/Tool.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameBasicSettings.h"
//- #include "V8DataModel/PartOperationAsset.h"
#include "v8datamodel/PlayerGui.h"
#include "v8datamodel/VehicleSeat.h"
#include "v8datamodel/KeyframeSequence.h"
#include "v8datamodel/KeyframeSequenceProvider.h"
//- #include "V8DataModel/NonReplicatedCSGDictionaryService.h"
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "v8xml/XmlSerializer.h"
#include "v8xml/Serializer.h"
#include "v8xml/SerializerBinary.h"
#include "v8xml/WebParser.h"
#include "v8xml/TextXmlParser.h"
#include "v8xml/SerializerV2.h"
#include "V8DataModel/RunService.h"
#include "Network/Client.h"
#include "Network/Players.h"
#include "Network/api.h"
#include "V8DataModel/Script.h"
#include "util/FileSystem.h"
//- #include "util/HttpAsync.h"

// Roblox Studio Headers
#include "RbxContent.h"
#include "RobloxMainWindow.h"
#include "RobloxPluginHost.h"
#include "RobloxToolBox.h"
#include "AuthenticationHelper.h"
#include "UpdateUIManager.h"
#include "RobloxGameExplorer.h"
#include "RobloxSettings.h"
#include "StudioUtilities.h"
#include "UpdateUIManager.h"
#include "RobloxStudioVerbs.h"
#include "RobloxIDEDoc.h"
#include "RobloxDocManager.h"
#include "RobloxWebDoc.h"
#include "WebDialog.h"
#include "CommonInsertWidget.h"
#include "RobloxView.h"

#include "Util/RobloxGoogleAnalytics.h"
#include "QtUtilities.h"
#include "V8DataModel/CoreGuiService.h"

// Publish Selection to Roblox
bool RbxWorkspace::isScriptAssetUploadEnabled = false;
bool RbxWorkspace::isAnimationAssetUploadEnabled = false;
bool RbxWorkspace::isImageModelAssetUploadEnabled = false;

FASTFLAG(GoogleAnalyticsTrackingEnabled)
FASTFLAG(StudioCSGAssets)

FASTFLAGVARIABLE(StudioEnableGameAnimationsTab, false)
FASTFLAGVARIABLE(StudioRecordToolboxInsert, true)
FASTFLAGVARIABLE(StudioRemoveInsertEvent, false)
FASTFLAGVARIABLE(StudioExposeSessionID, true)

FASTINTVARIABLE(StudioPartSizeCameraDistRatio, 30)

//enable this code for mac when we have the video recording capability available
#ifdef Q_WS_WIN32
static const std::string sVideoTitlePrefix("<media:title type=\"plain\">");
static const std::string sVideoTitlePostfix("</media:title>");

class UploadVideoThread : public QThread
{
public:
	UploadVideoThread(boost::shared_ptr<RBX::DataModel> pDataModel, const std::string &videoFileName, const std::string &youtubeToken, 
					  const std::string &videoTitle, const std::string &videoSEOInfo, bool siteSEO);

	~UploadVideoThread();

	virtual void run();

private:
	boost::shared_ptr<RBX::DataModel> m_pDataModel;

	std::string m_videoFileName;
	std::string m_youtubeToken;
	std::string m_videoTitle;
	std::string m_videoSEOInfo;
	
	bool m_bSiteSEO;
};

class VideoUploadStatus
{
public:
	VideoUploadStatus()
	{	StudioUtilities::setVideoUploading(true); }

	~VideoUploadStatus()
	{	StudioUtilities::setVideoUploading(false); }
};
#endif

RbxWorkspace::RbxWorkspace( QObject *parent, RBX::DataModel *dm ) 
: QObject(parent)
, m_pDataModel(dm)
, m_pParent(parent)
, m_screenShotInProgressMsgBox(NULL)
{
	m_pContent = new RbxContent(this);
}

RbxWorkspace::~RbxWorkspace()
{
	delete m_pContent;
}

// Publish To Roblox
bool RbxWorkspace::SaveUrl(const QString &saveUrl)
{
	STUB(0x7d0000c3);
	return bool();
}

// STUB: STUDIO 0x00425d40
bool RbxWorkspace::Save()
{
	if (!AuthenticationHelper::Instance().verifyUserAndAuthenticate() || 
		!AuthenticationHelper::validateMachine())
		return false;

	try 
	{
		RobloxIDEDoc* pIDEDoc = RobloxDocManager::Instance().getPlayDoc();
		if (!pIDEDoc)
			return false;

		RBX::Verb* pVerb = pIDEDoc->getVerb("PublishToRobloxVerb");
		PublishToRobloxVerb* pPublishVerb = dynamic_cast<PublishToRobloxVerb*>(pVerb);

		if (!pPublishVerb)
			return false;

		pPublishVerb->doIt(pIDEDoc->getDataModel());

		return true;
	}
	catch (std::exception&)
	{
		RobloxMainWindow::sendCounterEvent("QTStudioPublishSaveFailure", false);

        if (FFlag::GoogleAnalyticsTrackingEnabled)
		{
			RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ERROR, "StudioPublishSaveFailure");
		}

		return false;
	}
}

#ifdef ENABLE_EDIT_PLACE_IN_STUDIO
// To start edit of a place
bool RbxWorkspace::StartGame(const QString &ticket, const QString &url, const QString &script)
{
	static int errorCount = 0;
	Hide();
	bool result = UpdateUIManager::Instance().getMainWindow().handleFileOpen("", IRobloxDoc::IDE, script);
	if (result)
	{
		errorCount = 0;
		Close();
	}
	else
	{
		Show();
		errorCount++;
		QMessageBox::critical(
			NULL, 
			tr("ROBLOX Studio"), 
			errorCount <= 2 ? 
				tr("There was a problem opening your place.  Please try again.")
				: tr("Oh no!  It seems we're still unable to open this place.  Please restart your application and try again.  If you continue to encounter this error, please contact customer service.")
			);
	}
	return result;
}
#endif

void RbxWorkspace::InstallPlugin(int assetId, int assetVersion)
{
	QString url = QString("%1/asset/?id=%2").arg(RobloxSettings::getBaseURL()).arg(assetId);
	RBX::Http http(qPrintable(url));
	boost::function<void(bool)> completionCallback = 
		boost::bind(&RbxWorkspace::pluginInstallCompleteHelper, 
			boost::weak_ptr<RbxWorkspace>(shared_from_this()), _1, assetId);
	http.get(boost::bind(RobloxPluginHost::processInstallPluginFromWebsite,
		assetId, assetVersion, _1, _2, completionCallback));
}

QString RbxWorkspace::GetInstalledPlugins()
{
	return RobloxPluginHost::getPluginMetadataJson();
}

void RbxWorkspace::pluginInstallCompleteHelper(weak_ptr<RbxWorkspace> weakWorkspace, bool succeeded, int assetId)
{
	if (shared_ptr<RbxWorkspace> workspace = weakWorkspace.lock())
	{
		Q_EMIT workspace->PluginInstallComplete(succeeded, assetId);
	}
}

void RbxWorkspace::SetPluginEnabled(int assetId, bool enabled)
{
	RobloxPluginHost::setPluginEnabled(assetId, enabled);
}

void RbxWorkspace::UninstallPlugin(int assetId)
{
	RobloxPluginHost::uninstallPlugin(assetId);
}

// Publish Selection To Roblox
QObject* RbxWorkspace::WriteSelection()
{
	STUB(0x7d0000c2);
	return 0;
}

void RbxWorkspace::writeToStream(const XmlElement* root, std::ostream& stream)
{
	TextXmlWriter machine(stream);
	machine.serialize(root);
}

// Do not confuse the DataModel Workspace with the RbxWorkspace. We are using RbxWorkspace as a Javascript Bridge Object
RBX::Workspace* RbxWorkspace::getWorkspace() const
{
	return m_pDataModel ? m_pDataModel->getWorkspace() : NULL;
}

std::auto_ptr<XmlElement> RbxWorkspace::writeSelectionToXml()
{
	STUB(0x7d0000c1);
	return std::auto_ptr<XmlElement>();
}

QString RbxWorkspace::GetStudioSessionID()
{
	return QString("");
}

// STUB: STUDIO 0x00426500
bool RbxWorkspace::Insert(const QString& urlQStr)
{	
	try
	{
		if (!m_pDataModel)
			throw std::runtime_error("Can't insert at this time");	
				
		QByteArray ba = urlQStr.toLocal8Bit();
		const char *url = ba.data();
		
		bool success = RBX::Http::trustCheck(url);
		std::string urlString = urlQStr.toStdString();
				
        if (FFlag::GoogleAnalyticsTrackingEnabled)
        {
            // Get the assetID from the url and use it as the event label.
            QString url(urlString.c_str());
            QStringList urlSplit = url.split("?id=");
            if (!urlSplit.empty())
            {
                QString assetID = urlSplit.last();
				RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ACTION, "Insert", assetID.toStdString().c_str());
            }
        }

		insert(RBX::ContentId(urlString), false);

		RobloxMainWindow::sendCounterEvent("StudioWorkspaceInsertCounter", false);
	}
	catch (std::exception const& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
		return false;
	}
	return true;
}

// InsertInto:	TREE_VIEW, SUPPRESS_PROMPTS
// Insert:      3D_VIEW, ALLOW_PROMPTS

// STUB: STUDIO 0x00426880
void RbxWorkspace::insert(std::istream& stream, bool insertInto)
{
	if (!m_pDataModel)
		throw std::runtime_error("Can't insert at this time");

	RBX::Instances instances;
	{
		TextXmlParser machine(stream.rdbuf());
		std::auto_ptr<XmlElement> root = machine.parse();

		SerializerV2 serializer;
		serializer.loadInstancesFromText(root.get(), instances);
	}

	{
		RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);
		if (RBX::Network::Client::clientIsPresent(m_pDataModel))
			return;
	}

	RBX::PromptMode promptMode = RBX::SUPPRESS_PROMPTS;
	if (!insertInto && instances.size() == 1 && RBX::Instance::fastDynamicCast<RBX::Tool>(instances[0].get()))
	{
		if (QMessageBox::question(&UpdateUIManager::Instance().getMainWindow(), "Insert Tool",
			"Put this tool into the starter pack (otherwise drop into the 3d view)?",
			QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes)
			promptMode = RBX::PUT_TOOL_IN_STARTERPACK;
	}

	RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);

	shared_ptr<RBX::Workspace> spWorkspace = shared_from(m_pDataModel->getWorkspace());
	if (!spWorkspace)
		throw std::runtime_error("Can't insert at this time");

	RBX::Selection* sel = RBX::ServiceProvider::create<RBX::Selection>(spWorkspace.get());

	try
	{
		RBX::Instance* requestedParent = (insertInto && sel->size() == 1) ? sel->front().get() : spWorkspace.get();
		spWorkspace->insertInstances(instances, requestedParent, insertInto ? RBX::INSERT_TO_TREE : RBX::INSERT_TO_3D_VIEW, promptMode);

		if (RBX::shared_from(RBX::ServiceProvider::create<RBX::RunService>(m_pDataModel))->getRunState() == RBX::RS_STOPPED)
			sel->setSelection(instances.begin(), instances.end());
	}
	catch (...)
	{
		std::for_each(instances.begin(), instances.end(), boost::bind(&RBX::Instance::setParent, _1, (RBX::Instance*) NULL));
		throw;
	}
}

// STUB: STUDIO 0x00426ca0
void RbxWorkspace::insert(RBX::ContentId contentId, bool insertInto)
{
	std::auto_ptr<std::istream> stream = RBX::ServiceProvider::create<RBX::ContentProvider>(m_pDataModel)->getContent(contentId);
	insert(*stream, insertInto);
}

#ifdef ENABLE_DRAG_DROP_TOOLBOX
// STUB: STUDIO 0x00426d90
bool RbxWorkspace::StartDrag(const QString& urlQStr)
{
	try
	{
		if (!m_pDataModel)
			throw std::runtime_error("Can't insert at this time");	
				
		bool success = RBX::Http::trustCheck(urlQStr.toLocal8Bit().data());
		if(success)
		{
			QDrag *pDrag = new QDrag(qobject_cast<QWidget*>(m_pParent));
			QMimeData *pMimeData = new QMimeData;
			
			QList<QUrl> listUrl;
			listUrl << urlQStr;
			
			pMimeData->setUrls(listUrl);
			pDrag->setMimeData(pMimeData);
			
			QPixmap pixMap(1, 1);
			pDrag->setPixmap(pixMap);
			
#ifdef Q_WS_MAC
			pDrag->exec();	
#else
			pDrag->exec(Qt::CopyAction);
#endif
			pDrag->deleteLater();
		}	
		
	}
	catch (std::exception const& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
		return false;
	}
	
	return true;
	
}
#endif

bool RbxWorkspace::OpenRecentFile(const QString &recentFileName)
{
	return UpdateUIManager::Instance().getMainWindow().openRecentFile(recentFileName);
}



// STUB: STUDIO 0x00427050
bool RbxWorkspace::OpenPicFolder()
{
	QString path = RBX::FileSystem::getUserDirectory(true, RBX::DirPicture, NULL).c_str();
	QDir dir(path);
	if (!dir.exists())
		dir.mkpath(path);

	QDesktopServices::openUrl(QUrl::fromLocalFile(path));
	return true;
}

// STUB: STUDIO 0x00427150
void RbxWorkspace::PostImage(bool doPost, int postSetting, const QString &fileName, const QString &seoStr)
{
	RBX::GameSettings::singleton().setPostImageSetting((RBX::GameSettings::UploadSetting)postSetting);
	if (doPost)
		ScreenshotVerb::DoPostImage(shared_from(m_pDataModel), fileName, seoStr);
}

#ifdef Q_WS_WIN32
// STUB: STUDIO 0x004271a0
bool RbxWorkspace::OpenVideoFolder()
{
	QString path = RBX::FileSystem::getUserDirectory(true, RBX::DirVideo, NULL).c_str();
	QDir dir(path);
	if (!dir.exists())
		dir.mkpath(path);

	QDesktopServices::openUrl(QUrl::fromLocalFile(path));
	return true;
}

void RbxWorkspace::UploadVideo(const QString &token, bool doPost, int postSetting, const QString &title) 
{
	RBX::GameBasicSettings::singleton().setUploadVideoSetting((RBX::GameSettings::UploadSetting)postSetting);
	if (doPost != 1)
		return;









































































































	RBXASSERT(m_pDataModel);
	RBXASSERT(!StudioUtilities::isVideoUploading());
	
	std::string fileName(StudioUtilities::getVideoFileName());
	RBXASSERT(!fileName.empty());

	//get video title
	std::string videoTitle("");
	if (title.isEmpty())
		videoTitle = "ROBLOX ROCKS!";
	else
		videoTitle= title.toStdString();	
	
	//get SEO information
	std::string videoSEOInfo("");
	bool siteSEO(false);

	if (m_pDataModel->isVideoSEOInfoSet())
	{
		videoSEOInfo = m_pDataModel->getVideoSEOInfo();
		siteSEO = true;
	}
	else
	{
		siteSEO = false;

		int placeId = m_pDataModel->getPlaceID();
		if (placeId > 0) 
		{
			QString str(QString("To play this game, please visit: http://www.roblox.com/item.aspx?id=%1&amp;rbx_source=youtube&amp;rbx_medium=uservideo").arg(placeId));
			videoSEOInfo = str.toStdString();
		} 
	}

	// thread will be destroyed once the upload is over
	UploadVideoThread *pUploadVideoThread = new UploadVideoThread(RBX::shared_from(m_pDataModel), fileName, token.toStdString(), videoTitle, videoSEOInfo, siteSEO);
	pUploadVideoThread->start();
}

UploadVideoThread::UploadVideoThread(boost::shared_ptr<RBX::DataModel> pDataModel, const std::string &videoFileName, const std::string &youtubeToken, 
								 const std::string &videoTitle, const std::string &videoSEOInfo, bool siteSEO)
: QThread(&UpdateUIManager::Instance().getMainWindow())
, m_pDataModel(pDataModel)
, m_videoFileName(videoFileName)
, m_youtubeToken(youtubeToken)
, m_videoTitle(videoTitle)
, m_videoSEOInfo(videoSEOInfo)
, m_bSiteSEO(siteSEO)
{
	connect(this, SIGNAL(finished()), this, SLOT(deleteLater()));
}

UploadVideoThread::~UploadVideoThread()
{
	//RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO,  "UploadVideoThread::~UploadVideoThread");
}

void UploadVideoThread::run()
{
	STUB(0x7d0000bb);
}
#endif
bool RbxWorkspace::TakeThumbnail(QString selector)
{
	m_selectorForFileUpload = selector;
	if (m_screenShotInProgressMsgBox)
		return false;

	// Hide the current web dialog
	Hide();

	// Pop up a message box that they can click OK on to take a photo
	QMessageBox* msgBox = new QMessageBox();
	msgBox->setAttribute( Qt::WA_DeleteOnClose );
	msgBox->setStandardButtons( QMessageBox::Ok );
	msgBox->setWindowTitle( tr("Take Snapshot") );
	msgBox->setIconPixmap(QPixmap(":/16x16/images/Studio 2.0 icons/16x16/picture-icon.png"));
	msgBox->setWindowFlags(Qt::WindowStaysOnTopHint | Qt::Dialog | Qt::CustomizeWindowHint | Qt::WindowTitleHint);
	msgBox->setText("<p align='center'>Press OK when you've positioned the camera, and are ready to take a snapshot.</p>");
	msgBox->setModal( false );
	msgBox->show(); // Has to be before moving of msg box or we get wrong dimensions

	// Position the message box
	RobloxMainWindow& mainWindow = UpdateUIManager::Instance().getMainWindow();
	float winHeight = mainWindow.height();
	winHeight /= 1.3f;
	float winWidth = mainWindow.width();
	winWidth = winWidth - msgBox->frameGeometry().width();
	winWidth /= 2.0f;
	msgBox->move(winWidth, winHeight);

	// On OK Click, handle the thumbnail
	connect(msgBox, SIGNAL(buttonClicked(QAbstractButton*)), this, SLOT(handleTakeThumbnail(QAbstractButton*)));

	return true;
}
void RbxWorkspace::onScreenShotFinished_MT(QString fileName)
{
	WebDialog* pWebDialog = dynamic_cast<WebDialog*>(m_pParent);

	// Delete our processing dialog
	if (m_screenShotInProgressMsgBox)
	{
		m_screenShotInProgressMsgBox->hide();
		m_screenShotInProgressMsgBox->deleteLater();
		m_screenShotInProgressMsgBox = NULL;
	}

	// Re-show the web page
	Show();

	// Add the file to the page's input
	pWebDialog->getWebPage()->setUploadFile(m_selectorForFileUpload, fileName);

	// Tell the page we've added the thumb
	QImage image(fileName);
	Q_EMIT thumbnailTaken(image.width(), image.height());
}
void RbxWorkspace::onScreenshotFinished(const std::string &fileName)
{	
	// Re-enable other handling of screenshots 
	RobloxIDEDoc* pIDEDoc = RobloxDocManager::Instance().getPlayDoc();
	ScreenshotVerb* pVerb = dynamic_cast<ScreenshotVerb*>(pIDEDoc->getVerb("Screenshot"));
	shared_ptr<RBX::DataModel> pDataModel = shared_from(pIDEDoc->getDataModel());
	pDataModel->screenshotReadySignal.disconnectAll();
	pVerb->reconnectScreenshotSignal();

	QString qFileName = QString::fromStdString(fileName);
















































































































	// Switch it to the main thread
	if (QThread::currentThread() != qApp->thread())
	{	
		QMetaObject::invokeMethod(
            this,
            "onScreenShotFinished_MT",
            Qt::QueuedConnection,
            Q_ARG(QString, qFileName));
		return;
	}
	else
	{
		RBXASSERT(0);// Should never be here, but if so, handle it
		onScreenShotFinished_MT(qFileName);	
	}
}
void RbxWorkspace::handleTakeThumbnail(QAbstractButton*)
{
	RobloxIDEDoc* pIDEDoc = RobloxDocManager::Instance().getPlayDoc();
	if (!pIDEDoc)
		return;

	// Disabling other handling of screenshots
	shared_ptr<RBX::DataModel> pDataModel = shared_from(pIDEDoc->getDataModel());
	pDataModel->screenshotReadySignal.disconnectAll();
	pDataModel->screenshotReadySignal.connect(boost::bind(&RbxWorkspace::onScreenshotFinished, this, _1));
	pDataModel->submitTask( boost::bind(&RBX::DataModel::TakeScreenshotTask, weak_ptr<RBX::DataModel>(pDataModel)), RBX::DataModelJob::Write );

	// Give them a processing dialog
	m_screenShotInProgressMsgBox = new QMessageBox(&UpdateUIManager::Instance().getMainWindow());
	m_screenShotInProgressMsgBox->setAttribute( Qt::WA_DeleteOnClose ); 
	m_screenShotInProgressMsgBox->setStandardButtons( QMessageBox::NoButton );
	m_screenShotInProgressMsgBox->setWindowTitle( tr("Processing...") );
	m_screenShotInProgressMsgBox->setText( tr("Snapshot in progress...") );
	m_screenShotInProgressMsgBox->setWindowModality(Qt::NonModal);
	m_screenShotInProgressMsgBox->show();
}

void RbxWorkspace::OpenUniverse(int universeId)
{
	STUB(0x7d0000ba);
}

void RbxWorkspace::PublishAsNewUniverse()
{
	STUB(0x7d0000b9);
}

void RbxWorkspace::PublishAsNewGroupUniverse(int groupId)
{
	STUB(0x7d0000b8);
}

void RbxWorkspace::PublishToUniverse(int universeId)
{
	STUB(0x7d0000b7);
}

void RbxWorkspace::ImportAsset(int assetId)
{
	STUB(0x7d0000b6);
}

QString RbxWorkspace::GetGameAnimations(int universeId)
{
	STUB(0x7d0000b5);
	return QString();
}