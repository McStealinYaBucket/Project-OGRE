/* App/v8datamodel/FunctionalTest.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/FunctionalTest.h"

namespace RBX {
	const char* const sFunctionalTest = "FunctionalTest";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00819fa0
// STUB: STUDIO 0x0090f210
FunctionalTest::FunctionalTest() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<std::string> prop_Description("Description", "Data", &FunctionalTest::description);
static Reflection::BoundProp<double> prop_Timeout("Timeout", "Settings", &FunctionalTest::timeout, Reflection::PropertyDescriptor::LEGACY);
static Reflection::BoundProp<bool> prop_PhysicsEnvironmentalThrottle("PhysicsEnvironmentalThrottle", "Physics", &FunctionalTest::physicsEnvironmentalThrottle, Reflection::PropertyDescriptor::LEGACY);
static Reflection::BoundProp<bool> prop_AllowSleep("AllowSleep", "Physics", &FunctionalTest::allowSleep, Reflection::PropertyDescriptor::LEGACY);
static Reflection::BoundProp<bool> prop_Is30FpsThrottleEnabled("Is30FpsThrottleEnabled", "Physics", &FunctionalTest::is30FpsThrottleEnabled, Reflection::PropertyDescriptor::LEGACY);
static Reflection::BoundProp<bool> prop_HasMigratedSettingsToTestService("HasMigratedSettingsToTestService", "Settings", &FunctionalTest::hasMigratedSettingsToTestService, Reflection::PropertyDescriptor::STREAMING);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> func_Warn(&FunctionalTest::warn, "Warn", "message", std::string(""), Security::None);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> func_Pass(&FunctionalTest::pass, "Pass", "message", std::string(""), Security::None);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> func_Error(&FunctionalTest::error, "Error", "message", std::string(""), Security::None);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> func_Passed(&FunctionalTest::passed, "Passed", "message", std::string(""), Security::None);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> func_Failed(&FunctionalTest::failed, "Failed", "message", std::string(""), Security::None);

// STUB: STUDIO 0x0090fa00
void FunctionalTest::warn(std::string arg1)
{
}

void FunctionalTest::pass(std::string arg1)
{
}

void FunctionalTest::error(std::string arg1)
{
}

void FunctionalTest::passed(std::string arg1)
{
}

void FunctionalTest::failed(std::string arg1)
{
}
}
