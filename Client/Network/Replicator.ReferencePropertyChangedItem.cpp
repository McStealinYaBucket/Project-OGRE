// Network/Replicator.ReferencePropertyChangedItem.cpp -- October 2013, partial: write.

#include "Replicator.ReferencePropertyChangedItem.h"
#include "decomp.h"

namespace RBX {
namespace Network {

// FUNCTION: STUDIO 0x00682530
Replicator::ReferencePropertyChangedItem::ReferencePropertyChangedItem(Replicator* replicator,
	const shared_ptr<const Instance>& instance, const Reflection::RefPropertyDescriptor& desc)
	: PooledItem(*replicator)
	, instance(instance)
	, desc(desc)
{
	if (const Instance* value = Instance::fastDynamicCast<Instance>(desc.getRefValue(instance.get())))
		value->getGuid().extract(newValueGuid);
	else
		newValueGuid.scope.setNull();
}

// FUNCTION: PLAYER 0x005ea360
// FUNCTION: STUDIO 0x00682500
bool Replicator::ReferencePropertyChangedItem::write(RakNet::BitStream& bitStream)
{
	replicator.writeChangedRefProperty(instance.get(), desc, newValueGuid, bitStream);
	return true;
}

} // namespace Network
} // namespace RBX
