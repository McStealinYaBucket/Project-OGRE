/* App/v8datamodel/MarketplaceService.cpp — October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/MarketplaceService.h"

namespace RBX {
	const char* const sMarketplaceService = "MarketplaceService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x00807250
// FUNCTION: STUDIO 0x008f6320
template<>
EnumDesc<MarketplaceService::CurrencyType>::EnumDesc()
	: EnumDescriptor("CurrencyType", typeid(MarketplaceService::CurrencyType))
{
	addPair(MarketplaceService::CURRENCY_DEFAULT, "Default");
	addPair(MarketplaceService::CURRENCY_ROBUX, "Robux");
	addPair(MarketplaceService::CURRENCY_TIX, "Tix");
}

template<>
const Type& Type::getSingleton<MarketplaceService::CurrencyType>()
{
	return EnumDesc<MarketplaceService::CurrencyType>::singleton();
}

template<> EnumRegistrar<MarketplaceService::CurrencyType> EnumRegistrar<MarketplaceService::CurrencyType>::registrar(0);
template<> TypeRegistrar<MarketplaceService::CurrencyType> TypeRegistrar<MarketplaceService::CurrencyType>::registrar(0);

} // namespace Reflection
} // namespace RBX

#include "Network/Player.h"
#include "Network/Players.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/LuaWebService.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string)> func_SetProductInfoUrl(&MarketplaceService::setProductInfoUrl, "SetProductInfoUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string)> func_SetPlayerOwnsAssetUrl(&MarketplaceService::setPlayerOwnsAssetUrl, "SetPlayerOwnsAssetUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<MarketplaceService, void(int, int, bool)> func_signalPromptProductFinished(&MarketplaceService::signalPromptProductPurchaseFinished, "SignalPromptProductPurchaseFinished", "userId", "productId", "success", Security::RobloxScript);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool)> func_signalPromptPurchaseFinished(&MarketplaceService::signalPromptPurchaseFinished, "SignalPromptPurchaseFinished", "player", "assetId", "success", Security::RobloxScript);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> event_promptPurchaseRequested(&MarketplaceService::promptPurchaseRequested, "PromptPurchaseRequested", "player", "assetId", "equipIfPurchased", "currencyType", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> event_promptProductPurchaseRequested(&MarketplaceService::promptProductPurchaseRequested, "PromptProductPurchaseRequested", "player", "productId", "equipIfPurchased", "currencyType", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string, int, int)> func_signalClientPurchaseSuccess(&MarketplaceService::signalClientPurchaseSuccess, "SignalClientPurchaseSuccess", "ticket", "playerId", "productId", Security::RobloxScript);
static Reflection::RemoteEventDesc<MarketplaceService, void (std::string, int, int)> event_clientPurchaseSuccess(&MarketplaceService::clientPurchaseSuccess, "ClientPurchaseSuccess", "ticket", "playerId", "productId", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::BoundYieldFuncDesc<MarketplaceService, bool(boost::shared_ptr<RBX::Instance>, int)> func_playerOwnsAsset(&MarketplaceService::playerOwnsAsset, "PlayerOwnsAsset", "player", "assetId", Security::None);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> func_PromptPurchase(&MarketplaceService::promptPurchase, "PromptPurchase", "player", "assetId", "equipIfPurchased", true, "currencyType", (RBX::MarketplaceService::CurrencyType)0, Security::None);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> func_PromptProductPurchase(&MarketplaceService::promptProductPurchase, "PromptProductPurchase", "player", "productId", "equipIfPurchased", true, "currencyType", (RBX::MarketplaceService::CurrencyType)0, Security::None);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool)> event_promptPurchaseFinished(&MarketplaceService::promptPurchaseFinished, "PromptPurchaseFinished", "player", "assetId", "isPurchased", Security::None, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<MarketplaceService, void (int, int, bool)> event_promptProductPurchaseFinished(&MarketplaceService::promptProductPurchaseFinished, "PromptProductPurchaseFinished", "userId", "productId", "isPurchased", Security::None, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);

void MarketplaceService::setProductInfoUrl(std::string arg1)
{
	STUB(0x7f000029);
}

void MarketplaceService::setPlayerOwnsAssetUrl(std::string arg1)
{
	STUB(0x7f00002a);
}

// FUNCTION: PLAYER 0x00807780
// FUNCTION: STUDIO 0x008f6850
void MarketplaceService::signalPromptProductPurchaseFinished(int userId, int productId, bool success)
{
		event_promptProductPurchaseFinished.fireAndReplicateEvent(this,userId,productId,success);

}

// FUNCTION: PLAYER 0x008076d0
// FUNCTION: STUDIO 0x008f67a0
void MarketplaceService::signalPromptPurchaseFinished(boost::shared_ptr<RBX::Instance> player, int assetId, bool isPurchase)
{
		event_promptPurchaseFinished.fireAndReplicateEvent(this, player, assetId, isPurchase);

}

// FUNCTION: PLAYER 0x008077d0
// FUNCTION: STUDIO 0x008f68a0
void MarketplaceService::signalClientPurchaseSuccess(std::string ticket, int userId, int productId)
{
		event_clientPurchaseSuccess.fireAndReplicateEvent(this,ticket,userId,productId);

}

// STUB: PLAYER 0x0080ccf0
// STUB: STUDIO 0x008fbe90
void MarketplaceService::playerOwnsAsset(boost::shared_ptr<RBX::Instance> arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x8fbe90);
}

// STUB: PLAYER 0x0080adb0
// STUB: STUDIO 0x008f9f70
void MarketplaceService::promptPurchase(boost::shared_ptr<RBX::Instance> arg1, int arg2, bool arg3, RBX::MarketplaceService::CurrencyType arg4)
{
	STUB(0x8f9f70);
}

// STUB: PLAYER 0x0080ab10
// STUB: STUDIO 0x008f9cd0
void MarketplaceService::promptProductPurchase(boost::shared_ptr<RBX::Instance> arg1, int arg2, bool arg3, RBX::MarketplaceService::CurrencyType arg4)
{
	STUB(0x8f9cd0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
// STUB: PLAYER 0x00807aa0
// STUB: STUDIO 0x008f6b70
bool MarketplaceService::isValidPlayer(const shared_ptr<Instance> player, const std::string& funcName, boost::function<void(std::string)> errorFunction)
{
		if(Network::Player* thePlayer = Instance::fastDynamicCast<Network::Player>(player.get()))
		{
			if( thePlayer->getUserID() <=0 )
			{
				if (funcName != "PromptPurchase()" && funcName != "PromptProductPurchase()")
				{
					std::string longFuncName = RBX::format("MarketplaceService:%s",funcName.c_str());
					 longFuncName.append(" was called on a guest, please use this call only on players with an account.");

					RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, longFuncName);
					return false;
				}
			}
		}
		else
		{
            std::string longFuncName = RBX::format("MarketplaceService:%s",funcName.c_str());
            longFuncName.append(" player should be of type Player, but is of type ");
            longFuncName.append(player ? player->getClassNameStr().c_str() : "nil");

            if(errorFunction)
                errorFunction(longFuncName);
            else
                throw std::runtime_error(longFuncName);

            return false;
		}

		return true;

}
}
