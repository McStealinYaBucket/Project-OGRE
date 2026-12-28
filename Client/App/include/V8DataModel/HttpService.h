/* V8DataModel/HttpService.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<HttpService, Instance> 0x367BCE;
     sHttpService = "HttpService".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/HttpService.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sHttpService;

	class HttpService
		: public DescribedCreatable<HttpService, Instance, sHttpService, Reflection::ClassDescriptor::PERSISTENT_HIDDEN>
	{
	public:
		enum HttpContentType
		{
			APPLICATION_JSON = 0,
			TEXT_PLAIN = 2,
		};

		HttpService() {}
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x10];
		bool httpEnabled;	// +0x70
		char unk_71[0x7];

	public:
		void userHttpGetAsync(std::string arg1, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void userHttpPostAsync(std::string arg1, std::string arg2, RBX::HttpService::HttpContentType arg3, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);
	};

} // namespace RBX
