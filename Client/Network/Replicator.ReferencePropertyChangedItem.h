#pragma once

// Network/Replicator.ReferencePropertyChangedItem.h -- October 2013 (layout from write, PLAYER 0x005ea360).

#include "Item.h"
#include "Replicator.h"

namespace RBX {
namespace Network {

class Replicator::ReferencePropertyChangedItem : public PooledItem
{
	const shared_ptr<const Instance> instance;     // 0x20
	const Reflection::RefPropertyDescriptor& desc; // 0x28
	undefined4 m_unk0x2c;                          // 0x2c
	RBX::Guid::Data newValueGuid;                  // 0x30
public:
	ReferencePropertyChangedItem(Replicator* replicator, const shared_ptr<const Instance>& instance,
		const Reflection::RefPropertyDescriptor& desc);
	/*implement*/ virtual bool write(RakNet::BitStream& bitStream);   // vtable+0x04
};

} // namespace Network
} // namespace RBX
