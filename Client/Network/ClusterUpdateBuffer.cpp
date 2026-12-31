// Network/ClusterUpdateBuffer.cpp -- October 2013 (see ClusterUpdateBuffer.h). pop()'s asserts keep
// their 2013 lines (89 and 105).

#include "ClusterUpdateBuffer.h"
#include "Voxel/Serializer.h"
#include "rbx/Debug.h"

namespace RBX {
namespace Network {

// the region's set: x + 16 z + 256 y
static __forceinline unsigned int setIndex(const Vector3int16& p)
{
	return ((p.z >> 1) & ~0xf) + (p.x >> 5) + ((p.y & ~0xf) << 4);
}

static __forceinline unsigned int offsetInRegion(const Vector3int16& p)
{
	return ((((p.y & 0xf) << 5) + (p.z & 0x1f)) << 5) + (p.x & 0x1f);
}

// FUNCTION: PLAYER 0x005d9190
ClusterUpdateBuffer::ClusterUpdateBuffer()
	: sets(1024)
	, internalSize(0)
	, nextSet(0)
{
}

// FUNCTION: STUDIO 0x0066cd50
size_t ClusterUpdateBuffer::size() const
{
	return internalSize;
}

// FUNCTION: PLAYER 0x005d8df0
// FUNCTION: STUDIO 0x0066cd60
void ClusterUpdateBuffer::push(const Vector3int16& cellpos)
{
	internalSize += sets[setIndex(cellpos)].insert(offsetInRegion(cellpos));
}

// STUB: PLAYER 0x005d8e50
// FUNCTION: STUDIO 0x0066cdc0
bool ClusterUpdateBuffer::chk(const Vector3int16& cellpos) const
{
	return sets[setIndex(cellpos)].chk(offsetInRegion(cellpos));
}




































// STUB: PLAYER 0x005d8eb0
// STUB: STUDIO 0x0066ce20
void ClusterUpdateBuffer::pop(Vector3int16* out)
{
	RBXASSERT(internalSize > 0);
	for (unsigned int i = 0; i < 1024; ++i)
	{
		UintSet& set = sets[(nextSet + i) & 0x3ff];
		if (set.size() > 0)
		{
			nextSet = (nextSet + i) & 0x3ff;
			unsigned int value;
			set.pop(&value);
			*out = Vector3int16((nextSet & 0xf) << 5, ((nextSet >> 8) & 3) << 4, ((nextSet >> 4) & 0xf) << 5);
			out->x += value & 0x1f;
			out->z += (value >> 5) & 0x1f;
			out->y += (value >> 10) & 0xf;
			--internalSize;
			return;
		}
	}
	RBXASSERT(false);
}

} // namespace Network
} // namespace RBX

// --- terrain codec instantiations: encodeCells' callers (STUDIO 0x0062e4f0..) are not written yet ---
namespace RBX {
namespace LegacyClusterChunk {
int kMinChunkX = -16, kMinChunkY = 0, kMinChunkZ = -16;
int kShiftX = 4, kShiftY = 4, kShiftZ = 4;
} // namespace LegacyClusterChunk

namespace Voxel {
template void Serializer::encodeCells<ClusterCellIterator, RakNet::BitStream, Grid>(
	const Grid*, ClusterCellIterator&, RakNet::BitStream*, int) const;
template void Serializer::encodeCells<Network::ClusterUpdateBuffer, RakNet::BitStream, Grid>(
	const Grid*, Network::ClusterUpdateBuffer&, RakNet::BitStream*, int) const;
template void Serializer::encodeCells<OneQuarterClusterChunkCellIterator, RakNet::BitStream, Grid>(
	const Grid*, OneQuarterClusterChunkCellIterator&, RakNet::BitStream*, int) const;

#ifdef OGRE_TARGET_STUDIO
template void Serializer::encodeFromPosition<ClusterCellIterator, RakNet::BitStream, Grid, LegacyClusterStorage>(
	const Grid*, Vector3int16&, const SpatialRegion::Id&, const Region<LegacyClusterStorage>&,
	History&, ClusterCellIterator&, RakNet::BitStream*) const;
template void Serializer::encodeFromPosition<Network::ClusterUpdateBuffer, RakNet::BitStream, Grid, LegacyClusterStorage>(
	const Grid*, Vector3int16&, const SpatialRegion::Id&, const Region<LegacyClusterStorage>&,
	History&, Network::ClusterUpdateBuffer&, RakNet::BitStream*) const;
template void Serializer::encodeFromPosition<OneQuarterClusterChunkCellIterator, RakNet::BitStream, Grid, LegacyClusterStorage>(
	const Grid*, Vector3int16&, const SpatialRegion::Id&, const Region<LegacyClusterStorage>&,
	History&, OneQuarterClusterChunkCellIterator&, RakNet::BitStream*) const;
#endif
} // namespace Voxel
} // namespace RBX
DECOMP_SIZE_ASSERT(RBX::UintSet, 0x2c);
