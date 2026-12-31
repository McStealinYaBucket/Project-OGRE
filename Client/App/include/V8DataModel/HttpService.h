/* HttpService.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once 
#include "Reflection/Reflection.h"
#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "rbx/RunningAverage.h"


namespace RBX {
	class Http;

	extern const char* const sHttpService;
	class HttpService
		:public DescribedCreatable<HttpService, Instance, sHttpService, Reflection::ClassDescriptor::PERSISTENT_HIDDEN>
		,public Service
	{
	public:
		int m_unk0x64;			// request throttling: count and window start
		RBX::Time m_unk0x68;
		bool httpEnabled;		// 0x70
		static Reflection::BoundProp<bool> prop_httpEnabled;
		bool hasBetaAccess_unk0x007d3d50();
		bool underRequestLimit_unk0x007d3d90();
		bool checkEverything(std::string& url, boost::function<void(std::string)> errorFunction);

		void addIdHeader(Http& request);

	public:	
		HttpService();

		enum HttpContentType
		{	
			APPLICATION_JSON = 0,
			APPLICATION_XML = 1,
			TEXT_PLAIN = 2,		// 2013's values (EnumDesc and userHttpPostAsync's switch)
			TEXT_XML = 3, 
		};


		void userHttpGetAsync(std::string url, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void userHttpPostAsync(std::string url, std::string data, HttpContentType content, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);

		shared_ptr<const Reflection::ValueTable> decodeJSON(std::string input);	// 2013 returns the table
		std::string encodeJSON(shared_ptr<const Reflection::ValueTable> table);
		std::string urlEncode(std::string data);
		std::string generateGuid(bool wrapInCurlyBraces);
	};
}
