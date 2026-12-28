/* RobloxStudio/RbxContent.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RbxContent.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

// Standard C/C++ Headers
#include <sstream>

// Qt Headers
#include <QObject>

// Required for Publish Selection to Roblox
class RbxContent : public QObject
{
	Q_OBJECT
	
public:
	RbxContent(QObject *parent);
	std::stringstream data;
    
public Q_SLOTS:
    QString Upload(const QString &url);
	
};

