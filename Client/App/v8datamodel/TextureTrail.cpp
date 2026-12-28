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
TextureTrail::TextureTrail()
	: DescribedCreatable<TextureTrail, GuiBase3d, sTextureTrail>(sTextureTrail)
	, textureSize(1, 1)
	, velocity(2.0f)
	, studsBetweenTextures(4.0f)
	, cycleOffset(0.0f)
{
}
}

#include "decomp.h"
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
	STUB(0x7f00000b);
	return NULL;
}

// STUB: PLAYER 0x00939b50
// STUB: STUDIO 0x00963060
void TextureTrail::setFrom(RBX::PartInstance* value)
{
	STUB(0x963060);
}

RBX::PartInstance* TextureTrail::getTo() const
{
	STUB(0x7f00000c);
	return NULL;
}

// STUB: PLAYER 0x00939b70
// STUB: STUDIO 0x00963080
void TextureTrail::setTo(RBX::PartInstance* value)
{
	STUB(0x963080);
}

RBX::TextureId TextureTrail::getTexture() const
{
	STUB(0x7f00000d);
	return RBX::TextureId();
}

void TextureTrail::setTexture(RBX::TextureId value)
{
	STUB(0x7f00000e);
}

G3D::Vector2 TextureTrail::getTextureSize() const
{
	return textureSize;
}

void TextureTrail::setTextureSize(G3D::Vector2 textureSize)
{
	this->textureSize.x = textureSize.x;
	this->textureSize.y = textureSize.y;
}

float TextureTrail::getVelocity() const
{
	return velocity;
}

void TextureTrail::setVelocity(float velocity)
{
	this->velocity = velocity;
}

float TextureTrail::getStudsBetweenTextures() const
{
	return studsBetweenTextures;
}

void TextureTrail::setStudsBetweenTextures(float spacing)
{
	this->studsBetweenTextures = spacing;
}

float TextureTrail::getCycleOffset() const
{
	return cycleOffset;
}

void TextureTrail::setCycleOffset(float cycleOffset)
{
	this->cycleOffset = cycleOffset;
}
}
