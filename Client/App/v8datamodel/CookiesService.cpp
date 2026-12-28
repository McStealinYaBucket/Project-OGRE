/* App/v8datamodel/CookiesService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/CookiesService.h"

namespace RBX {
	const char* const sCookiesService = "CookiesService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x008443a0
// STUB: STUDIO 0x0098c5e0
CookiesService::CookiesService() {}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<CookiesService, void(std::string, std::string)> setValue(&CookiesService::SetValue, "SetCookieValue", "key", "value", Security::Roblox);
static Reflection::BoundFuncDesc<CookiesService, std::string(std::string)> getValue(&CookiesService::GetValue, "GetCookieValue", "key", Security::Roblox);
static Reflection::BoundFuncDesc<CookiesService, void(std::string)> deleteValue(&CookiesService::DeleteValue, "DeleteCookieValue", "key", Security::Roblox);

// STUB: PLAYER 0x00843b80
// STUB: STUDIO 0x0098bdc0
void CookiesService::SetValue(std::string arg1, std::string arg2)
{
	STUB(0x98bdc0);
}

// STUB: PLAYER 0x00843cb0
// STUB: STUDIO 0x0098bef0
std::string CookiesService::GetValue(std::string arg1)
{
	STUB(0x98bef0);
	return std::string();
}

// STUB: PLAYER 0x00843e40
// STUB: STUDIO 0x0098c080
void CookiesService::DeleteValue(std::string arg1)
{
	STUB(0x98c080);
}
}
