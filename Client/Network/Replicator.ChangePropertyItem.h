#pragma once

// Network/Replicator.ChangePropertyItem.h -- October 2013 (layout from write, PLAYER 0x005f5cf0).

#include "Item.h"
#include "Replicator.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
namespace Network {

class Replicator::ChangePropertyItem : public PooledItem
{
	const Reflection::PropertyDescriptor& desc; // 0x20
	const shared_ptr<const Instance> instance;  // 0x24
public:
	/*implement*/ virtual bool write(RakNet::BitStream& bitStream);   // vtable+0x04

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
//- static shared_ptr<DeserializedItem> read(Replicator& replicator, RakNet::BitStream& bitStream);
	// --- end of 2016 members ---
};

} // namespace Network
} // namespace RBX
