/* RobloxStudio/RobloxApplicationManager.cpp -- October 2013, from STUDIO 0x00443a70-0x00443e5f. The whole
   class is one QSharedMemory (static at 0x00fa962c) holding {studio, player} instance counts, plus starting
   another Studio process. 2016's child-process handler and local server do not exist yet. */

#include "stdafx.h"
#include "RobloxApplicationManager.h"

#include <QCoreApplication>
#include <QStringList>

#include "AuthenticationHelper.h"
#include "RobloxCookieJar.h"
#include "RobloxMainWindow.h"
#include "RobloxNetworkAccessManager.h"
#include "SharedLauncher.h"
#include "UpdateUIManager.h"

// STUB: STUDIO 0x00443b00
RobloxApplicationManager& RobloxApplicationManager::instance()
{
	static RobloxApplicationManager instance;
	return instance;
}

// STUB: STUDIO 0x00443a70
RobloxApplicationManager::RobloxApplicationManager()
{
	sharedMemory.setKey("QT_ROBLOX_STUDIO");
}

// 2013 also saves the application state and the cookies first (0x0045d6e0, RobloxCookieJar 0x004bda10).
// STUB: STUDIO 0x00443b70
bool RobloxApplicationManager::createNewStudioInstance(const QString& script, const QString& fileLocation, bool isTestMode, bool isAvatarMode)
{
	UpdateUIManager::Instance().getMainWindow().saveApplicationStates();

	QStringList args;
	args << SharedLauncher::IDEArgument;
	composeArgList(args, script, fileLocation, isTestMode, isAvatarMode);
	return QProcess::startDetached(QCoreApplication::applicationFilePath(), args);
}

// FUNCTION: STUDIO 0x00443c90
int RobloxApplicationManager::getApplicationCount()
{
	SharedData data;
	if (!sharedMemory.lock())
		return 0;

	SharedData* shared = (SharedData*)sharedMemory.data();
	if (!shared)
	{
		sharedMemory.unlock();
		return 0;
	}
	data = *shared;
	sharedMemory.unlock();
	return data.numStudioApplications;
}

// STUB: STUDIO 0x00443ce0
void RobloxApplicationManager::registerApplication()
{
	sharedMemory.attach();
	sharedMemory.create(sizeof(SharedData));
	if (sharedMemory.lock())
	{
		SharedData data;
		data.numStudioApplications = 0;
		data.numPlayerApplications = 0;
		SharedData* shared = (SharedData*)sharedMemory.data();
		if (shared)
		{
			data = *shared;
			++data.numStudioApplications;
			*shared = data;
		}
		sharedMemory.unlock();
	}
}

// STUB: STUDIO 0x00443d40
void RobloxApplicationManager::composeArgList(QStringList& argsContainer, const QString& script, const QString& fileLocation, bool isTestMode, bool isAvatarMode)
{
	if (!script.isEmpty())
		argsContainer << SharedLauncher::ScriptArgument << script;
	if (!fileLocation.isEmpty())
		argsContainer << SharedLauncher::FileLocationArgument << fileLocation;
	if (isTestMode)
		argsContainer << SharedLauncher::TestModeArgument;
	if (isAvatarMode)
		argsContainer << SharedLauncher::AvatarModeArgument;
}
