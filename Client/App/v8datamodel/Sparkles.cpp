/* App/v8datamodel/Sparkles.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Sparkles.h"

namespace RBX {
	const char* const sSparkles = "Sparkles";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00795e10
// STUB: STUDIO 0x0089efd0
Sparkles::Sparkles()
	: DescribedCreatable<Sparkles, Instance, sSparkles>("Sparkles")
	, enabled(true)
	, color(Color3(144, 25, 255)/255.0f)
{
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<bool> prop_Enabled("Enabled", "Data", &Sparkles::enabled);
static Reflection::PropDescriptor<Sparkles, G3D::Color3> prop_Color("SparkleColor", "Data", &Sparkles::getColor, &Sparkles::setColor);
static Reflection::PropDescriptor<Sparkles, G3D::Color3> prop_LegacyColor("Color", "Data", &Sparkles::getLegacyColor, &Sparkles::setLegacyColor, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);

G3D::Color3 Sparkles::getColor() const
{
	return color;
}

// FUNCTION: PLAYER 0x00795890
// FUNCTION: STUDIO 0x0089ea00
void Sparkles::setColor(G3D::Color3 value)
{
	if (color != value) {
		color = value;
		raisePropertyChanged(prop_Color);
	}
}

// FUNCTION: PLAYER 0x00795960
// FUNCTION: STUDIO 0x0089ead0
G3D::Color3 Sparkles::getLegacyColor() const
{
	return Color3(color.r *255 / 144, color.g * 255 / 25, color.b);
}

// FUNCTION: PLAYER 0x007958f0
// FUNCTION: STUDIO 0x0089ea60
void Sparkles::setLegacyColor(G3D::Color3 color)
{
	setColor(Color3(color.r * 144 / 255, color.g * 25 / 255, color.b));
}
}
