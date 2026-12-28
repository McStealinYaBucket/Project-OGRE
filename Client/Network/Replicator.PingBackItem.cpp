// Network/Replicator.PingBackItem.cpp -- October 2013, partial: the ctor. write (PLAYER 0x005e9da0)
// is VMProtect-mutated in PLAYER, so only STUDIO's copy can match. The ctor is 100% once the CSVs carry the ??_7 vftable row (private CSV run).

#include "Replicator.PingBackItem.h"
#include "ReplicatorStats.h"
#include "V8DataModel/DataModel.h"
#include "BitStream.h"
#include "streaming.h"
#include "Network/VMProtect.h"
#include "decomp.h"

namespace RBX {
namespace Network {

// STUB: PLAYER 0x005e9da0
// FUNCTION: STUDIO 0x00681ed0
bool Replicator::PingBackItem::write(RakNet::BitStream& bitStream)
{
	VMProtectBeginMutation("");
	if (replicator.settings().trackDataTypes)
		replicator.replicatorStats.incrementPacketsSent(PACKET_TYPE_Ping);
	writeItemType(bitStream, ItemTypePingBack);
	bitStream << true;
	RBX::operator<<(bitStream, time);
	unsigned int sendStats = DataModel::sendStats | DataModel::get(&replicator)->allHackFlagsOredTogether();
	bitStream << sendStats;
	VMProtectEnd();
	return true;
}

// FUNCTION: PLAYER 0x005e9e40
// FUNCTION: STUDIO 0x00681f50
Replicator::PingBackItem::PingBackItem(Replicator* replicator, RakNet::Time time)
	: PooledItem(*replicator), time(time)
{
}

} // namespace Network
} // namespace RBX
