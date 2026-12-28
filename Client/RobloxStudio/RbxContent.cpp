/* RobloxStudio/RbxContent.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RbxContent.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "RbxContent.h"

// Roblox Headers
#include "util/Http.h"
#include "util/standardout.h"

#include "RobloxGameExplorer.h"
#include "UpdateUIManager.h"

FASTFLAG(StudioEnableGameAnimationsTab)

RbxContent::RbxContent( QObject *parent) 
: QObject(parent)
{
}

// Publish Selection To Roblox
QString RbxContent::Upload(const QString &urlQStr)
{
	STUB(0x7d00001f);
	return QString();
}


