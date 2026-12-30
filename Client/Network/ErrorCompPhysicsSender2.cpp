/* ErrorCompPhysicsSender2.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2008 ROBLOX Corporation, All Rights Reserved */
#if 1 // removing deprecated senders, set to 0 when FastFlag RemoveUnusedPhysicsSenders is set to true and removed (delete this file)

#include "ErrorCompPhysicsSender2.h"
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
#include "V8World/Mechanism.h"
#include "BitStream.h"
#include "FastLog.h"
#include "rbx/RunningAverage.h"

using namespace RBX;
using namespace RBX::Network;

SYNCHRONIZED_FASTFLAG(PhysicsPacketSendWorldStepTimestamp)

#define NUM_GROUPS 4

ErrorCompPhysicsSender2::ErrorCompPhysicsSender2(Replicator& replicator)
: PhysicsSender(replicator)
, bucketIndex(0)
, stepId(0)
{

    if (replicator.isProtocolCompatible())
	    physicsPacketCache = shared_from(ServiceProvider::find<PhysicsPacketCache>(&replicator));

	for (int i = 0; i < NUM_GROUPS; i++)
	{
		nuggetSendGroups.push_back(Bucket());
	}
}

ErrorCompPhysicsSender2::~ErrorCompPhysicsSender2()
{
}



void ErrorCompPhysicsSender2::step()
{
	STUB(0x7d00000d);
}

void ErrorCompPhysicsSender2::calculateSendCount()
{
	bool last = true;
	int prev = nuggetSendGroups.size() - 1;
	for (int i = nuggetSendGroups.size() - 1; i >= 0; i--)
	{
		if (nuggetSendGroups[i].size() == 0)
		{
			nuggetSendGroups[i].targetSentCount = 0;
			nuggetSendGroups[i].sendCount = 0;
			continue;
		}
		// last non empty bucket always send 1
		if (last)
		{
			nuggetSendGroups[i].targetSentCount = 1;
			nuggetSendGroups[i].sendCount = 0;
			prev = i;
			last = false;
			continue;
		}

		// how many to send from this bucket before sending 1 item in next bucket, multiply by actual send count of next bucket count to keep ratio at 2:1
		float count = nuggetSendGroups[i].size() * 2.0f / nuggetSendGroups[prev].size() * nuggetSendGroups[prev].targetSentCount;

		nuggetSendGroups[i].targetSentCount = G3D::iCeil(count);
		
		prev = i;
	}
}


namespace {
bool isMechanismRootFlagged(const PartInstance* part)
{
	const Primitive* primitive = part->getConstPartPrimitive();
	if (!const_cast<Primitive*>(primitive)->getMechanism())
		return false;
	const Primitive* root = Mechanism::getConstRootMovingPrimitive(primitive);
	const PartInstance* rootPart = root ? PartInstance::fromPrimitive(const_cast<Primitive*>(root)) : NULL;
	return rootPart && *(reinterpret_cast<const bool*>(rootPart) + 0x150);
}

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

// STUB: STUDIO 0x0067cf60
int ErrorCompPhysicsSender2::sendPacket(int maxPackets, PacketPriority packetPriority,
	ReplicatorStats::PhysicsSenderStats* stats)
{
	const size_t mtuSize = replicator.getPhysicsMtuSize();
	shared_ptr<RakNet::BitStream> bitStream;
	int packetCount = 0;
	bool done = false;

	calculateSendCount();

	// One bit per bucket that may still have something to send.
	unsigned int pending = (1 << nuggetSendGroups.size()) - 1;
	while (pending && !done)
	{
		if (bucketIndex >= nuggetSendGroups.size())
			bucketIndex = 0;

		Bucket* curBucket = &nuggetSendGroups[bucketIndex];
		if (curBucket->nuggetList.size() == 0 || curBucket->iter->sendStepId == stepId)
		{
			pending &= ~(1 << bucketIndex);
			++bucketIndex;
			continue;
		}

		RBXASSERT(curBucket->iter != curBucket->nuggetList.end());

		while (curBucket->sendCount < curBucket->targetSentCount)
		{
			if (!bitStream)
			{
				if (packetCount >= maxPackets)
				{
					done = true;
					break;
				}

				bitStream.reset(new RakNet::BitStream(mtuSize));
				++packetCount;
				*bitStream << static_cast<unsigned char>(0x1b);
				boost::uint64_t timestamp = RakNet::GetTime();
				if (isMechanismRootFlagged(curBucket->iter->part.get()))
				{
					RBXASSERT(timestamp >= curBucket->iter->part->raknetTime);
					if (curBucket->iter->part->raknetTime != 0)
						timestamp = curBucket->iter->part->raknetTime;
				}
				*bitStream << timestamp;
				*bitStream << static_cast<unsigned char>(0x85);
				if (SFFlag::getPhysicsPacketSendWorldStepTimestamp())
					*bitStream << timestamp;
			}

			RBXASSERT(curBucket->iter != curBucket->nuggetList.end());
			Nugget& nugget = *curBucket->iter;

			if (!nugget.part->PhysicsServiceHook::is_linked())
			{
				removeNugget(nugget.part);
				if (curBucket->nuggetList.size() == 0)
					break;
			}
			else
			{
				RBXASSERT(curBucket->iter->sendStepId <= stepId);
				writeNugget(*bitStream, nugget);
				if (bitStream->GetNumberOfBytesUsed() > mtuSize)
				{
					sendPhysicsPacket(replicator, bitStream, packetPriority, stats);
					bitStream.reset();
				}
			}

			++curBucket->iter;
			++curBucket->sendCount;
			if (curBucket->iter == curBucket->nuggetList.end())
			{
				curBucket->iter = curBucket->nuggetList.begin();
				break;
			}
			RBXASSERT(curBucket->iter != curBucket->nuggetList.end());
		}

		if (curBucket->sendCount >= curBucket->targetSentCount)
			curBucket->sendCount = 0;
		++bucketIndex;
	}

	if (bitStream)
		sendPhysicsPacket(replicator, bitStream, packetPriority, stats);

	return packetCount;
}

bool ErrorCompPhysicsSender2::writeNugget(RakNet::BitStream& bitStream, Nugget& nugget)
{
	if (!sendPhysicsData(bitStream, nugget)) {
		nugget.sendStepId = stepId;
		return false;
	}

	if (nugget.part->getConstPartPrimitive()->getConstAssembly()) 
	{
		nugget.onSent(stepId);
		RBXASSERT(nugget.biggestSize == Nugget::minSize());
		RBXASSERT(nugget.errorStepId == 0);

		// move just sent item to front of update list
		nuggetUpdateList.splice(nuggetUpdateList.begin(), nuggetUpdateList, nugget.mapIter->second);

		// update iterators in map
		nugget.mapIter->second = nuggetUpdateList.begin();























































































































































































































		return true;
	}
	else
		RBXASSERT(0);

	return false;
}

void ErrorCompPhysicsSender2::onAddingAssembly(shared_ptr<Instance> assembly)
{
	shared_ptr<PartInstance> part = Instance::fastSharedDynamicCast<PartInstance>(assembly);
	RBXASSERT(part);

	newMovingAssemblies.push_back(part);
}

void ErrorCompPhysicsSender2::addNugget(PartInstance& part)
{
	addNugget2(shared_from(&part));
}

void ErrorCompPhysicsSender2::addNugget2(shared_ptr<PartInstance> part)
{
	// try add item to map
	std::pair<NuggetMap::iterator, bool> result = nuggetMap.insert(std::make_pair(part, nuggetUpdateList.end()));

	// add succeeded
	if (result.second)
	{
		int group = 0;
		NuggetIterator iter = nuggetSendGroups[group].push_back(part);
		iter->groupId = group;

		// add to send iterator to front of update list, so the nugget will be updated in step()
		nuggetUpdateList.push_front(iter);

		// set update iterator inside map
		result.first->second = nuggetUpdateList.begin();

		// cache map iterator inside nugget
		iter->mapIter = result.first;
	}
}

void ErrorCompPhysicsSender2::removeNugget(shared_ptr<const PartInstance> part)
{
	NuggetMap::iterator iter = nuggetMap.find(part);
	RBXASSERT(iter != nuggetMap.end());

	NuggetIterator nuggetIter = *iter->second;

	int groupID = nuggetIter->groupId;

	nuggetSendGroups[groupID].erase(nuggetIter);

	nuggetUpdateList.erase(iter->second);

	nuggetMap.erase(iter);
}

void ErrorCompPhysicsSender2::onRemovedAssembly(shared_ptr<Instance> assembly)
{
	shared_ptr<const PartInstance> part = Instance::fastSharedDynamicCast<PartInstance>(assembly);
	RBXASSERT(part);

	NuggetMap::iterator iter = nuggetMap.find(part);
	RBXASSERT(iter != nuggetMap.end());

	NuggetIterator nuggetIter = *iter->second;

	int groupID = nuggetIter->groupId;

	nuggetSendGroups[groupID].erase(nuggetIter);

	nuggetUpdateList.erase(iter->second);

	nuggetMap.erase(iter);
}

bool ErrorCompPhysicsSender2::sendPhysicsData(RakNet::BitStream& bitStream, const Nugget& nugget)
{
	sendDetailed = nugget.sendDetailed;
    CoordinateFrame cFrame = nugget.part->getCoordinateFrame();
    float accumulatedError;
	return PhysicsSender::sendPhysicsData(bitStream, nugget.part.get(), sendDetailed);
}

void ErrorCompPhysicsSender2::writeAssembly(RakNet::BitStream& bitStream, const Assembly* assembly)
{
	STUB(0x7d00003a);
}

ErrorCompPhysicsSender2::NuggetIterator ErrorCompPhysicsSender2::Bucket::push_back(shared_ptr<PartInstance> part)
{
	nuggetList.push_back(ErrorCompPhysicsSender2::Nugget(part));

	// set iterator at start of list if 1st item
	if (nuggetList.size() == 1)
		iter = nuggetList.begin();

	return --nuggetList.end();
}

ErrorCompPhysicsSender2::NuggetIterator ErrorCompPhysicsSender2::Bucket::splice(const NuggetIterator where, Bucket* from, const NuggetIterator first)
{
	if (this == from && where == first)
		return where;

	// splicing within self does not cause iterators to become invalid
	if (this != from && from->iter == first)
	{
		from->iter++;

		if (from->iter == from->nuggetList.end())
			from->iter = from->nuggetList.begin();
	}

	if (nuggetList.size() > 0)
	{
		nuggetList.splice(where, from->nuggetList, first);
		NuggetIterator temp = where;
		return --temp;
	}
	else
	{
		nuggetList.splice(nuggetList.begin(), from->nuggetList, first);
		iter = nuggetList.begin();
		return nuggetList.begin();
	}
}

void ErrorCompPhysicsSender2::Bucket::erase(const NuggetIterator where)
{
	if (iter == where)
	{
		iter = nuggetList.erase(where);
		if (iter == nuggetList.end())
			iter = nuggetList.begin();
	}
	else
		nuggetList.erase(where);

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

float ErrorCompPhysicsSender2::Nugget::minDistance()	{return 3.0f;}
float ErrorCompPhysicsSender2::Nugget::maxDistance()	{return 800.0f;}
float ErrorCompPhysicsSender2::Nugget::minSize()		{return 2.0f;}
float ErrorCompPhysicsSender2::Nugget::maxSize()		{return 25.0f;}
float ErrorCompPhysicsSender2::Nugget::midArea()		{return 312.5f;}

ErrorCompPhysicsSender2::Nugget::Nugget(shared_ptr<PartInstance> part)
	: part(part)			// indexes
	, errorStepId(-1)
	, sendStepId(-1)
	, biggestSize(minSize())
	, sendDetailed(true)
	, groupId(NUM_GROUPS-1)
{
}

ErrorCompPhysicsSender2::Nugget::~Nugget()
{
}

// static
void ErrorCompPhysicsSender2::Nugget::onSent(Nugget& nugget)			
{
	// part - no change
	nugget.errorStepId = 0;
	nugget.biggestSize = minSize();					// resets
}

void ErrorCompPhysicsSender2::Nugget::onSent(int stepId)
{
	// part - no change
	errorStepId = 0;
	sendStepId = stepId;
	biggestSize = minSize();					// resets
}

void ErrorCompPhysicsSender2::Nugget::computeDeltaError(const CoordinateFrame& focus, const ModelInstance* focusModel, int stepId)
{
	const Assembly* assembly = part->getConstPartPrimitive()->getConstAssembly();
	RBXASSERT(assembly);

	float radius = assembly->getLastComputedRadius();

	// 1. Biggest Size
	biggestSize = G3D::clamp(2*radius, biggestSize, maxSize());

	// current
	float currentDistance = minDistance();			// There is no center of interest.  Location doesn't affect error
	if (focusModel)	{
		currentDistance = Math::taxiCabMagnitude(part->getCoordinateFrame().translation - focus.translation) - radius;
		currentDistance = G3D::clamp(currentDistance, minDistance(), maxDistance());
	}

	float velocityError;
	float sizeError;

	// 2. Error
	// 3. Send Detailed
	if (part->isDescendantOf(focusModel)) {				// the character!
		groupId = 0;
		sendDetailed = true;
	}
	else 
	{
		// which group this object belongs to is initially set by the distance to player, then modified by the velocity and size
		float distance = currentDistance * NUM_GROUPS / maxDistance();
		
		float lVel = G3D::clamp(part->getLinearVelocity().squaredMagnitude(), 0.0f, 10000.0f);
		float rVel = G3D::clamp(part->getRotationalVelocity().squaredMagnitude(), 0.0f, 10000.0f);

		velocityError = -1 + ((lVel / 5000.0f * 0.80f) + (rVel/ 5000.0f * 0.25f));

		// -1 + (0 to 2), 0 == small object, 2 == big object
		sizeError = -1 + biggestSize * biggestSize / midArea();

		groupId = G3D::iRound(distance - sizeError - velocityError);
		groupId = G3D::clamp((double)groupId, 0, NUM_GROUPS - 1);

		sendDetailed = currentDistance < 20.0f;
	}

	// 4. errorStepId
	errorStepId = stepId;

	//const_cast<PartInstance*>(part.get())->setColor3(Color::colorFromError(groupId));

}
#endif  // removing deprecated senders