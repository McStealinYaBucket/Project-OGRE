/* App/v8datamodel/VehicleSeat.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/VehicleSeat.h"

namespace RBX {
	const char* const sVehicleSeat = "VehicleSeat";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x008cc540
VehicleSeat::VehicleSeat() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<VehicleSeat, bool> prop_Disabled("Disabled", "Control", &VehicleSeat::getDisabled, &VehicleSeat::setDisabled);
static Reflection::PropDescriptor<VehicleSeat, int> prop_Throttle("Throttle", "Control", &VehicleSeat::getThrottle, &VehicleSeat::setThrottle);
static Reflection::PropDescriptor<VehicleSeat, int> prop_Steer("Steer", "Control", &VehicleSeat::getSteer, &VehicleSeat::setSteer);
static Reflection::PropDescriptor<VehicleSeat, float> prop_MaxSpeed("MaxSpeed", "Control", &VehicleSeat::getMaxSpeed, &VehicleSeat::setMaxSpeed);
static Reflection::PropDescriptor<VehicleSeat, float> prop_TurnSpeed("TurnSpeed", "Control", &VehicleSeat::getTurnSpeed, &VehicleSeat::setTurnSpeed);
static Reflection::PropDescriptor<VehicleSeat, float> prop_Torque("Torque", "Control", &VehicleSeat::getTorque, &VehicleSeat::setTorque);
static Reflection::PropDescriptor<VehicleSeat, bool> prop_HeadsUpDisplay("HeadsUpDisplay", "Control", &VehicleSeat::getHeadsUpDisplay, &VehicleSeat::setHeadsUpDisplay);
static Reflection::PropDescriptor<VehicleSeat, int> prop_AreHingesDetected("AreHingesDetected", "Control", &VehicleSeat::getAreHingesDetected, NULL, Reflection::PropertyDescriptor::UI);

// STUB: STUDIO 0x007a6940
bool VehicleSeat::getDisabled() const
{
	return bool();
}

// STUB: STUDIO 0x007a9770
void VehicleSeat::setDisabled(bool value)
{
}

int VehicleSeat::getThrottle() const
{
	return throttle;
}

// STUB: STUDIO 0x007a65e0
void VehicleSeat::setThrottle(int value)
{
	if (throttle != value)
	{
		throttle = value;
		raisePropertyChanged(prop_Throttle);
	}
}

// STUB: STUDIO 0x007a6590
int VehicleSeat::getSteer() const
{
	return steer;
}

// STUB: STUDIO 0x007a6630
void VehicleSeat::setSteer(int value)
{
	if (steer != value)
	{
		steer = value;
		raisePropertyChanged(prop_Steer);
	}
}

// STUB: STUDIO 0x007a65a0
float VehicleSeat::getMaxSpeed() const
{
	return maxSpeed;
}

// STUB: STUDIO 0x007a66b0
void VehicleSeat::setMaxSpeed(float value)
{
	if (maxSpeed != value)
	{
		maxSpeed = value;
		raisePropertyChanged(prop_MaxSpeed);
	}
}

// STUB: STUDIO 0x007a65b0
float VehicleSeat::getTurnSpeed() const
{
	return turnSpeed;
}

// STUB: STUDIO 0x007a66e0
void VehicleSeat::setTurnSpeed(float value)
{
	if (turnSpeed != value)
	{
		turnSpeed = value;
		raisePropertyChanged(prop_TurnSpeed);
	}
}

// STUB: STUDIO 0x007a65c0
float VehicleSeat::getTorque() const
{
	return torque;
}

// STUB: STUDIO 0x007a6710
void VehicleSeat::setTorque(float value)
{
	if (torque != value)
	{
		torque = value;
		raisePropertyChanged(prop_Torque);
	}
}

// STUB: STUDIO 0x007a6580
bool VehicleSeat::getHeadsUpDisplay() const
{
	return headsUpDisplay;
}

// STUB: STUDIO 0x007a6680
void VehicleSeat::setHeadsUpDisplay(bool value)
{
	if (headsUpDisplay != value)
	{
		headsUpDisplay = value;
		raisePropertyChanged(prop_HeadsUpDisplay);
	}
}

// STUB: STUDIO 0x007a8330
int VehicleSeat::getAreHingesDetected() const
{
	return int();
}
}
