// Network/Replicator.PingItem.cpp -- October 2013, partial: the ctor. write (PLAYER 0x005eca80)
// is VMProtect-mutated in PLAYER, so only STUDIO's copy can match. The ctor is 100% once the CSVs carry the ??_7 vftable row (private CSV run).

#include "Replicator.PingItem.h"
#include "ReplicatorStats.h"
#include "V8DataModel/DataModel.h"
#include "BitStream.h"
#include "streaming.h"
#include "Network/VMProtect.h"
#include "decomp.h"

namespace RBX {
namespace Network {

// STUB: PLAYER 0x005eca80
// FUNCTION: STUDIO 0x00684ad0
bool Replicator::PingItem::write(RakNet::BitStream& bitStream)
{
	VMProtectBeginMutation("");
	if (replicator.settings().trackDataTypes)
		replicator.replicatorStats.incrementPacketsSent(PACKET_TYPE_Ping);
	writeItemType(bitStream, ItemTypePing);
	bitStream << false;
	RBX::operator<<(bitStream, time);
	unsigned int sendStats = DataModel::sendStats | DataModel::get(&replicator)->allHackFlagsOredTogether();
	bitStream << sendStats;
	VMProtectEnd();
	return true;
}

// FUNCTION: PLAYER 0x005ecb20
// FUNCTION: STUDIO 0x00684b50
Replicator::PingItem::PingItem(Replicator* replicator, RakNet::Time time)
	: PooledItem(*replicator), time(time)
{
}

} // namespace Network
} // namespace RBX
