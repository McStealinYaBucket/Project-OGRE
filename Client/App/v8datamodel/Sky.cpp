/* App/v8datamodel/Sky.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Sky.h"

namespace RBX {
	const char* const sSky = "Sky";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00739120
// STUB: STUDIO 0x00883830
Sky::Sky() {}

Sky::~Sky()
{
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<RBX::TextureId> prop_SkyUp("SkyboxUp", "Appearance", &Sky::getSkyboxUp);
static Reflection::BoundProp<RBX::TextureId> prop_SkyLf("SkyboxLf", "Appearance", &Sky::getSkyboxLf);
static Reflection::BoundProp<RBX::TextureId> prop_SkyRt("SkyboxRt", "Appearance", &Sky::getSkyboxRt);
static Reflection::BoundProp<RBX::TextureId> prop_SkyBk("SkyboxBk", "Appearance", &Sky::getSkyboxBk);
static Reflection::BoundProp<RBX::TextureId> prop_SkyFt("SkyboxFt", "Appearance", &Sky::getSkyboxFt);
static Reflection::BoundProp<RBX::TextureId> prop_SkyDn("SkyboxDn", "Appearance", &Sky::getSkyboxDn);
static Reflection::PropDescriptor<Sky, int> prop_StarCount("StarCount", "Appearance", &Sky::getNumStars, &Sky::setNumStars);
static Reflection::BoundProp<bool> prop_CelestialBodiesShown("CelestialBodiesShown", "Appearance", &Sky::drawCelestialBodies);

// FUNCTION: PLAYER 0x00480660
// FUNCTION: STUDIO 0x00514110
int Sky::getNumStars() const
{
	return numStars;
}

// STUB: PLAYER 0x00738ad0
// STUB: STUDIO 0x00883290
void Sky::setNumStars(int value)
{
	if (value != numStars)
	{
		numStars = value;
		raisePropertyChanged(prop_StarCount);
	}
}
}
