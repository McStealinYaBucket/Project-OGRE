/* GamePassService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/GamePassService.h"
#include "Util/LuaWebService.h"
#include "V8Xml/WebParser.h"
#include "Network/Player.h"
#include "V8DataModel/Workspace.h"
#include "util/RbxStringTable.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<GamePassService, void(std::string)> func_SetPlayerHasPassUrl(&GamePassService::setPlayerHasPassUrl, "SetPlayerHasPassUrl", "playerHasPassUrl", Security::LocalUser);
static Reflection::BoundYieldFuncDesc<GamePassService, bool(boost::shared_ptr<RBX::Instance>, int)> func_PlayerHasPass(&GamePassService::playerHasPass, "PlayerHasPass", "player", "gamePassId", Security::None);
}

namespace RBX
{
const char* const sGamePassService = "GamePassService";



// FUNCTION: PLAYER 0x00846790
// FUNCTION: STUDIO 0x0099cff0
GamePassService::GamePassService()
{
	setName(sGamePassService);
}

void GamePassService::setPlayerHasPassUrl(std::string value)
{
	playerHasPassUrl = value;
}

template<typename ResultType>
void GamePassService::dispatchRequest(const std::string& url, boost::function<void(ResultType)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if(LuaWebService* luaWebService = ServiceProvider::create<LuaWebService>(this))
	{
		try
		{
			luaWebService->asyncRequest(url, LUA_WEB_SERVICE_STANDARD_PRIORITY, resumeFunction, errorFunction);
		}
		catch(RBX::base_exception&)
		{
			errorFunction("Error during dispatch");
		}
	}
	else
	{
		errorFunction("Shutting down");
	}
}

// STUB: PLAYER 0x008468c0
// STUB: STUDIO 0x0099d090
void GamePassService::playerHasPass(shared_ptr<Instance> playerInstance, int gamePassId, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d000014);
}


}
