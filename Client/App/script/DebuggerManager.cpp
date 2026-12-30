/* App/v8datamodel/DebuggerManager.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DebuggerManager.h"
#include "V8DataModel/ScriptDebugger.h"
#include "V8DataModel/Script.h"
namespace RBX { namespace Scripting {
	const char* const sDebuggerManager = "DebuggerManager";
} }

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).




// mac: 0x725F74/0x726035/sub_725FA7 (batches 646/647): call_once singleton.
#include <boost/thread/once.hpp>
#include "Util/Object.h"
#include "V8Tree/Instance.h"

namespace RBX { namespace Scripting {
namespace {
boost::shared_ptr<DebuggerManager>& debuggermanagerStatic()
{
	static boost::shared_ptr<DebuggerManager> inst;
	return inst;
}
boost::once_flag debuggermanagerFlag;
void initDebuggerManagerSingleton()
{
	// DELTA: Limits::Counter::Activator omitted (limits-tracking only,
	// no functional effect; cf. DataModelJob::step note).
	if (!debuggermanagerStatic())
		debuggermanagerStatic() = Creatable<Instance>::create<DebuggerManager>();
}
}

boost::shared_ptr<DebuggerManager> DebuggerManager::singleton()
{
	boost::call_once(&initDebuggerManagerSingleton, debuggermanagerFlag);
	return debuggermanagerStatic();
}
} } // namespace RBX::Scripting

#include "V8DataModel/Script.h"
#include "rbx/DenseHashSet.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Scripting {
static Reflection::BoundFuncDesc<DebuggerManager, boost::shared_ptr<RBX::Instance>(boost::shared_ptr<RBX::Instance>)> func_AddDebugger(&DebuggerManager::addDebugger_Reflection, "AddDebugger", "script", Security::None);
static Reflection::BoundFuncDesc<DebuggerManager, void()> func_Enable(&DebuggerManager::enableDebugging, "EnableDebugging", Security::LocalUser);
static Reflection::PropDescriptor<DebuggerManager, bool> prop_Enabled("DebuggingEnabled", "Data", &DebuggerManager::getEnabled, NULL);
static Reflection::BoundFuncDesc<DebuggerManager, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetDebuggers(&DebuggerManager::getDebuggers_Reflection, "GetDebuggers", Security::None);

static Reflection::EventDesc<DebuggerManager, void(shared_ptr<Instance>)> event_DebuggerAdded(&DebuggerManager::debuggerAdded, "DebuggerAdded", "debugger", Security::None);
static Reflection::EventDesc<DebuggerManager, void(shared_ptr<Instance>)> event_DebuggerRemoved(&DebuggerManager::debuggerRemoved, "DebuggerRemoved", "debugger", Security::None);

// STUB: STUDIO 0x006e33f0
ScriptDebugger* DebuggerManager::findDebugger(Script* script)
{
	Debuggers::iterator iter = debuggers.find(script);
	return iter != debuggers.end() ? iter->second : NULL;
}

// STUB: STUDIO 0x006dd1e0
boost::shared_ptr<ScriptDebugger> DebuggerManager::addDebugger(Script* script)
{
	if (!debuggingEnabled)
		throw std::runtime_error("debugging is disabled");

	if (ScriptDebugger* debugger = findDebugger(script))
		return shared_from(debugger);

	shared_ptr<ScriptDebugger> debugger = Creatable<Instance>::create<ScriptDebugger>();
	debugger->setScript(script);
	debugger->setParent(this);
	return debugger;
}

// FUNCTION: STUDIO 0x006e5dd0
bool DebuggerManager::askForbidChild(const Instance* instance) const
{
	return Instance::fastDynamicCast<ScriptDebugger>(instance) == NULL;
}

// FUNCTION: STUDIO 0x006e6090
void DebuggerManager::onChildAdded(Instance* child)
{
	addScriptDebugger(child);
}

// STUB: STUDIO 0x006e5f20
void DebuggerManager::addScriptDebugger(Instance* child)
{
	if (ScriptDebugger* debugger = Instance::fastDynamicCast<ScriptDebugger>(child))
	{
		if (debugger->getScript())
		{
			RBXASSERT(debuggers.find(debugger->getScript()) == debuggers.end());
			debuggers[debugger->getScript()] = debugger;
			debuggerAdded(shared_from(static_cast<Instance*>(debugger)));
		}
	}
}

// STUB: STUDIO 0x006e5e20
void DebuggerManager::onChildRemoved(Instance* child)
{
	if (ScriptDebugger* debugger = Instance::fastDynamicCast<ScriptDebugger>(child))
	{
		debuggers.erase(debugger->getScript());
		debuggerRemoved(shared_from(static_cast<Instance*>(debugger)));
	}
}

// A debugger loaded from a place gets its script after it is parented
// STUB: STUDIO 0x006e60a0
void DebuggerManager::onChildChanged(Instance* instance, const PropertyChanged& event)
{
	Instance::onChildChanged(instance, event);
	if (event.getDescriptor().name == "Script")
		addScriptDebugger(instance);
}

// STUB: PLAYER 0x0089f2c0
// STUB: STUDIO 0x006ed4b0
boost::shared_ptr<RBX::Instance> DebuggerManager::addDebugger_Reflection(boost::shared_ptr<RBX::Instance> arg1)
{
	return addDebugger(Instance::fastDynamicCast<Script>(arg1.get()));
}

// STUB: PLAYER 0x0088fab0
// FUNCTION: STUDIO 0x006dd280
void DebuggerManager::enableDebugging()
{
	debuggingEnabled = true;
	raisePropertyChanged(prop_Enabled);
}

// FUNCTION: STUDIO 0x004964b0
bool DebuggerManager::getEnabled() const
{
	return debuggingEnabled;
}

// STUB: PLAYER 0x00899340
// STUB: STUDIO 0x006e7530
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> DebuggerManager::getDebuggers_Reflection()
{
	shared_ptr<Instances> result(new Instances());
	for (Debuggers::iterator iter = debuggers.begin(); iter != debuggers.end(); ++iter)
		result->push_back(shared_from(static_cast<Instance*>(iter->second)));
	return result;
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Scripting {

// FUNCTION: PLAYER 0x0088fac0
// FUNCTION: STUDIO 0x006dd290
void DebuggerManager::verifyAddChild(const Instance* newChild) const
{
	if (!askForbidChild(newChild))
		return;

	throw std::runtime_error("Only ScriptDebuggers can be children of DebuggerManager");
}





}}
