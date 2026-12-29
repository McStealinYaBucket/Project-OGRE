/* RobloxStudio/RobloxApplicationManager.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxApplicationManager.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

// Qt Headers
#include <QSharedMemory>
#include <QProcess>
#include <QObject>
#include <QPointer>

class QString;
class QStringList;

class RobloxApplicationManager
{
public:

	static RobloxApplicationManager& instance();
	
	// launches a new process
	bool createNewStudioInstance(
        const QString&  script = QString::null, 
        const QString&  fileLocation = QString::null,
        bool            isTestMode = false,
        bool            isAvatarMode = false);
	
	// Increment/decrement counters for application types
	void registerApplication();

	int getApplicationCount();

private:
	struct SharedData
	{
		int numStudioApplications;
		int numPlayerApplications;
	};
	RobloxApplicationManager();

	void composeArgList(
        QStringList&    argsContainer, 
        const QString&  script, 
        const QString&  fileLocation,
        bool            isTestMode,
        bool            isAvatarMode );

	QSharedMemory sharedMemory;
};

