/* Fire.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Fire.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundProp<bool> prop_Enabled("Enabled", "Data", &Fire::enabled);
static Reflection::PropDescriptor<Fire, G3D::Color3> prop_Color("Color", "Data", &Fire::getColor, &Fire::setColor);
static Reflection::PropDescriptor<Fire, G3D::Color3> prop_SecondaryColor("SecondaryColor", "Data", &Fire::getSecondaryColor, &Fire::setSecondaryColor);
static Reflection::PropDescriptor<Fire, float> prop_SizeUi("Size", "Data", &Fire::getSizeRaw, &Fire::setSizeUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Fire, float> dep_SizeUi("size", "Data", &Fire::getSizeRaw, &Fire::setSizeUi, Reflection::PropertyDescriptor::Attributes::deprecated(prop_SizeUi, Reflection::PropertyDescriptor::UI));
static Reflection::PropDescriptor<Fire, float> prop_HeatUi("Heat", "Data", &Fire::getHeatRaw, &Fire::setHeatUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Fire, float> prop_Size("size_xml", "Data", &Fire::getSize_xml, &Fire::setSize, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Fire, float> prop_Heat("heat_xml", "Data", &Fire::getHeat_xml, &Fire::setHeat, Reflection::PropertyDescriptor::STREAMING);
}


namespace RBX {

const char* const sFire = "Fire";





const float Fire::MaxHeat = 25.0f;
const float Fire::MaxSize = 30.0f;

// FUNCTION: PLAYER 0x007957b0
// FUNCTION: STUDIO 0x0089e920
Fire::Fire() 
	:
	DescribedCreatable<Fire, Instance, sFire>("Fire")
	,enabled(true)
	, size(5)
	, heat(9)
	, color(G3D::Color3::orange())
	, secondaryColor(G3D::Color3::red())
{
    
}

Fire::~Fire()
{
}


// FUNCTION: PLAYER 0x00794e50
// FUNCTION: STUDIO 0x0089dfc0
void Fire::setColor(G3D::Color3 value)
{
	if (color != value) {
		color = value;
		raisePropertyChanged(prop_Color);
	}
}

// FUNCTION: PLAYER 0x00794eb0
// FUNCTION: STUDIO 0x0089e020
void Fire::setSecondaryColor(G3D::Color3 value)
{
	if (secondaryColor != value) {
		secondaryColor = value;
		raisePropertyChanged(prop_SecondaryColor);
	}
}

float Fire::getClampedSize() const
{
	return G3D::clamp(getSizeRaw(), 2.0f, MaxSize);
}

void Fire::setSizeUi(float value)
{
	float clampedSize = G3D::clamp(value, 2.0f, MaxSize);
	if(clampedSize != getSizeRaw()){
		setSize(clampedSize);
	}
	else if(clampedSize != value){
		raisePropertyChanged(prop_SizeUi);
	}
}
// FUNCTION: PLAYER 0x00794f50
// FUNCTION: STUDIO 0x0089e0c0
void Fire::setSize(float value)
{
	if (size != value) {
		size = value;
		raisePropertyChanged(prop_Size);
		raisePropertyChanged(prop_SizeUi);
	}
}


float Fire::getClampedHeat() const
{
	return G3D::clamp(getHeatRaw(), -MaxHeat, MaxHeat);
}
// STUB: PLAYER 0x007950c0
// STUB: STUDIO 0x0089e270
void Fire::setHeatUi(float value)
{
	float clampedHeat = G3D::clamp(value, -MaxHeat, MaxHeat);
	if(clampedHeat != getHeatRaw()){
		setHeat(clampedHeat);
	}
	else if(clampedHeat != value){
		raisePropertyChanged(prop_HeatUi);
	}
}

// STUB: PLAYER 0x00794fd0
// STUB: STUDIO 0x0089e140
void Fire::setHeat(float value)
{
	if (heat != value) {
		heat = value;
		raisePropertyChanged(prop_Heat);
		raisePropertyChanged(prop_HeatUi);
	}
}

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- G3D::Color3 Fire::getColor() const
//- {
//- STUB(0x7d000095);
//- }

// FUNCTION: PLAYER 0x004fa4a0
// FUNCTION: STUDIO 0x0058a590
//- G3D::Color3 Fire::getSecondaryColor() const
//- {
//- STUB(0x7d000094);
//- }

//- float Fire::getSizeRaw() const
//- {
//- STUB(0x7d000093);
//- }

//- float Fire::getHeatRaw() const
//- {
//- STUB(0x7d000092);
//- }

float Fire::getSize_xml() const
{
	return size;
}

float Fire::getHeat_xml() const
{
	return heat;
}
}
