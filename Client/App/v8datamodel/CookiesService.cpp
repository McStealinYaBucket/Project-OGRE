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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<CookiesService, void(std::string, std::string)> func_SetCookieValue(&CookiesService::setCookieValue, "SetCookieValue", "key", "value", Security::Roblox);
static Reflection::BoundFuncDesc<CookiesService, std::string(std::string)> func_GetCookieValue(&CookiesService::getCookieValue, "GetCookieValue", "key", Security::Roblox);
static Reflection::BoundFuncDesc<CookiesService, void(std::string)> func_DeleteCookieValue(&CookiesService::deleteCookieValue, "DeleteCookieValue", "key", Security::Roblox);

// STUB: STUDIO 0x0098bdc0
void CookiesService::setCookieValue(std::string arg1, std::string arg2)
{
}

// STUB: STUDIO 0x0098bef0
std::string CookiesService::getCookieValue(std::string arg1)
{
	return std::string();
}

// STUB: STUDIO 0x0098c080
void CookiesService::deleteCookieValue(std::string arg1)
{
}
}
