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
Decal::Decal()
	: specular(0.0)
	, shiny(20.0)
	, transparency(0.0f)
{
	setName("Decal");
}

Decal::~Decal()
{
}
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

// FUNCTION: PLAYER 0x00737e30
// FUNCTION: STUDIO 0x007fafa0
void Decal::setTexture(RBX::TextureId value)
{

	if (this->texture != value)
	{
		this->texture = value;
		this->raisePropertyChanged(prop_Texture);
	}
}

// FUNCTION: PLAYER 0x00737c60
// FUNCTION: STUDIO 0x007fae10
float Decal::getSpecular() const
{
	return specular;
}

// FUNCTION: PLAYER 0x00737ca0
// FUNCTION: STUDIO 0x007fae50
void Decal::setSpecular(float value)
{

	if (this->specular!=value && value>=0.0)
	{
		this->specular = value;
		this->raisePropertyChanged(prop_Specular);
	}
}

// FUNCTION: PLAYER 0x00737c70
// FUNCTION: STUDIO 0x007fae20
float Decal::getShiny() const
{
	return shiny;
}

// FUNCTION: PLAYER 0x00737ce0
// FUNCTION: STUDIO 0x007fae90
void Decal::setShiny(float value)
{

	if (this->shiny!=value && value>0.0)
	{
		this->shiny = value;
		this->raisePropertyChanged(prop_Shiny);
	}
}

// FUNCTION: PLAYER 0x005051c0
// FUNCTION: STUDIO 0x00595410
float Decal::getTransparency() const
{
	return transparency;
}

// FUNCTION: PLAYER 0x00737d20
// FUNCTION: STUDIO 0x007faed0
void Decal::setTransparency(float value)
{
	if (value != transparency)
	{
		this->transparency = value;
		this->raisePropertyChanged(prop_Transparency);
	}
}
}
