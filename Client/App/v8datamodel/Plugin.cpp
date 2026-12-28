/* App/v8datamodel/Plugin.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Plugin.h"

namespace RBX {
	const char* const sPlugin = "Plugin";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x008a2f00
Plugin::Plugin() {}
}

#include "V8DataModel/Workspace.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Plugin, boost::shared_ptr<RBX::Instance>()> func_getMouseLua(&Plugin::getMouseLua, "GetMouse", Security::LocalUser);
static Reflection::BoundFuncDesc<Plugin, void(bool)> func_activate(&Plugin::activate, "Activate", "exclusiveMouse", Security::LocalUser);
static Reflection::BoundFuncDesc<Plugin, boost::shared_ptr<RBX::Instance>(std::string)> func_createToolbar(&Plugin::createToolbar, "CreateToolbar", "name", Security::LocalUser);

// STUB: PLAYER 0x0089f680
// STUB: STUDIO 0x007f6040
boost::shared_ptr<RBX::Instance> Plugin::getMouseLua()
{
	STUB(0x7f6040);
	return boost::shared_ptr<RBX::Instance>();
}

// STUB: PLAYER 0x0089f6b0
// STUB: STUDIO 0x007f6070
void Plugin::activate(bool arg1)
{
	STUB(0x7f6070);
}

// STUB: PLAYER 0x0089f600
// STUB: STUDIO 0x007f5fc0
boost::shared_ptr<RBX::Instance> Plugin::createToolbar(std::string arg1)
{
	STUB(0x7f5fc0);
	return boost::shared_ptr<RBX::Instance>();
}
}
