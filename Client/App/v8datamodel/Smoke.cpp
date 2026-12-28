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
Smoke::Smoke() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<bool> prop_Enabled("Enabled", "Data", &Smoke::enabled);
static Reflection::PropDescriptor<Smoke, G3D::Color3> prop_Color("Color", "Data", &Smoke::getColor, &Smoke::setColor);
static Reflection::PropDescriptor<Smoke, float> prop_Size("Size", "Data", &Smoke::getSize, &Smoke::setSize, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_Opacity("Opacity", "Data", &Smoke::getOpacity, &Smoke::setOpacity, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_RiseVelocity("RiseVelocity", "Data", &Smoke::getRiseVelocity, &Smoke::setRiseVelocity, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Smoke, float> prop_size_xml("size_xml", "Data", &Smoke::getSize_xml, &Smoke::setSize_xml, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Smoke, float> prop_opacity_xml("opacity_xml", "Data", &Smoke::getOpacity_xml, &Smoke::setOpacity_xml, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Smoke, float> prop_riseVelocity_xml("riseVelocity_xml", "Data", &Smoke::getRiseVelocity_xml, &Smoke::setRiseVelocity_xml, Reflection::PropertyDescriptor::STREAMING);

G3D::Color3 Smoke::getColor() const
{
	return color;
}

// STUB: STUDIO 0x0089b190
void Smoke::setColor(G3D::Color3 value)
{
	if (color != value)
	{
		color = value;
		raisePropertyChanged(prop_Color);
	}
}

float Smoke::getSize() const
{
	return size;
}

// STUB: STUDIO 0x0089b390
void Smoke::setSize(float value)
{
	if (size != value)
	{
		size = value;
		raisePropertyChanged(prop_Size);
	}
}

float Smoke::getOpacity() const
{
	return opacity;
}

// STUB: STUDIO 0x0089b410
void Smoke::setOpacity(float value)
{
	if (opacity != value)
	{
		opacity = value;
		raisePropertyChanged(prop_Opacity);
	}
}

float Smoke::getRiseVelocity() const
{
	return riseVelocity;
}

// STUB: STUDIO 0x0089b480
void Smoke::setRiseVelocity(float value)
{
	if (riseVelocity != value)
	{
		riseVelocity = value;
		raisePropertyChanged(prop_RiseVelocity);
	}
}

float Smoke::getSize_xml() const
{
	return size;
}

// STUB: STUDIO 0x0089b230
void Smoke::setSize_xml(float value)
{
	if (size != value)
	{
		size = value;
		raisePropertyChanged(prop_size_xml);
	}
}

float Smoke::getOpacity_xml() const
{
	return opacity;
}

// STUB: STUDIO 0x0089b2a0
void Smoke::setOpacity_xml(float value)
{
	if (opacity != value)
	{
		opacity = value;
		raisePropertyChanged(prop_opacity_xml);
	}
}

float Smoke::getRiseVelocity_xml() const
{
	return riseVelocity;
}

// STUB: STUDIO 0x0089b320
void Smoke::setRiseVelocity_xml(float value)
{
	if (riseVelocity != value)
	{
		riseVelocity = value;
		raisePropertyChanged(prop_riseVelocity_xml);
	}
}
}
