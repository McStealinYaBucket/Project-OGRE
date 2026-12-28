/* Replicator.NewInstanceItem.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "Replicator.NewInstanceItem.h"
#include "decomp.h"

#include "Item.h"
#include "Replicator.h"
#include "ReplicatorStats.h"
#include "Security/FuzzyTokens.h"
#include "Network/Players.h"
#include "FastLog.h"
#include "network/NetworkPacketCache.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/HackDefines.h"

#include "RakNetTime.h"
#include "BitStream.h"

//- #include "VMProtect/VMProtectSDK.h"

namespace RBX { 
namespace Network {

DeserializedNewInstanceItem::DeserializedNewInstanceItem() : classDescriptor(NULL)
{
	STUB(0x7d000019);
}

void DeserializedNewInstanceItem::process(Replicator& replicator)
{
	STUB(0x7d000018);
}

Replicator::NewInstanceItem::NewInstanceItem(Replicator* replicator, shared_ptr<const Instance> instance)
	: PooledItem(*replicator)
	, instance(instance)
	, useStoredParentGuid(false)
{
	STUB(0x7d000017);
}

bool Replicator::NewInstanceItem::write(RakNet::BitStream& bitStream) 
{
	STUB(0x7d000016);
	return bool();
}

bool Replicator::NewInstanceItem::read(Replicator& replicator, RakNet::BitStream& bitStream, bool isJoinData, DeserializedNewInstanceItem& deserializedItem)
{
	STUB(0x7d000015);
	return bool();
}

//- shared_ptr<DeserializedItem> Replicator::NewInstanceItem::read(Replicator& replicator, RakNet::BitStream& bitStream, bool isJoinData)
//- {
//- STUB(0x7d000014);
//- }

}}
