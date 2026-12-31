/* App/v8datamodel/LuaWebService.cpp -- October 2013. */

#include "stdafx.h"

#include "V8DataModel/LuaWebService.h"
#include "Util/AsyncHttpCache.h"
#include "Util/Object.h"
#include "rbx/boost.hpp"
#include "v8xml/WebParser.h"
#include "decomp.h"
#include <boost/bind.hpp>
#include <boost/scoped_ptr.hpp>
#include <sstream>

namespace RBX {
	const char* const sLuaWebService = "LuaWebService";

	// FUNCTION: PLAYER 0x007a8750
	// FUNCTION: STUDIO 0x008c4be0
	LuaWebService::CachedLuaWebServiceInfo::CachedLuaWebServiceInfo(boost::shared_ptr<const std::string> response, boost::shared_ptr<const std::string> filename)
	{
		boost::scoped_ptr<std::istringstream> stream(new std::istringstream(*response));
		if (!WebParser::parseWebGenericResponse(*stream, value))
			throw std::runtime_error("bad xml");
	}

	// FUNCTION: PLAYER 0x007adbc0
	// FUNCTION: STUDIO 0x008c9c50
	template<typename ResultType>
	bool LuaWebService::TryRawDispatchRequest(AsyncHttpCache<CachedRawLuaWebServiceInfo, true>* cache, const std::string& url,
		boost::function<void(ResultType)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		CachedRawLuaWebServiceInfo info;
		if (cache->findCacheItem(url, &info))
		{
			if (info.data.size() > 0)
				resumeFunction(info.data);
			else
				errorFunction("Raw Request: string is empty");
			return true;
		}
		return false;
	}

	// FUNCTION: PLAYER 0x007ae0a0
	// FUNCTION: STUDIO 0x008ca130
	void LuaWebService::RawCallback(boost::weak_ptr<LuaWebService> weakSelf, AsyncHttpQueue::RequestResult result, std::string url,
		boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (result == AsyncHttpQueue::Succeeded)
		{
			if (boost::shared_ptr<LuaWebService> self = weakSelf.lock())
				if (TryRawDispatchRequest<std::string>(self->rawContentCache.get(), url, resumeFunction, errorFunction))
					return;
		}
		errorFunction("RawCallback error");
	}

	// STUB: PLAYER 0x007ae590
	// STUB: STUDIO 0x008ca620
	bool LuaWebService::TryDispatchRequest_unk0x008ca620(AsyncHttpCache<CachedLuaWebServiceInfo, true>* cache, const std::string& url,
		boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		CachedLuaWebServiceInfo info;
		if (cache->findCacheItem(url, &info))
		{
			if (info.value.isType<shared_ptr<const Reflection::ValueArray> >())
				resumeFunction(info.value.cast<shared_ptr<const Reflection::ValueArray> >());
			else
				errorFunction("Wrong return data type");
			return true;
		}
		return false;
	}

	// FUNCTION: PLAYER 0x007af0d0
	// FUNCTION: STUDIO 0x008cb160
	bool LuaWebService::tryDispatchRequest_unk0x008cb160(const std::string& url,
		boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (TryDispatchRequest_unk0x008ca620(contentCache.get(), url, resumeFunction, errorFunction))
			return true;
		return false;
	}

	// STUB: PLAYER 0x007b0030
	// STUB: STUDIO 0x008cc0c0
	bool LuaWebService::tryRawDispatchRequest_unk0x008cc0c0(const std::string& url,
		boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (TryRawDispatchRequest<std::string>(rawContentCache.get(), url, resumeFunction, errorFunction))
			return true;
		return false;
	}

	bool LuaWebService::findLocalFile(const std::string& url, std::string* filename)
	{
		return true;	// 2013 (0x0078ad10, folded): fetch it; false would drop the request without an answer
	}

	// FUNCTION: PLAYER 0x007aee50
	// FUNCTION: STUDIO 0x008caee0
	LuaWebService::LuaWebService()
	{
		contentCache.reset(new AsyncHttpCache<CachedLuaWebServiceInfo, true>(this, &LuaWebService::findLocalFile, 2, 500));
		rawContentCache.reset(new AsyncHttpCache<CachedRawLuaWebServiceInfo, true>(this, &LuaWebService::findLocalFile, 2, 500));
	}

	// FUNCTION: STUDIO 0x008cb340
	void LuaWebService::Callback_unk0x008cb340(boost::weak_ptr<LuaWebService> weakSelf, AsyncHttpQueue::RequestResult result, std::string url,
		boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (result == AsyncHttpQueue::Succeeded)
		{
			if (boost::shared_ptr<LuaWebService> self = weakSelf.lock())
				if (TryDispatchRequest_unk0x008ca620(self->contentCache.get(), url, resumeFunction, errorFunction))
					return;
		}
		errorFunction("LuaWebService error");
	}

	// STUB: PLAYER 0x007b0210
	// STUB: STUDIO 0x008cc2a0
	void LuaWebService::asyncRequest(const std::string& url, float priority, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (!tryDispatchRequest_unk0x008cb160(url, resumeFunction, errorFunction))
		{
			AsyncHttpQueue::RequestCallback callback = boost::bind(&LuaWebService::Callback_unk0x008cb340,
				weak_from(this), _1, url, resumeFunction, errorFunction);
			contentCache->asyncRequest(url, priority, &callback, AsyncHttpQueue::AsyncNone);
		}
	}

	// STUB: PLAYER 0x007b0fe0
	// STUB: STUDIO 0x008cd070
	void LuaWebService::asyncRequest(const std::string& url, float priority, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (!tryRawDispatchRequest_unk0x008cc0c0(url, resumeFunction, errorFunction))
		{
			AsyncHttpQueue::RequestCallback callback = boost::bind(&LuaWebService::RawCallback,
				weak_from(this), _1, url, resumeFunction, errorFunction);
			rawContentCache->asyncRequest(url, priority, &callback, AsyncHttpQueue::AsyncNone);
		}
	}
}
