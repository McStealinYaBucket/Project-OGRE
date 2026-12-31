/* App/v8datamodel/ServerScriptService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */
#include "stdafx.h"

#include "V8DataModel/ServerScriptService.h"
#include "V8DataModel/LocalScript.h"
#include "Network/Players.h"

namespace RBX {
	const char* const sServerScriptService = "ServerScriptService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();


namespace RBX {
	// STUB: STUDIO 0x0081a530
	bool ServerScriptService::scriptShouldRun(BaseScript* script) {
		bool isAncestor = isAncestorOf(script);
		RBXASSERT(isAncestor);
		if (!isAncestor || !Network::Players::backendProcessing(script))
			return false;
		return Instance::fastDynamicCast<Script>(script) && !Instance::fastDynamicCast<LocalScript>(script);
	}
}

namespace RBX {
// FUNCTION: PLAYER 0x0070c770
// FUNCTION: STUDIO 0x0081a600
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

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---

#include "V8DataModel/Script.h"
#include "script/CoreScript.h"
#include "script/ModuleScript.h"
#include "network/Players.h"
#include "decomp.h"
namespace RBX {
void ServerScriptService::setLoadStringEnabled(bool value)
{
	STUB(0x7d00010b);
}

// FUNCTION: PLAYER 0x0070c640
// FUNCTION: STUDIO 0x0081a4d0
bool ServerScriptService::askAddChild(const Instance* instance) const
{
	return Instance::fastDynamicCast<Script>(instance) && !Instance::fastDynamicCast<LocalScript>(instance);
}

//- bool ServerScriptService::scriptShouldRun(BaseScript* script)
//- {
//- STUB(0x7d000109);
//- }
}
// --- end of 2016 members ---
