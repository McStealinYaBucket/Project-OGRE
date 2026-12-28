/* Replicator.JoinDataItem.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "Replicator.JoinDataItem.h"
#include "decomp.h"
#include "Replicator.NewInstanceItem.h"
#include "V8DataModel/PartInstance.h"

SYNCHRONIZED_FASTFLAGVARIABLE(NetworkAlignJoinData, true) // 223

namespace RBX {
namespace Network {

DeserializedJoinDataItem::DeserializedJoinDataItem() : numInstances(0)
{
	STUB(0x7d000056);
}

void DeserializedJoinDataItem::process(Replicator& replicator)
{
	STUB(0x7d000055);
}

bool Replicator::JoinDataItem::canUseCache(const Instance* instance)
{
	STUB(0x7d000054);
	return bool();
}


bool Replicator::JoinDataItem::writeInstance(const Instance* instance, RakNet::BitStream& bitStream)
{
	STUB(0x7d000053);
	return bool();
}


size_t Replicator::JoinDataItem::writeInstances(RakNet::BitStream& bitStream)
{
	STUB(0x7d000052);
	return size_t();
}

void Replicator::JoinDataItem::addInstance(shared_ptr<const Instance> instance)
{
	STUB(0x7d000051);
}


bool Replicator::JoinDataItem::write(RakNet::BitStream& bitStream) 
{
	RBXASSERT(sendBytesPerStep > 0);

	Timer<Time::Fast> writeTimer;
	++timesWriteCalled;

	writeItemType(bitStream, ItemTypeJoinData); 
	writeInstances(bitStream);

	if (DFInt::JoinDataBonus)
		writeBonus(bitStream, DFInt::JoinDataBonus);

	FASTLOG1F(DFLog::NetworkJoin, "\tTime: %f ms", writeTimer.delta().msec());

	return instances.empty();
}

//- shared_ptr<DeserializedItem> Replicator::JoinDataItem::read(Replicator& replicator, RakNet::BitStream& inBitstream)
//- {
//- STUB(0x7d000050);
//- }

}}
