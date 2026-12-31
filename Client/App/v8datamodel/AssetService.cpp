/* AssetService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/AssetService.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/MarketplaceService.h"
//- #include "v8datamodel/HttpRbxApiService.h"
#include "Network/Players.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/HttpService.h"
//- #include "Util/RobloxGoogleAnalytics.h"
#include "Util/standardout.h"
#include "Util/LuaWebService.h"

#include "V8Xml/WebParser.h"
#include "Util/Http.h"

#include <boost/lexical_cast.hpp>
#include "reflection/enumconverter.h"
#include "rbx/make_shared.h"
#include "decomp.h"
#include "decomp.h"

// More descriptors read from the 2013 initializers
namespace RBX {
static Reflection::BoundYieldFuncDesc<AssetService, shared_ptr<const Reflection::ValueTable>(int)> func_GetPlacePermissions(&AssetService::getPlacePermissions, "GetPlacePermissions", "placeId", Security::None);
static Reflection::BoundYieldFuncDesc<AssetService, shared_ptr<const Reflection::ValueTable>(int, int)> func_GetAssetVersions(&AssetService::getAssetVersions, "GetAssetVersions", "placeId", "pageNum", 1, Security::None);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<AssetService, void(std::string)> func_SetPlaceAccessUrl(&AssetService::setPlaceAccessUrl, "SetPlaceAccessUrl", "accessUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<AssetService, void(std::string)> func_SetAssetRevertUrl(&AssetService::setAssetRevertUrl, "SetAssetRevertUrl", "revertUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<AssetService, void(std::string)> func_setAssetVersionsUrl(&AssetService::setAssetVersionsUrl, "SetAssetVersionsUrl", "versionsUrl", Security::LocalUser);
static Reflection::BoundYieldFuncDesc<AssetService, bool(int, int)> func_revertAsset(&AssetService::revertAsset, "RevertAsset", "placeId", "versionNumber", Security::None);
static Reflection::BoundYieldFuncDesc<AssetService, bool(int, RBX::AssetService::AccessType, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> func_updatePermissions(&AssetService::setPlacePermissions, "SetPlacePermissions", "placeId", "accessType", (RBX::AssetService::AccessType)2, "inviteList", boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>(), Security::None);
static Reflection::BoundYieldFuncDesc<AssetService, int(int)> func_getCreatorAssetID(&AssetService::getCreatorAssetID, "GetCreatorAssetID", "creationID", Security::None);
}




namespace RBX {
	const char* const sAssetService = "AssetService";







	namespace Reflection {
		// FUNCTION: PLAYER 0x00849670
// FUNCTION: STUDIO 0x009837e0
template<>
EnumDesc<AssetService::AccessType>::EnumDesc()
	: EnumDescriptor("AccessType", typeid(AssetService::AccessType))
{
	addPair(AssetService::ME, "Me");
	addPair(AssetService::FRIENDS, "Friends");
	addPair(AssetService::EVERYONE, "Everyone");
	addPair(AssetService::INVITEONLY, "InviteOnly");
}

		template<>
		AssetService::AccessType& Variant::convert<AssetService::AccessType>(void)
		{
			return genericConvert<AssetService::AccessType>();
		}
	}//namespace Reflection

	template<>
	bool StringConverter<AssetService::AccessType>::convertToValue(const std::string& text, AssetService::AccessType& value)
	{
		return Reflection::EnumDesc<AssetService::AccessType>::singleton().convertToValue(text.c_str(),value);
	}

	
	// FUNCTION: PLAYER 0x0084aa70
	// FUNCTION: STUDIO 0x00984ac0
	AssetService::AssetService()
		:placeAccessUrl("")
		,assetRevertUrl("")
		,assetVersionsUrl("")
	{
		setName(sAssetService);
	}
	

	void AssetService::setPlaceAccessUrl(std::string url)
	{
		placeAccessUrl = url; 
	}	

	void AssetService::setAssetRevertUrl(std::string url)
	{
		assetRevertUrl = url; 
	}

	void AssetService::setAssetVersionsUrl(std::string url)
	{
		assetVersionsUrl = url; 
	}


	std::string enumToString(AssetService::AccessType eType) 
	{
		switch(eType)
		{
		case AssetService::ME:
			return std::string("Me");
		case AssetService::FRIENDS:
			return std::string("Friends");
		case AssetService::EVERYONE:
			return std::string("Everyone");
		case AssetService::INVITEONLY:
			return std::string("InviteOnly");
		default:
			return std::string("Me");
		}
	}

	// FUNCTION: PLAYER 0x0084c290
	// FUNCTION: STUDIO 0x009862e0
	void AssetService::processServiceResults(std::string *result, const std::exception* httpException, boost::function<void(shared_ptr<const Reflection::ValueTable>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (!httpException)
		{
			if (!result || result->empty())
				errorFunction("Invalid response received");

			shared_ptr<Reflection::ValueTable> table(rbx::make_shared<Reflection::ValueTable>());

			std::stringstream stream;
			stream << *result;

			if (WebParser::parseWebJSONResponse(stream, table))
				resumeFunction(table);
			else
				errorFunction("AssetService error occurred");
		}
		else
		{
			errorFunction(RBX::format("Http exception occurred %s", httpException->what()));
		}
	}

	namespace {
		static void sendCreatePlaceStats()
		{
	STUB(0x7d000072);
}
		static void sendCreatePlaceInPlayerInventoryStats()
		{
	STUB(0x7d000071);
}
	} // namespace

	static void CreatePlaceSuccessHelper(weak_ptr<DataModel> dm, const std::string& response, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (shared_ptr<DataModel> sharedDM = dm.lock())
		{
			if (!response.empty())
			{
				int newPlaceID = 0;
				try 
				{
					newPlaceID = boost::lexical_cast<int>(response.c_str());
				} 
				catch (boost::bad_lexical_cast const& e) 
				{
					errorFunction( RBX::format("Game:CreatePlace response was not a valid placeId because %s",e.what()) );
					return;
				}

				if (newPlaceID > 0)
				{
					resumeFunction( newPlaceID );
				}
				else
				{
					errorFunction("Game:CreatePlace response was not a valid placeId because id <= 0");
				}
			}
			else
			{
				errorFunction("Game:CreatePlace had no valid response");
			}
		}
	}

	static void CreatePlaceErrorHelper(weak_ptr<DataModel> dm, const std::string& error, boost::function<void(std::string)> errorFunction)
	{
		if (shared_ptr<DataModel> sharedDM = dm.lock())
		{
			if (!error.empty())
			{
				errorFunction( RBX::format("Game:CreatePlace received and error: %s.",error.c_str()) );
			}
			else
			{
				errorFunction("Game:CreatePlace had no valid response in error helper.");
			}
		}
	}

	bool AssetService::checkCreatePlaceAccess(const std::string& placeName, int templatePlaceId, std::string& message)
	{
	STUB(0x7d000070);
	return bool();
}

	void AssetService::createPlaceAsync(std::string placeName, int templatePlaceId, std::string desc, 
		boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		std::string message;
		if(!checkCreatePlaceAccess(placeName, templatePlaceId, message))
		{
			errorFunction(message);
			return;
		}
		createPlaceAsyncInternal(true, placeName, templatePlaceId, desc, shared_ptr<Instance>(), resumeFunction, errorFunction);
	}

	void AssetService::createPlaceInPlayerInventoryAsync(shared_ptr<Instance> player, std::string placeName, int templatePlaceId, 
		std::string desc, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		std::string message;
		if(!checkCreatePlaceAccess(placeName, templatePlaceId, message))
		{
			errorFunction(message);
			return;
		}

		MarketplaceService* marketPlaceService = ServiceProvider::create<MarketplaceService>(this);
		marketPlaceService->launchClientLuaDialog("Do you allow game to create new place in your inventory?", "Yes", "No", player, 
			boost::bind(&AssetService::createPlaceAsyncInternal, this, _1, placeName, templatePlaceId, desc, _2, resumeFunction, errorFunction));
	}

	void AssetService::createPlaceAsyncInternal(bool check, std::string placeName, int templatePlaceId, std::string desc,
		shared_ptr<Instance> playerInstance, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
	STUB(0x7d00006f);
}

	namespace {
		static void sendSavePlaceStats()
		{
	STUB(0x7d00006e);
}
	} // namespace

	void AssetService::savePlaceAsync(boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
	STUB(0x7d00006d);
}

	void AssetService::getAssetVersions(int assetId, int pageNum, boost::function<void(shared_ptr<const Reflection::ValueTable>)> resumeFunction, boost::function<void(std::string)> errorFunction)		
	{
		Http http(RBX::format(assetVersionsUrl.c_str(), assetId, pageNum)); 
		http.get(boost::bind(&AssetService::processServiceResults, this, _1, _2, resumeFunction, errorFunction));
	}
	
	void AssetService::getPlacePermissions(int placeId, boost::function<void(shared_ptr<const Reflection::ValueTable>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		Http http(RBX::format(placeAccessUrl.c_str(), placeId));		
		http.get(boost::bind(&AssetService::processServiceResults, this, _1, _2, resumeFunction, errorFunction)); 	
	}

	void AssetService::httpPostHelper(std::string* response, std::exception* httpException, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if(!httpException)
		{				
			if(!response) 
				resumeFunction(false);
			if(*response=="") 
				resumeFunction(false);
			else
				resumeFunction(true); 
		}
		else
		{
			errorFunction(httpException->what());
		}
	}

	// FUNCTION: PLAYER 0x0084abf0
// FUNCTION: STUDIO 0x00984c40
void AssetService::revertAsset(int assetId, int versionNumber, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{		
		Http http(RBX::format(assetRevertUrl.c_str(), assetId, versionNumber));
		std::string in; 
		http.post(in, true,
			boost::bind(&AssetService::httpPostHelper, this, _1, _2, resumeFunction, errorFunction));		
	}

	// FUNCTION: PLAYER 0x0084aeb0
// FUNCTION: STUDIO 0x00984f00
void AssetService::setPlacePermissions(int placeId, AccessType type, shared_ptr<const Reflection::ValueArray> inviteList, 
		boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{			
		std::string url = placeAccessUrl; 		
		url = RBX::format(url.append("/update?").c_str(), placeId); 
		url = RBX::format(url.append("access=%s").c_str(), enumToString(type).c_str()); 		

		if(type == INVITEONLY && inviteList) 
		{		
			
			for(Reflection::ValueArray::const_iterator iter = inviteList->begin(); iter != inviteList->end(); ++iter)
			{
				std::stringstream convert;								
				convert << iter->get<std::string>();
				url.append("&players=").append(convert.str()); 
			}
		}
		Http http(url); 
		std::string in; 
		http.post(in, true,
			boost::bind(&AssetService::httpPostHelper, this, _1, _2, resumeFunction, errorFunction));		
	}

	void AssetService::getCreatorAssetIDSuccessHelper(std::string response, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{	
		if( response.length() == 0 )
		{
			resumeFunction(0);
			return;
		}

		int creatorID = 0;
		try 
		{
			creatorID = boost::lexical_cast<int>(response);
		} 
		catch( boost::bad_lexical_cast const& e)
		{
			errorFunction( RBX::format("AssetService:GetCreatorAssetID response could not convert to number because %s",e.what()) );
			return;
		}

		if(creatorID <= 0)
		{
			errorFunction("AssetService:GetCreatorAssetID response converted but is an invalid assetID");
			return;
		}

		resumeFunction(creatorID);
	}

	void AssetService::getCreatorAssetIDErrorHelper(std::string error, boost::function<void(std::string)> errorFunction)
	{
		if (error.length() == 0)
		{
			errorFunction("AssetService::GetCreatorAssetID did not get a response or an error.");
		}

		errorFunction(RBX::format("AssetService:GetCreatorAssetID error: %s", error.c_str()));
	}

	// STUB: PLAYER 0x0084b370
// STUB: STUDIO 0x009853c0
void AssetService::getCreatorAssetID(int creationID, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
	STUB(0x7d00000c);
}

	void AssetService::getGamePlacesAsync(boost::function<void(shared_ptr<Instance>) > resumeFunction, boost::function<void(std::string)> errorFunction)
	{
	STUB(0x7d000069);
}
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<AssetService::AccessType> EnumRegistrar<AssetService::AccessType>::registrar(0);
template<> TypeRegistrar<AssetService::AccessType> TypeRegistrar<AssetService::AccessType>::registrar(0);
} }
