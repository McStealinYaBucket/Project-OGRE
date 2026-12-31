/* App/v8datamodel/DebuggerWatch.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DebuggerWatch.h"
#include "V8DataModel/ScriptDebugger.h"
namespace RBX { namespace Scripting {
	const char* const sDebuggerWatch = "DebuggerWatch";
} }

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "Util/ProtectedString.h"
#include "script/LuaArguments.h"
#include "script/LuaVM.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Scripting {
static Reflection::BoundFuncDesc<DebuggerWatch, void()> func_CheckExpressionSyntax(&DebuggerWatch::checkExpressionSyntax, "CheckSyntax", Security::None);
static Reflection::BoundProp<std::string> prop_Expression("Expression", "Data", &DebuggerWatch::expression);

// FUNCTION: STUDIO 0x006e6670
void DebuggerWatch::verifySetParent(const Instance* newParent) const
{
	if (newParent && !Instance::fastDynamicCast<ScriptDebugger>(newParent))
		throw std::runtime_error("DebuggerWatch must be a child of ScriptDebugger");
}
// STUB: PLAYER 0x00892070
// STUB: STUDIO 0x006df780
void DebuggerWatch::checkExpressionSyntax()
{
	lua_State* L = luaL_newstate();
	if (luaL_loadstring(L, ("return " + expression).c_str()) != 0)
	{
		const std::string message = Lua::safe_lua_tostring(L, -1);
		lua_close(L);
		throw std::runtime_error(message);
	}
	lua_close(L);
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Scripting {
// FUNCTION: PLAYER 0x006843a0
// STUB: STUDIO 0x00481c50
void DebuggerWatch::verifyAddChild(const Instance* newChild) const
{
				throw std::runtime_error("DebuggerWatch can have no children");

}

// FUNCTION: STUDIO 0x004c3550
bool DebuggerWatch::askForbidChild(const Instance* instance) const
{
 return true;
}

}}
