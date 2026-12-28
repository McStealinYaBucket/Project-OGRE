// Network/Replicator.MarkerItem.cpp -- October 2013.

#include "Replicator.MarkerItem.h"
#include "Util.h"
#include "Util/standardout.h"
#include "FastLog.h"
#include "decomp.h"

DYNAMIC_LOGGROUP(NetworkJoin)

namespace RBX {
namespace Network {

// FUNCTION: PLAYER 0x005ecb50
// FUNCTION: STUDIO 0x00684b80
bool Replicator::MarkerItem::write(RakNet::BitStream& bitStream)
{
	if (!replicator.isInitialDataSent())
		return false;

	writeItemType(bitStream, ItemTypeMarker);
	RBX::operator<<(bitStream, id);
	if (replicator.settings().printInstances)
		StandardOut::singleton()->printf(MESSAGE_INFO, "Replication: Sending marker %d to %s", id, RakNetAddressToString(replicator.remotePlayerId).c_str());

	replicator.onSentMarker(id);
	FASTLOG1F(DFLog::NetworkJoin, "MarkerItem %ld sent", id);
	return true;
}

// FUNCTION: PLAYER 0x005eccc0
// FUNCTION: STUDIO 0x00684cf0
Replicator::MarkerItem::MarkerItem(Replicator* replicator, long id)
	: Item(*replicator), id(id)
{
}

} // namespace Network
} // namespace RBX

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Item.h"
#include "Replicator.h"
#include "Replicator.StreamJob.h"
#include "BitStream.h"
#include <string>
#include "decomp.h"
namespace RBX { namespace Network {
//- shared_ptr<DeserializedItem> Replicator::MarkerItem::read(Replicator& replicator, RakNet::BitStream& bitStream)
//- {
//- STUB(0x7d000033);
//- }
}}
// --- end of 2016 members ---
