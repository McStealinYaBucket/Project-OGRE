/* App/v8datamodel/SpawnLocation.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/SpawnLocation.h"

namespace RBX {
	const char* const sSpawnLocation = "SpawnLocation";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x007a4240
// STUB: STUDIO 0x008b9790
SpawnLocation::SpawnLocation() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
namespace RBX {
static Reflection::BoundProp<int> prop_Duration("Duration", "Forcefield", &SpawnLocation::duration);
static Reflection::BoundProp<bool> prop_Neutral("Neutral", "Teams", &SpawnLocation::neutral);
static Reflection::BoundProp<bool> prop_AllowTeamChangeOnTouch("AllowTeamChangeOnTouch", "Teams", &SpawnLocation::allowTeamChangeOnTouch, &SpawnLocation::onAllowTeamChangeOnTouchChanged);
static Reflection::PropDescriptor<SpawnLocation, RBX::BrickColor> prop_TeamColor("TeamColor", "Teams", &SpawnLocation::getTeamColor, &SpawnLocation::setTeamColor);

void SpawnLocation::onAllowTeamChangeOnTouchChanged(const Reflection::PropertyDescriptor&)
{
}

RBX::BrickColor SpawnLocation::getTeamColor() const
{
	return RBX::BrickColor();
}

// STUB: STUDIO 0x008b7cf0
void SpawnLocation::setTeamColor(RBX::BrickColor value)
{
}
}
