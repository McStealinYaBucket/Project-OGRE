#pragma once

// Network/Replicator.EventInvocationItem.h -- October 2013 (layout from write, PLAYER 0x005ea680).

#include "Item.h"
#include "Replicator.h"
#include "reflection/Event.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
namespace Network {

class Replicator::EventInvocationItem : public PooledItem
{
	const Reflection::EventDescriptor& desc; // 0x20
	const shared_ptr<Instance> instance;     // 0x24
	const Reflection::EventArguments arguments; // 0x2c
public:
	/*implement*/ virtual bool write(RakNet::BitStream& bitStream);   // vtable+0x04

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
//- static shared_ptr<DeserializedItem> read(Replicator& replicator, RakNet::BitStream& bitStream);
	// --- end of 2016 members ---
};

} // namespace Network
} // namespace RBX
