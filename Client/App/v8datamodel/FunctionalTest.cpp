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
FunctionalTest::FunctionalTest()
	: hasMigratedSettingsToTestService(false)
	, description("?")
	, timeout(60)
	, isPhysicsThrottled(true)
	, allowSleep(true)
	, is30FpsThrottleEnabled(true)
{
}

FunctionalTest::~FunctionalTest()
{
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<std::string> descDescription("Description", "Data", &FunctionalTest::description);
static Reflection::BoundProp<double> descTimeout("Timeout", "Settings", &FunctionalTest::timeout, Reflection::PropertyDescriptor::LEGACY);
static Reflection::BoundProp<bool> descPhysicsEnvironmentalThrottle("PhysicsEnvironmentalThrottle", "Physics", &FunctionalTest::isPhysicsThrottled, Reflection::PropertyDescriptor::LEGACY);
static Reflection::BoundProp<bool> descAllowSleep("AllowSleep", "Physics", &FunctionalTest::allowSleep, Reflection::PropertyDescriptor::LEGACY);
static Reflection::BoundProp<bool> descIs30FpsThrottleEnabled("Is30FpsThrottleEnabled", "Physics", &FunctionalTest::is30FpsThrottleEnabled, Reflection::PropertyDescriptor::LEGACY);
static Reflection::BoundProp<bool> prop_HasMigratedSettingsToTestService("HasMigratedSettingsToTestService", "Settings", &FunctionalTest::hasMigratedSettingsToTestService, Reflection::PropertyDescriptor::STREAMING);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> descWarn(&FunctionalTest::warn, "Warn", "message", std::string(""), Security::None);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> descPassed(&FunctionalTest::pass, "Pass", "message", std::string(""), Security::None);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> descFailed(&FunctionalTest::error, "Error", "message", std::string(""), Security::None);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> descPassedDeprecated(&FunctionalTest::passed, "Passed", "message", std::string(""), Security::None);
static Reflection::BoundFuncDesc<FunctionalTest, void(std::string)> descFailedDeprecated(&FunctionalTest::failed, "Failed", "message", std::string(""), Security::None);

// STUB: PLAYER 0x0081a790
// STUB: STUDIO 0x0090fa00
void FunctionalTest::warn(std::string arg1)
{
	STUB(0x90fa00);
}

void FunctionalTest::pass(std::string arg1)
{
	STUB(0x7f000076);
}

void FunctionalTest::error(std::string arg1)
{
	STUB(0x7f000077);
}

void FunctionalTest::passed(std::string arg1)
{
	STUB(0x7f000078);
}

void FunctionalTest::failed(std::string arg1)
{
	STUB(0x7f000079);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
