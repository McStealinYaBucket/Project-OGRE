// Network/Replicator.ReferencePropertyChangedItem.cpp -- October 2013, partial: write.

#include "Replicator.ReferencePropertyChangedItem.h"
#include "decomp.h"

namespace RBX {
namespace Network {

// FUNCTION: PLAYER 0x005ea360
// FUNCTION: STUDIO 0x00682500
bool Replicator::ReferencePropertyChangedItem::write(RakNet::BitStream& bitStream)
{
	replicator.writeChangedRefProperty(instance.get(), desc, newValueGuid, bitStream);
	return true;
}

} // namespace Network
} // namespace RBX
