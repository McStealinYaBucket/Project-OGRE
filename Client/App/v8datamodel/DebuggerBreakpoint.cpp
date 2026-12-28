/* App/v8datamodel/DebuggerBreakpoint.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DebuggerBreakpoint.h"

namespace RBX { namespace Scripting {
	const char* const sDebuggerBreakpoint = "DebuggerBreakpoint";
} }

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Scripting {
static Reflection::PropDescriptor<DebuggerBreakpoint, int> prop_Line("Line", "Data", &DebuggerBreakpoint::getLine, NULL, Reflection::PropertyDescriptor::UI);

// STUB: STUDIO 0x00404490
int DebuggerBreakpoint::getLine() const
{
	STUB(0x404490);
	return int();
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Scripting {
// FUNCTION: PLAYER 0x008915d0
// FUNCTION: STUDIO 0x006deca0
void DebuggerBreakpoint::verifyAddChild(const Instance* newChild) const
{
				throw std::runtime_error("DebuggerBreakpoint can have no children");

}

}}
