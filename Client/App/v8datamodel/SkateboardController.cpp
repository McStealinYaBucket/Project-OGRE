/* App/v8datamodel/SkateboardController.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/SkateboardController.h"

namespace RBX {
	const char* const sSkateboardController = "SkateboardController";
	SkateboardController::SkateboardController() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<SkateboardController, float> prop_Throttle("Throttle", "Axes", &SkateboardController::getThrottle, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<SkateboardController, float> prop_Steer("Steer", "Axes", &SkateboardController::getSteer, NULL, Reflection::PropertyDescriptor::UI);

float SkateboardController::getThrottle() const
{
	return float();
}

float SkateboardController::getSteer() const
{
	return float();
}
}
