/* App/v8datamodel/FriendService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/FriendService.h"
#include "Network/Players.h"
#include "Util/Http.h"
#include "RbxFormat.h"
#include <sstream>

namespace RBX {
	const char* const sFriendService = "FriendService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar. 2013 defines it in FactoryRegistration.obj in both targets (its .bss run), but PLAYER
// keeps this .obj's classDescriptor copy (0x006afe70 pushes the literal) and STUDIO keeps
// FactoryRegistration.obj's (0x00734740 reads sFriendService), so PLAYER defines it here.
#ifndef OGRE_TARGET_STUDIO
namespace RBX {
namespace Reflection {
// GLOBAL: PLAYER 0x00e0c7ac

}
}
#endif

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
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
const Type& Type::getSingleton<FriendService::FriendStatus>()
{
	return EnumDesc<FriendService::FriendStatus>::singleton();
}

template<> EnumRegistrar<FriendService::FriendStatus> EnumRegistrar<FriendService::FriendStatus>::registrar(0);
template<> TypeRegistrar<FriendService::FriendStatus> TypeRegistrar<FriendService::FriendStatus>::registrar(0);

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
const Type& Type::getSingleton<FriendService::FriendEventType>()
{
	return EnumDesc<FriendService::FriendEventType>::singleton();
}

template<> EnumRegistrar<FriendService::FriendEventType> EnumRegistrar<FriendService::FriendEventType>::registrar(0);
template<> TypeRegistrar<FriendService::FriendEventType> TypeRegistrar<FriendService::FriendEventType>::registrar(0);

} // namespace Reflection
} // namespace RBX

#include "decomp.h"

namespace RBX {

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

	// FUNCTION: PLAYER 0x006b14e0
	// FUNCTION: STUDIO 0x008101e0
	void FriendService::friendEventReplicationChanged(int playerId, int otherPlayerId, FriendEventType eventType)
	{
		if (Network::Players* players = ServiceProvider::find<Network::Players>(this))
			players->friendEventFired(playerId, otherPlayerId, eventType);
	}

	// Not written yet (stores friendStatusTable[small][big] and replicates). STUB body so callers pair;
	// __declspec(noinline) is a stand-in until the real body lands (VC9 inlines a same-TU STUB).
	// STUB: PLAYER 0x006b1500
	// STUB: STUDIO 0x00810200
	__declspec(noinline) void FriendService::storeAndReplicateFriendStatus(int playerId, int otherPlayerId, FriendStatus status)
	{
		STUB(0x006b1500);
	}

	// Bodies not written yet. STUB bodies so Players::friendServiceRequest pairs its calls.
	// STUB: PLAYER 0x006b1d30
	// STUB: STUDIO 0x00810a30
	void FriendService::issueFriendRequestOrMakeFriendship(int userId, int otherUserId)
	{
		STUB(0x006b1d30);
	}

	// STUB: PLAYER 0x006b2040
	// STUB: STUDIO 0x00810d40
	void FriendService::rejectFriendRequestOrBreakFriendship(int userId, int otherUserId)
	{
		STUB(0x006b2040);
	}

	static FriendService::FriendStatus InvertFriendStatus(FriendService::FriendStatus status)
	{
		switch (status)
		{
		case FriendService::FRIEND_STATUS_FRIEND_REQUEST_SENT:
			return FriendService::FRIEND_STATUS_FRIEND_REQUEST_RECEIVED;
		case FriendService::FRIEND_STATUS_FRIEND_REQUEST_RECEIVED:
			return FriendService::FRIEND_STATUS_FRIEND_REQUEST_SENT;
		default:
			return status;
		}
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

	// FUNCTION: PLAYER 0x006b2780
	// FUNCTION: STUDIO 0x00811480
	FriendService::FriendService()
		: enable(false)
	{
		setName("FriendService");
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

	// Body not written (the async bulk-friends response handler). STUB body so callers pair.
	// STUB: PLAYER 0x006b2c80
	// STUB: STUDIO 0x00811980
	void FriendService::ProcessBulkFriendResponse(weak_ptr<FriendService> weakFriendService, int userId,
		std::set<int> userIdsRequested, std::string* response, std::exception* error)
	{
		STUB(0x006b2c80);
	}

	// FUNCTION: PLAYER 0x006b36a0
	// FUNCTION: STUDIO 0x008123a0
	void FriendService::playerAdded(int userId)
	{
		if (Network::Players::backendProcessing(this, false))
		{
			if (players.size() > 0)
			{
				if (!m_unk0x7c.empty() && userId >= 0)
				{
					bool nonGuests = false;
					std::ostringstream ostr;
					ostr << RBX::format(m_unk0x7c.c_str(), userId);
					for (std::set<int>::const_iterator iter = players.begin(), end = players.end(); iter != end; ++iter)
					{
						if (*iter >= 0)
						{
							ostr << "&otherUserIds=" << *iter;
							nonGuests = true;
						}
					}

					if (nonGuests)
						Http(ostr.str()).get(boost::bind(&ProcessBulkFriendResponse, weak_from(this), userId, players, _1, _2));
					else
						ProcessBulkFriendResponse(weak_from(this), userId, players, NULL, NULL);
				}
				else
				{
					ProcessBulkFriendResponse(weak_from(this), userId, players, NULL, NULL);
				}
			}
		}

		if (players.count(userId) == 0)
			players.insert(userId);
	}

} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetCreateFriendRequestUrl(&FriendService::setCreateFriendRequestUrl, "SetCreateFriendRequestUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetDeleteFriendRequestUrl(&FriendService::setDeleteFriendRequestUrl, "SetDeleteFriendRequestUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetMakeFriendUrl(&FriendService::setMakeFriendUrl, "SetMakeFriendUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetBreakFriendUrl(&FriendService::setBreakFriendUrl, "SetBreakFriendUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetGetFriendsUrl(&FriendService::setGetFriendsUrl, "SetGetFriendsUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(bool)> func_SetEnabled(&FriendService::setEnable, "SetEnabled", "enable", Security::LocalUser);
static Reflection::BoundFuncDesc<FriendService, void(std::string)> func_SetFriendsOnlineUrl(&FriendService::setFriendsOnlineUrl, "SetFriendsOnlineUrl", "url", Security::LocalUser);

// STUB: PLAYER 0x006aaa70
// STUB: STUDIO 0x008098c0
void FriendService::setCreateFriendRequestUrl(std::string arg1)
{
	STUB(0x8098c0);
}

// STUB: PLAYER 0x006aab10
// STUB: STUDIO 0x00809960
void FriendService::setDeleteFriendRequestUrl(std::string arg1)
{
	STUB(0x809960);
}

// STUB: PLAYER 0x006aabb0
// STUB: STUDIO 0x00809a00
void FriendService::setMakeFriendUrl(std::string arg1)
{
	STUB(0x809a00);
}

// STUB: PLAYER 0x006aac50
// STUB: STUDIO 0x00809aa0
void FriendService::setBreakFriendUrl(std::string arg1)
{
	STUB(0x809aa0);
}

// STUB: PLAYER 0x006aacf0
// STUB: STUDIO 0x00809b40
void FriendService::setGetFriendsUrl(std::string arg1)
{
	STUB(0x809b40);
}

// FUNCTION: PLAYER 0x006aaa10
// FUNCTION: STUDIO 0x00809860
void FriendService::setEnable(bool value)
{
	enable = value;
}

void FriendService::setFriendsOnlineUrl(std::string arg1)
{
	STUB(0x7f0000ca);
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::RemoteEventDesc<FriendService, void (int, int, RBX::FriendService::FriendEventType)> event_RemoteFriendEventSignal(&FriendService::friendEventReplicatingSignal, "RemoteFriendEventSignal", "userId", "userId", "event", Security::Roblox, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::BROADCAST);
static Reflection::RemoteEventDesc<FriendService, void (int, int, RBX::FriendService::FriendStatus)> event_RemoteFriendStatusSignal(&FriendService::friendStatusReplicatingSignal, "RemoteFriendStatusSignal", "userId", "userId", "status", Security::Roblox, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);

}
