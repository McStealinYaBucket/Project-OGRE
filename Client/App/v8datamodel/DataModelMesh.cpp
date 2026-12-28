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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<DataModelMesh, RBX::DataModelMesh::LODType> prop_LODX("LODX", "Data", &DataModelMesh::getLODX, &DataModelMesh::setLODX, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<DataModelMesh, RBX::DataModelMesh::LODType> prop_LODY("LODY", "Data", &DataModelMesh::getLODY, &DataModelMesh::setLODY, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> prop_Scale("Scale", "Data", &DataModelMesh::getScale, &DataModelMesh::setScale);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> prop_VertexColor("VertexColor", "Data", &DataModelMesh::getVertexColor, &DataModelMesh::setVertexColor);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> prop_Offset("Offset", "Data", &DataModelMesh::getOffset, &DataModelMesh::setOffset);

RBX::DataModelMesh::LODType DataModelMesh::getLODX() const
{
	return RBX::DataModelMesh::LODType();
}

// STUB: STUDIO 0x0089aa50
void DataModelMesh::setLODX(RBX::DataModelMesh::LODType value)
{
}

RBX::DataModelMesh::LODType DataModelMesh::getLODY() const
{
	return RBX::DataModelMesh::LODType();
}

// STUB: STUDIO 0x0089aa80
void DataModelMesh::setLODY(RBX::DataModelMesh::LODType value)
{
}

G3D::Vector3 DataModelMesh::getScale() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x0089a8e0
void DataModelMesh::setScale(G3D::Vector3 value)
{
}

// STUB: STUDIO 0x005953f0
G3D::Vector3 DataModelMesh::getVertexColor() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x0089a990
void DataModelMesh::setVertexColor(G3D::Vector3 value)
{
}

G3D::Vector3 DataModelMesh::getOffset() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x0089a9f0
void DataModelMesh::setOffset(G3D::Vector3 value)
{
}
}
