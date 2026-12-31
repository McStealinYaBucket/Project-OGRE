/* SpecialMesh.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/specialmesh.h"
#include "V8DataModel/PartInstance.h"
#include "reflection/EnumConverter.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<SpecialShape, RBX::SpecialShape::MeshType> desc_meshType("MeshType", "Data", &SpecialShape::getMeshType, &SpecialShape::setMeshType);
}

using namespace RBX;

const char* const RBX::sSpecialShape = "SpecialMesh";

namespace RBX {
namespace Reflection {
//- template<>
//- EnumDesc<SpecialShape::MeshType>::EnumDesc()
//- :EnumDescriptor("MeshType")
//- {
//- STUB(0x7d000125);
//- }
}//namespace Reflection
}//namespace RBX


SpecialShape::SpecialShape()
: meshType(HEAD_MESH)
{
	setName("Mesh");
}

// FUNCTION: PLAYER 0x00744590
// FUNCTION: STUDIO 0x007ffda0
void SpecialShape::setMeshType(MeshType value)
{
	if (meshType!=value)
	{
		meshType = value;
		raisePropertyChanged(desc_meshType);
	}
}

// FUNCTION: PLAYER 0x007445c0
// FUNCTION: STUDIO 0x007ffdd0
void SpecialShape::setMeshId(const MeshId& value)
{
	if (meshId!=value)
	{
		Super::setMeshId(value);
		setMeshType(SpecialShape::FILE_MESH);
	}
}


// FUNCTION: PLAYER 0x00744610
// FUNCTION: STUDIO 0x007ffe20
void SpecialShape::setTextureId(const TextureId& value)
{
	if (textureId!=value)
	{
		Super::setTextureId(value);	
		setMeshType(SpecialShape::FILE_MESH);
	}
}

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::SpecialShape::MeshType SpecialShape::getMeshType() const
//- {
//- STUB(0x7f000005);
//- return RBX::SpecialShape::MeshType();
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<SpecialShape::MeshType> EnumRegistrar<SpecialShape::MeshType>::registrar(0);
template<> TypeRegistrar<SpecialShape::MeshType> TypeRegistrar<SpecialShape::MeshType>::registrar(0);
} }
