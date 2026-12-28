/* BlockMesh.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"

/*
	Utility class - holds Block Meshes of same size for use by Geometry Pool.
*/

#include "V8World/Mesh.h"
#include "Util/Memory.h"

namespace RBX {

	namespace POLY {

		class BlockMesh : public Allocator<BlockMesh>
		{
			Mesh mesh;
		public:
			BlockMesh(const Vector3& size) {
				mesh.makeBlock(size);
			}
			const Mesh* getMesh() const {return &mesh;}
		};

	} // namespace POLY
} // namespace RBX
