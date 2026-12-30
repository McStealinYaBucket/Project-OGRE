/* TerrainPartition.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "V8Tree/Instance.h"
/* Copyright 2003-2011 ROBLOX Corporation, All Rights Reserved */

#include <map>
#include <vector>
#include "Util/G3DCore.h"
#include "V8World/Primitive.h"
#include "Voxel/Util.h"
#include "Voxel/CellChangeListener.h"
#include "Voxel/ChunkMap.h"
//- #include "Voxel2/GridListener.h"

namespace RBX {
namespace Voxel {
	class Grid;
}

namespace Voxel2 {
	class Grid;
}

class MegaClusterInstance;

// October 2013 only: a pyramid of "is anything in here" bits over the terrain cells, kept up to date
// as a cell listener. MegaClusterInstance builds one at STUDIO 0x0086aa30. 0x4c bytes.
class TerrainPartition:
    public Voxel::CellChangeListener
{
public:
    TerrainPartition(MegaClusterInstance* megaCluster, short numLevels, short partitionsPerPartition);

    void initTerrainPartition(MegaClusterInstance* megaCluster, short numLevels, short partitionsPerPartition);
    void buildPartitions();

    bool containsCellFast(short level, const Vector3int16& pos) const;
    void findCellsTouchingExtents(const Extents& extents, const short& level, const Vector3int16& partition, std::map<int, Vector3int16*>* found) const;

    /*override*/ virtual void terrainCellChanged(const Voxel::CellChangeInfo& info);
    void onTerrainCellAdded(const Vector3int16& pos);
    void onTerrainCellRemoved(const Vector3int16& pos);

private:
    bool findBoundingBoxPartitionExtentsIfTouching(const Extents& extents, const short& partitionSize, const Vector3int16& limitMin, const Vector3int16& limitMax, Vector3int16& outMin, Vector3int16& outMax) const;
    int computeUniqueId(const short& level, const Vector3int16& partition) const;
    void getContainingPartition(const short& level, const Vector3int16& pos, Vector3int16& partition) const;
    bool hasFilledChild(short level, const Vector3int16& partition) const;   // STUDIO 0x009fb2e0, unnamed
    void addCellIfTouching(const Vector3int16& pos, const Extents& extents, const Vector3int16& unused, std::map<int, Vector3int16*>* found) const;   // STUDIO 0x009fb660, unnamed

    std::vector<std::vector<bool> > partitionFilled;    // 0x04
    std::vector<Vector3int16> partitionCounts;          // 0x14
    std::vector<short> levelPartitionSize;              // 0x24
    bool initialPartitioningBuilt;                      // 0x34
    short numLevels;                                    // 0x36
    short partitionsPerPartition;                       // 0x38
    MegaClusterInstance* megaCluster;                   // 0x3c
    Voxel::Grid* voxelGrid;                             // 0x40
    Vector3int16 cellCount;                             // 0x44
};

class TerrainPartitionMega:
    public Voxel::CellChangeListener
{
public:
    TerrainPartitionMega(Voxel::Grid* voxelGrid);
    ~TerrainPartitionMega();

    void findCellsTouchingExtents(const Extents& extents, std::vector<Vector3int16>* found) const;

private:
    struct ChunkData
    {
        // filled[y][z][x] represents a sub-chunk of 4x2x4 cells, where 1 cell = 1 bit
        unsigned int count;
        unsigned int filled[Voxel::kY_CHUNK_SIZE / 2][Voxel::kXZ_CHUNK_SIZE / 4][Voxel::kXZ_CHUNK_SIZE / 4];

        ChunkData(): count(0)
        {
            memset(filled, 0, sizeof(filled));
        }
    };

    Voxel::ChunkMap<ChunkData> chunks;
	Voxel::Grid* voxelGrid;

	/*override*/ virtual void terrainCellChanged(const Voxel::CellChangeInfo& info);

    void findCellsInRegion(const SpatialRegion::Id& region, const ChunkData& chunk, const Vector3int16& minOffset, const Vector3int16& maxOffset, std::vector<Vector3int16>* found) const;
};

class TerrainPartitionSmooth
{
public:
    static const int kChunkSizeLog2 = 3;
	static const int kChunkSize = 1 << kChunkSizeLog2;

    TerrainPartitionSmooth(Voxel2::Grid* grid);
    ~TerrainPartitionSmooth();

    struct ChunkResult
	{
		Vector3int32 id;
        bool touchesSolid;
        bool touchesWater;
	};

	void findChunksTouchingExtents(const Extents& extents, std::vector<ChunkResult>* found) const;

    void updateChunk(const Vector3int32& id);

private:
    struct ChunkSlice
	{
        // 8x8 bits for each slice
        uint64_t solid;
        uint64_t water;
	};

    struct ChunkData
    {
		ChunkSlice slices[kChunkSize];

        ChunkData()
        {
            memset(slices, 0, sizeof(slices));
        }
    };

	typedef boost::unordered_map<Vector3int32, ChunkData> ChunkMap;
	
	ChunkMap chunks;
	Voxel2::Grid* grid;

	uint64_t masksHor[kChunkSize][kChunkSize];
	uint64_t masksVer[kChunkSize][kChunkSize];

	void fillChunkIfTouchingExtents(const Vector3int32& chunkId, const ChunkData& chunkData, const Vector3int32& minPos, const Vector3int32& maxPos, std::vector<ChunkResult>* found) const;
};

} // namespace

