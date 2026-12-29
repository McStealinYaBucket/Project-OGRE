/* HttpService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/HttpService.h"
#include "V8DataModel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Stats.h"
#include "V8Xml/WebParser.h"
#include "Network/Players.h"
#include "Util/Http.h"
//- #include "Util/RobloxGoogleAnalytics.h"
#include "reflection/enumconverter.h"
#include "FastLog.h"
#include "decomp.h"
#include "decomp.h"
#include "FastLog.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<HttpService, Reflection::Variant(std::string)> func_JSONDecode(&HttpService::decodeJSON, "JSONDecode", "input", Security::None);
static Reflection::BoundFuncDesc<HttpService, std::string(Reflection::Variant)> func_JSONEncode(&HttpService::encodeJSON, "JSONEncode", "input", Security::None);
}
DYNAMIC_FASTINTVARIABLE(UserHttpRequestsPerMinuteLimit, 500)
DYNAMIC_FASTFLAGVARIABLE(UserHttpAPIEnabled, false)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId0, -1)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId1, -1)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId2, -1)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId3, -1)
DYNAMIC_FASTINTVARIABLE(UserHttpAccessUserId4, -1)

// Reflection descriptors, from the 2013 initializers
namespace RBX {
//- static Reflection::BoundYieldFuncDesc<HttpService, std::string(std::string)> userHttpGetAsyncFunction(&HttpService::userHttpGetAsync, "GetAsync", "url", Security::None);
//- static Reflection::BoundYieldFuncDesc<HttpService, std::string(std::string, std::string, RBX::HttpService::HttpContentType)> userHttpPostAsyncFunction(&HttpService::userHttpPostAsync, "PostAsync", "url", "data", "content_type", (RBX::HttpService::HttpContentType)0, Security::None);
static Reflection::BoundProp<bool> prop_httpEnabled("HttpEnabled", "Data", &HttpService::httpEnabled, Reflection::PropertyDescriptor::STANDARD, Security::LocalUser);
}


namespace {
	static inline void sendHttpServiceStats(int placeId)
	{
	STUB(0x7d0000ad);
}
}

namespace RBX {
	const char* const sHttpService = "HttpService";



	namespace Reflection {
		// STUB: PLAYER 0x00916eb0
// STUB: STUDIO 0x007d4540
template<>
EnumDesc<HttpService::HttpContentType>::EnumDesc()
	: EnumDescriptor("HttpContentType", typeid(HttpService::HttpContentType))
{
	addPair(HttpService::APPLICATION_JSON, "ApplicationJson");
	addPair(HttpService::TEXT_PLAIN, "TextPlain");
}

		template<>
		HttpService::HttpContentType& Variant::convert<HttpService::HttpContentType>(void)
		{
			return genericConvert<HttpService::HttpContentType>();
		}
	}//namespace Reflection

	template<>
	bool StringConverter<HttpService::HttpContentType>::convertToValue(const std::string& text, HttpService::HttpContentType& value)
	{
		return Reflection::EnumDesc<HttpService::HttpContentType>::singleton().convertToValue(text.c_str(),value);
	}

	// STUB: PLAYER 0x00917bd0
	// STUB: STUDIO 0x007d53f0
	HttpService::HttpService()
		: Service(true)
		, httpEnabled(false)
	{
		setName("HttpService");
	}

	// STUB: PLAYER 0x00916d50
	// STUB: STUDIO 0x007d4350
	bool HttpService::checkEverything(std::string& url, boost::function<void(std::string)> errorFunction)
	{
	STUB(0x7d000019);
	return bool();
}

	void HttpService::addIdHeader(Http& request)
	{
		DataModel* dm = DataModel::get(this);
		request.additionalHeaders["Roblox-Id"] = RBX::StringConverter<int>::convertToString(dm->getPlaceID());
	}

	void HttpService::userHttpPostAsync(std::string url, std::string data, HttpContentType contentType, bool compress, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
	STUB(0x7d000018);
}

	void HttpService::userHttpGetAsync(std::string url, bool nocache, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
	STUB(0x7d000017);
}

	// STUB: PLAYER 0x00918ab0
	// STUB: STUDIO 0x007d6280
	Reflection::Variant HttpService::decodeJSON(std::string input)
	{
	STUB(0x7d000016);
	return Reflection::Variant();
}

	std::string HttpService::encodeJSON(Reflection::Variant obj)
	{
	STUB(0x7d0000a7);
	return std::string();
}

	std::string HttpService::urlEncode(std::string data)
	{
		return Http::urlEncode(data);
	}

	std::string HttpService::generateGuid(bool wrapInCurlyBraces)
	{
		std::string result;
		Guid::generateStandardGUID(result);

		if (!wrapInCurlyBraces)
		{
			RBXASSERT(result.size() > 2);
			result = result.substr(1, result.size() - 2);
		}

		return result;
	}
}

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x009181e0
// STUB: STUDIO 0x007d59b0
//- void HttpService::userHttpGetAsync(std::string arg1, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
//- {
//- STUB(0x7d59b0);
//- }

// STUB: PLAYER 0x00917cd0
// STUB: STUDIO 0x007d54a0
//- void HttpService::userHttpPostAsync(std::string arg1, std::string arg2, RBX::HttpService::HttpContentType arg3, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
//- {
//- STUB(0x7d54a0);
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<HttpService::HttpContentType> EnumRegistrar<HttpService::HttpContentType>::registrar(0);
template<> TypeRegistrar<HttpService::HttpContentType> TypeRegistrar<HttpService::HttpContentType>::registrar(0);
} }
