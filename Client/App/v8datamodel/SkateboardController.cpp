/* App/v8datamodel/SkateboardController.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/SkateboardController.h"

namespace RBX {
	const char* const sSkateboardController = "SkateboardController";
SkateboardController::SkateboardController()
{
	this->setName("SkateboardController");
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<SkateboardController, float> propThrottle("Throttle", "Axes", &SkateboardController::getThrottle, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<SkateboardController, float> propSteer("Steer", "Axes", &SkateboardController::getSteer, NULL, Reflection::PropertyDescriptor::UI);

float SkateboardController::getThrottle() const
{
	STUB(0x7f000033);
	return float();
}

float SkateboardController::getSteer() const
{
	STUB(0x7f000034);
	return float();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
