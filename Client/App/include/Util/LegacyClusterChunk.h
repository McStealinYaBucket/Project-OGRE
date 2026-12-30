/* util/LegacyClusterChunk.h -- October 2013 reconstruction. The index arithmetic of the two cell
   orders ClusterCellIterator.h walks. Names are ours. */
#pragma once

#include "Util/G3DCore.h"

namespace RBX {

// A linear index over the whole terrain: x:5 z:5 y:4 within a region, then the region's x:4 z:4 y:2.
__forceinline void voxelFromIterationIndexInline(unsigned int index, Vector3int16* out)
{
	Vector3int16 v;
	v.x = (short)(((index >> 9) & 0x1e0) + (index & 0x1f));
	v.y = (short)(((index >> 18) & 0x30) + ((index >> 10) & 0xf));
	v.z = (short)(((index >> 13) & 0x1e0) + ((index >> 5) & 0x1f));
	*out = v;
}

// the out-of-line copy (STUDIO 0x00622100)
__declspec(noinline) inline void voxelFromIterationIndex(unsigned int index, Vector3int16* out)
{
	voxelFromIterationIndexInline(index, out);
}

__forceinline unsigned int iterationIndexFromVoxel(const Vector3int16& p)
{
	int x = p.x, y = p.y, z = p.z;
	int planes = ((y & ~0xf) << 8) | (y & 0xf);
	int blocks = (((z & ~0x1f) << 4) | x) & ~0x1f;
	return ((((planes * 2 | blocks) << 4) | (z & 0x1f)) << 5) | (x & 0x1f);
}

// The older order: one 16x16x16 chunk, x first, then z, then y (join data and streaming).
namespace LegacyClusterChunk {

struct Index
{
	int x, y, z;
	bool operator==(const Index& o) const { return x == o.x && y == o.y && z == o.z; }
};

extern int kMinChunkX, kMinChunkY, kMinChunkZ;          // STUDIO 0x00e9c804: -16, 0, -16
extern int kShiftX, kShiftY, kShiftZ;                   // STUDIO 0x00e9c81c: 4, 4, 4

inline Index chunkContaining(Vector3int16 cell)
{
	Index c;
	c.x = kMinChunkX + (cell.x >> kShiftX);
	c.y = kMinChunkY + (cell.y >> kShiftY);
	c.z = kMinChunkZ + (cell.z >> kShiftZ);
	return c;
}

inline Vector3int16 firstCellOf(const Index& c)
{
	return Vector3int16((short)((c.x - kMinChunkX) << kShiftX),
	                    (short)((c.y - kMinChunkY) << kShiftY),
	                    (short)((c.z - kMinChunkZ) << kShiftZ));
}

inline Vector3int16 offsetFromIndex(unsigned int index)
{
	return Vector3int16((short)(index & 0xf), (short)((index >> 8) & 0xf), (short)((index >> 4) & 0xf));
}

} // namespace LegacyClusterChunk

} // namespace RBX
