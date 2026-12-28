/* App/v8datamodel/SpecialMesh.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/SpecialMesh.h"

namespace RBX {
	const char* const sSpecialShape = "SpecialMesh";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "reflection/EnumConverter.h"

namespace RBX {
namespace Reflection {
template<>
EnumDesc<SpecialShape::MeshType>::EnumDesc()
	: EnumDescriptor("MeshType", typeid(SpecialShape::MeshType))
{
	addPair(SpecialShape::HEAD_MESH_TYPE, "Head");
	addPair(SpecialShape::TORSO_MESH_TYPE, "Torso");
	addPair(SpecialShape::WEDGE_MESH_TYPE, "Wedge");
	addPair(SpecialShape::PRISM_MESH_TYPE, "Prism");
	addPair(SpecialShape::PYRAMID_MESH_TYPE, "Pyramid");
	addPair(SpecialShape::PARALLEL_RAMP_MESH_TYPE, "ParallelRamp");
	addPair(SpecialShape::RIGHT_ANGLE_RAMP_MESH_TYPE, "RightAngleRamp");
	addPair(SpecialShape::CORNER_WEDGE_MESH_TYPE, "CornerWedge");
	addPair(SpecialShape::BRICK_MESH_TYPE, "Brick");
	addPair(SpecialShape::SPHERE_MESH_TYPE, "Sphere");
	addPair(SpecialShape::CYLINDER_MESH_TYPE, "Cylinder");
	addPair(SpecialShape::FILE_MESH_MESH_TYPE, "FileMesh");
}

template<>
const Type& Type::getSingleton<SpecialShape::MeshType>()
{
	return EnumDesc<SpecialShape::MeshType>::singleton();
}

template<> EnumRegistrar<SpecialShape::MeshType> EnumRegistrar<SpecialShape::MeshType>::registrar(0);
template<> TypeRegistrar<SpecialShape::MeshType> TypeRegistrar<SpecialShape::MeshType>::registrar(0);
} // namespace Reflection
} // namespace RBX

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<SpecialShape, RBX::SpecialShape::MeshType> desc_meshType("MeshType", "Data", &SpecialShape::getMeshType, &SpecialShape::setMeshType);

RBX::SpecialShape::MeshType SpecialShape::getMeshType() const
{
	STUB(0x7f000005);
	return RBX::SpecialShape::MeshType();
}

// STUB: PLAYER 0x00744590
// STUB: STUDIO 0x007ffda0
void SpecialShape::setMeshType(RBX::SpecialShape::MeshType value)
{
	STUB(0x7ffda0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}
