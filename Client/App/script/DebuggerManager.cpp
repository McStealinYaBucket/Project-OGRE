/* App/v8datamodel/DebuggerManager.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DebuggerManager.h"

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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Scripting {
static Reflection::BoundFuncDesc<DebuggerManager, boost::shared_ptr<RBX::Instance>(boost::shared_ptr<RBX::Instance>)> func_AddDebugger(&DebuggerManager::addDebugger, "AddDebugger", "script", Security::None);
static Reflection::BoundFuncDesc<DebuggerManager, void()> func_EnableDebugging(&DebuggerManager::enableDebugging, "EnableDebugging", Security::LocalUser);
static Reflection::PropDescriptor<DebuggerManager, bool> prop_DebuggingEnabled("DebuggingEnabled", "Data", &DebuggerManager::getDebuggingEnabled, NULL);
static Reflection::BoundFuncDesc<DebuggerManager, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetDebuggers(&DebuggerManager::getDebuggers, "GetDebuggers", Security::None);

// STUB: STUDIO 0x006ed4b0
boost::shared_ptr<RBX::Instance> DebuggerManager::addDebugger(boost::shared_ptr<RBX::Instance> arg1)
{
	return boost::shared_ptr<RBX::Instance>();
}

// STUB: STUDIO 0x006dd280
void DebuggerManager::enableDebugging()
{
}

// STUB: STUDIO 0x004964b0
bool DebuggerManager::getDebuggingEnabled() const
{
	return bool();
}

// STUB: STUDIO 0x006e7530
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> DebuggerManager::getDebuggers()
{
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}
}}
