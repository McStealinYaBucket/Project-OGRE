#pragma once

// Network/Replicator.StreamJob.h -- October 2013, partial. Replicator+0x2184 holds it.
// Layout evidence: RegionSet at +0x224, numClientInstanceQuota at +0x244,
// regionIterator at +0x24c, readyToWork at +0x2a5 (ctor PLAYER 0x005d2220, STUDIO 0x006709d0).

#include "Replicator.h"
#include "decomp.h"
#include "Util/StreamRegion.h"
#include "Util/Extents.h"
#include "Util/Vector3int32.h"
#include "V8World/ContactManagerSpatialHash.h"
#include <cstdlib>
#include "V8DataModel/Workspace.h"
#include <boost/unordered_set.hpp>
#include <map>
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
// 2013's Util/StreamRegion.h, the parts StreamJob needs: App's copy of that header also wants the voxel headers,
// which are not written yet.


RakNet::BitStream& operator<<(RakNet::BitStream& stream, const StreamRegion::Id& id);
RakNet::BitStream& operator>>(RakNet::BitStream& stream, StreamRegion::Id& id);

namespace Network {

class Replicator::StreamJob : public ReplicatorJob
{
	undefined4 m_unk0x220;                         // +0x220 CoarseMovementCallback placeholder
private:
	class StreamRegionIterator
	{
		StreamRegion::Id worldMinRegion;       // +0x00
		StreamRegion::Id worldMaxRegion;       // +0x0c
		StreamRegion::Id currentRegion;        // +0x18
		Vector3 centerPosition;                // +0x24 (absolute +0x270)
		StreamRegion::Id centerRegion;         // +0x30
		int regionRadius;                      // +0x3c
		int clientMaxRegionRadius;             // +0x40
		int serverMaxRegionRadius;             // +0x44
		// Nodes hold a float and an Id (isnil at +0x1d); sortNextNRegions (iOS name, 0x005d0650) fills it. Name unproven.
		std::multimap<float, StreamRegion::Id> sortedRegions; // +0x48
		Workspace* workspace;                  // +0x54

	public:
		StreamRegionIterator(Replicator& replicator);

		bool resetCenter(const Vector3& worldPos, bool force);
		void updateWorldExtents();
		// The next region outward from the center; false once every region in range has been given.
		bool getNextRegion(StreamRegion::Id& regionId);
		// Fills sortedRegions with the next N regions by distance from the center.
		void sortNextNRegions(unsigned int numRegions);
		int getMaxRegionRadius() const { return clientMaxRegionRadius < serverMaxRegionRadius ? clientMaxRegionRadius : serverMaxRegionRadius; }
		void setClientMaxRegionRadius(int value) { clientMaxRegionRadius = value; }

		Extents possibleExtentsStreamed() const;
		const Vector3& getCenterPosition() const { return centerPosition; }
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		const StreamRegion::Id& getCenterRegion() const { return centerRegion; }
		const StreamRegion::Id& getCurrentRegion() const { return currentRegion; }
		int getRadius() const { return regionRadius; }
		bool isRegionInTerrainBoundaries(const StreamRegion::Id &regionId) const;
	// --- end of 2016 members ---
	};

	typedef boost::unordered_set<StreamRegion::Id> RegionSet;
	RegionSet collectedRegions;                  // +0x224
	float dataSendRate;                          // +0x23c (ObscureValue<float>)
	PacketPriority packetPriority;               // +0x240
	int numClientInstanceQuota;                  // +0x244
	int numCollectedInstances;                   // +0x248
	StreamRegionIterator regionIterator;         // +0x24c
	bool m_unk0x2a4;                             // +0x2a4 setStreamCenter writes 1
	bool readyToWork;                            // +0x2a5
	int numPacketsPerStep;                       // +0x2a8
	RBX::Timer<RBX::Time::Fast> networkHealthCheckTimer; // +0x2b0
	// pendingItems, its connections and counters: not declared yet (onServiceProvider news 0x398, STUDIO)
	undefined m_unk0x2b8[0x398 - 0x2b8];

	bool setStreamCenter(const G3D::Vector3& worldPos, bool force);
	void sendNRegions(unsigned int numRegions);                 // PLAYER 0x005d2760
	bool collectPartsFromNextRegion(bool force, bool highPriority); // PLAYER 0x005d1aa0 (iOS name; parameter names unproven)
	void clearPendingItems();                                   // PLAYER 0x005d0de0 (2016 name)

	/*override*/ Time::Interval sleepTime(const Stats& stats);  // vtable+0x04
	/*override*/ Error error(const Stats& stats);               // vtable+0x08

public:
	void setReady(bool isReady) { readyToWork = isReady; }

	void sendPackets(int maxPackets);                         // PLAYER 0x005cff10
	void updateClientQuota(int diff, short maxRegionRadius);  // PLAYER 0x005d1310
	void receiveInstanceGcMessage(const Guid::Data& id);      // PLAYER 0x005d25f0
	void readRegionRemoval(RakNet::BitStream& bitStream);     // PLAYER 0x005d2860
	void readInstanceRemoval(RakNet::BitStream& bitStream);   // PLAYER 0x005d29f0

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
//- StreamDataItem(Replicator* replicator, const StreamRegion::Id &id, StreamRegion::Id &lastId) : JoinDataItem(replicator),
//- regionId(id), lastSentRegionId(lastId), instancesSentLastWrite(0), streamedTerrain(false)
//- {
//- STUB(0x7d000010);
//- }
		bool write(RakNet::BitStream& bitStream);
		int getInstancesSentLastWrite() const {
	STUB(0x7d000014);
	return int();
}
		const StreamRegion::Id getRegionId() const {
	STUB(0x7d000013);
	return StreamRegion::Id();
}
		bool didStreamTerrain() const {
	STUB(0x7d000012);
	return bool();
}
		void setStreamedTerrain() {
	STUB(0x7d000011);
}
		//- static shared_ptr<DeserializedStreamDataItem> read(Replicator& replicator, RakNet::BitStream& inBitstream);
	// --- end of 2016 members ---

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		enum RegionIteratorSuccessor
			{
			ITER_NONE = 0, //00
			ITER_INCY = 1, //01
			ITER_INCZ = 2, //10
			ITER_INCX = 3, //11
			};
		//- typedef std::deque<StreamDataItem*> PendingItemsList;
		//- typedef std::multimap<float, StreamDataItem*> SortedPendingItemsList;
		StreamJob(Replicator& replicator);
		int getClientInstanceQuota() {
	STUB(0x7d00000f);
	return int();
}
		bool isRegionCollected(const StreamRegion::Id& regionId) const;
		bool isRegionInPendingStreamItemQueue(const StreamRegion::Id& regionId) const;
		bool isInStreamedRegions(const Extents& ext) const;
		bool isAreaInStreamedRadius(const Vector3& center, float radius) const;
		void setupListeners(Player* player);
		//- void adjustSimulationOwnershipRange(Region2::WeightedPoint* updatee);
		bool getReady() {
	STUB(0x7d00000e);
	return bool();
}
		void addInstanceToRegularQueue(shared_ptr<Instance> instance);
		void addInstanceAndDescendantsToRegularQueue(shared_ptr<Instance> instance);
		void unregisterCoarsePrimitiveCallback();
		//- void coarsePrimitiveMovement(Primitive* p, const UpdateInfo& info);
		float getPriorityAmplifier();
		TaskScheduler::StepResult stepDataModelJob(const Stats& stats);
		//- bool streamTerrain(StreamDataItem &item);
		//- void addInstanceToStreamQueue(shared_ptr<Instance> instance, StreamDataItem *item);
		//- size_t addInstanceAndDescendantsToStreamQueue(shared_ptr<Instance> instance, StreamDataItem* item);
		bool getNextUncollectedRegion(StreamRegion::Id &regionId);
		bool collectPartsForMinPlayerArea();
		void onPlayerCharacterAdd(shared_ptr<Instance> character);
		bool setStreamCenterAndSentMinRegions(const Vector3& worldPos, const bool forceSet);
	// --- end of 2016 members ---
};

} // namespace Network
} // namespace RBX
