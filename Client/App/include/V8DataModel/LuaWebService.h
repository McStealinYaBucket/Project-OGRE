/* LuaWebService.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sLuaWebService;

	class LuaWebService
		: public DescribedNonCreatable<LuaWebService, Instance, sLuaWebService>
		, public Service
	{
	public:
		LuaWebService();
	};

} // namespace RBX
