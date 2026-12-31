/* FriendService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/FriendService.h"
#include "Network/Players.h"
#include "V8Xml/WebParser.h"
#include "Util/Http.h"
#include "rbx/Log.h"
#include "Util/LuaWebService.h"
//- #include "v8datamodel/HttpRbxApiService.h"
#include "RbxFormat.h"
#include <sstream>
#include "V8DataModel/DataModel.h"
#include "V8DataModel/DataModelJob.h"
#include "reflection/enumconverter.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetCreateFriendRequestUrl(&FriendService::setCreateFriendRequestUrl, "SetCreateFriendRequestUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetDeleteFriendRequestUrl(&FriendService::setDeleteFriendRequestUrl, "SetDeleteFriendRequestUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetMakeFriendUrl(&FriendService::setMakeFriendUrl, "SetMakeFriendUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetBreakFriendUrl(&FriendService::setBreakFriendUrl, "SetBreakFriendUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetGetFriendsUrl(&FriendService::setGetFriendsUrl, "SetGetFriendsUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(bool)> func_SetEnabled(&FriendService::setEnable, "SetEnabled", "enable", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetFriendsOnlineUrl(&FriendService::setFriendsOnlineUrl, "SetFriendsOnlineUrl", "url", Security::LocalUser);
static Reflection::RemoteEventDesc<FriendService, void (int, int, RBX::FriendService::FriendEventType)> event_RemoteFriendEventSignal(&FriendService::friendEventReplicatingSignal, "RemoteFriendEventSignal", "userId", "userId", "event", Security::Roblox, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::BROADCAST);
static Reflection::RemoteEventDesc<FriendService, void (int, int, RBX::FriendService::FriendStatus)> event_RemoteFriendStatusSignal(&FriendService::friendStatusReplicatingSignal, "RemoteFriendStatusSignal", "userId", "userId", "status", Security::Roblox, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
}

namespace RBX
{

const char* const sFriendService = "FriendService";






// FUNCTION: PLAYER 0x006b2780
	// FUNCTION: STUDIO 0x00811480
	FriendService::FriendService()
		: enable(false)
	{
		setName("FriendService");
	}

// FUNCTION: PLAYER 0x006aaa10
// FUNCTION: STUDIO 0x00809860
void FriendService::setEnable(bool value)
{
	enable = value;
}
static int countNumberParams(const std::string& value)
{
	int count = 0;
	std::string::size_type pos = value.find("%d");
	while(pos != std::string::npos){
		count++;
		pos = value.find("%d", pos + 2);
	}
	return count;
}

void FriendService::processServiceSuccess(int maxFriends, std::string result, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction,			
									  boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d00009d);
}

void FriendService::processServiceError(std::string error, boost::function<void(std::string)> errorFunction)
{
	errorFunction( RBX::format("FriendService: Request Failed because %s", error.c_str()) );
}

void FriendService::getFriendsOnline(int maxFriends, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction) 
{
	STUB(0x7d00009c);
}

void FriendService::setFriendsOnlineUrl(std::string url)
{
	friendsOnlineUrl = url;
}

// FUNCTION: PLAYER 0x006aaa70
// FUNCTION: STUDIO 0x008098c0
void FriendService::setCreateFriendRequestUrl(std::string value)
{
	if(countNumberParams(value) != 2)
		throw std::runtime_error("CreateFriendRequestUrl requires 2 %%d parameters");

	createFriendRequestUrl = value;
}
// FUNCTION: PLAYER 0x006aab10
// FUNCTION: STUDIO 0x00809960
void FriendService::setDeleteFriendRequestUrl(std::string value)
{
	if(countNumberParams(value) != 2)
		throw std::runtime_error("DeleteFriendRequestUrl requires 2 %%d parameters");

	deleteFriendRequestUrl = value;
}
// FUNCTION: PLAYER 0x006aabb0
// FUNCTION: STUDIO 0x00809a00
void FriendService::setMakeFriendUrl(std::string value)
{
	if(countNumberParams(value) != 2)
		throw std::runtime_error("MakeFriendUrl requires 2 %%d parameters");

	makeFriendUrl = value;
}
// FUNCTION: PLAYER 0x006aac50
// FUNCTION: STUDIO 0x00809aa0
void FriendService::setBreakFriendUrl(std::string value)
{
	if(countNumberParams(value) != 2)
		throw std::runtime_error("BreakFriendUrl requires 2 %%d parameters");

	breakFriendUrl = value;
}	

// FUNCTION: PLAYER 0x006aacf0
// FUNCTION: STUDIO 0x00809b40
void FriendService::setGetFriendsUrl(std::string value)
{
	if(countNumberParams(value) != 1)
		throw std::runtime_error("GetFriendsUrl requires 1 %d parameters");

	getBulkFriendsUrl = value;
}

// FUNCTION: PLAYER 0x006b2b50
	// FUNCTION: STUDIO 0x00811850
	void FriendService::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
	{
		if (friendStatusConnection.connected())
			friendStatusConnection.disconnect();
		if (friendEventConnection.connected())
			friendEventConnection.disconnect();

		if (newProvider)
		{
			friendStatusConnection = friendStatusReplicatingSignal.connect(
				boost::bind(&FriendService::friendStatusReplicationChanged, this, _1, _2, _3));
			friendEventConnection = friendEventReplicatingSignal.connect(
				boost::bind(&FriendService::friendEventReplicationChanged, this, _1, _2, _3));
		}
	}


static void DontCareResponse(std::string*, std::exception*)
{

}

// STUB: PLAYER 0x006b1d30
// STUB: STUDIO 0x00810a30
void FriendService::issueFriendRequestOrMakeFriendship(int userId, int otherUserId)
{
	const bool isGuest = (userId < 0) || (otherUserId < 0);
	if(userId == otherUserId){
		//Can't friend yourself
		return;
	}

	//Already Friends
	if(getFriendStatus(userId, otherUserId) == FRIEND_STATUS_FRIEND)
		return;

	if(!createFriendRequestUrl.empty() && !isGuest){
		//Fire and forget on the website
		Http(RBX::format(createFriendRequestUrl.c_str(), userId, otherUserId))
			.post("", false, &DontCareResponse);
	}	

	if(friendRequestSet.find(std::pair<int,int>(otherUserId, userId)) != friendRequestSet.end()){
		//We are the second half of the request, so this is an "accept" event
		event_RemoteFriendEventSignal.fireAndReplicateEvent(this, userId, otherUserId, ACCEPT_REQUEST);

		friendRequestSet.erase(std::pair<int,int>(otherUserId, userId));
		friendRequestSet.erase(std::pair<int,int>(userId, otherUserId));

		storeAndReplicateFriendStatus(userId, otherUserId, FRIEND_STATUS_FRIEND);

		if(!makeFriendUrl.empty() && !isGuest){
			Http(RBX::format(makeFriendUrl.c_str(), userId, otherUserId))
				.post("", false, &DontCareResponse);
		}
	}
	else{
		if(friendRequestSet.find(std::pair<int,int>(userId, otherUserId)) == friendRequestSet.end()){
			friendRequestSet.insert(std::pair<int,int>(userId, otherUserId));
	
			//FireEvent that a request was issued
			event_RemoteFriendEventSignal.fireAndReplicateEvent(this, userId, otherUserId, ISSUE_REQUEST);
		}

		storeAndReplicateFriendStatus(userId, otherUserId, FRIEND_STATUS_FRIEND_REQUEST_SENT);
	}
}

// STUB: PLAYER 0x006b2040
// STUB: STUDIO 0x00810d40
void FriendService::rejectFriendRequestOrBreakFriendship(int userId, int otherUserId)
{
	const bool isGuest = (userId < 0) || (otherUserId < 0);

	if(userId == otherUserId)
		//Can't unfriend yourself
		return;

	//Already Not Friends
	if(getFriendStatus(userId, otherUserId) == FRIEND_STATUS_NOT_FRIEND)
		return;
	
	if(!breakFriendUrl.empty()  && !isGuest){
		//Fire and forget on the website
		Http(RBX::format(breakFriendUrl.c_str(), userId, otherUserId))
			.post("", false, &DontCareResponse);
	}

	if(!deleteFriendRequestUrl.empty() && !isGuest){
		//Fire and forget on the website
		Http(RBX::format(deleteFriendRequestUrl.c_str(), userId, otherUserId))
			.post("", false, &DontCareResponse);
	}

	if(friendRequestSet.find(std::pair<int,int>(userId, otherUserId)) != friendRequestSet.end()){
		friendRequestSet.erase(std::pair<int,int>(userId, otherUserId));

		//Send a notification that we removed this request
		event_RemoteFriendEventSignal.fireAndReplicateEvent(this, userId, otherUserId, REVOKE_REQUEST);
	}	

	if(friendRequestSet.find(std::pair<int,int>(otherUserId, userId)) != friendRequestSet.end()){
		friendRequestSet.erase(std::pair<int,int>(otherUserId, userId));
		
		//Send a notification that we rejected this request
		event_RemoteFriendEventSignal.fireAndReplicateEvent(this, userId, otherUserId, DENY_REQUEST);
	}

	storeAndReplicateFriendStatus(userId, otherUserId, FRIEND_STATUS_NOT_FRIEND);
}

// FUNCTION: PLAYER 0x006b2c80
// FUNCTION: STUDIO 0x00811980
void FriendService::ProcessBulkFriendResponse(weak_ptr<FriendService> weakFriendService, int userId, std::set<int> userIdsRequested, std::string* response, std::exception* error)
{
	if(shared_ptr<FriendService> friendService = weakFriendService.lock()){
		shared_ptr<FriendStatusInternalMap> map(new FriendStatusInternalMap());
		
		for(std::set<int>::const_iterator iter = userIdsRequested.begin(), end=userIdsRequested.end(); iter != end; ++iter)
		{
			(*map)[*iter] = FRIEND_STATUS_NOT_FRIEND;
		}
		if(response && response->size() > 1){
			try
			{
				std::auto_ptr<std::istream> stream(new std::istringstream(response->substr(1)));
				int otherUserId;
				char comma;
				(*stream) >> otherUserId >> comma;
				while(*stream)
				{
					(*map)[otherUserId] = FRIEND_STATUS_FRIEND;
					(*stream) >> otherUserId >> comma;
				}
			}
			catch(RBX::base_exception& e)
			{
				RBX::Log::current()->writeEntry(Log::Error, e.what());
			}
		}
		else{
			for(std::set<int>::const_iterator iter = userIdsRequested.begin(), end=userIdsRequested.end(); iter != end; ++iter)
			{
				(*map)[*iter] = FRIEND_STATUS_NOT_FRIEND;
			}
		}
		DataModel::get(friendService.get())->submitTask(boost::bind(&FriendService::StoreFriendsHelper, weakFriendService, userId, map), DataModelJob::Write);
	}
}

void FriendService::StoreFriendsHelper(weak_ptr<FriendService> weakFriendService, int userId, shared_ptr<FriendStatusInternalMap> friends)
{
	if(!friends) 
		return;

	if(shared_ptr<FriendService> friendService = weakFriendService.lock()){
		for(FriendStatusInternalMap::iterator iter = friends->begin(), end=friends->end(); iter != end; ++iter){
			friendService->storeAndReplicateFriendStatus(userId, iter->first, iter->second);
		}
	}
}

// STUB: PLAYER 0x006b36a0
	// STUB: STUDIO 0x008123a0
	void FriendService::playerAdded(int userId)
	{
		if (Network::Players::backendProcessing(this) && players.size() > 0)
		{
			if (!getBulkFriendsUrl.empty() && userId >= 0)
			{
				bool hasOthers = false;
				std::ostringstream url;
				url << RBX::format(getBulkFriendsUrl.c_str(), userId);

				for (std::set<int>::const_iterator iter = players.begin(); iter != players.end(); ++iter)
				{
					if (*iter >= 0)
					{
						url << "&otherUserIds=" << *iter;
						hasOthers = true;
					}
				}

				if (hasOthers)
					Http(url.str()).get(boost::bind(&FriendService::ProcessBulkFriendResponse, weak_from(this), userId, players, _1, _2));
				else
					ProcessBulkFriendResponse(weak_from(this), userId, players, NULL, NULL);
			}
			else
				ProcessBulkFriendResponse(weak_from(this), userId, players, NULL, NULL);
		}

		if (players.count(userId) == 0)
			players.insert(userId);
	}

// FUNCTION: PLAYER 0x006afb40
	// FUNCTION: STUDIO 0x0080e860
	void FriendService::playerRemoving(int userId)
	{
		if (Network::Players::backendProcessing(this, false))
		{
			FriendRequestSet::iterator iter = friendRequestSet.begin();
			FriendRequestSet::iterator end = friendRequestSet.end();
			while (iter != end)
			{
				if (iter->first == userId || iter->second == userId)
					friendRequestSet.erase(iter++);
				else
					++iter;
			}
		}

		FriendStatusMap::iterator iter = friendStatusTable.begin();
		FriendStatusMap::iterator end = friendStatusTable.end();
		while (iter != end)
		{
			if (iter->first == userId)
				friendStatusTable.erase(iter++);
			else
			{
				if (iter->first < userId)
				{
					FriendStatusInternalMap::iterator f = iter->second.find(userId);
					if (f != iter->second.end())
						iter->second.erase(f);
				}
				++iter;
			}
		}

		players.erase(userId);
	}

static FriendService::FriendStatus InvertFriendStatus(FriendService::FriendStatus status)
{
	switch(status)
	{
	case FriendService::FRIEND_STATUS_FRIEND_REQUEST_SENT:
		return FriendService::FRIEND_STATUS_FRIEND_REQUEST_RECEIVED;
	case FriendService::FRIEND_STATUS_FRIEND_REQUEST_RECEIVED:
		return FriendService::FRIEND_STATUS_FRIEND_REQUEST_SENT;
	default:
		return status;
	}
}

FriendService::FriendStatus FriendService::getFriendStatus(int userId, int otherUserId) const
{
	if(userId > otherUserId){
		return InvertFriendStatus(getFriendStatus(otherUserId, userId));
	}

	if(userId == otherUserId){
		return FRIEND_STATUS_FRIEND;
	}

	FriendStatusMap::const_iterator iter = friendStatusTable.find(userId);
	if(iter == friendStatusTable.end()){
		return FRIEND_STATUS_UNKNOWN;
	}
	FriendStatusInternalMap::const_iterator iter2 = iter->second.find(otherUserId);
	if(iter2 == iter->second.end()){
		return FRIEND_STATUS_UNKNOWN;
	}
	return iter2->second;
}


// FUNCTION: PLAYER 0x006b14e0
	// FUNCTION: STUDIO 0x008101e0
	void FriendService::friendEventReplicationChanged(int playerId, int otherPlayerId, FriendEventType eventType)
	{
		if (Network::Players* players = ServiceProvider::find<Network::Players>(this))
			players->friendEventFired(playerId, otherPlayerId, eventType);
	}
// FUNCTION: PLAYER 0x006b2440
	// FUNCTION: STUDIO 0x00811140
	void FriendService::friendStatusReplicationChanged(int playerId, int otherPlayerId, FriendStatus status)
	{
		if (!Network::Players::backendProcessing(this, false))
			storeAndReplicateFriendStatus(playerId, otherPlayerId, status);

		if (Network::Players* players = ServiceProvider::find<Network::Players>(this))
		{
			players->friendStatusChanged(playerId, otherPlayerId, status);
			players->friendStatusChanged(otherPlayerId, playerId, InvertFriendStatus(status));
		}
	}
// FUNCTION: PLAYER 0x006b1500
// FUNCTION: STUDIO 0x00810200
void FriendService::storeAndReplicateFriendStatus(int userId, int otherUserId, FriendStatus friendStatus)
{
	if(userId > otherUserId){
		storeAndReplicateFriendStatus(otherUserId, userId, InvertFriendStatus(friendStatus));
		return;
	}

	friendStatusTable[userId][otherUserId] = friendStatus;
	if (Network::Players::backendProcessing(this, false)) {		
		event_RemoteFriendStatusSignal.fireAndReplicateEvent(this, userId, otherUserId, friendStatus);
	}
}

namespace Reflection {
	// FUNCTION: PLAYER 0x006af1b0
// FUNCTION: STUDIO 0x0080dfb0
template<>
EnumDesc<FriendService::FriendStatus>::EnumDesc()
	: EnumDescriptor("FriendStatus", typeid(FriendService::FriendStatus))
{
	addPair(FriendService::FRIEND_STATUS_UNKNOWN, "Unknown");
	addPair(FriendService::FRIEND_STATUS_NOT_FRIEND, "NotFriend");
	addPair(FriendService::FRIEND_STATUS_FRIEND, "Friend");
	addPair(FriendService::FRIEND_STATUS_FRIEND_REQUEST_SENT, "FriendRequestSent");
	addPair(FriendService::FRIEND_STATUS_FRIEND_REQUEST_RECEIVED, "FriendRequestReceived");
}

	template<>
	FriendService::FriendStatus& Variant::convert<FriendService::FriendStatus>(void)
	{
		return genericConvert<FriendService::FriendStatus>();
	}
	// FUNCTION: PLAYER 0x006af2f0
// FUNCTION: STUDIO 0x0080e0f0
template<>
EnumDesc<FriendService::FriendEventType>::EnumDesc()
	: EnumDescriptor("FriendRequestEvent", typeid(FriendService::FriendEventType))
{
	addPair(FriendService::ISSUE_REQUEST, "Issue");
	addPair(FriendService::REVOKE_REQUEST, "Revoke");
	addPair(FriendService::ACCEPT_REQUEST, "Accept");
	addPair(FriendService::DENY_REQUEST, "Deny");
}

	template<>
	FriendService::FriendEventType& Variant::convert<FriendService::FriendEventType>(void)
	{
		return genericConvert<FriendService::FriendEventType>();
	}
}
template<>
bool StringConverter<FriendService::FriendStatus>::convertToValue(const std::string& text, FriendService::FriendStatus& value)
{
	return Reflection::EnumDesc<FriendService::FriendStatus>::singleton().convertToValue(text.c_str(),value);
}

template<>
bool StringConverter<FriendService::FriendEventType>::convertToValue(const std::string& text, FriendService::FriendEventType& value)
{
	return Reflection::EnumDesc<FriendService::FriendEventType>::singleton().convertToValue(text.c_str(),value);
}

}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<FriendService::FriendStatus> EnumRegistrar<FriendService::FriendStatus>::registrar(0);
template<> TypeRegistrar<FriendService::FriendStatus> TypeRegistrar<FriendService::FriendStatus>::registrar(0);
template<> EnumRegistrar<FriendService::FriendEventType> EnumRegistrar<FriendService::FriendEventType>::registrar(0);
template<> TypeRegistrar<FriendService::FriendEventType> TypeRegistrar<FriendService::FriendEventType>::registrar(0);
} }
