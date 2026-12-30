// Network/ClusterUpdateBuffer.h -- October 2013, partial: the cells waiting to be sent. One set per
// terrain region (16 x 4 x 16 of them, 0x2c bytes each, its vector at +0x18; _Destroy PLAYER
// 0x00598bf0), the number of cells held, and the region pop() resumes at (ctor PLAYER 0x005d9190).
// The set is RBX::UintSet (App/util/UintSet.cpp by its asserts), not written yet.

#pragma once

#include "decomp.h"
#include <vector>
#include "Util/G3DCore.h"
#include "Util/NormalId.h"
#include "Util/LegacyClusterChunk.h"

namespace RBX {

// SIZE 0x2c
class UintSet
{
	undefined m_unk0x00[0x18];                  // 0x00
	std::vector<undefined4> m_unk0x18;          // 0x18
	undefined4 m_unk0x28;                       // 0x28

public:
	unsigned int size() const;                  // STUDIO 0x00915cd0
	bool chk(unsigned int value) const;         // STUDIO 0x00915ce0
	void pop(unsigned int* out);                // STUDIO 0x00915d30
	bool insert(unsigned int value);            // STUDIO 0x00916120
};

namespace Network {

// SIZE 0x18
class ClusterUpdateBuffer
{
public:
	ClusterUpdateBuffer();

	size_t size() const;
	void push(const Vector3int16& cellpos);
	bool chk(const Vector3int16& cellpos) const;
	void pop(Vector3int16* out);

	// the same order ClusterCellIterator walks
	static __declspec(noinline) void nextCellInIterationOrder(const Vector3int16& cellpos, Vector3int16* out)
	{
		voxelFromIterationIndex(iterationIndexFromVoxel(cellpos) + 1, out);
	}
	static __forceinline void advance(const Vector3int16& cellpos, Vector3int16* out)
	{
		voxelFromIterationIndexInline(iterationIndexFromVoxel(cellpos) + 1, out);
	}

private:
	std::vector<UintSet> sets;                  // 0x00
	unsigned int internalSize;                  // 0x10
	unsigned int nextSet;                       // 0x14
};

} // namespace Network
} // namespace RBX
