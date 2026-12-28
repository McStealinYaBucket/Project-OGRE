// Network/NetworkOwnerJob.cpp -- October 2013, partial (see NetworkOwnerJob.h).

#include "NetworkOwnerJob.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/NetworkSettings.h"
#include "Network/Server.h"

namespace RBX {
namespace Network {

// Folded with Replicator::SendDataJob::sleepTime.
// FUNCTION: PLAYER 0x005f65c0
// FUNCTION: STUDIO 0x0063c240
Time::Interval NetworkOwnerJob::sleepTime(const Stats& stats)
{
	return computeStandardSleepTime(stats, networkOwnerRate);
}

// FUNCTION: PLAYER 0x005f65f0
// FUNCTION: STUDIO 0x0066a260
TaskScheduler::Job::Error NetworkOwnerJob::error(const Stats& stats)
{
	return computeStandardError(stats, networkOwnerRate);
}

// FUNCTION: PLAYER 0x005f7370
NetworkOwnerJob::NetworkOwnerJob(shared_ptr<DataModel> dataModel)
	: DataModelJob("Distributed Physics Ownership", DataModelJob::Write, false, dataModel, Time::Interval(0))
	, dataModel(dataModel)
	, networkOwnerRate(NetworkSettings::singleton().networkOwnerRate)
{
}

// STUB: PLAYER 0x005f7b20
TaskScheduler::StepResult NetworkOwnerJob::stepDataModelJob(const Stats& stats)
{
	STUB(0x005f7b20);
	return TaskScheduler::Done;
}

} // namespace Network
} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {
}}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "NetworkSettings.h"
#include "Network/Players.h"
#include "Server.h"
#include "ServerReplicator.h"
#include "Util.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8World/Assembly.h"
#include "V8World/Mechanism.h"
#include "V8World/Primitive.h"
#include "V8World/World.h"
#include "V8World/SpatialFilter.h"
#include "Network/NetworkOwner.h"
#include "decomp.h"
namespace RBX { namespace Network {
////////////////////////////////////////////////////////////////////////

//- void NetworkOwnerJob::updatePlayerLocations(Server* server)
//- {
//- STUB(0x7d000069);
//- }

// TODO - untangle, make more efficient

//- void NetworkOwnerJob::updateNetworkOwner(PartInstance* part)
//- {
//- STUB(0x7d000068);
//- }

//- void NetworkOwnerJob::resetNetworkOwner(PartInstance* part, const RBX::SystemAddress value)
//- {
//- STUB(0x7d000067);
//- }

//- NetworkOwnerJob::ClientMapConstIt NetworkOwnerJob::findClosestClientToPart(PartInstance* part) {
//- STUB(0x7d000066);
//- }

NetworkOwnerJob::ClientMapConstIt NetworkOwnerJob::findClosestClient(const Vector2& testLocation)
{
	STUB(0x7d000065);
	return NetworkOwnerJob::ClientMapConstIt();
}

//- /*
//- For a client to be able to simulate a part/assembly, it must be

//- Mechanisms that DO NOT include the client's character:		Within the client's simulation region

//- Mechanisms that DO include the client's character:
//- Standing on top of something simulated by someone else?		... never simulate
//- NOT standing on something simulated by others:				Always simulate
//- */


//- bool NetworkOwnerJob::clientCanSimulate(PartInstance* part, ClientMapConstIt testLocation)
//- {
//- STUB(0x7d0000b5);
//- }

//- bool NetworkOwnerJob::isClientCharacterMechanism(PartInstance* part, ClientMapConstIt testLocation)
//- {
//- STUB(0x7d0000b4);
//- }

//- bool NetworkOwnerJob::switchOwners(PartInstance* part, ClientMapConstIt currentOwner, ClientMapConstIt possibleNewOwner)
//- {
//- STUB(0x7d0000b3);
//- }

void NetworkOwnerJob::invalidateProjectileOwnership(RBX::SystemAddress addr)
{
	STUB(0x7d0000b2);
}
}}
// --- end of 2016 members ---
