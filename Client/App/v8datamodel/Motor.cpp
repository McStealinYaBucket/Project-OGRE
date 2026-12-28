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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Motor, float> prop_MaxVelocity("MaxVelocity", "Data", &Motor::getMaxVelocity, &Motor::setMaxVelocity);
static Reflection::PropDescriptor<Motor, float> prop_DesiredAngle("DesiredAngle", "Data", &Motor::getDesiredAngle, &Motor::setDesiredAngle);
static Reflection::BoundFuncDesc<Motor, void(float)> func_SetDesiredAngle(&Motor::setDesiredAngleUi, "SetDesiredAngle", "value", Security::None);
static Reflection::PropDescriptor<Motor, float> prop_CurrentAngle("CurrentAngle", "Data", &Motor::getCurrentAngle, &Motor::setCurrentAngleUi, Reflection::PropertyDescriptor::UI);

float Motor::getMaxVelocity() const
{
	STUB(0x7f00008c);
	return float();
}

void Motor::setMaxVelocity(float value)
{
	STUB(0x7f00008d);
}

float Motor::getDesiredAngle() const
{
	STUB(0x7f00008e);
	return float();
}

void Motor::setDesiredAngle(float value)
{
	STUB(0x7f00008f);
}

void Motor::setDesiredAngleUi(float arg1)
{
	STUB(0x7f000090);
}

float Motor::getCurrentAngle() const
{
	STUB(0x7f000091);
	return float();
}

void Motor::setCurrentAngleUi(float value)
{
	STUB(0x7f000092);
}
}
