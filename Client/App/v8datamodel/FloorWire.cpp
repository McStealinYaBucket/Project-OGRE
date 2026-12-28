/* App/v8datamodel/FloorWire.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/FloorWire.h"

namespace RBX {
	const char* const sFloorWire = "FloorWire";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0093ba20
// STUB: STUDIO 0x00964ff0
FloorWire::FloorWire()
	: DescribedCreatable<FloorWire, GuiBase3d, sFloorWire>(sFloorWire)
	, textureSize(1, 1)
	, velocity(2.0f)
	, studsBetweenTextures(4.0f)
	, cycleOffset(0.0f)
	, wireRadius(.0625)
{
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::RefPropDescriptor<FloorWire, RBX::PartInstance> prop_From("From", "Data", &FloorWire::getFrom, &FloorWire::setFrom);
static Reflection::RefPropDescriptor<FloorWire, RBX::PartInstance> prop_To("To", "Data", &FloorWire::getTo, &FloorWire::setTo);
static Reflection::PropDescriptor<FloorWire, RBX::TextureId> prop_Texture("Texture", "Appearance", &FloorWire::getTexture, &FloorWire::setTexture);
static Reflection::PropDescriptor<FloorWire, G3D::Vector2> prop_TextureSize("TextureSize", "Appearance", &FloorWire::getTextureSize, &FloorWire::setTextureSize);
static Reflection::PropDescriptor<FloorWire, float> prop_Velocity("Velocity", "Data", &FloorWire::getVelocity, &FloorWire::setVelocity);
static Reflection::PropDescriptor<FloorWire, float> prop_StudsBetweenTextures("StudsBetweenTextures", "Data", &FloorWire::getStudsBetweenTextures, &FloorWire::setStudsBetweenTextures);
static Reflection::PropDescriptor<FloorWire, float> prop_CycleOffset("CycleOffset", "Data", &FloorWire::getCycleOffset, &FloorWire::setCycleOffset);
static Reflection::PropDescriptor<FloorWire, float> prop_WireRadius("WireRadius", "Data", &FloorWire::getWireRadius, &FloorWire::setWireRadius);

RBX::PartInstance* FloorWire::getFrom() const
{
	STUB(0x7f00007a);
	return NULL;
}

// STUB: PLAYER 0x0093b2e0
// STUB: STUDIO 0x009648c0
void FloorWire::setFrom(RBX::PartInstance* value)
{
	STUB(0x9648c0);
}

RBX::PartInstance* FloorWire::getTo() const
{
	STUB(0x7f00007b);
	return NULL;
}

// STUB: PLAYER 0x0093b300
// STUB: STUDIO 0x009648e0
void FloorWire::setTo(RBX::PartInstance* value)
{
	STUB(0x9648e0);
}

RBX::TextureId FloorWire::getTexture() const
{
	STUB(0x7f00007c);
	return RBX::TextureId();
}

void FloorWire::setTexture(RBX::TextureId value)
{
	STUB(0x7f00007d);
}

G3D::Vector2 FloorWire::getTextureSize() const
{
	return textureSize;
}

void FloorWire::setTextureSize(G3D::Vector2 textureSize)
{
	this->textureSize.x = textureSize.x;
	this->textureSize.y = textureSize.y;
}

float FloorWire::getVelocity() const
{
	return velocity;
}

void FloorWire::setVelocity(float velocity)
{
	this->velocity = velocity;
}

float FloorWire::getStudsBetweenTextures() const
{
	return studsBetweenTextures;
}

void FloorWire::setStudsBetweenTextures(float spacing)
{
	if (spacing > 0)
	{
		this->studsBetweenTextures = spacing;
	}
	raisePropertyChanged(prop_StudsBetweenTextures);
}

float FloorWire::getCycleOffset() const
{
	return cycleOffset;
}

void FloorWire::setCycleOffset(float cycleOffset)
{
	this->cycleOffset = cycleOffset;
}

// FUNCTION: PLAYER 0x0093a430
// FUNCTION: STUDIO 0x009c2b00
float FloorWire::getWireRadius() const
{
	return wireRadius;
}

// FUNCTION: PLAYER 0x0093a410
// FUNCTION: STUDIO 0x00963960
void FloorWire::setWireRadius(float wireRadius)
{
	this->wireRadius = wireRadius;
}
}
