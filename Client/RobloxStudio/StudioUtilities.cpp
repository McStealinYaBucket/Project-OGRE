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

	void executeURLScript(boost::shared_ptr<RBX::DataModel> pDataModel, std::string urlScript)
	{
	STUB(0x7d000118);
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

    



























	void insertModel(boost::shared_ptr<RBX::DataModel> pDataModel, QString fileName, bool insertInto)
	{
	STUB(0x7d000112);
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

	QString getDebugInfoFile(const QString& fileName, const QString& debuggerFileExt)
	{
	STUB(0x7d000111);
	return QString();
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
