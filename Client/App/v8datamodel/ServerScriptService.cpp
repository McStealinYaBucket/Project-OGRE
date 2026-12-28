/* App/v8datamodel/ServerScriptService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ServerScriptService.h"

namespace RBX {
	const char* const sServerScriptService = "ServerScriptService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0070c770
// STUB: STUDIO 0x0081a600
ServerScriptService::ServerScriptService()
{
	setName(sServerScriptService);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


// FUNCTION: PLAYER 0x0070c810
// FUNCTION: STUDIO 0x0081a6a0
bool ServerScriptService::askForbidChild(const Instance* instance) const
{
 return !askAddChild(instance);
}
}
