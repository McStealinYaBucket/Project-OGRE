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
static Reflection::PropDescriptor<Fire, float> prop_SizeUi("Size", "Data", &Fire::getSizeRaw, &Fire::setSizeUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Fire, float> dep_SizeUi("size", "Data", &Fire::getSizeRaw, &Fire::setSizeUi, Reflection::PropertyDescriptor::Attributes::deprecated(prop_SizeUi, Reflection::PropertyDescriptor::UI));
static Reflection::PropDescriptor<Fire, float> prop_HeatUi("Heat", "Data", &Fire::getHeatRaw, &Fire::setHeatUi, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Fire, float> prop_Size("size_xml", "Data", &Fire::getSize_xml, &Fire::setSize, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Fire, float> prop_Heat("heat_xml", "Data", &Fire::getHeat_xml, &Fire::setHeat, Reflection::PropertyDescriptor::STREAMING);

G3D::Color3 Fire::getColor() const
{
	return color;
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

// FUNCTION: PLAYER 0x004fa4a0
// FUNCTION: STUDIO 0x0058a590
G3D::Color3 Fire::getSecondaryColor() const
{
	return secondaryColor;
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

float Fire::getSizeRaw() const
{
	return size;
}

void Fire::setSizeUi(float value)
{
	if (size != value)
	{
		size = value;
		raisePropertyChanged(prop_SizeUi);
	}
}

float Fire::getHeatRaw() const
{
	return heat;
}

// STUB: PLAYER 0x007950c0
// STUB: STUDIO 0x0089e270
void Fire::setHeatUi(float value)
{
	if (heat != value)
	{
		heat = value;
		raisePropertyChanged(prop_HeatUi);
	}
}

float Fire::getSize_xml() const
{
	return size;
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

float Fire::getHeat_xml() const
{
	return heat;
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
}
