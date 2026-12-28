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
FloorWire::FloorWire() {}
}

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
	return NULL;
}

// STUB: STUDIO 0x009648c0
void FloorWire::setFrom(RBX::PartInstance* value)
{
}

RBX::PartInstance* FloorWire::getTo() const
{
	return NULL;
}

// STUB: STUDIO 0x009648e0
void FloorWire::setTo(RBX::PartInstance* value)
{
}

RBX::TextureId FloorWire::getTexture() const
{
	return RBX::TextureId();
}

void FloorWire::setTexture(RBX::TextureId value)
{
}

G3D::Vector2 FloorWire::getTextureSize() const
{
	return textureSize;
}

void FloorWire::setTextureSize(G3D::Vector2 value)
{
	if (textureSize != value)
	{
		textureSize = value;
		raisePropertyChanged(prop_TextureSize);
	}
}

float FloorWire::getVelocity() const
{
	return velocity;
}

void FloorWire::setVelocity(float value)
{
	if (velocity != value)
	{
		velocity = value;
		raisePropertyChanged(prop_Velocity);
	}
}

float FloorWire::getStudsBetweenTextures() const
{
	return studsBetweenTextures;
}

void FloorWire::setStudsBetweenTextures(float value)
{
	if (studsBetweenTextures != value)
	{
		studsBetweenTextures = value;
		raisePropertyChanged(prop_StudsBetweenTextures);
	}
}

float FloorWire::getCycleOffset() const
{
	return cycleOffset;
}

void FloorWire::setCycleOffset(float value)
{
	if (cycleOffset != value)
	{
		cycleOffset = value;
		raisePropertyChanged(prop_CycleOffset);
	}
}

// FUNCTION: STUDIO 0x009c2b00
float FloorWire::getWireRadius() const
{
	return wireRadius;
}

// STUB: STUDIO 0x00963960
void FloorWire::setWireRadius(float value)
{
	if (wireRadius != value)
	{
		wireRadius = value;
		raisePropertyChanged(prop_WireRadius);
	}
}
}
