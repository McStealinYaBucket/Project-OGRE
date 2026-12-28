#pragma once

// Network/Replicator.DeleteInstanceItem.h -- October 2013 (layout from write, PLAYER 0x005e9ef0).

#include "Item.h"
#include "Replicator.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
namespace Network {

class Replicator::DeleteInstanceItem : public PooledItem
{
	// Kept only while NetworkSettings::printInstances is on (2016 names).
	struct InstanceDetails
	{
		std::string className;              // 0x00
		std::string guid;                   // 0x1c
	};
	Id id;                                  // 0x20
	boost::scoped_ptr<InstanceDetails> details; // 0x2c
public:
	/*implement*/ virtual bool write(RakNet::BitStream& bitStream);   // vtable+0x04

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		DeleteInstanceItem(Replicator* replicator, const shared_ptr<const Instance>& instance);
		//- static shared_ptr<DeserializedItem> read(Replicator& replicator, RakNet::BitStream& bitStream);
	// --- end of 2016 members ---
};

} // namespace Network
} // namespace RBX
