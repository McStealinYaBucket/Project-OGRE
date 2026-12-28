#pragma once

// Network/Replicator.DeleteInstanceItem.h -- October 2013 (layout from write, PLAYER 0x005e9ef0).

#include "Item.h"
#include "Replicator.h"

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
};

} // namespace Network
} // namespace RBX
