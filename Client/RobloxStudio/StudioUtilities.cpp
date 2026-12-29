/* RobloxStudio/StudioUtilities.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * StudioUtilities.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "StudioUtilities.h"

// Qt Headers
#include <QNetworkInterface>
#include <QFile>
#include <QFileInfo>
#include <QDir>

// 3rd Party Headers
#include "boost/iostreams/copy.hpp"

// Roblox Headers
#include "network/api.h"
#include "V8DataModel/Script.h"
#include "V8DataModel/ScriptContext.h"
#include "util/FileSystem.h"
#include "util/Hash.h"
#include "util/RobloxGoogleAnalytics.h"
#include "V8DataModel/RunService.h"
//- #include "util/Statistics.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/ContentProvider.h"
#include "v8datamodel/ChangeHistory.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Tool.h"
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"
#include "v8datamodel/Visit.h"
#include "v8xml/Serializer.h"
#include "v8xml/XmlSerializer.h"
#include "reflection/Type.h"
#include "Client.h"
#include "ClientReplicator.h"
#include "Network/Players.h"
#include "Marker.h"

// Roblox Studio Headers
#include "QtUtilities.h"
#include "RobloxMainWindow.h"
#include "UpdateUIManager.h"
#include "V8DataModel/Selection.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/TextXmlParser.h"
#include "security/SecurityContext.h"
#include <QMessageBox>
#include <algorithm>
#include <fstream>
#include <sstream>
#include "MobileDevelopmentDeployer.h"
#include "RobloxUser.h"
#include "RobloxDocManager.h"
#include "RobloxIDEDoc.h"
#include "RobloxGameExplorer.h"
#include "RobloxSettings.h"
#include "Network/Client.h"

DYNAMIC_FASTFLAG(MaterialPropertiesEnabled)
DYNAMIC_FASTFLAG(CloudEditGARespectsThrottling)
FASTFLAGVARIABLE(TeamCreateOptimizeRemoteSelection, false)

static const char* kCloudEditScriptUrlPrefix = "CloudEditPlace:";

namespace StudioUtilities
{
	static bool sIsVideoUploading = false;
	static std::string sVideoFileName("");
    static bool IsAvatarMode = false;
    static bool IsTestMode = false;
    static rbx::atomic<int> sNumScreenShotUploads;
    static bool IsFirstTimeOpeningStudio = false;

    bool isFirstTimeOpeningStudio()
    {
        return IsFirstTimeOpeningStudio;
    }

    void setIsFirstTimeOpeningStudio(bool value)
    {
        IsFirstTimeOpeningStudio = value;
    }

	bool isConnectedToNetwork()
	{
		QList<QNetworkInterface> ifaces = QNetworkInterface::allInterfaces();
		bool result = false;

		for (int i = 0; i < ifaces.count(); i++)
		{
			QNetworkInterface iface = ifaces.at(i);
			if ( iface.flags().testFlag(QNetworkInterface::IsUp)
				 && !iface.flags().testFlag(QNetworkInterface::IsLoopBack) )
			{

			#ifdef _DEBUG
				// details of connection
				qDebug() << "name:" << iface.name() << endl
						<< "ip addresses:" << endl
						<< "mac:" << iface.hardwareAddress() << endl;
			#endif

				// this loop is important
				for (int j=0; j<iface.addressEntries().count(); j++)
				{
			#ifdef _DEBUG
					qDebug() << iface.addressEntries().at(j).ip().toString()
							<< " / " << iface.addressEntries().at(j).netmask().toString() << endl;
			#endif

					// we have an interface that is up, and has an ip address
					// therefore the link is present

					// we will only enable this check on first positive,
					// all later results are incorrect
					if (result == false)
						result = true;
				}
			}
		}
		return result;
	}
	
	bool isAvatarMode()
	{ return IsAvatarMode; }

    void setAvatarMode(bool isAvatarMode)
    { IsAvatarMode = isAvatarMode; }

    bool isTestMode()
	{ return IsTestMode; }

    void setTestMode(bool isTestMode)
    { IsTestMode = isTestMode; }
	
	void setScreenShotUploading(bool state)
	{ state ? ++sNumScreenShotUploads : --sNumScreenShotUploads; }

	bool isScreenShotUploading()
	{ return sNumScreenShotUploads > 0; }
	
	void setVideoUploading(bool state)
	{	sIsVideoUploading = state; }

	bool isVideoUploading()
	{	return sIsVideoUploading; }

	void setVideoFileName(const std::string &fileName)
	{	sVideoFileName = fileName; }

	std::string getVideoFileName()
	{	return sVideoFileName; }

	bool containsEditScript(const QString& url)
	{
		return url.contains("edit.ashx", Qt::CaseInsensitive);
	}

	bool containsJoinScript(const QString& url)
	{
		return url.contains("join.ashx", Qt::CaseInsensitive);
	}

	bool containsVisitScript(const QString& url)
	{
		return url.contains("visit.ashx", Qt::CaseInsensitive);
	}
    
    bool containsGameServerScript(const QString& url)
    {
        return url.contains("gameserver.ashx", Qt::CaseInsensitive);
    }

	std::string authenticate(std::string &domain, std::string &url, std::string &ticket)
	{
	STUB(0x7d00011b);
	return std::string();
}

	RBX::ProtectedString fetchAndValidateScript(RBX::DataModel* pDataModel, const std::string& urlScript)
	{
	STUB(0x7d00011a);
	return RBX::ProtectedString();
}

	void executeURLJoinScript(boost::shared_ptr<RBX::Game> pGame, std::string urlScript)
	{
	STUB(0x7d000119);
}

	// STUB: STUDIO 0x004871f0
	void executeURLScript(boost::shared_ptr<RBX::DataModel> pDataModel, std::string urlScript)
	{
		if (!pDataModel)
			return;

		RBX::Security::Impersonator impersonate(RBX::Security::CmdLine_);
		std::ostringstream unused;	// 2013 makes it and never writes to it

		if (!RBX::ContentProvider::isUrl(urlScript))
			return;

		std::string code;
		try
		{
			try
			{
				RBX::DataModel::LegacyLock lock(pDataModel, RBX::DataModelJob::Write);
				std::auto_ptr<std::istream> stream(
					RBX::ServiceProvider::create<RBX::ContentProvider>(pDataModel.get())->getContent(RBX::ContentId(urlScript.c_str())));
				std::stringstream buffer;
				buffer << stream->rdbuf();
				code = buffer.str();
			}
			catch (std::exception& e)
			{
				RBX::StandardOut::singleton()->printf(RBX::MESSAGE_ERROR, "ContentProvider while executing url script failed because %s", e.what());
			}

			try
			{
				code = RBX::ContentProvider::verifyScriptSignature(code.c_str(), true);
			}
			catch (std::exception& e)
			{
				RBX::StandardOut::singleton()->printf(RBX::MESSAGE_ERROR, "Script signature verification failed -- %s", e.what());
				return;
			}

			RBX::DataModel::LegacyLock lock(pDataModel, RBX::DataModelJob::Write);
			if (pDataModel->isClosed())
				return;

			shared_ptr<RBX::ScriptContext> context = RBX::shared_from(RBX::ServiceProvider::create<RBX::ScriptContext>(pDataModel.get()));
			if (context)
				context->executeInNewThread(RBX::Security::CmdLine_, RBX::ProtectedString::fromTrustedSource(code), "Start Game");
		}
		catch (std::exception& e)
		{
			const std::string script(code);
			const std::string message = RBX::format("executeURLScript() failed because %s.  %s", e.what(), script.substr(0, 64).c_str());
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, message.c_str());
		}
	}

	void reportCloudEditJoinEvent(const char* label)
	{
		{
			RBX::RobloxGoogleAnalytics::trackEventWithoutThrottling(GA_CATEGORY_STUDIO, "CloudEdit", label);
		}
	}

	static void notifyCloudEditConnectionClosed(const char* category, std::string message)
	{
		std::string label = RBX::format("Connection Closed: %s | %s", category, message.c_str());
		reportCloudEditJoinEvent(label.c_str());
		QMetaObject::invokeMethod(&(UpdateUIManager::Instance().getMainWindow()),
			"notifyCloudEditConnectionClosed",
			Qt::QueuedConnection);
	}

	static void updateCameraLocation(RBX::DataModel* dm)
	{
		if (RBX::Network::Player* p = RBX::Network::Players::findLocalPlayer(dm))
		{
			p->setCloudEditCameraCoordinateFrame(dm->getWorkspace()->getCamera()->getCameraCoordinateFrame());
		}
	}

	static void doUpdateSelection(shared_ptr<bool> debouncer, RBX::DataModel* dm)
	{
	STUB(0x7d000117);
}

	static void updateSelection(shared_ptr<bool> debouncer, RBX::DataModel* dm)
	{
		{
			doUpdateSelection(debouncer, dm);
		}
	}

	static void onConnectionAccepted(int placeId, std::string url, shared_ptr<RBX::Instance> replicator)
	{
	STUB(0x7d000116);
}

	void joinCloudEditSession(shared_ptr<RBX::Game> pGame, shared_ptr<EntityProperties> config)
	{
	STUB(0x7d000115);
}

	void startMobileDevelopmentDeployer()
	{
	STUB(0x7d000114);
}
    
    void stopMobileDevelopmentDeployer()
    {
	STUB(0x7d000113);
}

    



























	// STUB: STUDIO 0x004877b0
	void insertModel(QString fileName, bool insertInto, boost::shared_ptr<RBX::DataModel> pDataModel)
	{
		if (fileName.isEmpty())
			return;

		if (!pDataModel)
			throw std::runtime_error("Can't insert at this time");

		std::ifstream stream(fileName.toAscii(), std::ios_base::in | std::ios_base::binary);

		RBX::Instances instances;
		try
		{
			TextXmlParser machine(stream.rdbuf());
			std::auto_ptr<XmlElement> root(machine.parse());
			SerializerV2 serializer;
			serializer.loadInstancesFromText(root.get(), instances);

			{
				RBX::DataModel::LegacyLock lock(pDataModel, RBX::DataModelJob::Write);
				if (RBX::Network::Players::isNetworkClient(pDataModel.get()))
					return;
			}

			RBX::PromptMode promptMode = RBX::SUPPRESS_PROMPTS;
			if (!insertInto && instances.size() == 1 && dynamic_cast<RBX::Tool*>(instances[0].get()))
			{
				if (QMessageBox::question(
						&UpdateUIManager::Instance().getMainWindow(),
						"Insert Model",
						"Put this tool into the starter pack (otherwise drop into the 3d view)?",
						QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes)
					promptMode = RBX::PUT_TOOL_IN_STARTERPACK;
			}

			RBX::DataModel::LegacyLock lock(pDataModel, RBX::DataModelJob::Write);
			shared_ptr<RBX::Workspace> spWorkspace = RBX::shared_from(pDataModel ? pDataModel->getWorkspace() : NULL);
			if (!spWorkspace)
				throw std::runtime_error("Can't insert at this time");

			RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(spWorkspace.get());
			RBX::Instance* pRequestedParent = (insertInto && pSelection->size() == 1) ? pSelection->front().get() : spWorkspace.get();
			spWorkspace->insertInstances(
				instances,
				pRequestedParent,
				insertInto ? RBX::INSERT_TO_TREE : RBX::INSERT_TO_3D_VIEW,
				promptMode);

			shared_ptr<RBX::RunService> spRunService = RBX::shared_from(RBX::ServiceProvider::create<RBX::RunService>(pDataModel.get()));
			if (spRunService->getRunState() == RBX::RS_STOPPED)
				pSelection->setSelection(instances.begin(), instances.end());
		}
		catch (...)
		{
			std::for_each(instances.begin(), instances.end(), boost::bind(&RBX::Instance::setParent, _1, (RBX::Instance*)NULL));
			throw;
		}
	}

	void insertScript(boost::shared_ptr<RBX::DataModel> pDataModel, const QString &fileName)
	{
		shared_ptr<RBX::Workspace> spWorkspace = shared_from(pDataModel ? pDataModel->getWorkspace() : NULL);
		if(!pDataModel || !spWorkspace)
			throw std::runtime_error("Script cannot be inserted at this time");

		QFile file(fileName);
		if (!file.open(QFile::ReadOnly | QFile::Text)) 
			throw std::runtime_error("Script file cannot be opened");
		
		RBX::DataModel::LegacyLock lock(pDataModel, RBX::DataModelJob::Write);

		shared_ptr<RBX::Script> pScriptInstance = RBX::Creatable<RBX::Instance>::create<RBX::Script>();
		if (!pScriptInstance)
			throw std::runtime_error("Script instance cannot be created");
		
		// set file name as script instance name
		pScriptInstance->setName(QFileInfo(fileName).completeBaseName().toStdString());

		// read and set code from file into script instance
		QTextStream in(&file);
		pScriptInstance->setEmbeddedCode(RBX::ProtectedString::fromTrustedSource(in.readAll().toAscii().data()));

		// set appropriate parent
		RBX::Selection* pSelection = RBX::ServiceProvider::create<RBX::Selection>(spWorkspace.get());
		RBX::Instance*  pRequestedParent = (pSelection && pSelection->size() == 1) ? pSelection->front().get() : spWorkspace.get();
		pScriptInstance->setParent(pRequestedParent);

		// select the created script instance
		if (pSelection)
			pSelection->setSelection(pScriptInstance.get());
	}

	// The breakpoint file of a place: named by a hash of the place's path, in the user's debugger directory.
	// STUB: STUDIO 0x00488070
	QString getDebugInfoFile(const QString& fileName, const QString& debuggerFileExt)
	{
		QString debugFile;
		if (!fileName.isEmpty())
		{
			static QString debuggerDir(RBX::FileSystem::getUserDirectory(true, RBX::DirAppData, "debugger").c_str());
			const unsigned int hash = RBX::Hash::hash(QFileInfo(fileName).absoluteFilePath().toStdString());
			debugFile = debuggerDir;
			debugFile.append(QString::number(hash, 10));
			debugFile.append(".rdbg");
		}
		return debugFile;
	}

	bool checkNetworkAndUserAuthentication(bool openStartPage)
	{
		if (!StudioUtilities::isConnectedToNetwork())
		{
			// we don't have network connect
			UpdateUIManager::Instance().showErrorMessage(QObject::tr("Publish to Roblox"), QObject::tr("Feature not available in offline mode.\nPlease check internet connection and restart Roblox."));
			return false;
		}

		if (RobloxUser::singleton().getUserId() <= 0)
		{
			UpdateUIManager::Instance().showErrorMessage(QObject::tr("Log in required"), QObject::tr("You must log in to perform this action!"));
			if (openStartPage)
            {
				UpdateUIManager::Instance().getMainWindow().openStartPage(true, "showlogin=True");
				UpdateUIManager::Instance().getMainWindow().setFocus();
            }
			return false;
		}

		return true;
	}

	int translateKeyModifiers(Qt::KeyboardModifiers state, const QString &text)
	{
		// Convert modifier combos to a single integer.
		int result = 0;
		if ((state & Qt::ShiftModifier) && (text.size() == 0 || !text.at(0).isPrint() || text.at(0).isLetter() || text.at(0).isSpace()))
			result |= Qt::SHIFT;
		if (state & Qt::ControlModifier)
			result |= Qt::CTRL;
		if (state & Qt::MetaModifier)
			result |= Qt::META;
		if (state & Qt::AltModifier)
			result |= Qt::ALT;
		return result;
	}
}
