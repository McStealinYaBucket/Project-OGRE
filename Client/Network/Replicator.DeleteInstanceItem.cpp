// Network/Replicator.DeleteInstanceItem.cpp -- October 2013, partial: write.

#include "Replicator.DeleteInstanceItem.h"
#include "Util.h"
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
