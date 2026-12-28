/* App/v8datamodel/SkateboardPlatform.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/SkateboardPlatform.h"

namespace RBX {
	const char* const sSkateboardPlatform = "SkateboardPlatform";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x00933490
// FUNCTION: STUDIO 0x0095b700
template<>
EnumDesc<SkateboardPlatform::MoveState>::EnumDesc()
	: EnumDescriptor("MoveState", typeid(SkateboardPlatform::MoveState))
{
	addPair(SkateboardPlatform::STOPPED, "Stopped");
	addPair(SkateboardPlatform::COASTING, "Coasting");
	addPair(SkateboardPlatform::PUSHING, "Pushing");
	addPair(SkateboardPlatform::STOPPING, "Stopping");
	addPair(SkateboardPlatform::AIR_FREE, "AirFree");
}

template<>
const Type& Type::getSingleton<SkateboardPlatform::MoveState>()
{
	return EnumDesc<SkateboardPlatform::MoveState>::singleton();
}

template<> EnumRegistrar<SkateboardPlatform::MoveState> EnumRegistrar<SkateboardPlatform::MoveState>::registrar(0);
template<> TypeRegistrar<SkateboardPlatform::MoveState> TypeRegistrar<SkateboardPlatform::MoveState>::registrar(0);

} // namespace Reflection
} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/SkateboardController.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<SkateboardPlatform, int> prop_Throttle("Throttle", "Control", &SkateboardPlatform::getThrottle, &SkateboardPlatform::setThrottle);
static Reflection::PropDescriptor<SkateboardPlatform, int> prop_Steer("Steer", "Control", &SkateboardPlatform::getSteer, &SkateboardPlatform::setSteer);
static Reflection::PropDescriptor<SkateboardPlatform, bool> prop_StickyWheels("StickyWheels", "Control", &SkateboardPlatform::getStickyWheels, &SkateboardPlatform::setStickyWheels);
static Reflection::EnumPropDescriptor<SkateboardPlatform, RBX::SkateboardPlatform::MoveState> prop_MoveState("MoveState", "Control", &SkateboardPlatform::getMoveState, &SkateboardPlatform::setMoveState, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::RefPropDescriptor<SkateboardPlatform, RBX::SkateboardController> prop_Controller("Controller", "Control", &SkateboardPlatform::getController, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::RefPropDescriptor<SkateboardPlatform, RBX::Humanoid> prop_ControllingHumanoid("ControllingHumanoid", "Control", &SkateboardPlatform::getControllingHumanoid, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundFuncDesc<SkateboardPlatform, void(G3D::Vector3)> func_ApplySpecificImpulse(&SkateboardPlatform::applySpecificImpulse, "ApplySpecificImpulse", "impulseWorld", Security::None);

// STUB: STUDIO 0x00958d80
int SkateboardPlatform::getThrottle() const
{
	return int();
}

// STUB: STUDIO 0x00958dc0
void SkateboardPlatform::setThrottle(int value)
{
}

int SkateboardPlatform::getSteer() const
{
	return int();
}

// STUB: STUDIO 0x00958e10
void SkateboardPlatform::setSteer(int value)
{
}

// STUB: STUDIO 0x00958da0
bool SkateboardPlatform::getStickyWheels() const
{
	return bool();
}

// STUB: STUDIO 0x00958e60
void SkateboardPlatform::setStickyWheels(bool value)
{
}

// STUB: STUDIO 0x00958d90
RBX::SkateboardPlatform::MoveState SkateboardPlatform::getMoveState() const
{
	return RBX::SkateboardPlatform::MoveState();
}

// STUB: STUDIO 0x0095b840
void SkateboardPlatform::setMoveState(RBX::SkateboardPlatform::MoveState value)
{
}

// STUB: STUDIO 0x00958fd0
RBX::SkateboardController* SkateboardPlatform::getController() const
{
	return NULL;
}

// STUB: STUDIO 0x00958db0
RBX::Humanoid* SkateboardPlatform::getControllingHumanoid() const
{
	return NULL;
}

// STUB: STUDIO 0x00958e90
void SkateboardPlatform::applySpecificImpulse(G3D::Vector3 arg1)
{
}
}
