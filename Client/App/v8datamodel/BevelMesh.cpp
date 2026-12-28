/* BevelMesh.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/BevelMesh.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<BevelMesh, float> desc_bevel("Bevel", "Data", &BevelMesh::getBevel, &BevelMesh::setBevel, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<BevelMesh, float> desc_roundness("Bevel Roundness", "Data", &BevelMesh::getRoundness, &BevelMesh::setRoundness, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<BevelMesh, float> desc_bulge("Bulge", "Data", &BevelMesh::getBulge, &BevelMesh::setBulge, Reflection::PropertyDescriptor::STREAMING);
}

using namespace RBX;

const char* const RBX::sBevelMesh = "BevelMesh";


BevelMesh::BevelMesh()
	: bevel(0.0)
	, roundness(0.0)
	, bulge(0.0)
{}

const float BevelMesh::getBevel() const
{
	return bevel;
}

// FUNCTION: PLAYER 0x0078eb50
// FUNCTION: STUDIO 0x0089dba0
void BevelMesh::setBevel(const float bev)
{ 
	bevel = bev; 
	raisePropertyChanged(desc_bevel);
}

const float BevelMesh::getRoundness() const
{
	return roundness;
}
// FUNCTION: PLAYER 0x0078eb80
// FUNCTION: STUDIO 0x0089dbd0
void BevelMesh::setRoundness(const float rnd)
{
	roundness = rnd;
	raisePropertyChanged(desc_roundness);
}

const float BevelMesh::getBulge() const
{
	return bulge;
}

// FUNCTION: PLAYER 0x0078ebb0
// FUNCTION: STUDIO 0x0089dbf0
void BevelMesh::setBulge(const float blg)
{
	bulge = blg;
	raisePropertyChanged(desc_bulge);
}