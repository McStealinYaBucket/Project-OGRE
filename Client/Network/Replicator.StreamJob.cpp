// Network/Replicator.StreamJob.cpp -- October 2013, partial (see Replicator.StreamJob.h).

#include "Replicator.StreamJob.h"
#include "FastLog.h"
#include "Util/standardout.h"
#include "decomp.h"
#include "V8World/World.h"
#include "Util/Region2.h"

DYNAMIC_LOGGROUP(PartStreamingRequests)
DYNAMIC_FASTINTVARIABLE(MaxStreamPacketsPerStep, 16)
DYNAMIC_FASTINTVARIABLE(MaxServerStreamRegionRadius, 16)

namespace RBX {
namespace Network {

// STUB: PLAYER 0x005d0a70
// STUB: STUDIO 0x0066f260
Replicator::StreamJob::StreamRegionIterator::StreamRegionIterator(Replicator& replicator)
	: regionRadius(0)
	, clientMaxRegionRadius(0x7FFF)
	, serverMaxRegionRadius(DFInt::MaxServerStreamRegionRadius)
	, workspace(ServiceProvider::find<Workspace>(&replicator))
{
}

// FUNCTION: PLAYER 0x005d0b30
// FUNCTION: STUDIO 0x0066f320
bool Replicator::StreamJob::StreamRegionIterator::resetCenter(const Vector3& worldPos, bool force)
{
	StreamRegion::Id newCenterRegion = StreamRegion::regionContainingWorldPosition(worldPos);
	if (centerRegion == newCenterRegion && !force)
		return false;

	Vector3 newCenterPos = (newCenterRegion.value() * StreamRegion::gridCellDimension() + StreamRegion::gridCellHalfDimension()).toVector3();
	float distToCurCenterPos = (worldPos - centerPosition).squaredMagnitude();
	float distToNewCenterPos = (worldPos - newCenterPos).squaredMagnitude();
	if (force || fabsf(distToNewCenterPos - distToCurCenterPos) > 1024.0f)
	{
		centerPosition = newCenterPos;
		currentRegion = centerRegion = newCenterRegion;
		regionRadius = 0;
		sortNextNRegions(StreamRegion::Constants::kMinNumPlayableRegion);

		FASTLOG3F(DFLog::PartStreamingRequests, "centerPosition: (%f,%f,%f)", centerPosition.x, centerPosition.y, centerPosition.z);
		FASTLOG3(DFLog::PartStreamingRequests, "worldMinRegion: (%d,%d,%d)", worldMinRegion.value().x, worldMinRegion.value().y, worldMinRegion.value().z);
		FASTLOG3(DFLog::PartStreamingRequests, "worldMaxRegion: (%d,%d,%d)", worldMaxRegion.value().x, worldMaxRegion.value().y, worldMaxRegion.value().z);
		FASTLOG3(DFLog::PartStreamingRequests, "centerRegion: (%d,%d,%d)", centerRegion.value().x, centerRegion.value().y, centerRegion.value().z);
		return true;
	}
	return false;
}

// FUNCTION: PLAYER 0x005ceb60
// FUNCTION: STUDIO 0x0066d960
void Replicator::StreamJob::StreamRegionIterator::updateWorldExtents()
{
	if (workspace)
	{
		static Extents maxExtents = Extents(Vector3(-2e6, -2e6, -2e6), Vector3(2e6, 2e6, 2e6));
		Extents worldExtents = workspace->computeExtentsWorldFast();
		worldExtents = worldExtents.clampInsideOf(maxExtents);

		int gridSize = StreamRegion::Id::streamGridCellSizeInStuds();
		StreamRegion::Id newWorldMinRegion = StreamRegion::regionContainingWorldPosition(worldExtents.min() - Vector3(gridSize, gridSize, gridSize));
		StreamRegion::Id newWorldMaxRegion = StreamRegion::regionContainingWorldPosition(worldExtents.max() + Vector3(gridSize, gridSize, gridSize));
		if (worldMaxRegion != newWorldMaxRegion)
		{
			worldMaxRegion = newWorldMaxRegion;
			regionRadius = 0;
		}
		if (worldMinRegion != newWorldMinRegion)
		{
			worldMinRegion = newWorldMinRegion;
			regionRadius = 0;
		}



















		RBXASSERT(worldMinRegion != worldMaxRegion);
	}
	else
		RBXASSERT(false);
}

// FUNCTION: PLAYER 0x005ceac0
// FUNCTION: STUDIO 0x0066d8c0
Extents Replicator::StreamJob::StreamRegionIterator::possibleExtentsStreamed() const
{
	Vector3int32 min = (centerRegion + Vector3int32(-regionRadius, -regionRadius, -regionRadius)).value();
	Vector3int32 max = (centerRegion + Vector3int32(regionRadius, regionRadius, regionRadius)).value();
	return Extents(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));
}

// FUNCTION: PLAYER 0x005cefc0
// FUNCTION: STUDIO 0x0066dd60
bool Replicator::StreamJob::StreamRegionIterator::getNextRegion(StreamRegion::Id& regionId)
{


	RBXASSERT(worldMinRegion != worldMaxRegion);
	Vector3int32 current = currentRegion.value();
	while (regionRadius <= getMaxRegionRadius())
	{
		Vector3int32 minRegion = (centerRegion + Vector3int32(-regionRadius, -regionRadius, -regionRadius)).value();
		Vector3int32 maxRegion = (centerRegion + Vector3int32(regionRadius, regionRadius, regionRadius)).value();

		// The shell is past the world on every side.
		if (minRegion.x < worldMinRegion.value().x && minRegion.y < worldMinRegion.value().y && minRegion.z < worldMinRegion.value().z &&
			maxRegion.x > worldMaxRegion.value().x && maxRegion.y > worldMaxRegion.value().y && maxRegion.z > worldMaxRegion.value().z)
			return false;

		Vector3int32 adjustedMinRegion = minRegion.max(worldMinRegion.value());
		Vector3int32 adjustedMaxRegion = maxRegion.min(worldMaxRegion.value());

		if (current.y > adjustedMaxRegion.y)
		{
			current.y = adjustedMinRegion.y;
			++current.z;
			if (current.z > adjustedMaxRegion.z)
			{
				current.z = adjustedMinRegion.z;
				++current.x;
				if (current.x > adjustedMaxRegion.x)
				{
					++regionRadius;
					current = centerRegion.value() - Vector3int32(regionRadius, regionRadius, regionRadius);
					current = current.max(worldMinRegion.value());
					currentRegion = StreamRegion::Id(current);
				}
			}
		}
		else
		{
			// Inside the shell: given out at a smaller radius.
			if (current.x > minRegion.x && current.x < maxRegion.x && current.y > minRegion.y && current.y < maxRegion.y &&
				current.z > minRegion.z && current.z < maxRegion.z)
			{
				++current.y;
				currentRegion = StreamRegion::Id(current);
				continue;
			}
			regionId = StreamRegion::Id(current);
			++current.y;
			currentRegion = StreamRegion::Id(current);
			return true;
		}
	}
	return false;
}

// FUNCTION: PLAYER 0x005d0650
// FUNCTION: STUDIO 0x0066eec0
void Replicator::StreamJob::StreamRegionIterator::sortNextNRegions(unsigned int numRegions)
{
	sortedRegions.clear();
	updateWorldExtents();
	for (unsigned int i = 0; i < numRegions; ++i)
	{
		StreamRegion::Id regionId;
		if (!getNextRegion(regionId))
			break;
		int distance = StreamRegion::Id::getRegionLongestAxisDistance(centerRegion, regionId);
		sortedRegions.insert(std::pair<float, StreamRegion::Id>(distance, regionId));
	}
}

// STUB: PLAYER 0x005cff10
// STUB: STUDIO 0x0066e9f0
__declspec(noinline) void Replicator::StreamJob::sendPackets(int maxPackets)
{
	STUB(0x005cff10);
	RBX::Name::getNullName(); // stand-in cross-TU call (see receiveInstanceGcMessage)
}

// STUB: PLAYER 0x005d0de0
__declspec(noinline) void Replicator::StreamJob::clearPendingItems()
{
	STUB(0x005d0de0);
	RBX::Name::getNullName(); // stand-in cross-TU call (see receiveInstanceGcMessage)
}

// FUNCTION: PLAYER 0x005d1310
// FUNCTION: STUDIO 0x0066fb00
void Replicator::StreamJob::updateClientQuota(int diff, short maxRegionRadius)
{
	numClientInstanceQuota += diff;




























































































	RBXASSERT(numClientInstanceQuota>=0);
	if (numClientInstanceQuota == 0)
		clearPendingItems();
	regionIterator.setClientMaxRegionRadius(maxRegionRadius);

	FASTLOG2(DFLog::PartStreamingRequests, "Received new client instance quota: %d, max region radius: %d", numClientInstanceQuota, maxRegionRadius);
	if (replicator->settings().printStreamInstanceQuota)
		StandardOut::singleton()->printf(MESSAGE_INFO, "Received new client instance quota: %d, max region radius: %d", numClientInstanceQuota, maxRegionRadius);
}

// FUNCTION: PLAYER 0x005d12e0
// FUNCTION: STUDIO 0x0066fad0
Time::Interval Replicator::StreamJob::sleepTime(const Stats& stats)
{
	return computeStandardSleepTime(stats, dataSendRate);
}

// STUB: PLAYER 0x005cf2d0
// STUB: STUDIO 0x0066e070
Replicator::StreamJob::Error Replicator::StreamJob::error(const Stats& stats)
{
	Error result;
	if (replicator)
	{
		if (!canSendPacket(replicator, packetPriority))
			return result;
		result = computeStandardError(stats, dataSendRate);
	}
	return result;
}

// STUB: PLAYER 0x005d1aa0
// STUB: STUDIO 0x00670290
__declspec(noinline) bool Replicator::StreamJob::collectPartsFromNextRegion(bool force, bool highPriority)
{
	STUB(0x005d1aa0);
	RBX::Name::getNullName(); // stand-in cross-TU call (see receiveInstanceGcMessage)
	return false;
}

// FUNCTION: PLAYER 0x005d2760
// FUNCTION: STUDIO 0x00670f10
void Replicator::StreamJob::sendNRegions(unsigned int numRegions)
{
	unsigned int collected = 0;
	for (unsigned int i = 0; i < numRegions; ++i)
		collected += collectPartsFromNextRegion(true, true);
	if (collected > 0)
	{
		if (readyToWork)
			sendPackets(-1);
		m_unk0x2a4 = true;
	}
}

// STUB: PLAYER 0x005d25f0
// STUB: STUDIO 0x00670da0
__declspec(noinline) void Replicator::StreamJob::receiveInstanceGcMessage(const Guid::Data& id)
{
	STUB(0x005d25f0);
	RBX::Name::getNullName(); // stand-in cross-TU call: a same-TU STUB that clobbers nothing changes the caller's registers
}

// FUNCTION: PLAYER 0x005d2860
// STUB: STUDIO 0x00671010
void Replicator::StreamJob::readRegionRemoval(RakNet::BitStream& bitStream)
{
	StreamRegion::Id regionId;
	RBX::operator>>(bitStream, regionId);
	collectedRegions.erase(regionId);

	const Vector3int32& vv = regionId.value();
	Vector3 regionMin(vv.x, vv.y, vv.z);
	if (regionIterator.possibleExtentsStreamed().contains(regionMin))
		setStreamCenter(regionIterator.getCenterPosition(), true);

	boost::uint32_t numGuids;
	RBX::operator>>(bitStream, numGuids);
	bool compressed;
	RBX::operator>>(bitStream, compressed);

	RakNet::BitStream decompressedIds;
	RakNet::BitStream* idList;
	if (compressed)
	{
		std::string decompressedData;
		Replicator::decompressBitStream(bitStream, decompressedData);
		decompressedIds.Write(decompressedData.c_str(), decompressedData.length());
		idList = &decompressedIds;
	}
	else
	{
		idList = &bitStream;
	}

	for (boost::uint32_t i = 0; i < numGuids; ++i)
	{
		Guid::Data tmp;
		replicator->deserializeId(*idList, tmp);
		receiveInstanceGcMessage(tmp);
	}
}

// 94.1%: our Guid::Data local runs Guid::Scope's default ctor (name = &Name::getNullName()); 2013's (and
// iOS's) local is not initialized, so 2013's Scope has no initializing default ctor (App's Util/Guid.h).
// FUNCTION: PLAYER 0x005d29f0
// FUNCTION: STUDIO 0x006711a0
void Replicator::StreamJob::readInstanceRemoval(RakNet::BitStream& bitStream)
{
	Guid::Data id;
	replicator->deserializeId(bitStream, id);
	receiveInstanceGcMessage(id);
}

// FUNCTION: PLAYER 0x005d27b0
// FUNCTION: STUDIO 0x00670f60
bool Replicator::StreamJob::setStreamCenter(const G3D::Vector3& worldPos, bool force)
{
	if (regionIterator.resetCenter(worldPos, force))
	{



















































































































































































































































































































































































































































		RBXASSERT(numClientInstanceQuota >= 0);
		sendNRegions(StreamRegion::Constants::kMinNumPlayableRegion);
		return true;
	}
	return false;
}

} // namespace Network
} // namespace RBX

// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a63380, STUDIO 0x00b102d0).
#include "FastLog.h"
#include "Util/standardout.h"
LOGVARIABLE(NetworkStreaming, 0)

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Replicator.JoinDataItem.h"
#include "Replicator.ItemSender.h"
#include "ClientReplicator.h"
#include "rbx/DenseHash.h"
#include "V8DataModel/ModelInstance.h"
#include "v8world/ContactManager.h"
#include "v8world/ContactManagerSpatialHash.h"
#include "util/StreamRegion.h"
#include "Network/Players.h"
#include "Humanoid/Humanoid.h"
#include "decomp.h"
namespace RBX { namespace Network {
//- void DeserializedStreamDataItem::process(Replicator& replicator)
//- {
//- STUB(0x7d00007c);
//- }

//- bool Replicator::StreamJob::StreamDataItem::write(RakNet::BitStream& bitStream)
//- {
//- STUB(0x7d00007b);
//- }

//- Replicator::StreamJob::StreamJob(Replicator& replicator)
//- {
//- STUB(0x7d000180);
//- }

//- Replicator::StreamJob::~StreamJob()
//- {
//- STUB(0x7d0000fe);
//- }

void Replicator::StreamJob::unregisterCoarsePrimitiveCallback()
{
	STUB(0x7d000078);
}

bool Replicator::StreamJob::isRegionCollected(const StreamRegion::Id& regionId) const
{
    return collectedRegions.end() != collectedRegions.find(regionId);
}

bool Replicator::StreamJob::isRegionInPendingStreamItemQueue(const StreamRegion::Id& regionId) const
{
	STUB(0x7d000077);
	return bool();
}

bool Replicator::StreamJob::isInStreamedRegions(const Extents& ext) const
{
	STUB(0x7d000076);
	return bool();
}

bool Replicator::StreamJob::isAreaInStreamedRadius(const Vector3& center, float radius) const
{
	STUB(0x7d000075);
	return bool();
}

void Replicator::StreamJob::setupListeners(Player* player)
{
	STUB(0x7d0000de);
}

//- void Replicator::StreamJob::adjustSimulationOwnershipRange(Region2::WeightedPoint* updatee) {
//- STUB(0x7d0000dd);
//- }

float Replicator::StreamJob::getPriorityAmplifier()
{
	STUB(0x7d0000dc);
	return float();
}

//- bool Replicator::StreamJob::streamTerrain(StreamDataItem &item) {
//- STUB(0x7d0000db);
//- }

TaskScheduler::StepResult Replicator::StreamJob::stepDataModelJob(const Stats& stats) 
{
	STUB(0x7d0000da);
	return TaskScheduler::StepResult();
}

//- template<>
//- Replicator::StreamJob::StreamDataItem* Replicator::StreamJob::iteratorToItem(SortedPendingItemsList::iterator& iter)
//- {
//- STUB(0x7d0000d9);
//- return 0;
//- }

// namespace RBX


//- template <class Container>
//- int Replicator::StreamJob::sendItems(Container& itemList, int maxInstances, Time syncTime)
//- {
//- STUB(0x7d000126);
//- }

//- void Replicator::StreamJob::addInstanceToStreamQueue(shared_ptr<Instance> instance, StreamDataItem *item)
//- {
//- STUB(0x7d000125);
//- }

//- size_t Replicator::StreamJob::addInstanceAndDescendantsToStreamQueue(shared_ptr<Instance> instance, StreamDataItem* item) {
//- STUB(0x7d000124);
//- }

bool Replicator::StreamJob::getNextUncollectedRegion(StreamRegion::Id &regionId)
{
	bool foundRegion = false;
	while (!foundRegion && regionIterator.getNextRegion(regionId))
	{
		foundRegion = collectedRegions.end() == collectedRegions.find(regionId);
	}
	return foundRegion;
}

bool Replicator::StreamJob::collectPartsForMinPlayerArea()
{
	STUB(0x7d000123);
	return bool();
}

void Replicator::StreamJob::onPlayerCharacterAdd(boost::shared_ptr<Instance> character)
{
	STUB(0x7d000122);
}

//- void Replicator::StreamJob::onPlayerTorsoChanged(const Reflection::PropertyDescriptor* desc)
//- {
//- STUB(0x7d000121);
//- }

bool Replicator::StreamJob::setStreamCenterAndSentMinRegions(const Vector3& worldPos, const bool forceSet)
{
	if (!readyToWork)
		return false;

	if (regionIterator.resetCenter(worldPos, forceSet))
	{
		RBXASSERT (numClientInstanceQuota >= 0);
		
		clearPendingItems();

		// parts collected here should be marked as high priority and will be sent right away
		if (collectPartsForMinPlayerArea())
		{
			if (readyToWork)
				sendPackets(1);
		}

		return true;
	}

	return false;
}

void Replicator::StreamJob::addInstanceToRegularQueue(shared_ptr<Instance> instance)
{
	replicator->addReplicationData(instance, true, true);
	replicator->addToPendingItemsList(instance);
}

void Replicator::StreamJob::addInstanceAndDescendantsToRegularQueue(shared_ptr<Instance> instance) {
	addInstanceToRegularQueue(instance);
	instance->visitDescendants(boost::bind(&Replicator::StreamJob::addInstanceToRegularQueue, this, _1));
}

//- void Replicator::StreamJob::coarsePrimitiveMovement(Primitive* p, const UpdateInfo& info)
//- {
//- STUB(0x7d000120);
//- }
}}
// --- end of 2016 members ---

DECOMP_SIZE_ASSERT(RBX::Network::Replicator::StreamJob, 0x398);
