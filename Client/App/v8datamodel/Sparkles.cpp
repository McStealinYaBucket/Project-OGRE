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
Sparkles::Sparkles() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<bool> prop_Enabled("Enabled", "Data", &Sparkles::enabled);
static Reflection::PropDescriptor<Sparkles, G3D::Color3> prop_SparkleColor("SparkleColor", "Data", &Sparkles::getSparkleColor, &Sparkles::setSparkleColor);
static Reflection::PropDescriptor<Sparkles, G3D::Color3> prop_Color("Color", "Data", &Sparkles::getColor, &Sparkles::setColor, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);

G3D::Color3 Sparkles::getSparkleColor() const
{
	return sparkleColor;
}

// FUNCTION: STUDIO 0x0089ea00
void Sparkles::setSparkleColor(G3D::Color3 value)
{
	if (sparkleColor != value)
	{
		sparkleColor = value;
		raisePropertyChanged(prop_SparkleColor);
	}
}

// STUB: STUDIO 0x0089ead0
G3D::Color3 Sparkles::getColor() const
{
	return sparkleColor;
}

// STUB: STUDIO 0x0089ea60
void Sparkles::setColor(G3D::Color3 value)
{
	if (sparkleColor != value)
	{
		sparkleColor = value;
		raisePropertyChanged(prop_Color);
	}
}
}
