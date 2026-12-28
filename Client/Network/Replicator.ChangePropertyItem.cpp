// Network/Replicator.ChangePropertyItem.cpp -- October 2013, partial: write.

#include "Replicator.ChangePropertyItem.h"
#include "decomp.h"

namespace RBX {
namespace Network {

// FUNCTION: PLAYER 0x005f5cf0
// FUNCTION: STUDIO 0x0068e260
bool Replicator::ChangePropertyItem::write(RakNet::BitStream& bitStream)
{
	replicator.pendingChangedPropertyItems.erase(Reflection::ConstProperty(desc, instance.get()));

	// The object may have stopped replicating since the change.
	if (!replicator.isReplicationContainer(instance.get()))
		return true;

	replicator.writeChangedProperty(instance.get(), desc, bitStream);
	return true;
}

} // namespace Network
} // namespace RBX
