#pragma once

// Network/Replicator.StreamJob.h -- October 2013, partial. Replicator+0x2184 holds it.
// Layout evidence: RegionSet at +0x224, numClientInstanceQuota at +0x244,
// regionIterator at +0x24c, readyToWork at +0x2a5 (ctor PLAYER 0x005d2220, STUDIO 0x006709d0).

#include "Replicator.h"
#include "Util/Extents.h"
#include "V8DataModel/Workspace.h"
#include <boost/unordered_set.hpp>
#include <map>

namespace RBX {
namespace StreamRegion {
	// Minimal 2013 ID used by this StreamJob; the full Voxel/SpatialHash helpers stay out of this pass.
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
	};

	std::size_t hash_value(const Id& key);
}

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
