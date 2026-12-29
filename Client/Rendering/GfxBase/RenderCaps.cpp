#include "GfxBase/RenderCaps.h"

namespace RBX {

// 2013's class differs from the 2016 header here: vidMemSize, hardware vertex processing and 32-bit voxel index flags (0x4, 0x5), the
// name at 0x8, FSAA level (0x24) and largest vertex index (0x28), then the feature flags. It turns the voxel indices off for old cards.
// STUB: STUDIO 0x006c4ee0
RenderCaps::RenderCaps(std::string gfxCardName, size_t vidMemSize)
	: vidMemSize(vidMemSize)
	, gfxCardName(gfxCardName)
	, texturePowerOf2Only(false)
	, supportsGBuffer(false)
	, skinningBoneCount(0)
{
}

} // namespace RBX
