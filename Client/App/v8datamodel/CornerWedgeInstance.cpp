/* CornerWedgeInstance.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/CornerWedgeInstance.h"
#include "V8World/CornerWedgePoly.h"
#include "V8World/Primitive.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}

#ifdef _PRISM_PYRAMID_

namespace RBX
{
const char* const sCornerWedge = "CornerWedgePart";

using namespace Reflection;

const char* category_CornerWedge = "Part ";
static const Vector3 InitialCornerWedgePartSize = Vector3(2.0, 2.0, 2.0);

// STUB: PLAYER 0x00918fe0
// STUB: STUDIO 0x00942970
CornerWedgeInstance::CornerWedgeInstance() : DescribedCreatable<CornerWedgeInstance, PartInstance, sCornerWedge>(InitialCornerWedgePartSize)
{
	setName("CornerWedge");
	Primitive* myPrim = this->getPartPrimitive();
	myPrim->setGeometryType(Geometry::GEOMETRY_CORNERWEDGE);
	myPrim->setSurfaceType(NORM_X_NEG, NO_SURFACE);
	myPrim->setSurfaceType(NORM_Y_NEG, NO_SURFACE);
	myPrim->setSurfaceType(NORM_Y, NO_SURFACE);

	shouldRenderSetDirty();
}

CornerWedgeInstance::~CornerWedgeInstance()
{
}


}//namespace

#endif // _PRISM_PYRAMID_