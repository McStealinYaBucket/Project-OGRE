/* App/v8datamodel/RocketPropulsion.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/RocketPropulsion.h"

namespace RBX {
	const char* const sRocket = "RocketPropulsion";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::Rocket);
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::RefPropDescriptor<Rocket, RBX::PartInstance> prop_Target("Target", "Goals", &Rocket::getTargetDangerous, &Rocket::setTarget);
static Reflection::BoundFuncDesc<Rocket, void()> func_Fire(&Rocket::fire, "Fire", Security::None);
static Reflection::BoundFuncDesc<Rocket, void()> func_fire(&Rocket::fire_2013, "fire", Security::None, Reflection::Descriptor::Attributes::deprecated(func_Fire));
static Reflection::BoundFuncDesc<Rocket, void()> func_Abort(&Rocket::abort, "Abort", Security::None);

// STUB: PLAYER 0x00920bb0
// STUB: STUDIO 0x00948db0
RBX::PartInstance* Rocket::getTargetDangerous() const
{
	STUB(0x948db0);
	return NULL;
}

// STUB: PLAYER 0x00923e40
// STUB: STUDIO 0x0094c220
void Rocket::setTarget(RBX::PartInstance* value)
{
	STUB(0x94c220);
}

void Rocket::fire()
{
	STUB(0x7f000072);
}

void Rocket::fire_2013()
{
	STUB(0x7f000073);
}

// STUB: PLAYER 0x00921980
// STUB: STUDIO 0x00949c60
void Rocket::abort()
{
	STUB(0x949c60);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}
