/* RobloxGoogleAnalytics.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
* RobloxGoogleAnalytics.cpp
* Copyright (c) 2013 ROBLOX Corp. All rights reserved.
*/
#include "stdafx.h"
#include "decomp.h"

#include "Util/RobloxGoogleAnalytics.h"

#include "Util/Guid.h"
#include "Util/Http.h"
//- #include "Util/Statistics.h"
#include "Util/Object.h"
#include "util/ThreadPool.h"
//- #include "util/Analytics.h"
#include "v8datamodel/GameBasicSettings.h"

#include "boost/scoped_ptr.hpp"

using namespace RBX;

FASTFLAGVARIABLE(GoogleAnalyticsTrackingEnabled, false)
DYNAMIC_LOGVARIABLE(GoogleAnalyticsTracking, 0)

DYNAMIC_FASTFLAGVARIABLE(RobloxAnalyticsTrackingEnabled, false)
DYNAMIC_FASTSTRINGVARIABLE(RobloxAnalyticsURL, "http://test.public.ecs.roblox.com/")

FASTFLAGVARIABLE(DebugAnalyticsForceLotteryWin, false)
FASTFLAGVARIABLE(SendStudioEventsWithStudioSID, true)

DYNAMIC_FASTFLAGVARIABLE(DebugAnalyticsSendUserId, true)

DYNAMIC_FASTFLAG(UseNewAnalyticsApi)

namespace
{
	static const int kNumberThreadPoolThreads = 16;

	static std::string googleAccountPropertyID;
	static std::string googleClientID;
	static std::string experimentString;
	static std::string robloxSessionKey;
	static bool canUseGA = false, canUserRobloxEvents = false;
	static bool initialized = false;
	static bool atteptedToUseBeforeInit = false;
  	static rbx::signal<void()> analyticTrackedSignalVar;

	static int analyticsUserID = 0, analyticsPlaceID = 0;

	static const char* robloxProductName = NULL;

	static ThreadPool* threadPool;

	static inline std::string googleCollectionParams(const std::string &hitType)
	{
		std::stringstream ss;
		ss
			<< "v=1"
			<< "&tid=" << googleAccountPropertyID
			<< "&cid=" << googleClientID
			<< "&t=" << hitType;

		if (DFFlag::DebugAnalyticsSendUserId && analyticsUserID > 0)
			 ss << "&userId=" << analyticsUserID;

		return ss.str();
	}

	static inline void httpHandler(std::string url, std::string params, bool isGet)
	{
	STUB(0x7d0001f2);
}

	static inline bool checkUsage()
	{
		if (!initialized)
		{
			return false;
		}

		RBXASSERT(threadPool);
		RBXASSERT(googleAccountPropertyID.length() > 0);
		RBXASSERT(googleClientID.length() > 0);
		return true;
	}

	static inline void postOrGet(const std::string& url, const std::stringstream& params, bool sync, bool isGet)
	{
	STUB(0x7d0001f1);
}
}

namespace RBX
{
namespace RobloxGoogleAnalytics
{
	bool isInitialized()
	{
		return initialized;
	}

    void lotteryInit(const std::string &accountPropertyID, size_t maxThreadScheduleSize, int lotteryThreshold,
		const char * productName /* = NULL */,
		int robloxAnalyticsLottery /* = -1 */,
		const std::string &sessionKey /* = "sessionID=" */)
    {
	STUB(0x7d0001f0);
}

	std::string generateClientID()
	{
		RBX::Guid guid;
		std::string clientGUID;
		guid.generateStandardGUID(clientGUID);

		// OS Generated GUIDs come in braced form ie "{f81d4fae-7dec-11d0-a765-00a0c91e6bf6}"
		// whereas RFC 4122 http://www.ietf.org/rfc/rfc4122.txt is non-braced.
		clientGUID.erase(std::find(clientGUID.begin(), clientGUID.end(), '{'));
		clientGUID.erase(std::find(clientGUID.begin(), clientGUID.end(), '}'));

		return clientGUID;
	}

	void init(const std::string &accountPropertyID, size_t maxThreadScheduleSize, const char* productName /* = NULL */)
	{
	STUB(0x7d0001ef);
}

	void setUserID(int id)
	{
		analyticsUserID = id;
	}

	void setPlaceID(int id)
	{
		analyticsPlaceID = id;
	}

	const std::string& getSessionId()
	{
	STUB(0x7d0001ee);
	static std::string value; return value;
}

	bool getCanUseAnalytics()
	{
	STUB(0x7d0001ed);
	return bool();
}

	void setCanUseAnalytics()
	{
	STUB(0x7d0001ec);
}

	void sendEventGA(const char* category,
		const char* action,
		const char* label,
		int value,
		bool sync)
	{
		std::stringstream params;
		params
			<< googleCollectionParams("event")
			<< "&ec=" << category
			<< "&ea=" << action
			<< "&ev=" << value
			<< "&el=" << label;

		postOrGet(kGoogleAnalyticsBaseURL, params, sync, false);
	}

	void sendEventRoblox(const char* category,
		const char* action,
		const char* label,
		int value,
		bool sync)
    {
	STUB(0x7d0001eb);
}

	void trackEvent(const char *category,
		const char *action,
		const char *label,
		int value,
		bool sync)
	{
	STUB(0x7d0001ea);
}

	void trackEventWithoutThrottling(const char* category,
                                     const char* action,
									 const char* label,
									 int value,
									 bool sync)
	{
	STUB(0x7d0001e9);
}

	void trackUserTiming(const char *category,
                         const char *variable,
                         int milliseconds,
                         const char *label,
                         bool sync)
	{
	STUB(0x7d0001e8);
}
    
    rbx::signal<void()>& analyticTrackedSignal()
    {
        return analyticTrackedSignalVar;
    }

	void setExperimentVariation(const std::string& name, int value)
	{
		std::stringstream s;
		s << "&experiment=" << name << "&variation=" << value;
		experimentString = s.str();
	}
    
} // RobloxGoogleAnalytics
} // RBX
