// Network/Replicator.EventInvocationItem.cpp -- October 2013, partial: write.

#include "Replicator.EventInvocationItem.h"
#include "Util.h"
#include "Util/standardout.h"
#include "decomp.h"

namespace RBX {
namespace Network {

// FUNCTION: PLAYER 0x005ea680
// FUNCTION: STUDIO 0x00682780
bool Replicator::EventInvocationItem::write(RakNet::BitStream& bitStream)
{
	// The object may have stopped replicating since the event fired.
	if (!replicator.isReplicationContainer(instance.get()))
		return true;

	writeItemType(bitStream, ItemTypeEventInvocation);
	replicator.serializeId(bitStream, instance.get());
	replicator.eventDictionary.send(bitStream, &desc);

	if (replicator.settings().printEvents)
		StandardOut::singleton()->printf(MESSAGE_INFO, "Replication: %s-%s.%s >> %s", instance->getClassName().c_str(),
			instance->getGuid().readableString().c_str(), desc.name.c_str(), RakNetAddressToString(replicator.remotePlayerId).c_str());

	replicator.serializeEventInvocation(Reflection::EventInvocation(Reflection::Event(desc, instance), arguments), bitStream);
	return true;
}

} // namespace Network
} // namespace RBX
