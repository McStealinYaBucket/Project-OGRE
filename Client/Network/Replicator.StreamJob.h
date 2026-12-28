#pragma once

// Network/Replicator.StreamJob.h -- October 2013, partial. Replicator+0x2184 holds it.
// Layout evidence: RegionSet at +0x224, numClientInstanceQuota at +0x244,
// regionIterator at +0x24c, readyToWork at +0x2a5 (ctor PLAYER 0x005d2220, STUDIO 0x006709d0).

#include "Replicator.h"
#include "Util/Extents.h"
#include "Util/Vector3int32.h"
#include "V8World/ContactManagerSpatialHash.h"
#include <cstdlib>
#include "V8DataModel/Workspace.h"
#include <boost/unordered_set.hpp>
#include <map>

namespace RBX {
// 2013's Util/StreamRegion.h, the parts StreamJob needs: App's copy of that header also wants the voxel headers,
// which are not written yet.
namespace StreamRegion {
	namespace Constants {
		const int kMinNumPlayableRegion = 3 * 3 * 3;
	}
	namespace _PrivateConstants {
		const Vector3int32 kRegionDimensionInStudsAsBitShifts(6, 6, 6);     // PLAYER 0x00d26918
	}

	class Id
	{
		Vector3int32 internalValue;
	public:
		Id() : internalValue(Vector3int32(0, 0, 0)) {}
		explicit Id(const Vector3int32& internalValue) : internalValue(internalValue) {}
		Id(int x, int y, int z) : internalValue(Vector3int32(x, y, z)) {}

		const Vector3int32& value() const { return internalValue; }
		Id operator+(const Vector3int32& other) const { return Id(internalValue + other); }
		Id operator+(const Id& other) const { return Id(internalValue + other.internalValue); }
		bool operator==(const Id& other) const { return internalValue == other.internalValue; }
		bool operator!=(const Id& other) const { return internalValue != other.internalValue; }

		static int streamGridCellSizeInStuds()
		{
			return static_cast<int>(SpatialHashStatic::hashGridSize(CONTACTMANAGER_MAXLEVELS - 1));
		}

		static int getRegionLongestAxisDistance(Id r1, Id r2)
		{
			int xDistance = abs(r1.value().x - r2.value().x);
			int yDistance = abs(r1.value().y - r2.value().y);
			int zDistance = abs(r1.value().z - r2.value().z);
			int result = xDistance;
			if (yDistance > result)
				result = yDistance;
			if (zDistance > result)
				result = zDistance;
			return result;
		}
	};

	std::size_t hash_value(const Id& key);

	inline const Vector3int32& gridCellDimension()
	{
		static Vector3int32 v = Vector3int32(Id::streamGridCellSizeInStuds(), Id::streamGridCellSizeInStuds(), Id::streamGridCellSizeInStuds());
		return v;
	}

	inline const Vector3int32& gridCellHalfDimension()
	{
		static Vector3int32 v = Vector3int32(Id::streamGridCellSizeInStuds() / 2, Id::streamGridCellSizeInStuds() / 2, Id::streamGridCellSizeInStuds() / 2);
		return v;
	}

	inline Id regionContainingWorldPosition(const Vector3& worldPos)
	{
		Vector3int32 floorPos = Vector3int32::floor(worldPos);
		return Id(floorPos >> _PrivateConstants::kRegionDimensionInStudsAsBitShifts);
	}
}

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
};

} // namespace Network
} // namespace RBX
