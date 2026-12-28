/* App/v8datamodel/Motor.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Motor.h"

namespace RBX {
	const char* const sMotor = "Motor";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x007fe570
Motor::Motor() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Motor, float> prop_MaxVelocity("MaxVelocity", "Data", &Motor::getMaxVelocity, &Motor::setMaxVelocity);
static Reflection::PropDescriptor<Motor, float> prop_DesiredAngle("DesiredAngle", "Data", &Motor::getDesiredAngle, &Motor::setDesiredAngle);
static Reflection::BoundFuncDesc<Motor, void(float)> func_SetDesiredAngle(&Motor::setDesiredAngle_2013, "SetDesiredAngle", "value", Security::None);
static Reflection::PropDescriptor<Motor, float> prop_CurrentAngle("CurrentAngle", "Data", &Motor::getCurrentAngle, &Motor::setCurrentAngle, Reflection::PropertyDescriptor::UI);

float Motor::getMaxVelocity() const
{
	return float();
}

void Motor::setMaxVelocity(float value)
{
}

float Motor::getDesiredAngle() const
{
	return float();
}

void Motor::setDesiredAngle(float value)
{
}

void Motor::setDesiredAngle_2013(float arg1)
{
}

float Motor::getCurrentAngle() const
{
	return float();
}

void Motor::setCurrentAngle(float value)
{
}
}
