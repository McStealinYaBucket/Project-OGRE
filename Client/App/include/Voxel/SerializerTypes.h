/* Voxel/SerializerTypes.h -- October 2013 reconstruction: what Serializer.h works on besides the grid. */
#pragma once

#include "Util/G3DCore.h"
#include "Voxel/Grid.h"
#include <vector>

namespace RBX {

namespace Network { class ClusterUpdateBuffer; }

namespace Voxel {

// The pre-voxel-grid terrain: one flat array of the whole 512x64x512 world (STUDIO only).
struct LegacyClusterStorage
{
	static const int kXOffsetMultiplier;                  // STUDIO 0x00eeab90: 1
	static const int kYOffsetMultiplier;                  // 0x00eeab94: 0x40000
	static const int kZOffsetMultiplier;                  // 0x00eeab98: 512

	std::vector<Cell>* cells;
	std::vector<unsigned char>* materials;

	const std::vector<Cell>& getConstData() const { return *cells; }
	const std::vector<unsigned char>& getConstMaterial() const { return *materials; }
	int voxelCoordToArrayIndex(const Vector3int16& p) const
	{
		return p.x * kXOffsetMultiplier + p.y * kYOffsetMultiplier + p.z * kZOffsetMultiplier;
	}
};

// Cells the receiver has changed itself and not yet sent are not overwritten.
struct ClusterUpdateFilter
{
	const Network::ClusterUpdateBuffer* buffer;
	bool enabled;
};

// The receiver writes into the grid (PLAYER) or through the cluster part (STUDIO).
inline void setClusterCell(Grid* grid, const Vector3int16& pos, const Cell& cell, CellMaterial material)
{
	grid->setCell(pos, cell, material);
}

template<class Cluster>
inline void setClusterCell(Cluster* cluster, const Vector3int16& pos, const Cell& cell, CellMaterial material)
{
	cluster->setCellInternal(pos, cell, material, true);
}

} // namespace Voxel
} // namespace RBX
