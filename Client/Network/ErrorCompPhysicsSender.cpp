/* ErrorCompPhysicsSender.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2008 ROBLOX Corporation, All Rights Reserved */
#if 1 // removing deprecated senders, set to 0 when FastFlag RemoveUnusedPhysicsSenders is set to true and removed (delete this file)
#include "ErrorCompPhysicsSender.h"
#include "decomp.h"
#include "Replicator.h"
#include "Compressor.h"

#include "Network/Player.h"

#include "V8World/World.h"
#include "V8World/Primitive.h"
#include "V8World/Assembly.h"
#include "MechanismItem.h"

#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PhysicsService.h"

#include "GetTime.h"
#include "RakPeerInterface.h"
#include "NetworkSettings.h"
#include "ConcurrentRakPeer.h"
#include "Network/NetworkPacketCache.h"

#include "Streaming.h"
#include "BitStream.h"
#include "FastLog.h"
#include "rbx/RunningAverage.h"

using namespace RBX;
using namespace RBX::Network;

SYNCHRONIZED_FASTFLAG(PhysicsPacketSendWorldStepTimestamp)



ErrorCompPhysicsSender::ErrorCompPhysicsSender(Replicator& replicator)
: PhysicsSender(replicator)
, stepId(0)
{
    if (replicator.isProtocolCompatible())
	    physicsPacketCache = shared_from(ServiceProvider::find<PhysicsPacketCache>(&replicator));
}

ErrorCompPhysicsSender::~ErrorCompPhysicsSender()
{
}



void ErrorCompPhysicsSender::step()
{
	STUB(0x7d00000b);
}

namespace {
struct SenderReplicatorAccess : Replicator
{
	static ConcurrentRakPeer* rakPeerOf(Replicator& r) { return static_cast<SenderReplicatorAccess&>(r).rakPeer.get(); }
	static const RakNet::SystemAddress& remoteOf(Replicator& r) { return static_cast<SenderReplicatorAccess&>(r).remotePlayerId; }
};

// The head of STUDIO's PhysicsSenderStats; the header leaves it as raw bytes.
struct PhysicsSenderStatsLayout
{
	RunningAverageTimeInterval<> packetsSent;          // 0x00
	RunningAverageTimeInterval<> packetsSent2;         // 0x40
	RunningAverage<> m_unk0x80;                        // 0x80
	RunningAverage<int> packetSize;                    // 0xb0
};

// Ends a physics packet, sends it and counts it. Inlined twice in sendPacket.
void sendPhysicsPacket(Replicator& replicator, const shared_ptr<RakNet::BitStream>& bitStream,
	PacketPriority packetPriority, ReplicatorStats::PhysicsSenderStats* stats)
{
	if (replicator.isStreamingEnabled())
		*bitStream << true;
	else
		replicator.serializeId(*bitStream, NULL);

	SenderReplicatorAccess::rakPeerOf(replicator)->Send(bitStream, packetPriority, UNRELIABLE, 0,
		SenderReplicatorAccess::remoteOf(replicator), false);

	PhysicsSenderStatsLayout* layout = reinterpret_cast<PhysicsSenderStatsLayout*>(stats);
	layout->packetsSent.sample();
	layout->packetsSent2.sample();
	layout->packetSize.sample(bitStream->GetNumberOfBytesUsed());
}
}

// STUB: STUDIO 0x00680670
int ErrorCompPhysicsSender::sendPacket(int maxPackets, PacketPriority packetPriority,
	ReplicatorStats::PhysicsSenderStats* stats)
{
	const size_t mtuSize = replicator.getPhysicsMtuSize();
	shared_ptr<RakNet::BitStream> bitStream;
	int packetCount = 0;

	for (SortedNuggetList::iterator iter = nuggetSendList.begin(); iter != nuggetSendList.end(); )
	{
		Nugget& nugget = *iter;
		if (!bitStream)
		{
			if (packetCount >= maxPackets)
				break;

			bitStream.reset(new RakNet::BitStream(mtuSize));
			++packetCount;
			*bitStream << static_cast<unsigned char>(0x1b);
			boost::uint64_t timestamp = RakNet::GetTime();
			*bitStream << timestamp;
			*bitStream << static_cast<unsigned char>(0x85);
			if (SFFlag::getPhysicsPacketSendWorldStepTimestamp())
				*bitStream << timestamp;
		}

		if (!nugget.part->PhysicsServiceHook::is_linked())
		{
			++iter;
			removeNugget(nugget.part);
		}
		else if (!sendPhysicsData(*bitStream, nugget))
		{
			++iter;
			continue;
		}
		else if (nugget.part->getConstPartPrimitive()->getConstAssembly())
		{
			nugget.errorStepId = 0;
			nugget.lastSent = nugget.part->getCoordinateFrame();
			nugget.biggestSize = Nugget::minSize();
			if (nugget.updateListIter != nuggetUpdateList.end())
				nuggetUpdateList.splice(nuggetUpdateList.begin(), nuggetUpdateList, nugget.updateListIter);
			nugget.updateListIter = nuggetUpdateList.begin();

			RBXASSERT((*iter).lastSent == nugget.part->getCoordinateFrame());
			RBXASSERT((*iter).biggestSize == Nugget::minSize());
			RBXASSERT((*iter).errorStepId == 0);
			++iter;
		}
		else
			RBXASSERT(0);

		if (bitStream->GetNumberOfBytesUsed() > mtuSize)
		{
			sendPhysicsPacket(replicator, bitStream, packetPriority, stats);
			bitStream.reset();
		}
	}

	if (bitStream)
		sendPhysicsPacket(replicator, bitStream, packetPriority, stats);

	return packetCount;
}





















































































































































































void ErrorCompPhysicsSender::onAddingAssembly(shared_ptr<Instance> assembly)
{
	shared_ptr<PartInstance> part = Instance::fastSharedDynamicCast<PartInstance>(assembly);
	RBXASSERT(part);

	newMovingAssemblies.push_back(part);
}

void ErrorCompPhysicsSender::addNugget(PartInstance& part)
{
	addNugget2(shared_from(&part));
}

void ErrorCompPhysicsSender::addNugget2(shared_ptr<PartInstance> part)
{
	// try add item to map
	std::pair<NuggetMap::iterator, bool> result = nuggetMap.insert(std::make_pair(part, Nugget(part)));

	// add succeeded
	if (result.second)
	{
		// put new nugget to end of send list, it'll get updated next step()
		SortedNuggetList::iterator iter = nuggetSendList.insert(nuggetSendList.end(), result.first->second);
		nuggetUpdateList.push_front(iter);

		iter->updateListIter = nuggetUpdateList.begin();
		iter->radius = part->getPartPrimitive()->getAssembly()->getLastComputedRadius();

	}
}

void ErrorCompPhysicsSender::removeNugget(shared_ptr<const PartInstance> part)
{
	NuggetMap::iterator iter = nuggetMap.find(part);
	RBXASSERT(iter != nuggetMap.end());

	nuggetSendList.erase(*iter->second.updateListIter);
	nuggetUpdateList.erase(iter->second.updateListIter);
	nuggetMap.erase(iter);
}

void ErrorCompPhysicsSender::onRemovedAssembly(shared_ptr<Instance> assembly)
{
	shared_ptr<const PartInstance> part = Instance::fastSharedDynamicCast<PartInstance>(assembly);
	RBXASSERT(part);

	removeNugget(part);
}

bool ErrorCompPhysicsSender::sendPhysicsData(RakNet::BitStream& bitStream, const Nugget& nugget)
{
	sendDetailed = nugget.sendDetailed;
    CoordinateFrame cFrame = nugget.lastSent;
    float accumulatedError;
	return PhysicsSender::sendPhysicsData(bitStream, nugget.part.get(), sendDetailed);
}

void ErrorCompPhysicsSender::writeAssembly(RakNet::BitStream& bitStream, const Assembly* assembly)
{
	STUB(0x7d000039);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

float ErrorCompPhysicsSender::Nugget::minDistance() {return 3.0f;}
float ErrorCompPhysicsSender::Nugget::maxDistance() {return 1000.0f;}
float ErrorCompPhysicsSender::Nugget::minSize()		{return 2.0f;}
float ErrorCompPhysicsSender::Nugget::maxSize()		{return 50.0f;}

ErrorCompPhysicsSender::Nugget::Nugget(shared_ptr<PartInstance> part)
	: part(part)			// indexes
	, error(0.0f)
	, errorStepId(-1)
	, lastSent(part->getCoordinateFrame())
	, biggestSize(minSize())
	, sendDetailed(true)
	, radius(0.0f)
{
}

// static
void ErrorCompPhysicsSender::Nugget::onSent(Nugget& nugget)			
{
	// part - no change
	// error - will be computed
	nugget.errorStepId = 0;
	nugget.lastSent = nugget.part->getCoordinateFrame();
	nugget.biggestSize = minSize();					// resets
}





















void ErrorCompPhysicsSender::Nugget::computeError(const CoordinateFrame& focus, const ModelInstance* focusModel, int stepId)
{
	RBXASSERT(part->getConstPartPrimitive()->getConstAssembly());

	if ((stepId % 20) == 0)
	{
		const Assembly* assembly = part->getConstPartPrimitive()->getConstAssembly();
		RBXASSERT(assembly);

		radius = assembly->getLastComputedRadius();
	}

	const CoordinateFrame& cf = part->getCoordinateFrame();

	// 1. Biggest Size
	biggestSize = G3D::clamp(2*radius, biggestSize, maxSize());
		
	// current
	float currentDistance = minDistance();			// There is no center of interest.  Location doesn't affect error
	if (focusModel)	{
		currentDistance = Math::taxiCabMagnitude(cf.translation - focus.translation) - radius;
		currentDistance = G3D::clamp(currentDistance, minDistance(), maxDistance());
	}

	// 2. Error
	// 3. Send Detailed
	if (part->isDescendantOf(focusModel)) {				// the character!
		error = std::numeric_limits<double>::max();
		sendDetailed = true;
	}
	else {
		const float positionalError = Math::taxiCabMagnitude(cf.translation - lastSent.translation);
		const float rotationError = Math::sumDeltaAxis(cf.rotation, lastSent.rotation) * radius * 0.2f;	// factor down - we are summing the axis
		error = biggestSize * biggestSize * (rotationError + positionalError) / currentDistance;
		sendDetailed = currentDistance < 20.0f;
	}

	// 4. errorStepId
	errorStepId = stepId;
}
#endif  // removing deprecated senders