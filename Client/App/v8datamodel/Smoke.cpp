/* Smoke.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Smoke.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundProp<bool> prop_Enabled("Enabled", "Data", &Smoke::enabled);
static Reflection::PropDescriptor<Smoke, G3D::Color3> prop_Color("Color", "Data", &Smoke::getColor, &Smoke::setColor);
static Reflection::PropDescriptor<Smoke, float> prop_SizeUi("Size", "Data", &Smoke::getSizeRaw, &Smoke::setSizeUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_OpacityUi("Opacity", "Data", &Smoke::getOpacityRaw, &Smoke::setOpacityUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_RiseVelocityUi("RiseVelocity", "Data", &Smoke::getRiseVelocityRaw, &Smoke::setRiseVelocityUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_Size("size_xml", "Data", &Smoke::getSize_xml, &Smoke::setSize, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Smoke, float> prop_Opacity("opacity_xml", "Data", &Smoke::getOpacity_xml, &Smoke::setOpacity, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Smoke, float> prop_RiseVelocity("riseVelocity_xml", "Data", &Smoke::getRiseVelocity_xml, &Smoke::setRiseVelocity, Reflection::PropertyDescriptor::STREAMING);
}

namespace RBX {

const char* const sSmoke = "Smoke";





const float Smoke::MaxRiseVelocity = 25.0f;
const float Smoke::MaxSize = 100.0f;

// FUNCTION: PLAYER 0x0075d2a0
// FUNCTION: STUDIO 0x0089bb70
Smoke::Smoke() 
	: DescribedCreatable<Smoke, Instance, sSmoke>("Smoke")
	, enabled(true)
	, size(1)
	, opacity(0.5)
	, riseVelocity(1)
	, color(G3D::Color3::white())
{

}

Smoke::~Smoke()
{
}


// FUNCTION: PLAYER 0x0075c8c0
// FUNCTION: STUDIO 0x0089b190
void Smoke::setColor(G3D::Color3 value)
{
	if (color != value) {
		color = value;
		raisePropertyChanged(prop_Color);
	}
}

float Smoke::getClampedSize() const
{
	return G3D::clamp(getSizeRaw(), 0.1f, MaxSize);
}

// FUNCTION: PLAYER 0x0075caf0
// FUNCTION: STUDIO 0x0089b390
void Smoke::setSizeUi(float value)
{
	float clampedSize = G3D::clamp(value, 0.1f, MaxSize);
	if(clampedSize != getSizeRaw()){
		setSize(clampedSize);
	}
	else if(clampedSize != value){
		raisePropertyChanged(prop_SizeUi);
	}
}
// FUNCTION: PLAYER 0x0075c960
// FUNCTION: STUDIO 0x0089b230
void Smoke::setSize(float value)
{
	if (size != value) {
		size = value;
		raisePropertyChanged(prop_Size);
		raisePropertyChanged(prop_SizeUi);
	}
}

float Smoke::getClampedOpacity() const
{
	return G3D::clamp(getOpacityRaw(), 0, 1);
}
// STUB: PLAYER 0x0075cb70
// STUB: STUDIO 0x0089b410
void Smoke::setOpacityUi(float value)
{
	float clampedOpacity = G3D::clamp(value, 0, 1);
	if(clampedOpacity != getOpacityRaw()){
		setOpacity(clampedOpacity);
	}
	else if(clampedOpacity != value){
		raisePropertyChanged(prop_OpacityUi);
	}
}
// STUB: PLAYER 0x0075c9d0
// STUB: STUDIO 0x0089b2a0
void Smoke::setOpacity(float value)
{
	if (opacity != value) {
		opacity = value;
		raisePropertyChanged(prop_Opacity);
		raisePropertyChanged(prop_OpacityUi);
	}
}

float Smoke::getClampedRiseVelocity() const
{
	return G3D::clamp(getRiseVelocityRaw(), -MaxRiseVelocity, MaxRiseVelocity);
}
// STUB: PLAYER 0x0075cbe0
// STUB: STUDIO 0x0089b480
void Smoke::setRiseVelocityUi(float value)
{
	float clampedRiseVelocity = G3D::clamp(value, -MaxRiseVelocity, MaxRiseVelocity);
	if(clampedRiseVelocity != getRiseVelocityRaw()){
		setRiseVelocity(clampedRiseVelocity);
	}
	else if(clampedRiseVelocity != value){
		raisePropertyChanged(prop_RiseVelocityUi);
	}
}

// STUB: PLAYER 0x0075ca50
// STUB: STUDIO 0x0089b320
void Smoke::setRiseVelocity(float value)
{
	if (riseVelocity != value) {
		riseVelocity = value;
		raisePropertyChanged(prop_RiseVelocity);
		raisePropertyChanged(prop_RiseVelocityUi);
	}
}



} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- G3D::Color3 Smoke::getColor() const
//- {
//- STUB(0x7d00011e);
//- }

//- float Smoke::getSizeRaw() const
//- {
//- STUB(0x7d00011d);
//- }

//- float Smoke::getOpacityRaw() const
//- {
//- STUB(0x7d00011c);
//- }

//- float Smoke::getRiseVelocityRaw() const
//- {
//- STUB(0x7d00011b);
//- }

float Smoke::getSize_xml() const
{
	return size;
}

float Smoke::getOpacity_xml() const
{
	return opacity;
}

float Smoke::getRiseVelocity_xml() const
{
	return riseVelocity;
}
}
