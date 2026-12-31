// Network/Replicator.DeleteInstanceItem.cpp -- October 2013, partial: write.

#include "Replicator.DeleteInstanceItem.h"
#include "Util.h"
#include "Network/NetworkPacketCache.h"
#include "V8DataModel/NetworkSettings.h"
#include "Util/standardout.h"
#include <stdexcept>
#include "decomp.h"

namespace RBX {
namespace Network {

// FUNCTION: PLAYER 0x005e9ef0
// FUNCTION: STUDIO 0x006820b0
bool Replicator::DeleteInstanceItem::write(RakNet::BitStream& bitStream)
{
	if (!id.valid)
		StandardOut::singleton()->printf(MESSAGE_ERROR, "Replication: ~NULL >> %s", RakNetAddressToString(replicator.remotePlayerId).c_str());
	else
	{
		try
		{
#ifndef OGRE_TARGET_STUDIO
			int byteStart = bitStream.GetNumberOfBytesUsed();
#endif
			writeItemType(bitStream, ItemTypeDelete);
			replicator.sendId(bitStream, id);

			if (details)
				StandardOut::singleton()->printf(MESSAGE_INFO, "Replication: ~%s:%s >> %s", details->className.c_str(),
					details->guid.c_str(), RakNetAddressToString(replicator.remotePlayerId).c_str());

			if (replicator.settings().trackDataTypes)
			{
				replicator.replicatorStats.incrementPacketsSent(PACKET_TYPE_InstanceDelete);
#ifndef OGRE_TARGET_STUDIO
				replicator.replicatorStats.samplePacketsSent(PACKET_TYPE_InstanceDelete, bitStream.GetNumberOfBytesUsed() - byteStart);
#endif
			}
		}
		catch (std::runtime_error& e)
		{
			StandardOut::singleton()->printf(MESSAGE_ERROR, "Replication: ~%s >> %s, %s", "UnknownInstance",
				RakNetAddressToString(replicator.remotePlayerId).c_str(), e.what());
		}
	}
	return true;
}

} // namespace Network
} // namespace RBX

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Item.h"
#include "Network/NetworkPacketCache.h"
#include "Replicator.h"
#include "ReplicatorStats.h"
#include "Streaming.h"
#include "V8Tree/Instance.h"
#include "BitStream.h"
#include <string>
#include "decomp.h"
namespace RBX { namespace Network {
//- DeserializedDeleteInstanceItem::DeserializedDeleteInstanceItem()
//- {
//- STUB(0x7d0000bf);
//- }

//- void DeserializedDeleteInstanceItem::process(Replicator& replicator)
//- {
//- STUB(0x7d00002e);
//- }

// STUB: PLAYER 0x005e9d10
// FUNCTION: STUDIO 0x00682340
Replicator::DeleteInstanceItem::DeleteInstanceItem(Replicator* replicator, const shared_ptr<const Instance>& instance)
	: PooledItem(*replicator)
	, id(replicator->extractId(instance.get()))
{
	if (replicator->settings().printInstances)
	{
		details.reset(new InstanceDetails());
		details->className = instance->getClassName().c_str();
		details->guid = instance->getGuid().readableString(4);
	}
	if (replicator->instancePacketCache)
		replicator->instancePacketCache->remove(instance.get());
}

//- shared_ptr<DeserializedItem> Replicator::DeleteInstanceItem::read(Replicator& replicator, RakNet::BitStream& inBitstream)
//- {
//- STUB(0x7d00002c);
//- }
}}
// --- end of 2016 members ---
