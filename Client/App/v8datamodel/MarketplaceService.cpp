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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string)> func_SetProductInfoUrl(&MarketplaceService::setProductInfoUrl, "SetProductInfoUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string)> func_SetPlayerOwnsAssetUrl(&MarketplaceService::setPlayerOwnsAssetUrl, "SetPlayerOwnsAssetUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<MarketplaceService, void(int, int, bool)> func_SignalPromptProductPurchaseFinished(&MarketplaceService::signalPromptProductPurchaseFinished, "SignalPromptProductPurchaseFinished", "userId", "productId", "success", Security::RobloxScript);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool)> func_SignalPromptPurchaseFinished(&MarketplaceService::signalPromptPurchaseFinished, "SignalPromptPurchaseFinished", "player", "assetId", "success", Security::RobloxScript);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> event_PromptPurchaseRequested(&MarketplaceService::promptPurchaseRequestedSignal, "PromptPurchaseRequested", "player", "assetId", "equipIfPurchased", "currencyType", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> event_PromptProductPurchaseRequested(&MarketplaceService::promptProductPurchaseRequestedSignal, "PromptProductPurchaseRequested", "player", "productId", "equipIfPurchased", "currencyType", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string, int, int)> func_SignalClientPurchaseSuccess(&MarketplaceService::signalClientPurchaseSuccess, "SignalClientPurchaseSuccess", "ticket", "playerId", "productId", Security::RobloxScript);
static Reflection::RemoteEventDesc<MarketplaceService, void (std::string, int, int)> event_ClientPurchaseSuccess(&MarketplaceService::clientPurchaseSuccessSignal, "ClientPurchaseSuccess", "ticket", "playerId", "productId", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::BoundYieldFuncDesc<MarketplaceService, bool(boost::shared_ptr<RBX::Instance>, int)> func_PlayerOwnsAsset(&MarketplaceService::playerOwnsAsset, "PlayerOwnsAsset", "player", "assetId", Security::None);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> func_PromptPurchase(&MarketplaceService::promptPurchase, "PromptPurchase", "player", "assetId", "equipIfPurchased", true, "currencyType", (RBX::MarketplaceService::CurrencyType)0, Security::None);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> func_PromptProductPurchase(&MarketplaceService::promptProductPurchase, "PromptProductPurchase", "player", "productId", "equipIfPurchased", true, "currencyType", (RBX::MarketplaceService::CurrencyType)0, Security::None);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool)> event_PromptPurchaseFinished(&MarketplaceService::promptPurchaseFinishedSignal, "PromptPurchaseFinished", "player", "assetId", "isPurchased", Security::None, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<MarketplaceService, void (int, int, bool)> event_PromptProductPurchaseFinished(&MarketplaceService::promptProductPurchaseFinishedSignal, "PromptProductPurchaseFinished", "userId", "productId", "isPurchased", Security::None, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);

void MarketplaceService::setProductInfoUrl(std::string arg1)
{
}

void MarketplaceService::setPlayerOwnsAssetUrl(std::string arg1)
{
}

// STUB: STUDIO 0x008f6850
void MarketplaceService::signalPromptProductPurchaseFinished(int arg1, int arg2, bool arg3)
{
}

// STUB: STUDIO 0x008f67a0
void MarketplaceService::signalPromptPurchaseFinished(boost::shared_ptr<RBX::Instance> arg1, int arg2, bool arg3)
{
}

// STUB: STUDIO 0x008f68a0
void MarketplaceService::signalClientPurchaseSuccess(std::string arg1, int arg2, int arg3)
{
}

// STUB: STUDIO 0x008fbe90
void MarketplaceService::playerOwnsAsset(boost::shared_ptr<RBX::Instance> arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x008f9f70
void MarketplaceService::promptPurchase(boost::shared_ptr<RBX::Instance> arg1, int arg2, bool arg3, RBX::MarketplaceService::CurrencyType arg4)
{
}

// STUB: STUDIO 0x008f9cd0
void MarketplaceService::promptProductPurchase(boost::shared_ptr<RBX::Instance> arg1, int arg2, bool arg3, RBX::MarketplaceService::CurrencyType arg4)
{
}
}
