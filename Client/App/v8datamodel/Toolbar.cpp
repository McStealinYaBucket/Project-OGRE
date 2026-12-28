/* App/v8datamodel/Toolbar.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/Toolbar.h"

namespace RBX {
	const char* const sToolbar = "Toolbar";
	Toolbar::Toolbar() {}
}

#include "Util/AsyncHttpQueue.h"
#include "V8DataModel/Button.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/PluginManager.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Toolbar, boost::shared_ptr<RBX::Instance>(std::string, std::string, std::string)> func_createButton(&Toolbar::createButton, "CreateButton", "text", "tooltip", "iconname", Security::LocalUser);

// STUB: PLAYER 0x008a3ad0
// STUB: STUDIO 0x007f9af0
boost::shared_ptr<RBX::Instance> Toolbar::createButton(std::string arg1, std::string arg2, std::string arg3)
{
	STUB(0x7f9af0);
	return boost::shared_ptr<RBX::Instance>();
}
}
