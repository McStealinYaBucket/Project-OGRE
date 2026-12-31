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
#include "rbx/make_shared.h"
#include "V8DataModel/StatsService.h"

DYNAMIC_FASTFLAG(UserHttpAPIEnabled)

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<HttpService, shared_ptr<const Reflection::ValueTable>(std::string)> func_JSONDecode(&HttpService::decodeJSON, "JSONDecode", "input", Security::None);
static Reflection::BoundFuncDesc<HttpService, std::string(shared_ptr<const Reflection::ValueTable>)> func_JSONEncode(&HttpService::encodeJSON, "JSONEncode", "input", Security::None);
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
static Reflection::BoundYieldFuncDesc<HttpService, std::string(std::string)> userHttpGetAsyncFunction(&HttpService::userHttpGetAsync, "GetAsync", "url", Security::None);
static Reflection::BoundYieldFuncDesc<HttpService, std::string(std::string, std::string, RBX::HttpService::HttpContentType)> userHttpPostAsyncFunction(&HttpService::userHttpPostAsync, "PostAsync", "url", "data", "content_type", (RBX::HttpService::HttpContentType)0, Security::None);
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

	// FUNCTION: PLAYER 0x00917bd0
	// FUNCTION: STUDIO 0x007d53f0
	HttpService::HttpService()
		: Service(true)
		, httpEnabled(false)
	{
		setName("HttpService");
		m_unk0x68 = RBX::Time::nowFast();
		m_unk0x64 = 0;
	}

	// FUNCTION: STUDIO 0x007d3d50
	bool HttpService::hasBetaAccess_unk0x007d3d50()
	{
		int creatorID = DataModel::get(this)->getCreatorID();
		return creatorID == DFInt::UserHttpAccessUserId0 || creatorID == DFInt::UserHttpAccessUserId1
			|| creatorID == DFInt::UserHttpAccessUserId2 || creatorID == DFInt::UserHttpAccessUserId3
			|| creatorID == DFInt::UserHttpAccessUserId4;
	}

	// STUB: STUDIO 0x007d3d90
	bool HttpService::underRequestLimit_unk0x007d3d90()
	{
		RBX::Time now = RBX::Time::nowFast();
		if ((now - m_unk0x68).seconds() > 60.0)
		{
			m_unk0x64 = 0;
			m_unk0x68 = now;
		}
		else
		{
			++m_unk0x64;
		}
		return m_unk0x64 <= DFInt::UserHttpRequestsPerMinuteLimit;
	}

	// STUB: PLAYER 0x00916d50
	// STUB: STUDIO 0x007d4350
	bool HttpService::checkEverything(std::string& url, boost::function<void(std::string)> errorFunction)
	{
		if (url.size() == 0)
			errorFunction("Empty URL");
		else if (httpEnabled && DFFlag::UserHttpAPIEnabled)
		{
			if (!hasBetaAccess_unk0x007d3d50())
				errorFunction("Http requests require beta access");
			else if (!Network::Players::serverIsPresent(this, false))
				errorFunction("Http requests can only be executed by game server");
			else if (!underRequestLimit_unk0x007d3d90())
				errorFunction("Number of requests exceeded limit");
			else
				return true;
		}
		else
			errorFunction("Http requests are not enabled");
		return false;
	}

	// 2013 binds DataModel::HttpHelper (0x00756c40), which DataModel.h declares private; same body.
	static void httpHelper_DataModel(std::string* response, std::exception* exception, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (response)
			resumeFunction(*response);
		else
			errorFunction(exception->what());
	}

	void HttpService::addIdHeader(Http& request)
	{
		DataModel* dm = DataModel::get(this);
		request.additionalHeaders["Roblox-Id"] = RBX::StringConverter<int>::convertToString(dm->getPlaceID());
	}

	// STUB: PLAYER 0x00917cd0
	// STUB: STUDIO 0x007d54a0
	void HttpService::userHttpPostAsync(std::string url, std::string data, HttpContentType contentType, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (!checkEverything(url, errorFunction))
			return;

		Http http(url);
		switch (contentType)
		{
		case APPLICATION_JSON:
			http.additionalHeaders["Content-type"] = "application/json";
			break;
		case APPLICATION_XML:
			http.additionalHeaders["Content-type"] = "application/xml";
			break;
		case TEXT_PLAIN:
			http.additionalHeaders["Content-type"] = "text/plain";
			break;
		case TEXT_XML:
			http.additionalHeaders["Content-type"] = "text/xml";
			break;
		default:
			errorFunction("Unsupported content type");
			return;
		}

		http.post(data, data.size() > 256, boost::bind(&httpHelper_DataModel, _1, _2, resumeFunction, errorFunction), true);
	}

	// STUB: PLAYER 0x009181e0
	// STUB: STUDIO 0x007d59b0
	void HttpService::userHttpGetAsync(std::string url, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (!checkEverything(url, errorFunction))
			return;

		Http http(url);
		http.get(boost::bind(&httpHelper_DataModel, _1, _2, resumeFunction, errorFunction), true);
	}

	shared_ptr<const Reflection::ValueTable> HttpService::decodeJSON(std::string input)
	{
		if (!DFFlag::UserHttpAPIEnabled)
			throw std::runtime_error("API disabled");

		shared_ptr<Reflection::ValueTable> table(rbx::make_shared<Reflection::ValueTable>());

		std::stringstream stream;
		stream << input;

		if (WebParser::parseWebJSONResponse(stream, table))
			return table;

		throw std::runtime_error("Can't parse JSON");
	}

	// STUB: STUDIO 0x007d4080
	std::string HttpService::encodeJSON(shared_ptr<const Reflection::ValueTable> table)
	{
		if (!DFFlag::UserHttpAPIEnabled)
			throw std::runtime_error("API disabled");

		std::stringstream stream;
		stream << "{\n";
		bool written = false;
		Stats::JsonWriter_unk0x007c8620 writer = { &stream, &written };
		writer.writeTable(*table);
		stream << "\n}";
		return stream.str();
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

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<HttpService::HttpContentType> EnumRegistrar<HttpService::HttpContentType>::registrar(0);
template<> TypeRegistrar<HttpService::HttpContentType> TypeRegistrar<HttpService::HttpContentType>::registrar(0);
} }
