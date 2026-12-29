/* RobloxStudio/RobloxBasicDoc.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxBasicDoc.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

#include <QIcon>

// Standard C/C++ Headers
#include <map>

// Roblox Studio Headers
#include "IRobloxDoc.h"

typedef std::map<QString, IExternalHandler*> HandlersMap;

class RobloxBasicDoc: public IRobloxDoc
{
public:
	virtual void addExternalHandler(IExternalHandler* extHandler);
	virtual void removeExternalHandler(const QString &handlerId);
	virtual IExternalHandler* getExternalHandler(const QString &handlerId);

	virtual bool isInitialized() { return m_bInitialized; }
	virtual bool isActive() { return m_bActive; }	// vtable+0x5c

	virtual bool handleDrop(const QString &fileName) { return true; }
	virtual bool doHandleAction(const QString& actionID, bool isChecked) { return false; }
#ifdef _WIN32 
	bool close() sealed; // do not override -- sealed is CLI, so at least we prevent it at compile time in Windows.
#else
	bool close(); // do not override
#endif

protected:
	RobloxBasicDoc();
	virtual ~RobloxBasicDoc();

	HandlersMap     m_handlersMap;
	bool            m_bInitialized;	// 0x10
	bool            m_bActive;		// 0x11

private:
	virtual bool doClose() = 0;
	bool handleAction(const QString &actionID, bool isChecked = true);

};
