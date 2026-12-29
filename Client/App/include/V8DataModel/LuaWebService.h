/* LuaWebService.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "reflection/Type.h"
#include <boost/function.hpp>

namespace RBX {

	extern const char* const sLuaWebService;

	class LuaWebService
		: public DescribedNonCreatable<LuaWebService, Instance, sLuaWebService>
		, public Service
	{
	public:
		LuaWebService();

		// STUDIO 0x008cc2a0, called by InsertService::dispatchRequest.
		void asyncRequest(const std::string& url, float priority, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction);
	};

} // namespace RBX
