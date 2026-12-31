/* MarketplaceService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/MarketplaceService.h"
//- #include "v8datamodel/HttpRbxApiService.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "Util/LuaWebService.h"
#include "V8DataModel/HttpService.h"
//- #include "Util/Analytics.h"
//- #include "Util/RobloxGoogleAnalytics.h"
#include "v8xml/WebParser.h"
#include <boost/algorithm/string.hpp>
#include "reflection/enumconverter.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/LuaWebService.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"
#include "rbx/make_shared.h"

FASTFLAG(InGamePurchases)

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::RemoteEventDesc<MarketplaceService, void(shared_ptr<const Reflection::ValueTable>)> event_ServerPurchaseVerification(&MarketplaceService::serverPurchaseVerification, "ServerPurchaseVerification", "serverResponseTable", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string)> func_SetProductInfoUrl(&MarketplaceService::setProductInfoUrl, "SetProductInfoUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string)> func_SetPlayerOwnsAssetUrl(&MarketplaceService::setPlayerOwnsAssetUrl, "SetPlayerOwnsAssetUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<MarketplaceService, void(int, int, bool)> func_signalPromptProductFinished(&MarketplaceService::signalPromptProductPurchaseFinished, "SignalPromptProductPurchaseFinished", "userId", "productId", "success", Security::RobloxScript);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool)> func_signalPromptPurchaseFinished(&MarketplaceService::signalPromptPurchaseFinished, "SignalPromptPurchaseFinished", "player", "assetId", "success", Security::RobloxScript);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> event_promptPurchaseRequested(&MarketplaceService::promptPurchaseRequested, "PromptPurchaseRequested", "player", "assetId", "equipIfPurchased", "currencyType", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::BROADCAST);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> event_promptProductPurchaseRequested(&MarketplaceService::promptProductPurchaseRequested, "PromptProductPurchaseRequested", "player", "productId", "equipIfPurchased", "currencyType", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::BROADCAST);
static Reflection::BoundFuncDesc<MarketplaceService, void(std::string, int, int)> func_signalClientPurchaseSuccess(&MarketplaceService::signalClientPurchaseSuccess, "SignalClientPurchaseSuccess", "ticket", "playerId", "productId", Security::RobloxScript);
static Reflection::RemoteEventDesc<MarketplaceService, void (std::string, int, int)> event_clientPurchaseSuccess(&MarketplaceService::clientPurchaseSuccess, "ClientPurchaseSuccess", "ticket", "playerId", "productId", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::BoundYieldFuncDesc<MarketplaceService, bool(boost::shared_ptr<RBX::Instance>, int)> func_playerOwnsAsset(&MarketplaceService::playerOwnsAsset, "PlayerOwnsAsset", "player", "assetId", Security::None);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> func_PromptPurchase(&MarketplaceService::promptPurchase, "PromptPurchase", "player", "assetId", "equipIfPurchased", true, "currencyType", (RBX::MarketplaceService::CurrencyType)0, Security::None);
static Reflection::BoundFuncDesc<MarketplaceService, void(boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> func_PromptProductPurchase(&MarketplaceService::promptProductPurchase, "PromptProductPurchase", "player", "productId", "equipIfPurchased", true, "currencyType", (RBX::MarketplaceService::CurrencyType)0, Security::None);
static Reflection::RemoteEventDesc<MarketplaceService, void (boost::shared_ptr<RBX::Instance>, int, bool)> event_promptPurchaseFinished(&MarketplaceService::promptPurchaseFinished, "PromptPurchaseFinished", "player", "assetId", "isPurchased", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::BROADCAST);
static Reflection::RemoteEventDesc<MarketplaceService, void (int, int, bool)> event_promptProductPurchaseFinished(&MarketplaceService::promptProductPurchaseFinished, "PromptProductPurchaseFinished", "userId", "productId", "isPurchased", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::BROADCAST);
}


// When the client reports an asset was purchased in game, make a second call to verify.

// In the event the web call generates an error, allow the client message to pass


// Reporting Rates.


namespace RBX
{

	// backend



    

	// frontend
    
    // used by core script to automatically convert app store product purchases into roblox items
    
    
    // used by some roblox created games to do direct purchases from app stores

    
    // rbx dev purchasing calls

    
    
    
    
	 
	const char* const sMarketplaceService = "MarketplaceService";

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
	MarketplaceService::CurrencyType& Variant::convert<MarketplaceService::CurrencyType>(void)
	{
		return genericConvert<MarketplaceService::CurrencyType>();
	}

    //- template<>
//- EnumDesc<MarketplaceService::InfoType>::EnumDesc()
//- :EnumDescriptor("InfoType")
//- {
//- STUB(0x7d0000ef);
//- }

	template<>
	MarketplaceService::InfoType& Variant::convert<MarketplaceService::InfoType>(void)
	{
		return genericConvert<MarketplaceService::InfoType>();
	}

	//- template<>
//- EnumDesc<MarketplaceService::ProductPurchaseDecision>::EnumDesc()
//- :EnumDescriptor("ProductPurchaseDecision")
//- {
//- STUB(0x7d0000ee);
//- }

	template<>
	MarketplaceService::ProductPurchaseDecision& Variant::convert<MarketplaceService::ProductPurchaseDecision>(void)
	{
		return genericConvert<MarketplaceService::ProductPurchaseDecision>();
	}

	} // namespace Reflection

	template<>
	bool StringConverter<MarketplaceService::CurrencyType>::convertToValue(const std::string& text, MarketplaceService::CurrencyType& value)
	{
		return Reflection::EnumDesc<MarketplaceService::CurrencyType>::singleton().convertToValue(text.c_str(), value);
	}

	template<>
	bool StringConverter<MarketplaceService::InfoType>::convertToValue(const std::string& text, MarketplaceService::InfoType& value)
	{
		return Reflection::EnumDesc<MarketplaceService::InfoType>::singleton().convertToValue(text.c_str(), value);
	}

	template<>
	bool StringConverter<MarketplaceService::ProductPurchaseDecision>::convertToValue(const std::string& text, MarketplaceService::ProductPurchaseDecision& value)
	{
		return Reflection::EnumDesc<MarketplaceService::ProductPurchaseDecision>::singleton().convertToValue(text.c_str(), value);
	}

	MarketplaceService::MarketplaceService() :
		productInfoUrl(std::string(urlApiPath()) + "/productinfo?assetId=%d")
		, playerOwnsAssetUrl("ownership/hasasset?userId=%d&assetId=%d")
		, devProductInfoUrl(std::string(urlApiPath()) + "/productDetails?productId=%d")
        , clientLuaDialogRequested()
		, luaDialogCallbackSignal()
		, receiptProcessingEnabledByUser(false)
	{
		setName(sMarketplaceService);
        

		luaDialogCallbackSignal.connect(boost::bind(&MarketplaceService::executeClientDialogCallback, this, _1, _2));
	}

	// STUB: PLAYER 0x00807aa0
// STUB: STUDIO 0x008f6b70
bool MarketplaceService::isValidPlayer(const shared_ptr<Instance> player, const std::string& funcName, boost::function<void(std::string)> errorFunction)
	{
		if(Network::Player* thePlayer = Instance::fastDynamicCast<Network::Player>(player.get()))
		{
			if( thePlayer->getUserID() <=0 ) // warn when we use a guest player (otherwise this call will fail in all local test scenarios!)
			{
				std::string longFuncName = RBX::format("MarketplaceService:%s",funcName.c_str());
				longFuncName.append(" was called on a guest, please use this call only on players with an account.");

				RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, longFuncName.c_str());
				return false;
			}
		}
		else // we don't have a player type object, are you even trying?
		{
			std::string longFuncName = RBX::format("MarketplaceService:%s",funcName.c_str());
			longFuncName.append(" player should be of type Player, but is of type %s");
			std::string message = RBX::format(longFuncName.c_str(), player ? std::string(player->getClassNameStr()).c_str() : "nil");

			if(errorFunction)
				errorFunction(RBX::format(message.c_str()));
			else
				throw RBX::runtime_error(message.c_str());

			return false;
		}

		return true;
	}

	// FUNCTION: PLAYER 0x0080ab10
// FUNCTION: STUDIO 0x008f9cd0
void MarketplaceService::promptProductPurchase(const shared_ptr<Instance> player, const int productId, const bool equipIfPurchased, const CurrencyType currencyType)
	{
	if (!FFlag::InGamePurchases)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, "MarketplaceService is temporarily disabled, sorry!");
		return;
	}

	if (!isValidPlayer(player, "PromptProductPurchase()"))
		return;

	if (Network::Players* players = ServiceProvider::find<Network::Players>(this))
	{
		if (Network::Players::frontendProcessing(this) && player.get() != players->getLocalPlayer())
		{
			RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, "MarketplaceService:PromptProductPurchase called from a local script, but not called on a local player. Local scripts can only prompt the local player.");
			return;
		}
	}

	if (productId <= 0)
		throw RBX::runtime_error("MarketplaceService:PromptPurchase() second argument is not a valid productId (supplied productId was less than 0)");

	event_promptProductPurchaseRequested.fireAndReplicateEvent(this, player, productId, equipIfPurchased, currencyType);
}

	// FUNCTION: PLAYER 0x0080adb0
// FUNCTION: STUDIO 0x008f9f70
void MarketplaceService::promptPurchase(const shared_ptr<Instance> player, const int assetId, const bool equipIfPurchased, const CurrencyType currencyType)
	{
	if (!FFlag::InGamePurchases)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, "MarketplaceService is temporarily disabled, sorry!");
		return;
	}

	if (!isValidPlayer(player, "PromptPurchase()"))
		return;

	if (Network::Players* players = ServiceProvider::find<Network::Players>(this))
	{
		if (Network::Players::frontendProcessing(this) && player.get() != players->getLocalPlayer())
		{
			RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, "MarketplaceService:PromptPurchase called from a local script, but not called on a local player. Local scripts can only prompt the local player.");
			return;
		}
	}

	if (assetId <= 0)
		throw RBX::runtime_error("MarketplaceService:PromptPurchase() second argument is not a valid assetId (supplied assetId was less than 0)");

	event_promptPurchaseRequested.fireAndReplicateEvent(this, player, assetId, equipIfPurchased, currencyType);
}

	// FUNCTION: PLAYER 0x008076d0
// FUNCTION: STUDIO 0x008f67a0
void MarketplaceService::signalPromptPurchaseFinished(boost::shared_ptr<RBX::Instance> player, int assetId, bool isPurchase)
{
		event_promptPurchaseFinished.fireAndReplicateEvent(this, player, assetId, isPurchase);

}

    void MarketplaceService::processRemoteEvent(const Reflection::EventDescriptor& descriptor, const Reflection::EventArguments& args, const SystemAddress& source)
    {
        {
            Super::processRemoteEvent(descriptor, args, source);
        }
    }

    //- void MarketplaceService::processPurchaseFinished( weak_ptr<DataModel> weakDm, Reflection::EventArguments args, SystemAddress source, const bool isOwner)
//- {
//- STUB(0x7d0000ea);
//- }

    //- void MarketplaceService::processPurchaseError( weak_ptr<DataModel> weakDm, Reflection::EventArguments args, SystemAddress source, const std::string msg)
//- {
//- STUB(0x7d0000e9);
//- }

    //- void MarketplaceService::processPurchaseFinishedCallback(DataModel* dm, Reflection::EventArguments args, SystemAddress source)
//- {
//- STUB(0x7d0000e8);
//- }


	// FUNCTION: PLAYER 0x00807780
// FUNCTION: STUDIO 0x008f6850
void MarketplaceService::signalPromptProductPurchaseFinished(int userId, int productId, bool success)
{
		event_promptProductPurchaseFinished.fireAndReplicateEvent(this,userId,productId,success);

}

	template<typename ResultType>
	void MarketplaceService::dispatchRequest(const std::string& url, boost::function<void(ResultType)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if(LuaWebService* luaWebService = ServiceProvider::create<LuaWebService>(this))
		{ 
			try
			{
				luaWebService->asyncRequest(url, 50.0f, resumeFunction, errorFunction);
			}
			catch(RBX::base_exception&)
			{
				errorFunction("MarketplaceService:getProductInfo() - Error during dispatch");
			}
		} 
		else
		{
			errorFunction("MarketplaceService:getProductInfo() - Shutting down");
		}
	}

// STUB: STUDIO 0x008fd2d0
	void MarketplaceService::getProductInfo(const int assetId, const MarketplaceService::InfoType infoType, boost::function<void(shared_ptr<const Reflection::ValueTable>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (!FFlag::InGamePurchases)
		{
			RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, "MarketplaceService is temporarily disabled, sorry!");
			resumeFunction(rbx::make_shared<Reflection::ValueTable>());
			return;
		}

		if (productInfoUrl.empty())
		{
			errorFunction("MarketplaceService:GetProductInfo() productInfoUrl is empty");
			return;
		}

		if (assetId <= 0)
		{
			errorFunction("MarketplaceService:GetProductInfo() argument is not a valid assetId (supplied assetId was less than 0)");
			return;
		}

		dispatchRequest<std::string>(RBX::format(productInfoUrl.c_str(), assetId),
			boost::bind(&MarketplaceService::onReceivedRawProductInfo, this, _1, resumeFunction, errorFunction),
			errorFunction);
	}

	// FUNCTION: STUDIO 0x008fd110
	void MarketplaceService::onReceivedRawProductInfo(std::string response, boost::function<void(shared_ptr<const Reflection::ValueTable>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		shared_ptr<Reflection::ValueTable> table(rbx::make_shared<Reflection::ValueTable>());

		std::stringstream stream;
		stream << response;

		if (WebParser::parseWebJSONResponse(stream, table))
			resumeFunction(table);
		else
			errorFunction("MarketplaceService::getProductInfo() an error occured while parsing web response");
	}

	//- void MarketplaceService::onReceivedRawProductInfoSuccess(std::string url, std::string response, boost::weak_ptr<RBX::DataModel> weakDM, boost::function<void(shared_ptr<const Reflection::ValueTable>)> resumeFunction, boost::function<void(std::string)> errorFunction)
//- {
//- STUB(0x7d0000e6);
//- }
	//- void MarketplaceService::onReceivedRawProductInfoError(std::string error, boost::weak_ptr<RBX::DataModel> weakDM, boost::function<void(std::string)> errorFunction)
//- {
//- STUB(0x7d0000e5);
//- }

	void MarketplaceService::processPlayerOwnsAssetResponseSuccess(std::string response, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (response.empty())
		{
			errorFunction("MarketPlaceService::PlayerOwnsAsset failed because the response was nil");
			return;
		}

		boost::algorithm::to_lower(response);

		bool isOwner = false;
		std::istringstream is(response);
		is >> std::boolalpha >> isOwner;

		resumeFunction(isOwner);
	}
	void MarketplaceService::processPlayerOwnsAssetResponseError(std::string error, boost::function<void(std::string)> errorFunction)
	{
		if (!error.empty())
		{
			errorFunction(RBX::format("MarketPlaceService::PlayerOwnsAsset failed because %s",error.c_str()));
			return;
		}
		else
		{
			errorFunction("MarketPlaceService::PlayerOwnsAsset failed with an unknown error");
		}
	}

	// STUB: PLAYER 0x0080ccf0
// STUB: STUDIO 0x008fbe90
void MarketplaceService::playerOwnsAsset(const shared_ptr<Instance> player, const int assetId, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
	STUB(0x7d000035);
}

	void MarketplaceService::verifyPurchaseResponseNoDMLock(std::string response, int userId, int productId)
	{
	STUB(0x7d0000de);
}

	void MarketplaceService::verifyPurchaseErrorNoDMLock(std::string error, int userId, int productId)
	{
	STUB(0x7d0000dd);
}

	void MarketplaceService::verifyPurchaseTicket(std::string ticket, int userId, int productId)
	{
	STUB(0x7d0000dc);
}

	// FUNCTION: PLAYER 0x008077d0
// FUNCTION: STUDIO 0x008f68a0
void MarketplaceService::signalClientPurchaseSuccess(std::string ticket, int userId, int productId)
{
		event_clientPurchaseSuccess.fireAndReplicateEvent(this,ticket,userId,productId);

}

	bool MarketplaceService::launchClientLuaDialog(std::string message, std::string accept, std::string decline, shared_ptr<Instance> player, boost::function<void(bool, shared_ptr<Instance>)> callback)
	{
	STUB(0x7d0000db);
	return bool();
}

	void MarketplaceService::executeClientDialogCallback(bool value, shared_ptr<Instance> player)
	{
		if (callbackFunctionMap.find(player) == callbackFunctionMap.end())
			return;

		if (!(&callbackFunctionMap[player])->empty())
		{
			boost::function<void(bool, shared_ptr<Instance>)> callbackFunction = callbackFunctionMap[player];
			callbackFunctionMap.erase(player);
			callbackFunction(value, player);
		}
	}

	void MarketplaceService::signalServerLuaDialogClosed(bool value)
	{
	STUB(0x7d0000da);
}

	void MarketplaceService::onServiceProvider(ServiceProvider* oldSp, ServiceProvider* newSp)
	{
		playerAddedReceiptConnection.disconnect();
		playerPurchaseReceiptConnection.disconnect();
		verifyPurchaseConnection.disconnect();

		Instance::onServiceProvider(oldSp, newSp);

		if (newSp && Network::Players::backendProcessing(newSp))
		{
			setupBackendOnlyReceiptHandling();

			Network::Players* players = ServiceProvider::create<Network::Players>(this);

			// Attach listener for player joined to query for receipts
			playerAddedReceiptConnection = players->getOrCreateChildAddedSignal()->connect(boost::bind(
				&MarketplaceService::getReceiptsForJoiningPlayer, this, _1));

			// Attach listener for player purchases
			playerPurchaseReceiptConnection = clientPurchaseSuccess.connect(boost::bind(
				&MarketplaceService::getReceiptsAfterPurchase, this, _1, _2, _3));
		}

		if (newSp)
		{
			verifyPurchaseConnection = clientPurchaseSuccess.connect(boost::bind(&RBX::MarketplaceService::verifyPurchaseTicket,
				this, _1, _2, _3));
		}
	}

	void MarketplaceService::processReceiptsCallbackChanged(const ReceiptCallback& oldValue)
	{
		if (!Network::Players::backendProcessing(this))
		{
			// Property changed callbacks are called after the value has been updated,
			// so if we are not backend processing we should revert the value
			receiptCallback.clear();
			throw RBX::runtime_error("Can only register ProcessReceipt callback on server");
		}

		receiptProcessingEnabledByUser = true;
	}

	static void alwaysApproveReceiptsCallback(Reflection::Variant,
		Reflection::AsyncCallbackDescriptor::ResumeFunction resumeFunc,
		Reflection::AsyncCallbackDescriptor::ErrorFunction)
	{
		shared_ptr<Reflection::Tuple> t(new Reflection::Tuple(1));
		t->values[0] = MarketplaceService::DECISION_PURCHASE_GRANTED;
		resumeFunc(t);
	}

	void MarketplaceService::setupBackendOnlyReceiptHandling()
	{
		RBXASSERT(Network::Players::backendProcessing(this));
		RBXASSERT(!receiptProcessingEnabledByUser);
		receiptProcessingEnabledByUser = false;
		receiptCallback = boost::bind(&alwaysApproveReceiptsCallback, _1, _2, _3);
	}

	void MarketplaceService::getReceiptsForJoiningPlayer(shared_ptr<Instance> inst)
	{
		if (shared_ptr<Network::Player> player = Instance::fastSharedDynamicCast<Network::Player>(inst))
		{
			fetchAndProcessTransactions(player->getUserID());
		}
	}

	void MarketplaceService::getReceiptsAfterPurchase(std::string response, int userId, int productId)
	{
		fetchAndProcessTransactions(userId);
	}

	void MarketplaceService::fetchAndProcessTransactions(int userId)
	{
	STUB(0x7d0000d9);
}

	static shared_ptr<const Reflection::ValueTable> buildReceiptInfoFromJson(const Reflection::Variant& jsonReceiptAsVariant)
	{
		shared_ptr<const Reflection::ValueTable> sourceTable =
			jsonReceiptAsVariant.cast<shared_ptr<const Reflection::ValueTable> >();
		shared_ptr<Reflection::ValueTable> receiptTable(new Reflection::ValueTable);
		(*receiptTable)["PlayerId"] = sourceTable->at("playerId");
		(*receiptTable)["PlaceIdWherePurchased"] = sourceTable->at("placeId");
		(*receiptTable)["PurchaseId"]= sourceTable->at("receipt");

		if (sourceTable->at("actionArgs").isType<shared_ptr<const Reflection::ValueArray> >())
		{
			shared_ptr<const Reflection::ValueArray> argsArray =
				sourceTable->at("actionArgs").cast<shared_ptr<const Reflection::ValueArray> >();
			for (size_t j = 0; j < argsArray->size(); ++j)
			{
				if (argsArray->at(j).isType<shared_ptr<const Reflection::ValueTable> >())
				{
					shared_ptr<const Reflection::ValueTable> kvPair =
						argsArray->at(j).cast<shared_ptr<const Reflection::ValueTable> >();

					int intValue;
					bool isNumber = StringConverter<int>::convertToValue(kvPair->at("Value").get<std::string>(), intValue);
					if (kvPair->at("Key").get<std::string>() == "productId" && isNumber)
					{
						(*receiptTable)["ProductId"] = intValue;
					}
					if (kvPair->at("Key").get<std::string>() == "currencyTypeId" && isNumber)
					{
						(*receiptTable)["CurrencyType"] = static_cast<MarketplaceService::CurrencyType>(intValue);
					}
					if (kvPair->at("Key").get<std::string>() == "unitPrice" && isNumber)
					{
						(*receiptTable)["CurrencySpent"] = intValue;
					}
				}
			}
		}

		return shared_ptr<const Reflection::ValueTable>(receiptTable);
	}

	void MarketplaceService::handleReceiptQueryResponseSuccess(weak_ptr<MarketplaceService> weakMk, std::string response)
	{
	STUB(0x7d0000d8);
}

	void MarketplaceService::handleReceiptQueryResponseFailure(weak_ptr<MarketplaceService> weakMk, std::string error)
	{
		// nothing to do here, maybe in the future we will need to handle/report error
	}

	static void doNothingHttpCallbackSuccess(std::string response)
	{

	}
	static void doNothingHttpCallbackError(std::string error)
	{

	}

	static void doNothingErrorHandler(std::string error)
	{
	}

	void MarketplaceService::processReceipt(weak_ptr<MarketplaceService> weakMk, shared_ptr<const Reflection::ValueTable> receiptInfo)
	{
		if (shared_ptr<MarketplaceService> mk = weakMk.lock())
		{
			if (!mk->receiptCallback.empty())
			{
				try
				{
					// try to get metadata for logging
					int currencyType = -1;
					int currencySpent = -1;
					try
					{
						currencyType = receiptInfo->at("CurrencyType").get<CurrencyType>();
						currencySpent = receiptInfo->at("CurrencySpent").get<int>();
					}
					catch (const RBX::base_exception&)
					{
						RBXASSERT(false);
					}

					std::string receiptId = receiptInfo->at("PurchaseId").get<std::string>();
					mk->receiptCallback(receiptInfo,
						boost::bind(&MarketplaceService::processReceiptSuccessContinuation, mk,
							receiptId, currencyType, currencySpent, _1),
						boost::bind(&doNothingErrorHandler, _1));
				}
				catch (const RBX::base_exception&)
				{
				}
			}
		}
	}

	void MarketplaceService::processReceiptSuccessContinuation(shared_ptr<MarketplaceService> mk,
		std::string receiptId, int currencyType, int currencySpent, shared_ptr<const Reflection::Tuple> result)
	{
	STUB(0x7d0000d7);
}

	void MarketplaceService::promptThirdPartyPurchase(const shared_ptr<Instance> player, std::string thirdPartyProductId)
	{
	STUB(0x7d0000d6);
}

	void MarketplaceService::signalPromptThirdPartyPurchaseFinished(const shared_ptr<Instance> player, std::string productId, std::string receipt, const bool success)
	{
	STUB(0x7d0000d5);
}
    
    void MarketplaceService::promptNativePurchase(const shared_ptr<Instance> player, std::string nativeProductId)
    {
	STUB(0x7d0000d4);
}
    void MarketplaceService::signalPromptNativePurchaseFinished(const shared_ptr<Instance> player, std::string productId, const bool success)
    {
	STUB(0x7d0000d3);
}
    
    
    void MarketplaceService::getDeveloperProductsAsync(boost::function<void (shared_ptr<Instance>)> resumeFunction, boost::function<void (std::string)> errorFunction)
    {
	STUB(0x7d0000d2);
}

} // namespace RBX

// Ours only (not in the 2016 file)
namespace RBX {
void MarketplaceService::setProductInfoUrl(std::string arg1)
{
	STUB(0x7f000029);
}

void MarketplaceService::setPlayerOwnsAssetUrl(std::string arg1)
{
	STUB(0x7f00002a);
}
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<MarketplaceService::CurrencyType> EnumRegistrar<MarketplaceService::CurrencyType>::registrar(0);
template<> TypeRegistrar<MarketplaceService::CurrencyType> TypeRegistrar<MarketplaceService::CurrencyType>::registrar(0);
} }
