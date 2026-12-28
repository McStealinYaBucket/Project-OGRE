/* App/v8datamodel/DebuggerWatch.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DebuggerWatch.h"

namespace RBX { namespace Scripting {
	const char* const sDebuggerWatch = "DebuggerWatch";
} }

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Scripting {
static Reflection::BoundFuncDesc<DebuggerWatch, void()> func_CheckSyntax(&DebuggerWatch::checkSyntax, "CheckSyntax", Security::None);

// STUB: STUDIO 0x006df780
void DebuggerWatch::checkSyntax()
{
}
}}
