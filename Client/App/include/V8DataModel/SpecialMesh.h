/* V8DataModel/SpecialMesh.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<SpecialShape, FileMesh> 0x8287E8 (Creator 0x49D150; MeshType enum proves rename); sSpecialShape="SpecialMesh";
     sSpecialShape = "SpecialMesh".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/SpecialMesh.h */

#pragma once

#include "V8DataModel/FileMesh.h"

namespace RBX {

	extern const char* const sSpecialShape;

	class SpecialShape
		: public DescribedCreatable<SpecialShape, FileMesh, sSpecialShape>
	{
	public:
		// Names and values: EnumDesc ctor STUDIO 0x007ffff0.
		enum MeshType { HEAD_MESH_TYPE = 0, TORSO_MESH_TYPE = 1, WEDGE_MESH_TYPE = 2, PRISM_MESH_TYPE = 7, PYRAMID_MESH_TYPE = 8, PARALLEL_RAMP_MESH_TYPE = 9, RIGHT_ANGLE_RAMP_MESH_TYPE = 10, CORNER_WEDGE_MESH_TYPE = 11, BRICK_MESH_TYPE = 6, SPHERE_MESH_TYPE = 3, CYLINDER_MESH_TYPE = 4, FILE_MESH_MESH_TYPE = 5 };
		SpecialShape() {}

	public:
		RBX::SpecialShape::MeshType getMeshType() const;
		void setMeshType(RBX::SpecialShape::MeshType value);
	};

} // namespace RBX
