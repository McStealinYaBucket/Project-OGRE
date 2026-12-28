/* App/v8datamodel/StudioTool.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/StudioTool.h"

namespace RBX {
	const char* const sStudioTool = "StudioTool";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<StudioTool, bool> prop_Enabled("Enabled", "State", &StudioTool::getEnabled, &StudioTool::setEnabled);

// STUB: STUDIO 0x00992220
bool StudioTool::getEnabled() const
{
	STUB(0x992220);
	return bool();
}

// STUB: PLAYER 0x00955e90
// STUB: STUDIO 0x00992230
void StudioTool::setEnabled(bool value)
{
	STUB(0x992230);
}
}
