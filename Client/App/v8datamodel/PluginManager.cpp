/* App/v8datamodel/PluginManager.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/PluginManager.h"

namespace RBX {
	const char* const sPluginManager = "PluginManager";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// mac: 0x69DE60/0x69E716/0x69E688 (batches 646/647): call_once singleton.
#include <boost/thread/once.hpp>
#include "Util/Object.h"
#include "V8Tree/Instance.h"

namespace RBX {
namespace {
boost::shared_ptr<PluginManager>& pluginmanagerStatic()
{
	static boost::shared_ptr<PluginManager> inst;
	return inst;
}
boost::once_flag pluginmanagerFlag;
void initPluginManagerSingleton()
{
	// DELTA: Limits::Counter::Activator omitted (limits-tracking only,
	// no functional effect; cf. DataModelJob::step note).
	if (!pluginmanagerStatic())
		pluginmanagerStatic() = Creatable<Instance>::create<PluginManager>();
}
}

boost::shared_ptr<PluginManager> PluginManager::singleton()
{
	boost::call_once(&initPluginManagerSingleton, pluginmanagerFlag);
	return pluginmanagerStatic();
}
} // namespace RBX

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<PluginManager, boost::shared_ptr<RBX::Instance>()> func_createPlugin(&PluginManager::createPlugin, "CreatePlugin", Security::LocalUser);

// STUB: PLAYER 0x008a30b0
// STUB: STUDIO 0x007f8fe0
boost::shared_ptr<RBX::Instance> PluginManager::createPlugin()
{
	STUB(0x7f8fe0);
	return boost::shared_ptr<RBX::Instance>();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
