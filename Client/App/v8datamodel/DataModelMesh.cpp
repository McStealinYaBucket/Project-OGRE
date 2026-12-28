/* App/v8datamodel/DataModelMesh.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DataModelMesh.h"

namespace RBX {
	const char* const sDataModelMesh = "DataModelMesh";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x0075c1c0
// FUNCTION: STUDIO 0x0089ac10
template<>
EnumDesc<DataModelMesh::LODType>::EnumDesc()
	: EnumDescriptor("LevelOfDetailSetting", typeid(DataModelMesh::LODType))
{
	addPair(DataModelMesh::HIGH_LOD, "High");
	addPair(DataModelMesh::MEDIUM_LOD, "Medium");
	addPair(DataModelMesh::LOW_LOD, "Low");
}

template<>
const Type& Type::getSingleton<DataModelMesh::LODType>()
{
	return EnumDesc<DataModelMesh::LODType>::singleton();
}

template<> EnumRegistrar<DataModelMesh::LODType> EnumRegistrar<DataModelMesh::LODType>::registrar(0);
template<> TypeRegistrar<DataModelMesh::LODType> TypeRegistrar<DataModelMesh::LODType>::registrar(0);

} // namespace Reflection
} // namespace RBX

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<DataModelMesh, RBX::DataModelMesh::LODType> desc_levelOfDetailX("LODX", "Data", &DataModelMesh::getLevelOfDetailX, &DataModelMesh::setLevelOfDetailX, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<DataModelMesh, RBX::DataModelMesh::LODType> desc_levelOfDetailY("LODY", "Data", &DataModelMesh::getLevelOfDetailY, &DataModelMesh::setLevelOfDetailY, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> desc_scale("Scale", "Data", &DataModelMesh::getScale, &DataModelMesh::setScale);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> desc_vertColor("VertexColor", "Data", &DataModelMesh::getVertColor, &DataModelMesh::setVertColor);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> desc_offset("Offset", "Data", &DataModelMesh::getOffset, &DataModelMesh::setOffset);

RBX::DataModelMesh::LODType DataModelMesh::getLevelOfDetailX() const
{
	STUB(0x7f000048);
	return RBX::DataModelMesh::LODType();
}

// STUB: PLAYER 0x0075bcd0
// STUB: STUDIO 0x0089aa50
void DataModelMesh::setLevelOfDetailX(RBX::DataModelMesh::LODType value)
{
	STUB(0x89aa50);
}

RBX::DataModelMesh::LODType DataModelMesh::getLevelOfDetailY() const
{
	STUB(0x7f000049);
	return RBX::DataModelMesh::LODType();
}

// STUB: PLAYER 0x0075bd00
// STUB: STUDIO 0x0089aa80
void DataModelMesh::setLevelOfDetailY(RBX::DataModelMesh::LODType value)
{
	STUB(0x89aa80);
}

G3D::Vector3 DataModelMesh::getScale() const
{
	STUB(0x7f00004a);
	return G3D::Vector3();
}

// STUB: PLAYER 0x0075bb60
// STUB: STUDIO 0x0089a8e0
void DataModelMesh::setScale(G3D::Vector3 value)
{
	STUB(0x89a8e0);
}

// STUB: PLAYER 0x005051b0
// STUB: STUDIO 0x005953f0
G3D::Vector3 DataModelMesh::getVertColor() const
{
	STUB(0x5953f0);
	return G3D::Vector3();
}

// STUB: PLAYER 0x0075bc10
// STUB: STUDIO 0x0089a990
void DataModelMesh::setVertColor(G3D::Vector3 value)
{
	STUB(0x89a990);
}

G3D::Vector3 DataModelMesh::getOffset() const
{
	STUB(0x7f00004b);
	return G3D::Vector3();
}

// STUB: PLAYER 0x0075bc70
// STUB: STUDIO 0x0089a9f0
void DataModelMesh::setOffset(G3D::Vector3 value)
{
	STUB(0x89a9f0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
