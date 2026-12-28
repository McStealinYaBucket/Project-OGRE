/* RobloxStudio/RobloxUser.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxUser.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "RobloxUser.h"

// Roblox headers
#include "Rbx/debug.h"

// Roblox Studio headers
#include "RobloxCookieJar.h"
#include "RobloxNetworkAccessManager.h"
#include "RobloxNetworkReply.h"
#include "RobloxSettings.h"
#include "AuthenticationHelper.h"

#include "Util/RobloxGoogleAnalytics.h"
#include "V8DataModel/Stats.h"

RobloxUser& RobloxUser::singleton()
{
    static RobloxUser user;
	return user;
}

RobloxUser::RobloxUser()
	: m_webKitUserId(-1)
{
    connect(&AuthenticationHelper::Instance(), SIGNAL(authenticationChanged(bool)), this, SLOT(onAuthenticationChanged(bool)));
}

RobloxUser::~RobloxUser()
{
	m_webKitUserIDQuery.get();
}

void RobloxUser::init()
{
	if (m_webKitUserId == -1)
		getWebkitUserId();
}

// Keep this user up to sync on auth changes
void RobloxUser::onAuthenticationChanged(bool)
{
	m_webKitUserId = -1;
	getWebkitUserId();
}

//- void RobloxUser::currentUserReplied(RBX::HttpFuture future)
//- {
//- STUB(0x7d000074);
//- }

void RobloxUser::getWebkitUserId()
{
	STUB(0x7d000073);
}

int RobloxUser::getUserId()
{
	if(m_webKitUserId == -1)
	{
		// make sure we are authenticated before querying user id		
		AuthenticationHelper::Instance().waitForHttpAuthentication();
		if (!m_webKitUserIDQuery.valid())
			getWebkitUserId();		

		m_webKitUserIDQuery.get();
	}

	return m_webKitUserId;
}
