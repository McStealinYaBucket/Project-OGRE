/* App/v8datamodel/LocalBackpack.cpp — October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/LocalBackpack.h"

namespace RBX {
	const char* const sLocalBackpack = "LocalBackpack";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0083a990
// STUB: STUDIO 0x00991340
LocalBackpack::LocalBackpack() {}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<LocalBackpack, void(bool)> func_SetOldSchoolBackpack(&LocalBackpack::setOldSchoolBackpack, "SetOldSchoolBackpack", "show", Security::RobloxScript);
static Reflection::BoundFuncDesc<LocalBackpack, bool()> func_GetOldSchoolBackpack(&LocalBackpack::getOldSchoolBackpack, "GetOldSchoolBackpack", Security::RobloxScript);

void LocalBackpack::setOldSchoolBackpack(bool arg1)
{
	STUB(0x7f000009);
}

bool LocalBackpack::getOldSchoolBackpack()
{
	STUB(0x7f00000a);
	return bool();
}
}
