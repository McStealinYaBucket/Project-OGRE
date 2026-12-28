#pragma once

// Network/Replicator.ChangePropertyItem.h -- October 2013 (layout from write, PLAYER 0x005f5cf0).

#include "Item.h"
#include "Replicator.h"

namespace RBX {
namespace Network {

class Replicator::ChangePropertyItem : public PooledItem
{
	const Reflection::PropertyDescriptor& desc; // 0x20
	const shared_ptr<const Instance> instance;  // 0x24
public:
	/*implement*/ virtual bool write(RakNet::BitStream& bitStream);   // vtable+0x04
};

} // namespace Network
} // namespace RBX
