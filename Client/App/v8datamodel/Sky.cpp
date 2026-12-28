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
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<RBX::TextureId> prop_SkyboxUp("SkyboxUp", "Appearance", &Sky::skyboxUp);
static Reflection::BoundProp<RBX::TextureId> prop_SkyboxLf("SkyboxLf", "Appearance", &Sky::skyboxLf);
static Reflection::BoundProp<RBX::TextureId> prop_SkyboxRt("SkyboxRt", "Appearance", &Sky::skyboxRt);
static Reflection::BoundProp<RBX::TextureId> prop_SkyboxBk("SkyboxBk", "Appearance", &Sky::skyboxBk);
static Reflection::BoundProp<RBX::TextureId> prop_SkyboxFt("SkyboxFt", "Appearance", &Sky::skyboxFt);
static Reflection::BoundProp<RBX::TextureId> prop_SkyboxDn("SkyboxDn", "Appearance", &Sky::skyboxDn);
static Reflection::PropDescriptor<Sky, int> prop_StarCount("StarCount", "Appearance", &Sky::getStarCount, &Sky::setStarCount);
static Reflection::BoundProp<bool> prop_CelestialBodiesShown("CelestialBodiesShown", "Appearance", &Sky::celestialBodiesShown);

// STUB: STUDIO 0x00514110
int Sky::getStarCount() const
{
	return starCount;
}

// STUB: STUDIO 0x00883290
void Sky::setStarCount(int value)
{
	if (starCount != value)
	{
		starCount = value;
		raisePropertyChanged(prop_StarCount);
	}
}
}
