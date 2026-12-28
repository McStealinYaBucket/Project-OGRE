/* ScriptService.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX
{
	extern const char* const sScriptService;
	class ScriptService
		: public DescribedNonCreatable<ScriptService, Instance, sScriptService>
		, public Service
	{
	};
}
