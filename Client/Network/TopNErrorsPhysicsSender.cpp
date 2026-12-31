/* TopNErrorsPhysicsSender.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2008 ROBLOX Corporation, All Rights Reserved */

#include "TopNErrorsPhysicsSender.h"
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
#include "Util.h"
//- #include "util/MovementHistory.h"
#include "util/VarInt.h"
#include "util/Http.h"
//- #include "v8world/DistributedPhysics.h"
#include "V8World/Mechanism.h"
#include "Util/Region2.h"
#include "rbx/RunningAverage.h"

using namespace RBX;
using namespace RBX::Network;

DYNAMIC_FASTINT(PhysicsCompressionSizeFilter)

DYNAMIC_FASTINTVARIABLE(PhysicsSenderBufferHealthThreasholdPercent, 40)
DYNAMIC_FASTINTVARIABLE(PhysicsSenderRotationThresholdThousandth, 20)

DYNAMIC_FASTFLAGVARIABLE(PhysicsSenderSleepingUpdate, false)
LOGVARIABLE(PhysicsSenderSleepingLog, 0);

DYNAMIC_FASTFLAGVARIABLE(PhysicsSenderUseOwnerTimestamp, false)
DYNAMIC_FASTFLAGVARIABLE(PhysicsSenderCheckPartInServiceBeforeSend, false)
DYNAMIC_FASTFLAGVARIABLE(DebugPhysicsSenderLogCacheMissToGA, false)

SYNCHRONIZED_FASTFLAG(PhysicsPacketSendWorldStepTimestamp)

#define CROSS_PACKET_COMPRESSION_DISTANCE_SQ_THRESHOLD 2500.0f
#define CROSS_PACKET_COMPRESSION_VELOCITY_THRESHOLD 15.0f

TopNErrorsPhysicsSender::TopNErrorsPhysicsSender(Replicator& replicator)
: PhysicsSender(replicator)
, stepId(0)
, sendId(0)
, sortId(0)
{
    if (replicator.isProtocolCompatible())
	    physicsPacketCache = shared_from(ServiceProvider::find<PhysicsPacketCache>(&replicator));
}

TopNErrorsPhysicsSender::~TopNErrorsPhysicsSender()
{
}

void TopNErrorsPhysicsSender::step()
{
	STUB(0x7d00001b);
}

namespace {
// FUNCTION: STUDIO 0x007b7680
// A byte (+0x150) of the part that owns the mechanism's root primitive; its name is unknown.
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

// STUB: STUDIO 0x00679d10
int TopNErrorsPhysicsSender::sendPacket(int maxPackets, PacketPriority packetPriority,
	ReplicatorStats::PhysicsSenderStats* stats)
{
	const size_t mtuSize = replicator.getPhysicsMtuSize();
	shared_ptr<RakNet::BitStream> bitStream;
	int packetCount = 0;
	int itemCount = 0;

	for (NuggetList::iterator iter = nuggetList.begin(); iter != nuggetList.end(); )
	{
		Nugget* nugget = *iter;
		if (!bitStream)
		{
			if (packetCount >= maxPackets)
				break;

			bitStream.reset(new RakNet::BitStream(mtuSize));
			++packetCount;
			*bitStream << static_cast<unsigned char>(0x1b);
			boost::uint64_t timestamp = RakNet::GetTime();
			if (isMechanismRootFlagged(nugget->part.get()))
			{
				RBXASSERT(timestamp >= nugget->part->raknetTime);
				if (nugget->part->raknetTime != 0)
					timestamp = nugget->part->raknetTime;
			}
			*bitStream << timestamp;
			*bitStream << static_cast<unsigned char>(0x85);
			if (SFFlag::getPhysicsPacketSendWorldStepTimestamp())
				*bitStream << timestamp;
		}

		RBXASSERT(nugget->part->PhysicsServiceHook::is_linked());

		sendDetailed = nugget->sendDetailed;
		if (!PhysicsSender::sendPhysicsData(*bitStream, nugget->part.get(), nugget->sendDetailed))
		{
			++iter;
			continue;
		}

		RBXASSERT(nugget->part->getConstPartPrimitive()->getConstAssembly());

		nugget->lastSent = nugget->part->getCoordinateFrame();

		RBXASSERT((*iter)->lastSent == nugget->part->getCoordinateFrame());

		++iter;
		++itemCount;

		if (bitStream->GetNumberOfBytesUsed() > mtuSize)
		{
			sendPhysicsPacket(replicator, bitStream, packetPriority, stats);
			bitStream.reset();
		}
	}

	if (bitStream)
		sendPhysicsPacket(replicator, bitStream, packetPriority, stats);

	// 2013 then samples itemCount into a running average at +0xc0, which the header does not declare.
	return packetCount;
}

























































































































void TopNErrorsPhysicsSender::onAddingAssembly(shared_ptr<Instance> assembly)
{
	shared_ptr<PartInstance> part = Instance::fastSharedDynamicCast<PartInstance>(assembly);
	RBXASSERT(part);

	newMovingAssemblies.push_back(part);
}

void TopNErrorsPhysicsSender::addNugget(PartInstance& part)
{
	addNugget2(shared_from(&part));
}

void TopNErrorsPhysicsSender::addNugget2(shared_ptr<PartInstance> part)
{
	// try add item to map
	std::pair<NuggetMap::iterator, bool> result = nuggetMap.insert(std::make_pair(part, Nugget(part)));

	// add succeeded
	if (result.second)
	{
		nuggetList.push_back(&(result.first->second));
	}
	else if( DFFlag::PhysicsSenderSleepingUpdate )
	{
		result.first->second.notInService = false;
	}
}

void TopNErrorsPhysicsSender::removeNugget(shared_ptr<const PartInstance> part)
{
	NuggetMap::iterator iter = nuggetMap.find(part);
	RBXASSERT(iter != nuggetMap.end());

	for (NuggetList::iterator i = nuggetList.begin(); i != nuggetList.end(); i++)
	{
		if (*i == &(iter->second))
		{
			nuggetList.erase(i);
			break;
		}
	}

	nuggetMap.erase(iter);
}

void TopNErrorsPhysicsSender::onRemovedAssembly(shared_ptr<Instance> assembly)
{
	shared_ptr<const PartInstance> part = Instance::fastSharedDynamicCast<PartInstance>(assembly);
	RBXASSERT(part);

	removeNugget(part);
}


bool TopNErrorsPhysicsSender::sendPhysicsData(RakNet::BitStream& bitStream, const Nugget& nugget, CoordinateFrame& outLastSendCFrame, float& accumulatedError, const PartInstance* playerHead)
{
	sendDetailed = nugget.sendDetailed;
	return PhysicsSender::sendPhysicsData(bitStream, nugget.part.get(), sendDetailed);
}

void TopNErrorsPhysicsSender::writeAssembly(RakNet::BitStream& bitStream, const Assembly* assembly)
{
	STUB(0x7d000098);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

float TopNErrorsPhysicsSender::Nugget::minDistance() {return 9.0f;}
float TopNErrorsPhysicsSender::Nugget::maxDistance() {return 1000000.0f;}
float TopNErrorsPhysicsSender::Nugget::minSize()		{return 2.0f;}
float TopNErrorsPhysicsSender::Nugget::maxSize()		{return 50.0f;}

TopNErrorsPhysicsSender::Nugget::Nugget(shared_ptr<PartInstance> part)
	: part(part)
	, error(0.0f)
	, lastSent(CoordinateFrame())
	, biggestSize(minSize())
	, sendDetailed(true)
	, notInService(false)
	, radius(0.0f)
    , lastSendTime(Time())
    , accumulatedError(0.f)
{
}

void TopNErrorsPhysicsSender::Nugget::onSent(const Time& t, const CoordinateFrame& cf, float err)			
{
	// part - no change
	// error - will be computed
	lastSent = cf;
    lastSendTime = t;
	accumulatedError = err;
}


void TopNErrorsPhysicsSender::Nugget::computeError(const CoordinateFrame& focus, const ModelInstance* focusModel, int stepId, const TopNErrorsPhysicsSender* sender)
{
	// Opt: getting assembly is expensive, only do this periodically 
	if ((stepId % 20) == 0)
	{
		const Assembly* assembly = part->getConstPartPrimitive()->getConstAssembly();
		RBXASSERT(assembly);

		radius = assembly->getLastComputedRadius();
		
		// 1. Biggest Size
		biggestSize = G3D::clamp(2*radius, minSize(), maxSize());
	}

	const CoordinateFrame& cf = part->getCoordinateFrame();
		
	// current
	float currentDistance = minDistance();			// There is no center of interest.  Location doesn't affect error
	if (focusModel)	{
		currentDistance = (cf.translation - focus.translation).squaredMagnitude() - radius*radius;
		currentDistance = G3D::clamp(currentDistance, minDistance(), maxDistance());
	}

	// 2. Error
	// 3. Send Detailed
	if (part->isDescendantOf(focusModel)) {				// the character!
		error = std::numeric_limits<float>::max();
		sendDetailed = true;
	}
	else {
		const float positionalError = Math::taxiCabMagnitude(cf.translation - lastSent.translation);
		const float rotationError = Math::sumDeltaAxis(cf.rotation, lastSent.rotation) * radius * 0.2f;	// factor down - we are summing the axis
		error = biggestSize * biggestSize * (rotationError + positionalError) / currentDistance;
		sendDetailed = currentDistance < 400.0f; /*20.0f * 20.0f */ // using square distance
		if (!sendDetailed)
		{
			// if it is a huge object, we send details otherwise it could be jittering due to heavy compression
            if (biggestSize > (float)(DFInt::PhysicsCompressionSizeFilter))
			{
				sendDetailed = true;
			}
		}
	}
}

void TopNErrorsPhysicsSender::writePV(RakNet::BitStream& bitStream, const Assembly* a, Compressor::CompressionType compressionType, bool crossPacketCompression)
{
	STUB(0x7d000097);
}

bool TopNErrorsPhysicsSender::writeMovementHistory(RakNet::BitStream& bitStream, const MovementHistory& history, const Assembly* assembly, const Time& lastSendTime, CoordinateFrame& lastSendCFrame, bool& hasMovement, Compressor::CompressionType compressionType, float& accumulatedError, const PartInstance* playerHead)
{
	STUB(0x7d000096);
	return bool();
}


bool TopNErrorsPhysicsSender::isSleepingRootPrimitive(const PartInstance* part)
{
	const Primitive* prim = part->getConstPartPrimitive();
	if(prim->getWorld() == NULL || !Assembly::isAssemblyRootPrimitive(prim))
	{
		return false;
	}

	// Modification of the objects radius after removal from service means that 
	// its maxRadius will be dirty causing its error calculation to stop being
	// thread safe.
	const Assembly* assembly = prim->getConstAssembly();
	if( assembly->isComputedRadiusDirty() )
	{
		return false;
	}

	// The ServerReplicator applies additional restrictions.
	// Search for:  RBXASSERT(getConstMechanismRootMovingPart(part) == part)

	const Primitive* p = Mechanism::getConstRootMovingPrimitive(part->getConstPartPrimitive());
	return PartInstance::fromConstPrimitive(p) == part;
}
