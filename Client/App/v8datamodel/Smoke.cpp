/* App/v8datamodel/Smoke.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Smoke.h"

namespace RBX {
	const char* const sSmoke = "Smoke";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0075d2a0
// STUB: STUDIO 0x0089bb70
Smoke::Smoke()
	: DescribedCreatable<Smoke, Instance, sSmoke>("Smoke")
	, enabled(true)
	, color(G3D::Color3::white())
	, size(1)
	, opacity(0.5)
	, riseVelocity(1)
{
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<bool> prop_Enabled("Enabled", "Data", &Smoke::enabled);
static Reflection::PropDescriptor<Smoke, G3D::Color3> prop_Color("Color", "Data", &Smoke::getColor, &Smoke::setColor);
static Reflection::PropDescriptor<Smoke, float> prop_SizeUi("Size", "Data", &Smoke::getSizeRaw, &Smoke::setSizeUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_OpacityUi("Opacity", "Data", &Smoke::getOpacityRaw, &Smoke::setOpacityUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_RiseVelocityUi("RiseVelocity", "Data", &Smoke::getRiseVelocityRaw, &Smoke::setRiseVelocityUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_Size("size_xml", "Data", &Smoke::getSize_xml, &Smoke::setSize, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Smoke, float> prop_Opacity("opacity_xml", "Data", &Smoke::getOpacity_xml, &Smoke::setOpacity, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Smoke, float> prop_RiseVelocity("riseVelocity_xml", "Data", &Smoke::getRiseVelocity_xml, &Smoke::setRiseVelocity, Reflection::PropertyDescriptor::STREAMING);

G3D::Color3 Smoke::getColor() const
{
	return color;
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

float Smoke::getSizeRaw() const
{
	return size;
}

// STUB: PLAYER 0x0075caf0
// STUB: STUDIO 0x0089b390
void Smoke::setSizeUi(float value)
{
	if (size != value)
	{
		size = value;
		raisePropertyChanged(prop_SizeUi);
	}
}

float Smoke::getOpacityRaw() const
{
	return opacity;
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

float Smoke::getRiseVelocityRaw() const
{
	return riseVelocity;
}

// STUB: PLAYER 0x0075cbe0
// STUB: STUDIO 0x0089b480
void Smoke::setRiseVelocityUi(float value)
{
	if (riseVelocity != value)
	{
		riseVelocity = value;
		raisePropertyChanged(prop_RiseVelocityUi);
	}
}

float Smoke::getSize_xml() const
{
	return size;
}

// STUB: PLAYER 0x0075c960
// STUB: STUDIO 0x0089b230
void Smoke::setSize(float value)
{
	if (size != value) {
		size = value;
		raisePropertyChanged(prop_Size);
		raisePropertyChanged(prop_SizeUi);
	}
}

float Smoke::getOpacity_xml() const
{
	return opacity;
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

float Smoke::getRiseVelocity_xml() const
{
	return riseVelocity;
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
}
