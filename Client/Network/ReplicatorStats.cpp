// Network/ReplicatorStats.cpp -- October 2013, partial (see ReplicatorStats.h). No 2013 __FILE__
// names this file. The STUBs sit outside Replicator.cpp: VC9 inlines a same-TU STUB into
// ~Replicator and proves it nothrow, which drops an EH state from Replicator's ctor.

#include "ReplicatorStats.h"
#include "Replicator.h"
#include "rbx/TaskScheduler.Job.h"

namespace RBX {
namespace Network {

// STUB: PLAYER 0x00589100
// STUB: STUDIO 0x0062d510
ReplicatorStats::~ReplicatorStats()
{
	STUB(0x00589100);
}

// ReplicatorJob's ctor (iOS ReplicatorJob(char const*, Replicator&, DataModelJob::TaskType)) stands here for
// the same reason: ProcessPacketsJob's ctor keeps its EH states only with the call in another TU.
// STUB: PLAYER 0x00591550
ReplicatorJob::ReplicatorJob(const char* name, Replicator& replicator, TaskType taskType)
	: DataModelJob(name, taskType, false, shared_ptr<DataModelArbiter>(), Time::Interval(0))
{
	STUB(0x00591550);
}

// STUB: PLAYER 0x005d3950
// STUB: STUDIO 0x00681bd0
ReplicatorStats::ReplicatorStats()
{
	STUB(0x005d3950);
}

// FUNCTION: PLAYER 0x005d33f0
// FUNCTION: STUDIO 0x006818f0
void ReplicatorStats::incrementPacketsSent(PacketType type)
{
	dataPacketSentTypes[type].increment();
}

#ifndef OGRE_TARGET_STUDIO
// FUNCTION: PLAYER 0x005d34d0
void ReplicatorStats::samplePacketsSent(PacketType type, int size)
{
	dataPacketSizeSentTypes[type].sample(size);
}
#endif

// Not written yet; its asserts sit on different lines in the two targets (PLAYER 998/1006, STUDIO 1012/1020).
// STUB: PLAYER 0x005a3980
// STUB: STUDIO 0x006476a0
void Replicator::serializeEventInvocation(const Reflection::EventInvocation& eventInvocation, RakNet::BitStream& outBitStream)
{
	STUB(0x005a3980);
}

// Not written yet.
// STUB: PLAYER 0x00581b20
bool Replicator::isInitialDataSent()
{
	STUB(0x00581b20);
	return true;
}

} // namespace Network
} // namespace RBX

#ifdef OGRE_TARGET_STUDIO
DECOMP_SIZE_ASSERT(RBX::Network::ReplicatorStats, 0x7e8);
DECOMP_STATIC_ASSERT(offsetof(RBX::Network::ReplicatorStats, numberOfUnsplitMessages) == 0x440);
#else
DECOMP_SIZE_ASSERT(RBX::Network::ReplicatorStats, 0xf68);
DECOMP_STATIC_ASSERT(offsetof(RBX::Network::ReplicatorStats, numberOfUnsplitMessages) == 0x940);
#endif

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {
}}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8Tree/Property.h"
#include "GetTime.h"
#include "decomp.h"
namespace RBX { namespace Network {
//- ReplicatorStats::PhysicsSenderStats::PhysicsSenderStats()
//- {
//- STUB(0x7d000129);
//- }

//- ReplicatorStats::PhysicsReceiverStats::PhysicsReceiverStats()
//- {
//- STUB(0x7d0000e2);
//- }

//- ReplicatorStats::PhysicsPacketDetailedStats::PhysicsPacketDetailedStats()
//- {
//- STUB(0x7d000128);
//- }

//- void ReplicatorStats::PhysicsPacketDetailedStats::CreateStatsItems(Stats::Item* parent) const
//- {
//- STUB(0x7d00007f);
//- }

void ReplicatorStats::incrementPacketsReceived(PacketType type) {
	dataPacketReceiveTypes[type].increment();
}

void ReplicatorStats::samplePacketsReceived(PacketType type, int size) {
	STUB(0x7d00007e);
}

void ReplicatorStats::resetSecurityTimes()
    {
	STUB(0x7d00007d);
}
}}
// --- end of 2016 members ---
