/* TerrainPartition.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2011 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "V8World/TerrainPartition.h"

#include "V8DataModel/MegaCluster.h"
#include "V8World/Primitive.h"
#include "Voxel/Grid.h"
#include "Voxel/Grid.Chunk.h"
#include "Voxel/Region.h"

//- #include "voxel2/Grid.h"

LOGGROUP(TerrainCellListener)

namespace RBX {

TerrainPartitionMega::TerrainPartitionMega(Voxel::Grid* voxelGrid)
    : voxelGrid(voxelGrid)
{
    voxelGrid->connectListener(this);
}

TerrainPartitionMega::~TerrainPartitionMega()
{
    voxelGrid->disconnectListener(this);
}

void TerrainPartitionMega::findCellsTouchingExtents(const Extents& extents, std::vector<Vector3int16>* found) const
{
    Extents clampedExtents = extents;

    if (!clampedExtents.clampToOverlap(Voxel::getTerrainExtents()))
    {
        return;
    }

    Vector3int16 minPos = Voxel::worldToCell_floor(clampedExtents.min());
    Vector3int16 maxPos = Voxel::worldToCell_floor(clampedExtents.max());

    SpatialRegion::Id minRegion = SpatialRegion::regionContainingVoxel(minPos);
    SpatialRegion::Id maxRegion = SpatialRegion::regionContainingVoxel(maxPos);

    for (int y = minRegion.value().y; y <= maxRegion.value().y; ++y)
    {
        for (int z = minRegion.value().z; z <= maxRegion.value().z; ++z)
        {
            for (int x = minRegion.value().x; x <= maxRegion.value().x; ++x)
            {
                SpatialRegion::Id region(x, y, z);

                if (const ChunkData* chunk = chunks.find(region))
                {
                    Region3int16 regionExtents = SpatialRegion::inclusiveVoxelExtentsOfRegion(region);

                    Vector3int16 minOffset = SpatialRegion::voxelCoordinateRelativeToEnclosingRegion(regionExtents.getMinPos().max(minPos));
                    Vector3int16 maxOffset = SpatialRegion::voxelCoordinateRelativeToEnclosingRegion(regionExtents.getMaxPos().min(maxPos));

                    findCellsInRegion(region, *chunk, minOffset, maxOffset, found);
                }
            }
        }
    }
}

inline unsigned int lsb(unsigned int value)
{
#ifdef _WIN32
	unsigned long bitPosition;
	_BitScanForward(&bitPosition, value);
	return bitPosition;
#else
	return ffs(value) - 1;
#endif
}

void TerrainPartitionMega::findCellsInRegion(const SpatialRegion::Id& region, const ChunkData& chunk, const Vector3int16& minOffset, const Vector3int16& maxOffset, std::vector<Vector3int16>* found) const
{
    Vector3int16 minSubOffset = minOffset >> Vector3int16(2, 1, 2);
    Vector3int16 maxSubOffset = maxOffset >> Vector3int16(2, 1, 2);

    Region3int16 offsetExtents(minOffset, maxOffset);

    for (int y = minSubOffset.y; y <= maxSubOffset.y; ++y)
    {
        for (int z = minSubOffset.z; z <= maxSubOffset.z; ++z)
        {
            for (int x = minSubOffset.x; x <= maxSubOffset.x; ++x)
            {
                unsigned int group = chunk.filled[y][z][x];

                // this group has certain bits set; let's just iterate through all of them
                while (group)
                {
                    unsigned int bit = lsb(group);

                    Vector3int16 pos((x << 2) | (bit & 3), (y << 1) | (bit >> 4), (z << 2) | ((bit >> 2) & 3));

                    if (offsetExtents.contains(pos))
                    {
                        found->push_back(SpatialRegion::globalVoxelCoordinateFromRegionAndRelativeCoordinate(region, pos));
                    }

                    group &= ~(1 << bit);
                }
            }
        }
    }
}

void TerrainPartitionMega::terrainCellChanged(const Voxel::CellChangeInfo& info)
{
	bool beforeNotSolid = info.beforeCell.solid.getBlock() == Voxel::CELL_BLOCK_Empty;
	bool afterNotSolid = info.afterCell.solid.getBlock() == Voxel::CELL_BLOCK_Empty;

	if (beforeNotSolid != afterNotSolid)
    {
        SpatialRegion::Id region = SpatialRegion::regionContainingVoxel(info.position);
        ChunkData& chunk = chunks.insert(region);

        Vector3int16 localPos = SpatialRegion::voxelCoordinateRelativeToEnclosingRegion(info.position);

        unsigned int bitPos = (localPos.x & 3) | ((localPos.z & 3) << 2) | ((localPos.y & 1) << 4);
        unsigned int bitMask = 1 << bitPos;

		if (beforeNotSolid)
        {
            RBXASSERT((chunk.filled[localPos.y >> 1][localPos.z >> 2][localPos.x >> 2] & bitMask) == 0);

            chunk.filled[localPos.y >> 1][localPos.z >> 2][localPos.x >> 2] |= bitMask;
            chunk.count++;
        }
		else
        {
            RBXASSERT((chunk.filled[localPos.y >> 1][localPos.z >> 2][localPos.x >> 2] & bitMask) != 0);

            chunk.filled[localPos.y >> 1][localPos.z >> 2][localPos.x >> 2] &= ~bitMask;
            chunk.count--;

            if (chunk.count == 0)
            {
                // last cell in the chunk, we don't need it any more
                chunks.erase(region);
            }
        }
	}
}

TerrainPartitionSmooth::TerrainPartitionSmooth(Voxel2::Grid* grid)
    : grid(grid)
{
	for (int min = 0; min < kChunkSize; ++min)
        for (int max = 0; max < kChunkSize; ++max)
		{
            uint64_t hor = 0;

            for (int z = min; z <= max; ++z)
				for (int x = 0; x < kChunkSize; ++x)
					hor |= 1ull << (z * kChunkSize + x);

            uint64_t ver = 0;

            for (int z = 0; z < kChunkSize; ++z)
                for (int x = min; x <= max; ++x)
					ver |= 1ull << (z * kChunkSize + x);

			masksHor[min][max] = hor;
			masksVer[min][max] = ver;
		}
}

TerrainPartitionSmooth::~TerrainPartitionSmooth()
{
}

void TerrainPartitionSmooth::findChunksTouchingExtents(const Extents& extents, std::vector<ChunkResult>* found) const
{
	STUB(0x7d000040);
}

template <int Size> static void dilate(uint32_t (&data)[Size][Size])
{
	// Dilate along X
	for (int y = 0; y < Size; ++y)
		for (int z = 0; z < Size; ++z)
			data[y][z] = (data[y][z] << 1) | data[y][z] | (data[y][z] >> 1);

	// Dilate along Z
	uint32_t temp[Size][Size];

	for (int y = 0; y < Size; ++y)
		for (int z = 1; z < Size - 1; ++z)
			temp[y][z] = data[y][z - 1] | data[y][z] | data[y][z + 1];

	// Dilate along Y
	for (int y = 1; y < Size - 1; ++y)
		for (int z = 0; z < Size; ++z)
			data[y][z] = temp[y - 1][z] | temp[y][z] | temp[y + 1][z];
}

void TerrainPartitionSmooth::updateChunk(const Vector3int32& id)
{
	STUB(0x7d00003f);
}

void TerrainPartitionSmooth::fillChunkIfTouchingExtents(const Vector3int32& chunkId, const ChunkData& chunkData, const Vector3int32& minPos, const Vector3int32& maxPos, std::vector<ChunkResult>* found) const
{
	Vector3int32 chunkOffset = chunkId << kChunkSizeLog2;

	Vector3int32 regionMin = (minPos - chunkOffset).max(Vector3int32(0, 0, 0)).min(Vector3int32(kChunkSize - 1, kChunkSize - 1, kChunkSize - 1));
	Vector3int32 regionMax = (maxPos - chunkOffset).max(Vector3int32(0, 0, 0)).min(Vector3int32(kChunkSize - 1, kChunkSize - 1, kChunkSize - 1));

    RBXASSERT(regionMin.x <= regionMax.x && regionMin.y <= regionMax.y && regionMin.z <= regionMax.z);

	uint64_t mask = masksVer[regionMin.x][regionMax.x] & masksHor[regionMin.z][regionMax.z];

    bool touchesSolid = false;
    bool touchesWater = false;

    for (int y = regionMin.y; y <= regionMax.y; ++y)
	{
		if (chunkData.slices[y].solid & mask)
			touchesSolid = true;

		if (chunkData.slices[y].water & mask)
			touchesWater = true;

		if (touchesSolid & touchesWater)
            break;
	}

	if (touchesSolid | touchesWater)
	{
		ChunkResult result = { chunkId, touchesSolid, touchesWater };
		found->push_back(result);
	}
}

} // namespace

