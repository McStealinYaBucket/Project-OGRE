/* App/v8datamodel/Toolbar.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/Toolbar.h"

namespace RBX {
	const char* const sToolbar = "Toolbar";
	Toolbar::Toolbar() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Toolbar, boost::shared_ptr<RBX::Instance>(std::string, std::string, std::string)> func_CreateButton(&Toolbar::createButton, "CreateButton", "text", "tooltip", "iconname", Security::LocalUser);

// STUB: STUDIO 0x007f9af0
boost::shared_ptr<RBX::Instance> Toolbar::createButton(std::string arg1, std::string arg2, std::string arg3)
{
	return boost::shared_ptr<RBX::Instance>();
}
}
