/* LuaWebService.h -- October 2013. Bases, class name and members are from the 2013 RTTI, the iOS names
   and the STUDIO bodies at 0x008c4be0-0x008cd3f0. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "reflection/Type.h"
#include "Util/AsyncHttpQueue.h"
#include <boost/function.hpp>

namespace RBX {

	template<typename CachedContent, bool Log> class AsyncHttpCache;

	extern const char* const sLuaWebService;

	class LuaWebService
		: public DescribedNonCreatable<LuaWebService, Instance, sLuaWebService>
		, public Service
	{
	public:
		// An answer parsed as a web XML value.
		struct CachedLuaWebServiceInfo
		{
			Reflection::Variant value;

			CachedLuaWebServiceInfo() {}
			CachedLuaWebServiceInfo(boost::shared_ptr<const std::string> response, boost::shared_ptr<const std::string> filename);
		};

		struct CachedRawLuaWebServiceInfo
		{
			std::string data;

			CachedRawLuaWebServiceInfo() {}
			CachedRawLuaWebServiceInfo(boost::shared_ptr<const std::string> response, boost::shared_ptr<const std::string> filename)
			{
				if (response)
					data = *response;
			}
		};

		LuaWebService();

		// STUDIO 0x008cc2a0, called by InsertService::dispatchRequest.
		void asyncRequest(const std::string& url, float priority, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void asyncRequest(const std::string& url, float priority, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);

	private:
		bool tryDispatchRequest_unk0x008cb160(const std::string& url,
			boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		bool tryRawDispatchRequest_unk0x008cc0c0(const std::string& url,
			boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);
		static bool findLocalFile(const std::string& url, std::string* filename);

		static bool TryDispatchRequest_unk0x008ca620(AsyncHttpCache<CachedLuaWebServiceInfo, true>* cache, const std::string& url,
			boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction);

		template<typename ResultType>
		static bool TryRawDispatchRequest(AsyncHttpCache<CachedRawLuaWebServiceInfo, true>* cache, const std::string& url,
			boost::function<void(ResultType)> resumeFunction, boost::function<void(std::string)> errorFunction);

		static void Callback_unk0x008cb340(boost::weak_ptr<LuaWebService> weakSelf, AsyncHttpQueue::RequestResult result, std::string url,
			boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		static void RawCallback(boost::weak_ptr<LuaWebService> weakSelf, AsyncHttpQueue::RequestResult result, std::string url,
			boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);

		boost::shared_ptr<AsyncHttpCache<CachedLuaWebServiceInfo, true> > contentCache;			// 0x64
		boost::shared_ptr<AsyncHttpCache<CachedRawLuaWebServiceInfo, true> > rawContentCache;	// 0x6c
	};

} // namespace RBX
