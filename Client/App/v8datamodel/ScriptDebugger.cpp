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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Script.h"
#include "V8Tree/Instance.h"
namespace RBX { namespace Scripting {
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<RBX::Instance>(int)> func_SetBreakpoint(&ScriptDebugger::setBreakpoint, "SetBreakpoint", "line", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetBreakpoints(&ScriptDebugger::getBreakpoints, "GetBreakpoints", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<RBX::Instance>(std::string)> func_AddWatch(&ScriptDebugger::addWatch, "AddWatch", "expression", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetWatches(&ScriptDebugger::getWatches, "GetWatches", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, RBX::Reflection::Variant(boost::shared_ptr<RBX::Instance>)> func_GetWatchValue(&ScriptDebugger::getWatchValue, "GetWatchValue", "watch", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_Resume(&ScriptDebugger::resume, "Resume", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepOver(&ScriptDebugger::stepOver, "StepOver", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepIn(&ScriptDebugger::stepIn, "StepIn", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepOut(&ScriptDebugger::stepOut, "StepOut", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>()> func_GetStack(&ScriptDebugger::getStack, "GetStack", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant, int)> func_SetLocal(&ScriptDebugger::setLocal, "SetLocal", "name", "value", "stackFrame", 0, Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant, int)> func_SetUpvalue(&ScriptDebugger::setUpvalue, "SetUpvalue", "name", "value", "stackFrame", 0, Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant)> func_SetGlobal(&ScriptDebugger::setGlobal, "SetGlobal", "name", "value", Security::None);
static Reflection::RefPropDescriptor<ScriptDebugger, RBX::Script> prop_Script("Script", "Data", &ScriptDebugger::getScript, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, std::string> prop_ScriptPath("ScriptPath", "Data", &ScriptDebugger::getScriptPath, &ScriptDebugger::setScriptPath, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<ScriptDebugger, bool> prop_IsDebugging("IsDebugging", "Data", &ScriptDebugger::getIsDebugging, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, bool> prop_IsPaused("IsPaused", "Data", &ScriptDebugger::getIsPaused, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, int> prop_CurrentLine("CurrentLine", "Data", &ScriptDebugger::getCurrentLine, NULL, Reflection::PropertyDescriptor::UI);

// STUB: STUDIO 0x006eb440
boost::shared_ptr<RBX::Instance> ScriptDebugger::setBreakpoint(int arg1)
{
	return boost::shared_ptr<RBX::Instance>();
}

// STUB: STUDIO 0x006e76f0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> ScriptDebugger::getBreakpoints()
{
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}

// STUB: STUDIO 0x006ea220
boost::shared_ptr<RBX::Instance> ScriptDebugger::addWatch(std::string arg1)
{
	return boost::shared_ptr<RBX::Instance>();
}

// STUB: STUDIO 0x006e78b0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> ScriptDebugger::getWatches()
{
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}

// STUB: STUDIO 0x006ec9c0
RBX::Reflection::Variant ScriptDebugger::getWatchValue(boost::shared_ptr<RBX::Instance> arg1)
{
	return RBX::Reflection::Variant();
}

// STUB: STUDIO 0x006e4370
void ScriptDebugger::resume()
{
}

// STUB: STUDIO 0x006e4610
void ScriptDebugger::stepOver()
{
}

// STUB: STUDIO 0x006e4490
void ScriptDebugger::stepIn()
{
}

// STUB: STUDIO 0x006e4550
void ScriptDebugger::stepOut()
{
}

// STUB: STUDIO 0x006eb4f0
boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> ScriptDebugger::getStack()
{
	return boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>();
}

// STUB: STUDIO 0x006ec670
void ScriptDebugger::setLocal(std::string arg1, RBX::Reflection::Variant arg2, int arg3)
{
}

// STUB: STUDIO 0x006ec790
void ScriptDebugger::setUpvalue(std::string arg1, RBX::Reflection::Variant arg2, int arg3)
{
}

// STUB: STUDIO 0x006ec8b0
void ScriptDebugger::setGlobal(std::string arg1, RBX::Reflection::Variant arg2)
{
}

RBX::Script* ScriptDebugger::getScript() const
{
	return NULL;
}

// STUB: STUDIO 0x006e2520
std::string ScriptDebugger::getScriptPath() const
{
	return std::string();
}

// STUB: STUDIO 0x006ecca0
void ScriptDebugger::setScriptPath(std::string value)
{
}

// STUB: STUDIO 0x004964d0
bool ScriptDebugger::getIsDebugging() const
{
	return bool();
}

// STUB: STUDIO 0x00496500
bool ScriptDebugger::getIsPaused() const
{
	return bool();
}

// STUB: STUDIO 0x00496530
int ScriptDebugger::getCurrentLine() const
{
	return int();
}
}}
