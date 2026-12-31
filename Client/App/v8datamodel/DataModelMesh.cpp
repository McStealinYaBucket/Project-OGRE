/* DataModelMesh.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/DataModelMesh.h"
#include "V8DataModel/PartInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialMesh.h"
//- #include "v8datamodel/PartCookie.h"

#include "humanoid/Humanoid.h"
#include "reflection/enumconverter.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<DataModelMesh, RBX::DataModelMesh::LODType> desc_levelOfDetailX("LODX", "Data", &DataModelMesh::getLevelOfDetailX, &DataModelMesh::setLevelOfDetailX, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<DataModelMesh, RBX::DataModelMesh::LODType> desc_levelOfDetailY("LODY", "Data", &DataModelMesh::getLevelOfDetailY, &DataModelMesh::setLevelOfDetailY, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> desc_scale("Scale", "Data", &DataModelMesh::getScale, &DataModelMesh::setScale);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> desc_vertColor("VertexColor", "Data", &DataModelMesh::getVertColor, &DataModelMesh::setVertColor);
static Reflection::PropDescriptor<DataModelMesh, G3D::Vector3> desc_offset("Offset", "Data", &DataModelMesh::getOffset, &DataModelMesh::setOffset);
}

namespace RBX {

const char *const sDataModelMesh = "DataModelMesh";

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
}//namespace Reflection


DataModelMesh::DataModelMesh()
	: scale(1.0,1.0,1.0)
	, vertColor(1.0,1.0,1.0)
	, offset(0.0,0.0,0.0)
	, LODx(DataModelMesh::HIGH_LOD)
	, LODy(DataModelMesh::HIGH_LOD)
{
	setName("Mesh");
}

// FUNCTION: PLAYER 0x00915830
// FUNCTION: STUDIO 0x0089aec0
bool DataModelMesh::askSetParent(const Instance* instance) const
{
	return Instance::fastDynamicCast<PartInstance>(instance)!=NULL;
}


float DataModelMesh::getAlpha() const
{
	// Alpha for a special shape is the alpha of it's parent part
	const Instance *i = this->getParent();
	if (i)
	{
		const PartInstance *pi = i->fastDynamicCast<PartInstance>();
		if (pi) return pi->getTransparencyUi();
	}
	return 0;
}


// FUNCTION: PLAYER 0x0075bb60
// FUNCTION: STUDIO 0x0089a8e0
void DataModelMesh::setScale(const G3D::Vector3& value)
{
	// Sanitize the value by replacing non-finite components with 0
	// This avoids issues with tesselation while generating geometry
	G3D::Vector3 fixedValue = value;
	
	for (int i = 0; i < 3; ++i)
		if (Math::isNanInf(fixedValue[i]))
			fixedValue[i] = 0;

	if (scale!=fixedValue)
	{
		scale = fixedValue;
		raisePropertyChanged(desc_scale);
	}
}

// FUNCTION: PLAYER 0x0075bc10
// FUNCTION: STUDIO 0x0089a990
void DataModelMesh::setVertColor(const G3D::Vector3& value)
{
	if (vertColor!=value)
	{
		vertColor = value;
		raisePropertyChanged(desc_vertColor);
	}
}

// FUNCTION: PLAYER 0x0075bc70
// FUNCTION: STUDIO 0x0089a9f0
void DataModelMesh::setOffset(const G3D::Vector3 &value)
{
	if (offset != value)
	{
		offset = value;
		raisePropertyChanged(desc_offset);
	}
}

// FUNCTION: PLAYER 0x0075bcd0
// FUNCTION: STUDIO 0x0089aa50
void DataModelMesh::setLevelOfDetailX(LODType value)
{
	if (LODx != value)
	{
		LODx= value;
		raisePropertyChanged(desc_levelOfDetailX);
	}
}

// FUNCTION: PLAYER 0x0075bd00
// FUNCTION: STUDIO 0x0089aa80
void DataModelMesh::setLevelOfDetailY(LODType value)
{
	if (LODy != value)
	{
		LODy = value;
		raisePropertyChanged(desc_levelOfDetailY);
	}
}
} // Namespace RBX

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::DataModelMesh::LODType DataModelMesh::getLevelOfDetailX() const
//- {
//- STUB(0x7f000048);
//- return RBX::DataModelMesh::LODType();
//- }

//- RBX::DataModelMesh::LODType DataModelMesh::getLevelOfDetailY() const
//- {
//- STUB(0x7f000049);
//- return RBX::DataModelMesh::LODType();
//- }

//- G3D::Vector3 DataModelMesh::getScale() const
//- {
//- STUB(0x7f00004a);
//- return G3D::Vector3();
//- }

// FUNCTION: PLAYER 0x005051b0
// FUNCTION: STUDIO 0x005953f0
//- G3D::Vector3 DataModelMesh::getVertColor() const
//- {
//- STUB(0x5953f0);
//- return G3D::Vector3();
//- }

//- G3D::Vector3 DataModelMesh::getOffset() const
//- {
//- STUB(0x7f00004b);
//- return G3D::Vector3();
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<DataModelMesh::LODType> EnumRegistrar<DataModelMesh::LODType>::registrar(0);
template<> TypeRegistrar<DataModelMesh::LODType> TypeRegistrar<DataModelMesh::LODType>::registrar(0);
} }
