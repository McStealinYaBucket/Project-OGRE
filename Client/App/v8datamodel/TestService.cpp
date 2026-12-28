/* App/v8datamodel/TestService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/TestService.h"

namespace RBX {
	const char* const sTestService = "TestService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00819b80
// STUB: STUDIO 0x0090edf0
TestService::TestService() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundProp<std::string> prop_Description("Description", "Data", &TestService::description);
static Reflection::BoundProp<double> prop_Timeout("Timeout", "Settings", &TestService::timeout);
static Reflection::BoundProp<bool> prop_IsPhysicsEnvironmentalThrottled("IsPhysicsEnvironmentalThrottled", "Physics", &TestService::isPhysicsEnvironmentalThrottled);
static Reflection::BoundProp<bool> prop_IsSleepAllowed("IsSleepAllowed", "Physics", &TestService::isSleepAllowed);
static Reflection::BoundProp<bool> prop_Is30FpsThrottleEnabled("Is30FpsThrottleEnabled", "Physics", &TestService::is30FpsThrottleEnabled);
static Reflection::BoundProp<bool> prop_AutoRuns("AutoRuns", "Physics", &TestService::autoRuns);
static Reflection::BoundProp<int> prop_NumberOfPlayers("NumberOfPlayers", "Settings", &TestService::numberOfPlayers);
static Reflection::BoundProp<int> prop_TestCount("TestCount", "Results", &TestService::testCount);
static Reflection::BoundProp<int> prop_WarnCount("WarnCount", "Results", &TestService::warnCount);
static Reflection::BoundProp<int> prop_ErrorCount("ErrorCount", "Results", &TestService::errorCount);
static Reflection::BoundYieldFuncDesc<TestService, void()> func_Run(&TestService::run, "Run", Security::LocalUser);
static Reflection::BoundFuncDesc<TestService, void(std::string, boost::shared_ptr<RBX::Instance>, int)> func_Message(&TestService::message, "Message", "text", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(std::string, boost::shared_ptr<RBX::Instance>, int)> func_Checkpoint(&TestService::checkpoint, "Checkpoint", "text", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(bool, std::string, boost::shared_ptr<RBX::Instance>, int)> func_Warn(&TestService::warn, "Warn", "condition", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(bool, std::string, boost::shared_ptr<RBX::Instance>, int)> func_Check(&TestService::check, "Check", "condition", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(bool, std::string, boost::shared_ptr<RBX::Instance>, int)> func_Require(&TestService::require, "Require", "condition", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(std::string, boost::shared_ptr<RBX::Instance>, int)> func_Error(&TestService::error, "Error", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(std::string, boost::shared_ptr<RBX::Instance>, int)> func_Fail(&TestService::fail, "Fail", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void()> func_Done(&TestService::done, "Done", Security::None);
static Reflection::BoundFuncDesc<TestService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>()> func_GetCommandNames(&TestService::getCommandNames, "GetCommandNames", Security::LocalUser);
static Reflection::BoundFuncDesc<TestService, void(std::string)> func_DoCommand(&TestService::doCommand, "DoCommand", "name", Security::LocalUser);
static Reflection::BoundFuncDesc<TestService, bool(std::string)> func_IsCommandEnabled(&TestService::isCommandEnabled, "IsCommandEnabled", "name", Security::LocalUser);
static Reflection::BoundFuncDesc<TestService, bool(std::string)> func_IsCommandChecked(&TestService::isCommandChecked, "IsCommandChecked", "name", Security::LocalUser);
static Reflection::RemoteEventDesc<TestService, void (std::string, boost::shared_ptr<RBX::Instance>, int)> event_ServerCollectResult(&TestService::serverCollectResultSignal, "ServerCollectResult", "text", "script", "line", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);

// STUB: STUDIO 0x00910670
void TestService::run(boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x0090ae40
void TestService::message(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
}

// STUB: STUDIO 0x00907540
void TestService::checkpoint(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
}

// STUB: STUDIO 0x00907690
void TestService::warn(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4)
{
}

// STUB: STUDIO 0x0090afc0
void TestService::check(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4)
{
}

// STUB: STUDIO 0x0090fc70
void TestService::require(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4)
{
}

// STUB: STUDIO 0x009078e0
void TestService::error(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
}

// STUB: STUDIO 0x0090fe00
void TestService::fail(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
}

// STUB: STUDIO 0x0090f6d0
void TestService::done()
{
}

// STUB: STUDIO 0x0090f100
boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> TestService::getCommandNames()
{
	return boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>();
}

// STUB: STUDIO 0x00904260
void TestService::doCommand(std::string arg1)
{
}

// STUB: STUDIO 0x009042e0
bool TestService::isCommandEnabled(std::string arg1)
{
	return bool();
}

// STUB: STUDIO 0x00904350
bool TestService::isCommandChecked(std::string arg1)
{
	return bool();
}
}
