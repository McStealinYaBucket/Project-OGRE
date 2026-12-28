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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<VehicleSeat, bool> propDisabled("Disabled", "Control", &VehicleSeat::getDisabled, &VehicleSeat::setDisabled);
static Reflection::PropDescriptor<VehicleSeat, int> propThrottle("Throttle", "Control", &VehicleSeat::getThrottle, &VehicleSeat::setThrottle);
static Reflection::PropDescriptor<VehicleSeat, int> propSteer("Steer", "Control", &VehicleSeat::getSteer, &VehicleSeat::setSteer);
static Reflection::PropDescriptor<VehicleSeat, float> propMaxSpeed("MaxSpeed", "Control", &VehicleSeat::getMaxSpeed, &VehicleSeat::setMaxSpeed);
static Reflection::PropDescriptor<VehicleSeat, float> propTurnSpeed("TurnSpeed", "Control", &VehicleSeat::getTurnSpeed, &VehicleSeat::setTurnSpeed);
static Reflection::PropDescriptor<VehicleSeat, float> propTorque("Torque", "Control", &VehicleSeat::getTorque, &VehicleSeat::setTorque);
static Reflection::PropDescriptor<VehicleSeat, bool> propEnableHud("HeadsUpDisplay", "Control", &VehicleSeat::getEnableHud, &VehicleSeat::setEnableHud);
static Reflection::PropDescriptor<VehicleSeat, int> propNumHinges("AreHingesDetected", "Control", &VehicleSeat::getNumHinges, NULL, Reflection::PropertyDescriptor::UI);

// STUB: PLAYER 0x008c98c0
// STUB: STUDIO 0x007a6940
bool VehicleSeat::getDisabled() const
{
	STUB(0x7a6940);
	return bool();
}

// STUB: PLAYER 0x008cc330
// STUB: STUDIO 0x007a9770
void VehicleSeat::setDisabled(bool value)
{
	STUB(0x7a9770);
}

int VehicleSeat::getThrottle() const
{
	return throttle;
}

// STUB: PLAYER 0x008c9760
// STUB: STUDIO 0x007a65e0
void VehicleSeat::setThrottle(int value)
{
	if (throttle != value) {
		throttle = G3D::iClamp(value, -1, 1);
		raisePropertyChanged(propThrottle);
	}
}

// STUB: PLAYER 0x008c9710
// STUB: STUDIO 0x007a6590
int VehicleSeat::getSteer() const
{
	return steer;
}

// STUB: PLAYER 0x008c97b0
// STUB: STUDIO 0x007a6630
void VehicleSeat::setSteer(int value)
{
	if (steer != value) {
		steer = G3D::iClamp(value, -1, 1);
		raisePropertyChanged(propSteer);
	}
}

// STUB: PLAYER 0x008c9720
// STUB: STUDIO 0x007a65a0
float VehicleSeat::getMaxSpeed() const
{
	return maxSpeed;
}

// STUB: PLAYER 0x008c9830
// STUB: STUDIO 0x007a66b0
void VehicleSeat::setMaxSpeed(float value)
{
	if (maxSpeed != value) {
		maxSpeed = value;
		raisePropertyChanged(propMaxSpeed);
	}
}

// STUB: PLAYER 0x008c9730
// STUB: STUDIO 0x007a65b0
float VehicleSeat::getTurnSpeed() const
{
	return turnSpeed;
}

// STUB: PLAYER 0x008c9860
// STUB: STUDIO 0x007a66e0
void VehicleSeat::setTurnSpeed(float value)
{
	if (turnSpeed != value) {
		turnSpeed = value;
		raisePropertyChanged(propTurnSpeed);
	}
}

// STUB: PLAYER 0x008c9740
// STUB: STUDIO 0x007a65c0
float VehicleSeat::getTorque() const
{
	return torque;
}

// STUB: PLAYER 0x008c9890
// STUB: STUDIO 0x007a6710
void VehicleSeat::setTorque(float value)
{
	if (torque != value) {
		torque = value;
		raisePropertyChanged(propTorque);
	}
}

// STUB: PLAYER 0x008c9700
// STUB: STUDIO 0x007a6580
bool VehicleSeat::getEnableHud() const
{
	return enableHud;
}

// STUB: PLAYER 0x008c9800
// STUB: STUDIO 0x007a6680
void VehicleSeat::setEnableHud(bool value)
{
	if(enableHud != value){
		enableHud = value;
		raisePropertyChanged(propEnableHud);
	}
}

// STUB: PLAYER 0x008cb560
// STUB: STUDIO 0x007a8330
int VehicleSeat::getNumHinges() const
{
	STUB(0x7a8330);
	return int();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {






}
