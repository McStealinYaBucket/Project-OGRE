/* App/v8datamodel/TextureTrail.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/TextureTrail.h"

namespace RBX {
	const char* const sTextureTrail = "TextureTrail";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0093a1e0
// STUB: STUDIO 0x00963730
TextureTrail::TextureTrail() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::RefPropDescriptor<TextureTrail, RBX::PartInstance> prop_From("From", "Data", &TextureTrail::getFrom, &TextureTrail::setFrom, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::RefPropDescriptor<TextureTrail, RBX::PartInstance> prop_To("To", "Data", &TextureTrail::getTo, &TextureTrail::setTo, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, RBX::TextureId> prop_Texture("Texture", "Appearance", &TextureTrail::getTexture, &TextureTrail::setTexture, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, G3D::Vector2> prop_TextureSize("TextureSize", "Appearance", &TextureTrail::getTextureSize, &TextureTrail::setTextureSize, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, float> prop_Velocity("Velocity", "Data", &TextureTrail::getVelocity, &TextureTrail::setVelocity, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, float> prop_StudsBetweenTextures("StudsBetweenTextures", "Data", &TextureTrail::getStudsBetweenTextures, &TextureTrail::setStudsBetweenTextures, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, float> prop_CycleOffset("CycleOffset", "Data", &TextureTrail::getCycleOffset, &TextureTrail::setCycleOffset, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);

RBX::PartInstance* TextureTrail::getFrom() const
{
	return NULL;
}

// STUB: STUDIO 0x00963060
void TextureTrail::setFrom(RBX::PartInstance* value)
{
}

RBX::PartInstance* TextureTrail::getTo() const
{
	return NULL;
}

// STUB: STUDIO 0x00963080
void TextureTrail::setTo(RBX::PartInstance* value)
{
}

RBX::TextureId TextureTrail::getTexture() const
{
	return RBX::TextureId();
}

void TextureTrail::setTexture(RBX::TextureId value)
{
}

G3D::Vector2 TextureTrail::getTextureSize() const
{
	return textureSize;
}

void TextureTrail::setTextureSize(G3D::Vector2 value)
{
	if (textureSize != value)
	{
		textureSize = value;
		raisePropertyChanged(prop_TextureSize);
	}
}

float TextureTrail::getVelocity() const
{
	return velocity;
}

void TextureTrail::setVelocity(float value)
{
	if (velocity != value)
	{
		velocity = value;
		raisePropertyChanged(prop_Velocity);
	}
}

float TextureTrail::getStudsBetweenTextures() const
{
	return studsBetweenTextures;
}

void TextureTrail::setStudsBetweenTextures(float value)
{
	if (studsBetweenTextures != value)
	{
		studsBetweenTextures = value;
		raisePropertyChanged(prop_StudsBetweenTextures);
	}
}

float TextureTrail::getCycleOffset() const
{
	return cycleOffset;
}

void TextureTrail::setCycleOffset(float value)
{
	if (cycleOffset != value)
	{
		cycleOffset = value;
		raisePropertyChanged(prop_CycleOffset);
	}
}
}
