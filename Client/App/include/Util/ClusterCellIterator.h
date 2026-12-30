/* util/ClusterCellIterator.h -- October 2013 reconstruction. The two orders the terrain codec walks
   cells in. Both pop() asserts keep their 2013 lines (44 and 93); member names are ours. */
#pragma once

#include "Util/G3DCore.h"
#include "rbx/Debug.h"
#include "Util/LegacyClusterChunk.h"

namespace RBX {

// Cells in iteration order from a start index.
class ClusterCellIterator
{
	unsigned int internalSize;
	unsigned int index;

public:
	// 2013 calls this copy (STUDIO 0x00622160) at some sites and expands advance() at others
	static __declspec(noinline) void nextCellInIterationOrder(const Vector3int16& cell, Vector3int16* out)
	{
		voxelFromIterationIndex(iterationIndexFromVoxel(cell) + 1, out);
	}
	static __forceinline void advance(const Vector3int16& cell, Vector3int16* out)
	{
		voxelFromIterationIndexInline(iterationIndexFromVoxel(cell) + 1, out);
	}

	unsigned int size() const { return internalSize; }
	bool chk(const Vector3int16&) const { return internalSize > 0; }












	__forceinline void pop(Vector3int16* out)
	{
		RBXASSERT(internalSize);
		voxelFromIterationIndexInline(index, out);
		--internalSize;
		++index;
	}
};

class OneQuarterClusterChunkCellIterator
{
	Vector3int16 base;
	unsigned short index;
	unsigned short internalSize;
	LegacyClusterChunk::Index chunk;

public:
	static __declspec(noinline) void nextCellInIterationOrder(const Vector3int16& cell, Vector3int16* out)
	{
		Vector3int16 first = LegacyClusterChunk::firstCellOf(LegacyClusterChunk::chunkContaining(cell));
		Vector3int16 local = cell - first;
		unsigned int next = ((((local.y << 4) | local.z) << 4) | local.x) + 1;
		*out = LegacyClusterChunk::offsetFromIndex(next) + first;
	}
	static void advance(const Vector3int16& cell, Vector3int16* out) { nextCellInIterationOrder(cell, out); }

	unsigned int size() const { return internalSize; }
	bool chk(const Vector3int16& cell) const
	{
		return internalSize > 0 && LegacyClusterChunk::chunkContaining(cell) == chunk;
	}


















	__forceinline void pop(Vector3int16* out)
	{
		RBXASSERT(internalSize);
		*out = base + LegacyClusterChunk::offsetFromIndex(index);
		++index;
		--internalSize;
	}
};

} // namespace RBX
