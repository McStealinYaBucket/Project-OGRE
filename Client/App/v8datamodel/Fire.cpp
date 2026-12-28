/* App/v8datamodel/Fire.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Fire.h"

namespace RBX {
	const char* const sFire = "Fire";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x007957b0
// STUB: STUDIO 0x0089e920
Fire::Fire() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<bool> prop_Enabled("Enabled", "Data", &Fire::enabled);
static Reflection::PropDescriptor<Fire, G3D::Color3> prop_Color("Color", "Data", &Fire::getColor, &Fire::setColor);
static Reflection::PropDescriptor<Fire, G3D::Color3> prop_SecondaryColor("SecondaryColor", "Data", &Fire::getSecondaryColor, &Fire::setSecondaryColor);
static Reflection::PropDescriptor<Fire, float> prop_Size("Size", "Data", &Fire::getSize, &Fire::setSize, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Fire, float> prop_size("size", "Data", &Fire::getSize, &Fire::setSize, Reflection::PropertyDescriptor::Attributes::deprecated(prop_Size, Reflection::PropertyDescriptor::UI));
static Reflection::PropDescriptor<Fire, float> prop_Heat("Heat", "Data", &Fire::getHeat, &Fire::setHeat, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Fire, float> prop_size_xml("size_xml", "Data", &Fire::getSize_xml, &Fire::setSize_xml, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Fire, float> prop_heat_xml("heat_xml", "Data", &Fire::getHeat_xml, &Fire::setHeat_xml, Reflection::PropertyDescriptor::STREAMING);

G3D::Color3 Fire::getColor() const
{
	return color;
}

// FUNCTION: STUDIO 0x0089dfc0
void Fire::setColor(G3D::Color3 value)
{
	if (color != value)
	{
		color = value;
		raisePropertyChanged(prop_Color);
	}
}

// FUNCTION: STUDIO 0x0058a590
G3D::Color3 Fire::getSecondaryColor() const
{
	return secondaryColor;
}

// FUNCTION: STUDIO 0x0089e020
void Fire::setSecondaryColor(G3D::Color3 value)
{
	if (secondaryColor != value)
	{
		secondaryColor = value;
		raisePropertyChanged(prop_SecondaryColor);
	}
}

float Fire::getSize() const
{
	return size;
}

void Fire::setSize(float value)
{
	if (size != value)
	{
		size = value;
		raisePropertyChanged(prop_Size);
	}
}

float Fire::getHeat() const
{
	return heat;
}

// STUB: STUDIO 0x0089e270
void Fire::setHeat(float value)
{
	if (heat != value)
	{
		heat = value;
		raisePropertyChanged(prop_Heat);
	}
}

float Fire::getSize_xml() const
{
	return size;
}

// STUB: STUDIO 0x0089e0c0
void Fire::setSize_xml(float value)
{
	if (size != value)
	{
		size = value;
		raisePropertyChanged(prop_size_xml);
	}
}

float Fire::getHeat_xml() const
{
	return heat;
}

// STUB: STUDIO 0x0089e140
void Fire::setHeat_xml(float value)
{
	if (heat != value)
	{
		heat = value;
		raisePropertyChanged(prop_heat_xml);
	}
}
}
