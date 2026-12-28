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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/SkateboardController.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<SkateboardPlatform, int> propThrottle("Throttle", "Control", &SkateboardPlatform::getThrottle, &SkateboardPlatform::setThrottle);
static Reflection::PropDescriptor<SkateboardPlatform, int> propSteer("Steer", "Control", &SkateboardPlatform::getSteer, &SkateboardPlatform::setSteer);
static Reflection::PropDescriptor<SkateboardPlatform, bool> propStickyWheels("StickyWheels", "Control", &SkateboardPlatform::getStickyWheels, &SkateboardPlatform::setStickyWheels);
static Reflection::EnumPropDescriptor<SkateboardPlatform, RBX::SkateboardPlatform::MoveState> propMoveState("MoveState", "Control", &SkateboardPlatform::getMoveState, &SkateboardPlatform::setMoveState, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::RefPropDescriptor<SkateboardPlatform, RBX::SkateboardController> prop_Controller("Controller", "Control", &SkateboardPlatform::getController, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::RefPropDescriptor<SkateboardPlatform, RBX::Humanoid> prop_ControllingHumanoid("ControllingHumanoid", "Control", &SkateboardPlatform::getControllingHumanoid, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundFuncDesc<SkateboardPlatform, void(G3D::Vector3)> desc_ApplySpecificImpulse(&SkateboardPlatform::applySpecificImpulse, "ApplySpecificImpulse", "impulseWorld", Security::None);

// STUB: PLAYER 0x00930840
// STUB: STUDIO 0x00958d80
int SkateboardPlatform::getThrottle() const
{
	STUB(0x958d80);
	return int();
}

// STUB: PLAYER 0x00930880
// STUB: STUDIO 0x00958dc0
void SkateboardPlatform::setThrottle(int value)
{
	STUB(0x958dc0);
}

int SkateboardPlatform::getSteer() const
{
	STUB(0x7f00008b);
	return int();
}

// STUB: PLAYER 0x009308d0
// STUB: STUDIO 0x00958e10
void SkateboardPlatform::setSteer(int value)
{
	STUB(0x958e10);
}

// STUB: PLAYER 0x00930860
// STUB: STUDIO 0x00958da0
bool SkateboardPlatform::getStickyWheels() const
{
	STUB(0x958da0);
	return bool();
}

// STUB: PLAYER 0x00930920
// STUB: STUDIO 0x00958e60
void SkateboardPlatform::setStickyWheels(bool value)
{
	STUB(0x958e60);
}

// STUB: PLAYER 0x00930850
// STUB: STUDIO 0x00958d90
RBX::SkateboardPlatform::MoveState SkateboardPlatform::getMoveState() const
{
	STUB(0x958d90);
	return RBX::SkateboardPlatform::MoveState();
}

// STUB: PLAYER 0x009335d0
// STUB: STUDIO 0x0095b840
void SkateboardPlatform::setMoveState(RBX::SkateboardPlatform::MoveState value)
{
	STUB(0x95b840);
}

// STUB: PLAYER 0x00930c90
// STUB: STUDIO 0x00958fd0
RBX::SkateboardController* SkateboardPlatform::getController() const
{
	STUB(0x958fd0);
	return NULL;
}

// STUB: PLAYER 0x00930870
// STUB: STUDIO 0x00958db0
RBX::Humanoid* SkateboardPlatform::getControllingHumanoid() const
{
	STUB(0x958db0);
	return NULL;
}

// STUB: PLAYER 0x00930b50
// STUB: STUDIO 0x00958e90
void SkateboardPlatform::applySpecificImpulse(G3D::Vector3 arg1)
{
	STUB(0x958e90);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {




}
