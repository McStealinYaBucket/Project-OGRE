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
FASTFLAG(VoxelGridInsideMegaCluster)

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

namespace RBX {

// STUB: PLAYER 0x0090d9f0
// STUB: STUDIO 0x009fbfd0
void TerrainPartition::buildPartitions()
{
#line 25
	RBXASSERT(numLevels > 1);
	RBXASSERT(partitionsPerPartition > 1 && partitionsPerPartition < 5);

	for (short level = 0; level < numLevels; ++level)
	{
		Vector3int16 below = level > 0 ? partitionCounts[level - 1] : cellCount;

		Vector3int16 counts = below / partitionsPerPartition + Vector3int16(
			below.x % partitionsPerPartition > 0,
			below.y % partitionsPerPartition > 0,
			below.z % partitionsPerPartition > 0);

		partitionCounts[level] = counts;
		levelPartitionSize[level] = (short)std::pow((float)partitionsPerPartition, level + 1);
		partitionFilled[level] = std::vector<bool>(counts.z * counts.y * counts.x, false);
	}

	initialPartitioningBuilt = true;
}

// STUB: PLAYER 0x0090cd90
// STUB: STUDIO 0x009fb520
bool TerrainPartition::containsCellFast(short level, const Vector3int16& pos) const
{
#line 86
	RBXASSERT(initialPartitioningBuilt);

	if (level >= 0)
	{
		int id = computeUniqueId(level, pos);
		return partitionFilled[level][id];
	}

	if (FFlag::VoxelGridInsideMegaCluster)
	{
		const Voxel::Cell cell = voxelGrid->getCell(pos);
		return cell.solid.getBlock() != Voxel::CELL_BLOCK_Empty;
	}

	const Voxel::Cell cell = megaCluster->getCellInternal(pos);
	return cell.solid.getBlock() != Voxel::CELL_BLOCK_Empty;
}

// STUB: PLAYER 0x0090c740
// FUNCTION: STUDIO 0x009faf50
bool TerrainPartition::findBoundingBoxPartitionExtentsIfTouching(const Extents& extents, const short& partitionSize, const Vector3int16& limitMin, const Vector3int16& limitMax, Vector3int16& outMin, Vector3int16& outMax) const
{
#line 135
	RBXASSERT(initialPartitioningBuilt);

	outMin = Voxel::worldToCell_floor(extents.min()) / partitionSize;
	outMax = Voxel::worldToCell_floor(extents.max()) / partitionSize;

	if (outMin.x <= limitMax.x && outMin.y <= limitMax.y && outMin.z <= limitMax.z &&
		outMax.x >= limitMin.x && outMax.y >= limitMin.y && outMax.z >= limitMin.z)
	{
		outMin = outMin.max(limitMin);
		outMax = outMax.min(limitMax);
		return true;
	}

	return false;
}

// STUB: PLAYER 0x0090d3c0
// STUB: STUDIO 0x009fbb60
void TerrainPartition::findCellsTouchingExtents(const Extents& extents, const short& level, const Vector3int16& partition, std::map<int, Vector3int16*>* found) const
{
#line 157
	RBXASSERT(initialPartitioningBuilt);
	RBXASSERT(level >= -1);

	short partitionSize = level < 0 ? (short)1 : levelPartitionSize[level];
#line 163
	RBXASSERT(partitionSize == (short)pow((float)partitionsPerPartition, level+1));

	Vector3int16 limitMin;
	Vector3int16 limitMax;

	if (level < numLevels - 1)
	{
		limitMin = Vector3int16(partition.x * partitionsPerPartition, partition.y * partitionsPerPartition, partition.z * partitionsPerPartition);
		limitMax = limitMin + Vector3int16(partitionsPerPartition - 1, partitionsPerPartition - 1, partitionsPerPartition - 1);
	}
	else
	{
		limitMin = Vector3int16(0, 0, 0);
		const Vector3int16& counts = partitionCounts[level];
		limitMax = Vector3int16(counts.x - 1, counts.y - 1, counts.z - 1);
	}

	Vector3int16 minPartition(0, 0, 0);
	Vector3int16 maxPartition(0, 0, 0);

	if (!findBoundingBoxPartitionExtentsIfTouching(extents, partitionSize, limitMin, limitMax, minPartition, maxPartition))
		return;

	for (short y = minPartition.y; y <= maxPartition.y; ++y)
	{
		for (short z = minPartition.z; z <= maxPartition.z; ++z)
		{
			for (short x = minPartition.x; x <= maxPartition.x; ++x)
			{
				Vector3int16 child(x, y, z);

				if (containsCellFast(level, child))
				{
					if (level >= 0)
					{
						short childLevel = level - 1;
						findCellsTouchingExtents(extents, childLevel, child, found);
					}
					else
					{
						addCellIfTouching(child, extents, child, found);
					}
				}
			}
		}
	}
}

// STUB: PLAYER 0x0090c8a0
// STUB: STUDIO 0x009fb0b0
int TerrainPartition::computeUniqueId(const short& level, const Vector3int16& partition) const
{
#line 224
	RBXASSERT(level >= -1);

	if (level >= 0)
	{
		const Vector3int16& counts = partitionCounts[level];
		return (counts.z * partition.y + partition.z) * counts.x + partition.x;
	}

	return (cellCount.z * partition.y + partition.z) * cellCount.x + partition.x;
}

// STUB: PLAYER 0x0090cf70
// STUB: STUDIO 0x009fb740
void TerrainPartition::onTerrainCellAdded(const Vector3int16& pos)
{
	if (partitionsPerPartition == 2)
	{
#line 258
		RBXASSERT(initialPartitioningBuilt);

		int x = pos.x >> 1;
		int y = pos.y >> 1;
		int z = pos.z >> 1;
		int countX = partitionCounts[0].x;
		int countXZ = partitionCounts[0].z * countX;

		for (int level = 0; level < numLevels; ++level)
		{
			partitionFilled[level][countXZ * y + countX * z + x] = true;

			countXZ >>= 2;
			countX >>= 1;
			x >>= 1;
			y >>= 1;
			z >>= 1;
		}
	}
	else
	{
#line 282
		RBXASSERT(initialPartitioningBuilt);

		for (short level = 0; level < numLevels; ++level)
		{
			Vector3int16 partition(0, 0, 0);
			getContainingPartition(level, pos, partition);
			partitionFilled[level][computeUniqueId(level, partition)] = true;
		}
	}
}

// STUB: PLAYER 0x0090d190
// STUB: STUDIO 0x009fb960
void TerrainPartition::onTerrainCellRemoved(const Vector3int16& pos)
{
#line 295
	RBXASSERT(initialPartitioningBuilt);

	for (short level = 0; level < numLevels; ++level)
	{
		Vector3int16 partition(0, 0, 0);
		getContainingPartition(level, pos, partition);

		if (hasFilledChild(level, partition))
			partitionFilled[level][computeUniqueId(level, partition)] = true;
		else
			partitionFilled[level][computeUniqueId(level, partition)] = false;
	}
}

// STUB: PLAYER 0x0090c950
// FUNCTION: STUDIO 0x009fb160
void TerrainPartition::getContainingPartition(const short& level, const Vector3int16& pos, Vector3int16& partition) const
{
#line 315
	RBXASSERT(initialPartitioningBuilt);

	if (level >= 0 && level < numLevels)
	{
#line 319
		RBXASSERT(levelPartitionSize[level] == (short)pow((float)partitionsPerPartition, level+1));

		if (partitionsPerPartition == 2)
		{
			partition.x = pos.x >> (level + 1);
			partition.y = pos.y >> (level + 1);
			partition.z = pos.z >> (level + 1);
		}
		else
		{
			short size = levelPartitionSize[level];
			partition.x = pos.x / size;
			partition.y = pos.y / size;
			partition.z = pos.z / size;
		}
	}
}

// STUB: STUDIO 0x009fb2e0
bool TerrainPartition::hasFilledChild(short level, const Vector3int16& partition) const
{
	Vector3int16 counts = level > 0 ? partitionCounts[level - 1] : cellCount;

	Vector3int16 first = partition * partitionsPerPartition;

	for (short y = first.y; y < first.y + partitionsPerPartition; ++y)
	{
		for (short z = first.z; z < first.z + partitionsPerPartition; ++z)
		{
			for (short x = first.x; x < first.x + partitionsPerPartition; ++x)
			{
				Vector3int16 child(x, y, z);
				child = child.min(counts);

				if (level > 0)
				{
					short childLevel = level - 1;
					if (partitionFilled[level - 1][computeUniqueId(childLevel, child)])
						return true;
				}
				else
				{
					Voxel::Cell cell;
					if (FFlag::VoxelGridInsideMegaCluster)
						cell = voxelGrid->getCell(child);
					else
						cell = megaCluster->getCellInternal(child);

					if (cell.solid.getBlock() != Voxel::CELL_BLOCK_Empty)
						return true;
				}
			}
		}
	}

	return false;
}

// STUB: PLAYER 0x0090ce90
// STUB: STUDIO 0x009fb660
void TerrainPartition::addCellIfTouching(const Vector3int16& pos, const Extents& extents, const Vector3int16& unused, std::map<int, Vector3int16*>* found) const
{
	Vector3 corner((float)(pos.x * 4 - 1024), (float)(pos.y * 4), (float)(pos.z * 4 - 1024));
	Extents cellExtents(corner, corner + Vector3(4.0f, 4.0f, 4.0f));

	if (cellExtents.overlapsOrTouches(extents))
	{
		short level = -1;
		int id = computeUniqueId(level, pos);
		found->insert(std::pair<int, Vector3int16*>(id, new Vector3int16(pos)));
	}
}

// STUB: PLAYER 0x0090d6e0
// STUB: STUDIO 0x009fbe80
void TerrainPartition::terrainCellChanged(const Voxel::CellChangeInfo& info)
{
	bool beforeEmpty = info.beforeCell.solid.getBlock() == Voxel::CELL_BLOCK_Empty;
	bool afterEmpty = info.afterCell.solid.getBlock() == Voxel::CELL_BLOCK_Empty;

	if (beforeEmpty != afterEmpty)
	{
		if (beforeEmpty)
			onTerrainCellAdded(info.position);
		else
			onTerrainCellRemoved(info.position);
	}
}

// STUB: PLAYER 0x0090e2f0
// STUB: STUDIO 0x009fc8d0
void TerrainPartition::initTerrainPartition(MegaClusterInstance* mci, short levels, short perPartition)
{
	numLevels = levels;

	partitionFilled.resize(levels);
	partitionCounts.resize(levels);
	levelPartitionSize.resize(levels);

	partitionsPerPartition = perPartition;

	if (FFlag::VoxelGridInsideMegaCluster)
	{
		voxelGrid = mci->getVoxelGrid();
		FASTLOG2(FLog::TerrainCellListener, "TerrainPartition: connecting %p to vg %p", this, voxelGrid);
		voxelGrid->connectListener(this);
		cellCount = Vector3int16(511, 63, 511);
	}
	else
	{
		megaCluster = mci;
		FASTLOG2(FLog::TerrainCellListener, "TerrainPartition: connecting %p to mci %p", this, megaCluster);
		megaCluster->connectListener(this);
		cellCount = megaCluster->getUnk00861d50();
	}
}

// STUB: PLAYER 0x00764e40
// STUB: STUDIO 0x00867990
TerrainPartition::TerrainPartition(MegaClusterInstance* mci, short levels, short perPartition)
	: initialPartitioningBuilt(false)
	, numLevels(levels)
	, partitionsPerPartition(perPartition)
	, megaCluster(mci)
{
	initTerrainPartition(mci, levels, perPartition);
}

} // namespace
