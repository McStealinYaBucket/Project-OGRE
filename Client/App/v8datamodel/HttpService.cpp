/* App/v8datamodel/HttpService.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/HttpService.h"

namespace RBX {
	const char* const sHttpService = "HttpService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x00916eb0
// FUNCTION: STUDIO 0x007d4540
template<>
EnumDesc<HttpService::HttpContentType>::EnumDesc()
	: EnumDescriptor("HttpContentType", typeid(HttpService::HttpContentType))
{
	addPair(HttpService::APPLICATION_JSON, "ApplicationJson");
	addPair(HttpService::TEXT_PLAIN, "TextPlain");
}

template<>
const Type& Type::getSingleton<HttpService::HttpContentType>()
{
	return EnumDesc<HttpService::HttpContentType>::singleton();
}

template<> EnumRegistrar<HttpService::HttpContentType> EnumRegistrar<HttpService::HttpContentType>::registrar(0);
template<> TypeRegistrar<HttpService::HttpContentType> TypeRegistrar<HttpService::HttpContentType>::registrar(0);

} // namespace Reflection
} // namespace RBX

// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a861a0, STUDIO 0x00b23aa0).
#include "FastLog.h"
DYNAMIC_FASTINTVARIABLE(UserHttpRequestsPerMinuteLimit, 500)
DYNAMIC_FASTFLAGVARIABLE(UserHttpAPIEnabled, false)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId0, -1)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId1, -1)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId2, -1)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId3, -1)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId4, -1)

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundYieldFuncDesc<HttpService, std::string(std::string)> userHttpGetAsyncFunction(&HttpService::userHttpGetAsync, "GetAsync", "url", Security::None);
static Reflection::BoundYieldFuncDesc<HttpService, std::string(std::string, std::string, RBX::HttpService::HttpContentType)> userHttpPostAsyncFunction(&HttpService::userHttpPostAsync, "PostAsync", "url", "data", "content_type", (RBX::HttpService::HttpContentType)0, Security::None);
static Reflection::BoundProp<bool> prop_httpEnabled("HttpEnabled", "Data", &HttpService::httpEnabled, Reflection::PropertyDescriptor::STANDARD, Security::LocalUser);

// STUB: PLAYER 0x009181e0
// STUB: STUDIO 0x007d59b0
void HttpService::userHttpGetAsync(std::string arg1, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d59b0);
}

// STUB: PLAYER 0x00917cd0
// STUB: STUDIO 0x007d54a0
void HttpService::userHttpPostAsync(std::string arg1, std::string arg2, RBX::HttpService::HttpContentType arg3, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d54a0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}
