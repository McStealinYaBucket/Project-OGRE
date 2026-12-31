#pragma once

// Network/PropertySynchronization.h -- October 2013.
// PropertyKey, MasterItem and the Base/ Master containers are the shapes proved by
// onReceivedAcknowledgement 0x00578df0: a map at Base+8 and slaveVersion at map-node +0x24.

#include "rbx/rbxtime.h"
#include "rbx/threadsafe.h"
#include "reflection/property.h"
#include "Network/API.h"
#include "Util/Guid.h"
#include "decomp.h"
#include <boost/unordered_map.hpp>
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
namespace Network {
namespace PropSync {
namespace detail {

class PropertyKey
{
	const Reflection::PropertyDescriptor* descriptor;
	Guid::Data guidData;

public:
	PropertyKey() : descriptor(NULL) { guidData.scope = NULL; guidData.index = 0; }

	PropertyKey(const Reflection::ConstProperty& prop) : descriptor(&prop.getDescriptor())
	{
		guidData.scope = NULL;
		guidData.index = 0;
		if (prop.getInstance())
		{
			if (const Instance* instance = prop.getInstance()->fastDynamicCast<const Instance>())
				instance->getGuid().extract(guidData);
		}
	}

	bool operator==(const PropertyKey& other) const
	{
		return descriptor == other.descriptor && guidData.scope == other.guidData.scope && guidData.index == other.guidData.index;
	}

	friend std::size_t hash_value(const PropertyKey& key)
	{
		std::size_t seed = boost::hash_value(key.descriptor);
		boost::hash_combine(seed, key.guidData.scope.getName());
		boost::hash_combine(seed, key.guidData.index);
		return seed;
	}
};

class Item
{
public:
	int version;
	RBX::Time expiration;
	Item() : version(0) {}

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		typedef boost::unordered_map<PropertyKey, Item> Map;
		//- Base(RBX::Time::Interval expirationTime):expirationTime(expirationTime) {
//- STUB(0x7d00000c);
//- }
		size_t itemCount() const {
	STUB(0x7d00000b);
	return size_t();
}
		void expireItems()
			{
	STUB(0x7d00000a);
}
	// --- end of 2016 members ---
};

class MasterItem : public Item
{
public:
	bool isVersionSent;
	int slaveVersion;                    // map node +0x24
	MasterItem() : isVersionSent(false), slaveVersion(-1) {}
};

// SIZE 0x48 (Master puts propertyRejectionCount at 0x48)
template<class Item>
class Base
{
protected:
	RBX::Time::Interval expirationTime;
	typedef boost::unordered_map<PropertyKey, Item> Map;
	Map map;                                         // 0x08
	rbx::timestamped_safe_queue<PropertyKey> expirationQueue;

	// FUNCTION: PLAYER 0x005becb0
	Base(RBX::Time::Interval expirationTime) : expirationTime(expirationTime) {}

public:
	size_t itemCount() const { return map.size(); }







	// STUB: PLAYER 0x00574f90
	// STUB: STUDIO 0x006502d0
	void expireItems()
	{
		PropertyKey prop;
		while (expirationQueue.pop_if_waited(expirationTime, prop))
		{
			typename Map::iterator iter = map.find(prop);
			RBXASSERT(iter != map.end());
			if (RBX::Time::now<RBX::Time::Fast>() > iter->second.expiration)
				map.erase(iter);
			else
				expirationQueue.push(prop);
		}
	}
};

} // namespace detail

// SIZE 0x50
class Master : protected detail::Base<detail::MasterItem>
{
	typedef detail::Base<detail::MasterItem> Super;
public:
	unsigned int propertyRejectionCount;             // 0x48

	Master() : Super(RBX::Time::Interval(2)), propertyRejectionCount(0) {}

	void expireItems() { Super::expireItems(); }
	size_t itemCount() const { return Super::itemCount(); }

	// STUB: PLAYER 0x00578a70
	// STUB: STUDIO 0x00657d20
	void onPropertyChanged(Reflection::ConstProperty prop)
	{
		std::pair<Map::iterator, bool> pair = map.insert(Map::value_type(detail::PropertyKey(prop), detail::MasterItem()));
		detail::MasterItem& item(pair.first->second);
		bool createdItem = pair.second;
























		if (createdItem)
		{
			RBXASSERT(item.version==0);
			RBXASSERT(!item.isVersionSent);
			item.expiration = RBX::Time::now<RBX::Time::Fast>() + expirationTime;
			expirationQueue.push(detail::PropertyKey(prop));
		}
		else if (item.isVersionSent)
		{
			item.version++;
			item.isVersionSent = false;
			item.expiration = expirationTime + RBX::Time::now<RBX::Time::Fast>();
		}
	}

	// FUNCTION: PLAYER 0x00578e70
	// FUNCTION: STUDIO 0x00658120
	FilterResult onReceivedPropertyChanged(Reflection::ConstProperty prop)
	{
		Map::iterator iter = map.find(detail::PropertyKey(prop));
		if (iter == map.end())
			return Accept;

		detail::MasterItem& item(iter->second);
		if (item.slaveVersion == item.version)
			return Accept;

		propertyRejectionCount++;
		return Reject;
	}

	// FUNCTION: PLAYER 0x00578df0
	// FUNCTION: STUDIO 0x006580a0
	void onReceivedAcknowledgement(Reflection::ConstProperty prop, int version)
	{
		Map::iterator iter = map.find(detail::PropertyKey(prop));
		if (iter == map.end())
			return;

		iter->second.slaveVersion = version;
	}

	void setExpiration(RBX::Time::Interval expirationTime) { this->expirationTime = expirationTime; }

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		// Call this function when the master is about to send a property.
			// The returned value specifies if a version reset message should
			// be sent to the slave
			typedef enum { SendVersionReset, DontSendVersionReset } PropertySendResult;
	// --- end of 2016 members ---
};

// The client's side: a property it sends is acknowledged once per version the server sent.
class SlaveItem : public detail::Item
{
public:
	bool isAckSent;
	SlaveItem() : isAckSent(false) {}
};

// SIZE 0x50
class Slave : protected detail::Base<SlaveItem>
{
	typedef detail::Base<SlaveItem> Super;
public:
	unsigned int acknowledgementCount;               // 0x48
	typedef enum { SendAcknowledgement, DontSendAcknowledgement } PropertySendResult;

	Slave() : Super(RBX::Time::Interval(2)), acknowledgementCount(0) {}

	void expireItems() { Super::expireItems(); }
	size_t itemCount() const { return Super::itemCount(); }

	// STUB: PLAYER 0x005bf590
	// STUB: STUDIO 0x00650d60
	PropertySendResult onPropertySend(Reflection::ConstProperty prop, int& version)
	{
		Map::iterator iter = map.find(detail::PropertyKey(prop));
		if (iter == map.end() || iter->second.isAckSent)
			return DontSendAcknowledgement;
		iter->second.isAckSent = true;
		version = iter->second.version;
		++acknowledgementCount;
		return SendAcknowledgement;
	}

	// STUB: PLAYER 0x005bf3e0
	// STUB: STUDIO 0x00650bb0
	void onReceivedPropertyChanged(Reflection::ConstProperty prop, bool versionReset)
	{
		std::pair<Map::iterator, bool> pair = map.insert(Map::value_type(detail::PropertyKey(prop), SlaveItem()));
		SlaveItem& item(pair.first->second);
		if (pair.second)
		{
			RBXASSERT(versionReset);
			item.expiration = RBX::Time::now<RBX::Time::Fast>() + expirationTime;
			expirationQueue.push(detail::PropertyKey(prop));
		}
		else
			item.expiration = RBX::Time::now<RBX::Time::Fast>() + expirationTime;
		item.isAckSent = false;
		if (versionReset)
			item.version = 0;
		else
			item.version++;
	}
};

} // namespace PropSync
} // namespace Network
} // namespace RBX
