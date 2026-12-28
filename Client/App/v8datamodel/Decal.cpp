/* App/v8datamodel/Decal.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Decal.h"

namespace RBX {
	const char* const sDecal = "Decal";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00738820
Decal::Decal() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Decal, RBX::TextureId> prop_Texture("Texture", "Appearance", &Decal::getTexture, &Decal::setTexture);
static Reflection::PropDescriptor<Decal, float> prop_Specular("Specular", "Appearance", &Decal::getSpecular, &Decal::setSpecular);
static Reflection::PropDescriptor<Decal, float> prop_Shiny("Shiny", "Appearance", &Decal::getShiny, &Decal::setShiny);
static Reflection::PropDescriptor<Decal, float> prop_Transparency("Transparency", "Appearance", &Decal::getTransparency, &Decal::setTransparency);

// STUB: STUDIO 0x00463380
RBX::TextureId Decal::getTexture() const
{
	return texture;
}

// FUNCTION: STUDIO 0x007fafa0
void Decal::setTexture(RBX::TextureId value)
{
	if (texture != value)
	{
		texture = value;
		raisePropertyChanged(prop_Texture);
	}
}

// STUB: STUDIO 0x007fae10
float Decal::getSpecular() const
{
	return specular;
}

// STUB: STUDIO 0x007fae50
void Decal::setSpecular(float value)
{
	if (specular != value)
	{
		specular = value;
		raisePropertyChanged(prop_Specular);
	}
}

// STUB: STUDIO 0x007fae20
float Decal::getShiny() const
{
	return shiny;
}

// STUB: STUDIO 0x007fae90
void Decal::setShiny(float value)
{
	if (shiny != value)
	{
		shiny = value;
		raisePropertyChanged(prop_Shiny);
	}
}

// STUB: STUDIO 0x00595410
float Decal::getTransparency() const
{
	return transparency;
}

// STUB: STUDIO 0x007faed0
void Decal::setTransparency(float value)
{
	if (transparency != value)
	{
		transparency = value;
		raisePropertyChanged(prop_Transparency);
	}
}
}
