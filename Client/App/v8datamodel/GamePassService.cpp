/* App/v8datamodel/GamePassService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/GamePassService.h"

namespace RBX {
	const char* const sGamePassService = "GamePassService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00846790
// STUB: STUDIO 0x0099cff0
GamePassService::GamePassService() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<GamePassService, void(std::string)> func_SetPlayerHasPassUrl(&GamePassService::setPlayerHasPassUrl, "SetPlayerHasPassUrl", "playerHasPassUrl", Security::LocalUser);
static Reflection::BoundYieldFuncDesc<GamePassService, bool(boost::shared_ptr<RBX::Instance>, int)> func_PlayerHasPass(&GamePassService::playerHasPass, "PlayerHasPass", "player", "gamePassId", Security::None);

void GamePassService::setPlayerHasPassUrl(std::string arg1)
{
}

// STUB: STUDIO 0x0099d090
void GamePassService::playerHasPass(boost::shared_ptr<RBX::Instance> arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}
}
