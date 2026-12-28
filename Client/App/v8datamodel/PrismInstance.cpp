/* PrismInstance.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/PrismInstance.h"
#include "V8World/PrismPoly.h"
#include "V8World/Primitive.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<PrismInstance, RBX::PrismInstance::NumSidesEnum> prop_sidesXML("sides", "Part ", &PrismInstance::GetNumSides, &PrismInstance::SetNumSides, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<PrismInstance, RBX::PrismInstance::NumSidesEnum> prop_sidesUI("Sides", "Part ", &PrismInstance::GetNumSides, &PrismInstance::SetNumSides, Reflection::PropertyDescriptor::UI);
}

#ifdef _PRISM_PYRAMID_

namespace RBX
{
const char* const  sPrism = "PrismPart";

using namespace Reflection;

const char* category_Prism = "Part ";

static const Vector3 InitialPrismPartSize = Vector3(4.0, 2.0, 4.0);

// Disable slice control for now.
//const PropDescriptor<PrismInstance, int> PrismInstance::prop_slices("Slices", category_Prism, &PrismInstance::GetNumSlices, &PrismInstance::SetNumSlices);


PrismInstance::PrismInstance() : DescribedNonCreatable<PrismInstance, PartInstance, sPrism>(InitialPrismPartSize)
{
	setName("Prism");
	Primitive* myPrim = this->getPartPrimitive();
	myPrim->setGeometryType(Geometry::GEOMETRY_PRISM);
	myPrim->setGeometryParameter("NumSides", 8);
	myPrim->setGeometryParameter("NumSlices", 8);
}

PrismInstance::~PrismInstance()
{
}

PrismInstance::NumSidesEnum PrismInstance::GetNumSides() const
{
	int num = getConstPartPrimitive()->getGeometryParameter("NumSides");
	return static_cast<NumSidesEnum>(num);
}

int PrismInstance::GetNumSlices() const
{
	return getConstPartPrimitive()->getGeometryParameter("NumSides");
}


// This is identical to Pyramid - should descend from same object.....
//
void PrismInstance::SetNumSides(PrismInstance::NumSidesEnum num)
{
	// disable slices control from UI.  set slices = sides
	int NumSides = num; 
	raisePropertyChanged(RBX::prop_sidesXML); 
	raisePropertyChanged(prop_sidesUI); 

	getPartPrimitive()->setGeometryParameter("NumSides", NumSides);
	getPartPrimitive()->setGeometryParameter("NumSlices", NumSides);

	shouldRenderSetDirty();
}

void PrismInstance::SetNumSlices(int num)
{
	getPartPrimitive()->setGeometryParameter("NumSlices", num);

	shouldRenderSetDirty();
}


void PrismInstance::setPartSizeXml(const Vector3& rbxSize)
{
	Vector3 newSize = rbxSize;
	Vector3 currentSize = getPartSizeXml();

	if( rbxSize.x != currentSize.x )
		newSize.x = newSize.z = rbxSize.x;
	else if( rbxSize.z != currentSize.z )
		newSize.z = newSize.x = rbxSize.z;

	if(newSize != getPartSizeXml())
	{
		Super::setPartSizeXml(newSize);
	}
	else
	{
		refreshPartSizeUi();
	}
}

}//namespace

#endif // _PRISM_PYRAMID_
