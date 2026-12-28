/* Grid.Chunk.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "decomp.h"

#include "Voxel/Grid.h"

#include "Voxel/Cell.h"

#include "rbx/Profiler.h"

namespace RBX { namespace Voxel {

const int Grid::Chunk::kFaceDirectionToPointerOffset[7] = {
    kXOffsetMultiplier,
	kZOffsetMultiplier,
	-kXOffsetMultiplier,
	-kZOffsetMultiplier,
	kYOffsetMultiplier,
	-kYOffsetMultiplier,
	0
};


Grid::Chunk::Chunk() :
	data(),
	material(),
	countOfNonEmptyCells(0),
	initialized(false)
{
}
 
Grid::Chunk::~Chunk()
{
	STUB(0x7d000002);
}

void Grid::Chunk::init(const Grid* owner) {
	STUB(0x7d000001);
}

} }
