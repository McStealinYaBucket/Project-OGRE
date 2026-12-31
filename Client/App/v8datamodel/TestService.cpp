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

TestService::~TestService()
{
}
}

#include "V8DataModel/DataModel.h"
#include "V8DataModel/RunService.h"
#include "V8DataModel/TimerService.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundProp<std::string> prop_Description("Description", "Data", &TestService::description);
static Reflection::BoundProp<double> prop_Timeout("Timeout", "Settings", &TestService::timeout);
static Reflection::BoundProp<bool> prop_IsPhysicsEnvironmentalThrottled("IsPhysicsEnvironmentalThrottled", "Physics", &TestService::isPhysicsThrottled);
static Reflection::BoundProp<bool> prop_IsSleepAllowed("IsSleepAllowed", "Physics", &TestService::allowSleep);
static Reflection::BoundProp<bool> prop_Is30FpsThrottleEnabled("Is30FpsThrottleEnabled", "Physics", &TestService::is30FpsThrottleEnabled);
static Reflection::BoundProp<bool> prop_AutoStart("AutoRuns", "Physics", &TestService::autoRuns);
static Reflection::BoundProp<int> prop_NumberOfPlayers("NumberOfPlayers", "Settings", &TestService::numberOfPlayers);
static Reflection::BoundProp<int> TestCount("TestCount", "Results", &TestService::testCount);
static Reflection::BoundProp<int> WarnCount("WarnCount", "Results", &TestService::warnCount);
static Reflection::BoundProp<int> ErrorCount("ErrorCount", "Results", &TestService::errorCount);
static Reflection::BoundYieldFuncDesc<TestService, void()> func_Run(&TestService::run, "Run", Security::LocalUser);
static Reflection::BoundFuncDesc<TestService, void(std::string, boost::shared_ptr<RBX::Instance>, int)> func_Message(&TestService::message, "Message", "text", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(std::string, boost::shared_ptr<RBX::Instance>, int)> func_Checkpoint(&TestService::checkpoint, "Checkpoint", "text", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(bool, std::string, boost::shared_ptr<RBX::Instance>, int)> func_Warn(&TestService::warn, "Warn", "condition", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(bool, std::string, boost::shared_ptr<RBX::Instance>, int)> func_Check(&TestService::check, "Check", "condition", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(bool, std::string, boost::shared_ptr<RBX::Instance>, int)> func_Require(&TestService::require2, "Require", "condition", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(std::string, boost::shared_ptr<RBX::Instance>, int)> func_Error(&TestService::error, "Error", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void(std::string, boost::shared_ptr<RBX::Instance>, int)> func_Fails(&TestService::fail, "Fail", "description", "source", boost::shared_ptr<RBX::Instance>(), "line", 0, Security::None);
static Reflection::BoundFuncDesc<TestService, void()> func_Done(&TestService::done, "Done", Security::None);
static Reflection::BoundFuncDesc<TestService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>()> func_GetCommandNames(&TestService::getCommandNames, "GetCommandNames", Security::LocalUser);
static Reflection::BoundFuncDesc<TestService, void(std::string)> func_DoCommand(&TestService::doCommand, "DoCommand", "name", Security::LocalUser);
static Reflection::BoundFuncDesc<TestService, bool(std::string)> func_IsCommandEnabled(&TestService::isCommandEnabled, "IsCommandEnabled", "name", Security::LocalUser);
static Reflection::BoundFuncDesc<TestService, bool(std::string)> func_IsCommandChecked(&TestService::isCommandChecked, "IsCommandChecked", "name", Security::LocalUser);
static Reflection::RemoteEventDesc<TestService, void (bool, std::string, boost::shared_ptr<RBX::Instance>, int)> desc_serverCollectConditionalResult(&TestService::serverCollectConditionalResultSignal, "ServerCollectConditionalResult", "condition", "text", "script", "line", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<TestService, void (std::string, boost::shared_ptr<RBX::Instance>, int)> desc_serverCollectResult(&TestService::serverCollectResultSignal, "ServerCollectResult", "text", "script", "line", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);

// STUB: PLAYER 0x0081b3f0
// STUB: STUDIO 0x00910670
void TestService::run(boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x910670);
}

// STUB: PLAYER 0x00815a50
// STUB: STUDIO 0x0090ae40
void TestService::message(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
	if (m_unk0xe0)
		desc_serverCollectResult.fireAndReplicateEvent(this, arg1, arg2, arg3);

	if (onMessage)
		onMessage(arg1, arg2, arg3);
	else
		output(MESSAGE_INFO, arg2, arg3, arg1);
}

// STUB: PLAYER 0x008121d0
// STUB: STUDIO 0x00907540
void TestService::checkpoint(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
	if (onCheckpoint)
		onCheckpoint(arg1, arg2, arg3);
	else
		output(MESSAGE_INFO, arg2, arg3, "checkpoint " + arg1);
}

// STUB: PLAYER 0x00812320
// STUB: STUDIO 0x00907690
void TestService::warn(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4)
{
	++testCount;
	raisePropertyChanged(TestCount);
	if (!arg1)
	{
		++warnCount;
		raisePropertyChanged(WarnCount);
	}

	if (onWarn)
		onWarn(arg1, arg2, arg3, arg4);
	else if (!arg1)
		output(MESSAGE_WARNING, arg3, arg4, arg2);
}

// STUB: PLAYER 0x00815bd0
// STUB: STUDIO 0x0090afc0
void TestService::check(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4)
{
	if (m_unk0xe0)
		desc_serverCollectConditionalResult.fireAndReplicateEvent(this, arg1, arg2, arg3, arg4);

	++testCount;
	raisePropertyChanged(TestCount);
	if (!arg1)
	{
		++errorCount;
		raisePropertyChanged(ErrorCount);
	}

	if (onCheck)
		onCheck(arg1, arg2, arg3, arg4);
	else if (!arg1)
		output(MESSAGE_ERROR, arg3, arg4, arg2);
}

// STUB: PLAYER 0x0081a9f0
// STUB: STUDIO 0x0090fc70
void TestService::require2(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4)
{
	++testCount;
	raisePropertyChanged(TestCount);
	if (!arg1)
	{
		++errorCount;
		raisePropertyChanged(ErrorCount);
	}

	if (onCheck)
	{
		onCheck(arg1, arg2, arg3, arg4);
		if (!arg1)
			done();
	}
	else if (!arg1)
	{
		output(MESSAGE_ERROR, arg3, arg4, "fatal " + arg2);
		done();
	}
}

// STUB: PLAYER 0x00812570
// STUB: STUDIO 0x009078e0
void TestService::error(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
	++testCount;
	raisePropertyChanged(TestCount);
	++errorCount;
	raisePropertyChanged(ErrorCount);

	if (onCheck)
		onCheck(false, arg1, arg2, arg3);
	else
		output(MESSAGE_ERROR, arg2, arg3, arg1);
}

// STUB: PLAYER 0x0081ab80
// STUB: STUDIO 0x0090fe00
void TestService::fail(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
	++testCount;
	raisePropertyChanged(TestCount);
	++errorCount;
	raisePropertyChanged(ErrorCount);

	if (onCheck)
		onCheck(false, arg1, arg2, arg3);
	else
		output(MESSAGE_ERROR, arg2, arg3, "fatal " + arg1);

	done();
}

// FUNCTION: PLAYER 0x00812470
// FUNCTION: STUDIO 0x009077e0
void TestService::onRemoteConditionalResult(bool condition, std::string description, shared_ptr<Instance> source, int line)
{
	++testCount;
	raisePropertyChanged(TestCount);
	if (!condition)
	{
		++errorCount;
		raisePropertyChanged(ErrorCount);
	}

	onCheck(condition, description, source, line);
}

// STUB: PLAYER 0x008126c0
// STUB: STUDIO 0x00907a30
void TestService::stillWaiting(int count, double timeout)
{
	if (count != runCount || !running)
		return;

	if (onStillWaiting)
		onStillWaiting(timeout);
	else
		StandardOut::singleton()->printf(MESSAGE_INFO, "TestService: Waiting a total of %g seconds for the test to end", timeout);
}

// STUB: PLAYER 0x00819e10
// STUB: STUDIO 0x0090f080
void TestService::onDone_unk0x0090f080()
{
	STUB(0x90f080);
}

// STUB: PLAYER 0x0081a460
// STUB: STUDIO 0x0090f6d0
void TestService::done()
{
	if (running)
	{
		running = false;
		if (resume)
			resume();
		else if (testCount == 0)
			StandardOut::singleton()->print(MESSAGE_INFO, "TestService: Doesn't include any assertions");
		else
			StandardOut::singleton()->printf(MESSAGE_INFO, "TestService: Run completed, tests: %u, warns: %u, errors: %u", testCount, warnCount, errorCount);

		onDone_unk0x0090f080();
	}
}

// STUB: PLAYER 0x00819e90
// STUB: STUDIO 0x0090f100
boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> TestService::getCommandNames()
{
	STUB(0x90f100);
	return boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>();
}

// FUNCTION: PLAYER 0x0080ee10
// FUNCTION: STUDIO 0x00904260
void TestService::doCommand(std::string name)
{
	getVerb(name)->doIt(DataModel::get(this));
}

// FUNCTION: PLAYER 0x0080ee90
// FUNCTION: STUDIO 0x009042e0
bool TestService::isCommandEnabled(std::string name)
{
	return getVerb(name)->isEnabled();
}

// FUNCTION: PLAYER 0x0080ef00
// FUNCTION: STUDIO 0x00904350
bool TestService::isCommandChecked(std::string name)
{
	return getVerb(name)->isChecked();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

// FUNCTION: PLAYER 0x0080e880
// FUNCTION: STUDIO 0x00903d10
Verb* TestService::getVerb(std::string name)
{
	DataModel* dm = DataModel::get(this);
	if (!dm)
		throw std::runtime_error("Invalid operation");
	Verb* verb = dm->getVerb(name);
	if (!verb)
		throw RBX::runtime_error("Verb %s does not exist", name.c_str());
	return verb;
}

// STUB: PLAYER 0x0080ec80
// STUB: STUDIO 0x009040d0
void TestService::output(MessageType type, shared_ptr<Instance> source, int line, const std::string& message)
{
	if (source)
		RBX::StandardOut::singleton()->printf(type, "TestService.%s(%d): %s", source->getName().c_str(), line, message.c_str());
	else
		RBX::StandardOut::singleton()->printf(type, "TestService: %s", message.c_str());
}








}

// Template bodies this object emits that are the 2013 instructions (compared one by one, operands masked).

// TEMPLATE: PLAYER 0x005b4b40
// TEMPLATE: STUDIO 0x00614f90
// ??0?$EventDesc@VTestService@RBX@@$$A6AX_NV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@H@ZV?$remote_signal@$$A6AX_NV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@H@Z@rbx@@PQ12@V78@@Reflection@RBX@@QAE@PQTestService@2@V?$remote_signal@$$A6AX_NV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@H@Z@rbx@@PBD1111W4Permissions@Security@2@UAttributes@Descriptor@12@@Z

// TEMPLATE: STUDIO 0x00615c60
// ?connectGeneric@?$EventDescImpl@$03VTestService@RBX@@$$A6AX_NV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@H@ZV?$remote_signal@$$A6AX_NV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@H@Z@rbx@@PQ12@V78@@Reflection@RBX@@UBE?AVconnection@signals@rbx@@PAVDescribedBase@23@V?$shared_ptr@VGenericSlotWrapper@Reflection@RBX@@@boost@@@Z

// TEMPLATE: STUDIO 0x007400f0
// ?call@?$Call0Helper@VTestService@RBX@@P812@AE?AV?$shared_ptr@$$CBV?$vector@VVariant@Reflection@RBX@@V?$allocator@VVariant@Reflection@RBX@@@std@@@std@@@boost@@XZV34@@Reflection@RBX@@SAXPAVTestService@3@P843@AE?AV?$shared_ptr@$$CBV?$vector@VVariant@Reflection@RBX@@V?$allocator@VVariant@Reflection@RBX@@@std@@@std@@@boost@@XZAAVVariant@23@@Z

// TEMPLATE: STUDIO 0x00740190
// ?execute@?$BoundFuncDesc@VTestService@RBX@@$$A6A?AV?$shared_ptr@$$CBV?$vector@VVariant@Reflection@RBX@@V?$allocator@VVariant@Reflection@RBX@@@std@@@std@@@boost@@XZ$0A@@Reflection@RBX@@UBEXPAVDescribedBase@23@AAVArguments@FunctionDescriptor@23@@Z

// TEMPLATE: STUDIO 0x007d3e80
// ?declareSignature@?$BoundFuncDesc@VTestService@RBX@@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@H@Z$02@Reflection@RBX@@AAEXPBDVVariant@23@0101@Z
