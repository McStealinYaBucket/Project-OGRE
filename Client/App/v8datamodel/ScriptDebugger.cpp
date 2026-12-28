/* App/v8datamodel/ScriptDebugger.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ScriptDebugger.h"

namespace RBX { namespace Scripting {
	const char* const sScriptDebugger = "ScriptDebugger";
} }

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "V8DataModel/DataModel.h"
#include "V8DataModel/DebuggerWatch.h"
#include "rbx/DenseHashSet.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Script.h"
#include "V8Tree/Instance.h"
namespace RBX { namespace Scripting {
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<RBX::Instance>(int)> func_SetBreakpoint(&ScriptDebugger::setBreakpoint_Reflection, "SetBreakpoint", "line", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetBreakpoints(&ScriptDebugger::getBreakpoints_Reflection, "GetBreakpoints", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<RBX::Instance>(std::string)> func_AddWatch(&ScriptDebugger::addWatch_Reflection, "AddWatch", "expression", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetWatches(&ScriptDebugger::getWatches_Reflection, "GetWatches", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, RBX::Reflection::Variant(boost::shared_ptr<RBX::Instance>)> func_GetValue(&ScriptDebugger::getWatchValue_Reflection, "GetWatchValue", "watch", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_Resume_dep(&ScriptDebugger::resume, "Resume", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepOver_dep(&ScriptDebugger::stepOver, "StepOver", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepInto_dep(&ScriptDebugger::stepInto, "StepIn", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepOut_dep(&ScriptDebugger::stepOut, "StepOut", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>()> func_GetStack(&ScriptDebugger::getStack_Reflection, "GetStack", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant, int)> func_SetLocal(&ScriptDebugger::setLocal, "SetLocal", "name", "value", "stackFrame", 0, Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant, int)> func_SetUpvalue(&ScriptDebugger::setUpvalue, "SetUpvalue", "name", "value", "stackFrame", 0, Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant)> func_SetGlobal(&ScriptDebugger::setGlobal, "SetGlobal", "name", "value", Security::None);
static Reflection::RefPropDescriptor<ScriptDebugger, RBX::Script> prop_Script("Script", "Data", &ScriptDebugger::getScript, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, std::string> prop_ScriptPath("ScriptPath", "Data", &ScriptDebugger::getScriptPath, &ScriptDebugger::setScriptPath, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<ScriptDebugger, bool> prop_IsDebugging("IsDebugging", "Data", &ScriptDebugger::isDebugging, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, bool> prop_IsPaused("IsPaused", "Data", &ScriptDebugger::isPaused, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, int> prop_CurrentLine("CurrentLine", "Data", &ScriptDebugger::getCurrentLine, NULL, Reflection::PropertyDescriptor::UI);

// STUB: PLAYER 0x0089d250
// STUB: STUDIO 0x006eb440
boost::shared_ptr<RBX::Instance> ScriptDebugger::setBreakpoint_Reflection(int arg1)
{
	STUB(0x6eb440);
	return boost::shared_ptr<RBX::Instance>();
}

// STUB: PLAYER 0x00899500
// STUB: STUDIO 0x006e76f0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> ScriptDebugger::getBreakpoints_Reflection()
{
	STUB(0x6e76f0);
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}

// STUB: PLAYER 0x0089c030
// STUB: STUDIO 0x006ea220
boost::shared_ptr<RBX::Instance> ScriptDebugger::addWatch_Reflection(std::string arg1)
{
	STUB(0x6ea220);
	return boost::shared_ptr<RBX::Instance>();
}

// STUB: PLAYER 0x008996c0
// STUB: STUDIO 0x006e78b0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> ScriptDebugger::getWatches_Reflection()
{
	STUB(0x6e78b0);
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}

// STUB: PLAYER 0x0089e7d0
// STUB: STUDIO 0x006ec9c0
RBX::Reflection::Variant ScriptDebugger::getWatchValue_Reflection(boost::shared_ptr<RBX::Instance> arg1)
{
	STUB(0x6ec9c0);
	return RBX::Reflection::Variant();
}

// STUB: PLAYER 0x008968d0
// STUB: STUDIO 0x006e4370
void ScriptDebugger::resume()
{
	throw std::runtime_error("Depricated API - Use DebuggerManager::resume instead");
}

// STUB: PLAYER 0x00896b70
// STUB: STUDIO 0x006e4610
void ScriptDebugger::stepOver()
{
	throw std::runtime_error("Depricated API - Use DebuggerManager::stepOver instead");
}

// STUB: PLAYER 0x008969f0
// STUB: STUDIO 0x006e4490
void ScriptDebugger::stepInto()
{
	throw std::runtime_error("Depricated API - Use DebuggerManager::stepInto instead");
}

// STUB: PLAYER 0x00896ab0
// STUB: STUDIO 0x006e4550
void ScriptDebugger::stepOut()
{
	throw std::runtime_error("Depricated API - Use DebuggerManager::stepOut instead");
}

// STUB: PLAYER 0x0089d300
// STUB: STUDIO 0x006eb4f0
boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> ScriptDebugger::getStack_Reflection()
{
	STUB(0x6eb4f0);
	return boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>();
}

// STUB: PLAYER 0x0089e480
// STUB: STUDIO 0x006ec670
void ScriptDebugger::setLocal(std::string arg1, RBX::Reflection::Variant arg2, int arg3)
{
	STUB(0x6ec670);
}

// STUB: PLAYER 0x0089e5a0
// STUB: STUDIO 0x006ec790
void ScriptDebugger::setUpvalue(std::string arg1, RBX::Reflection::Variant arg2, int arg3)
{
	STUB(0x6ec790);
}

// STUB: PLAYER 0x0089e6c0
// STUB: STUDIO 0x006ec8b0
void ScriptDebugger::setGlobal(std::string arg1, RBX::Reflection::Variant arg2)
{
	STUB(0x6ec8b0);
}

RBX::Script* ScriptDebugger::getScript() const
{
	STUB(0x7f000058);
	return NULL;
}

// STUB: PLAYER 0x00894dc0
// STUB: STUDIO 0x006e2520
std::string ScriptDebugger::getScriptPath() const
{
	STUB(0x6e2520);
	return std::string();
}

// STUB: PLAYER 0x0089eab0
// STUB: STUDIO 0x006ecca0
void ScriptDebugger::setScriptPath(std::string value)
{
	STUB(0x6ecca0);
}

// STUB: PLAYER 0x00890680
// STUB: STUDIO 0x004964d0
bool ScriptDebugger::isDebugging() const
{
	STUB(0x4964d0);
	return bool();
}

// STUB: PLAYER 0x008906b0
// STUB: STUDIO 0x00496500
bool ScriptDebugger::isPaused() const
{
	STUB(0x496500);
	return bool();
}

// STUB: PLAYER 0x0088fa00
// STUB: STUDIO 0x00496530
int ScriptDebugger::getCurrentLine() const
{
	STUB(0x496530);
	return int();
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Scripting {
// FUNCTION: PLAYER 0x0088ff40
// FUNCTION: STUDIO 0x006dd710
void ScriptDebugger::verifyAddChild(const Instance* newChild) const
{
	if (!askForbidChild(newChild))
		return;

	throw std::runtime_error("Only DebuggerWatch and DebuggerBreakpoint can be children of ScriptDebugger");
}

















}}
