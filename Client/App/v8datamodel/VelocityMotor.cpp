/* App/v8datamodel/VelocityMotor.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/VelocityMotor.h"

namespace RBX {
	const char* const sVelocityMotor = "VelocityMotor";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0091e000
// STUB: STUDIO 0x00944710
VelocityMotor::VelocityMotor() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Hole.h"
namespace RBX {
static Reflection::RefPropDescriptor<VelocityMotor, RBX::Hole> prop_Hole("Hole", "Data", &VelocityMotor::getHole, &VelocityMotor::setHole);
static Reflection::PropDescriptor<VelocityMotor, float> prop_MaxVelocity("MaxVelocity", "Data", &VelocityMotor::getMaxVelocity, &VelocityMotor::setMaxVelocity);
static Reflection::PropDescriptor<VelocityMotor, float> prop_DesiredAngle("DesiredAngle", "Data", &VelocityMotor::getDesiredAngle, &VelocityMotor::setDesiredAngle);
static Reflection::PropDescriptor<VelocityMotor, float> prop_CurrentAngle("CurrentAngle", "Data", &VelocityMotor::getCurrentAngle, &VelocityMotor::setCurrentAngle);

RBX::Hole* VelocityMotor::getHole() const
{
	return NULL;
}

// STUB: STUDIO 0x00944b00
void VelocityMotor::setHole(RBX::Hole* value)
{
}

// STUB: STUDIO 0x00942d00
float VelocityMotor::getMaxVelocity() const
{
	return maxVelocity;
}

// STUB: STUDIO 0x00942d10
void VelocityMotor::setMaxVelocity(float value)
{
	if (maxVelocity != value)
	{
		maxVelocity = value;
		raisePropertyChanged(prop_MaxVelocity);
	}
}

// STUB: STUDIO 0x007a0d60
float VelocityMotor::getDesiredAngle() const
{
	return maxVelocity;
}

// STUB: STUDIO 0x00942d50
void VelocityMotor::setDesiredAngle(float value)
{
	if (maxVelocity != value)
	{
		maxVelocity = value;
		raisePropertyChanged(prop_DesiredAngle);
	}
}

// STUB: STUDIO 0x00942d90
float VelocityMotor::getCurrentAngle() const
{
	return maxVelocity;
}

// STUB: STUDIO 0x00942da0
void VelocityMotor::setCurrentAngle(float value)
{
	if (maxVelocity != value)
	{
		maxVelocity = value;
		raisePropertyChanged(prop_CurrentAngle);
	}
}
}
