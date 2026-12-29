/* App/v8datamodel/LuaWebService.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/LuaWebService.h"
#include "decomp.h"

namespace RBX {
	const char* const sLuaWebService = "LuaWebService";
	LuaWebService::LuaWebService() {}

	// STUB: STUDIO 0x008cc2a0
	void LuaWebService::asyncRequest(const std::string& url, float priority, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		STUB(0x008cc2a0);
	}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}
