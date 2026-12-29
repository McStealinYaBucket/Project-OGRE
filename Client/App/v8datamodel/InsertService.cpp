/* App/v8datamodel/InsertService.cpp -- October 2013. Setters, ctor, implicit dtor and onServiceProvider
   (its assert on the 2013 line 178) from the PLAYER bytes (0x007cfb40..0x007de310); the insert, asset-
   loading, web-request and reflection bodies are not written yet. Layout evidence in the header. */

#include "stdafx.h"

#include "V8DataModel/InsertService.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Workspace.h"
#include "security/SecurityContext.h"
#include "Network/Players.h"
#include <boost/bind.hpp>
#include "decomp.h"
#include "Util/AsyncHttpQueue.h"

#include "V8DataModel/TeleportService.h"
#include "FastLog.h"
#include "V8DataModel/ContentProvider.h"
#include "script/LuaSourceContainer.h"
#include "V8Kernel/Point.h"
#include "V8DataModel/value.h"
DYNAMIC_FASTFLAG(GASendInsertRequestFail)
DYNAMIC_FASTFLAG(GetLastestAssetVersionEnabled)
DYNAMIC_FASTFLAG(InfluxSendInsertRequestFail)
DYNAMIC_FASTFLAG(InsertServiceLoadModelErrorDoNotCreateEmpty)
DYNAMIC_FASTFLAG(InsertServiceLoadModelErrorNoLuaExceptionReturnNull)
DYNAMIC_FASTSTRING(AssetVersionsUrl)
FASTFLAG(AllowInsertFreeModels)
FASTFLAG(InsertUnderFolder)

DECOMP_SIZE_ASSERT(RBX::InsertService, 0x188);

namespace RBX {
	const char* const sInsertService = "InsertService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {

	// FUNCTION: PLAYER 0x007cfb40
	// FUNCTION: STUDIO 0x0086b520
	void InsertService::setTrustLevel(float value)
	{
		trustLevel = value;
	}

	// FUNCTION: PLAYER 0x007cfb60
	// FUNCTION: STUDIO 0x0086b540
	void InsertService::setFreeModelUrl(std::string value)
	{
		freeModelUrl = value;
	}

	// FUNCTION: PLAYER 0x007cfbb0
	// FUNCTION: STUDIO 0x0086b590
	void InsertService::setFreeDecalUrl(std::string value)
	{
		freeDecalUrl = value;
	}

	// FUNCTION: PLAYER 0x007cfc00
	// FUNCTION: STUDIO 0x0086b5e0
	void InsertService::setBaseSetsUrl(std::string value)
	{
		baseSetsUrl = value;
	}

	// FUNCTION: PLAYER 0x007cfc50
	// FUNCTION: STUDIO 0x0086b630
	void InsertService::setUserSetsUrl(std::string value)
	{
		userSetsUrl = value;
	}

	// FUNCTION: PLAYER 0x007cfca0
	// FUNCTION: STUDIO 0x0086b680
	void InsertService::setCollectionUrl(std::string value)
	{
		collectionUrl = value;
	}

	// FUNCTION: PLAYER 0x007cfcf0
	// FUNCTION: STUDIO 0x0086b6d0
	void InsertService::setAssetUrl(std::string value)
	{
		assetUrl = value;
	}

	// FUNCTION: PLAYER 0x007cfd40
	// FUNCTION: STUDIO 0x0086b720
	void InsertService::setAssetVersionUrl(std::string value)
	{
		assetVersionUrl = value;
	}

	// 2013 passes two bools to publicInsertRaw and requires permission 2 (2016: Plugin).
	// STUB: PLAYER 0x007d6a20
	void InsertService::insert(shared_ptr<Instance> instance)
	{
		if (DataModel* dataModel = (DataModel*)getParent())
		{
			if (!instance)
				throw std::runtime_error("instance must be non-nil");

			if (instance->getRobloxLocked())
				RBX::Security::Context::current().requirePermission((RBX::Security::Permissions)2, "Roblox locked in InsertService:Insert()");

			Instances instances;
			instances.push_back(instance);

			std::vector<weak_ptr<PartInstance> > parts;
			dataModel->getWorkspace()->publicInsertRaw(instances, dataModel->getWorkspace(), parts, true, true);
		}
	}

	// 2013: no holder Folder; the service itself is made non-archivable, then loadCount is cleared.
	// FUNCTION: PLAYER 0x007db980
	// FUNCTION: STUDIO 0x008775b0
	InsertService::InsertService()
		: trustLevel(0.5f)
	{
		setName(sInsertService);
		Instance::propArchivable.setValue(this, false);
		loadCount = 0;
	}


	// The three backend handlers fire the remote insert events; their bodies wait on the
	// InsertService reflection block (RemoteEventDesc statics, e.g. 0x00e0fd3c).
	// STUB: PLAYER 0x007ddf70
	// STUB: STUDIO 0x00879ba0
	void InsertService::backendInsertRequested(std::string key, ContentId contentId)
	{
		STUB(0x007ddf70);
	}

	// STUB: PLAYER 0x007de070
	// STUB: STUDIO 0x00879ca0
	void InsertService::backendInsertAssetVersionRequested(std::string key, int assetVersionId, int userId)
	{
		STUB(0x007de070);
	}

	// STUB: PLAYER 0x007de1c0
	// STUB: STUDIO 0x00879df0
	void InsertService::backendInsertAssetRequested(std::string key, int assetId, int userId)
	{
		STUB(0x007de1c0);
	}











	// Only the backend (server) listens for insert requests. Instance::onServiceProvider is empty
	// and inline, so Super adds no call.
	// FUNCTION: PLAYER 0x007de310
	// FUNCTION: STUDIO 0x00879f40
	void InsertService::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
	{
		if (oldProvider && Network::Players::backendProcessing(oldProvider))
		{
			RBXASSERT(backendInsertConnection.connected());
			backendInsertConnection.disconnect();
			backendInsertAssetConnection.disconnect();
			backendInsertAssetVersionConnection.disconnect();
		}

		Super::onServiceProvider(oldProvider, newProvider);

		if (newProvider && Network::Players::backendProcessing(newProvider))
		{
			backendInsertConnection = insertRequestSignal.connect(boost::bind(&InsertService::backendInsertRequested, this, _1, _2));
			backendInsertAssetConnection = insertRequestAssetSignal.connect(boost::bind(&InsertService::backendInsertAssetRequested, this, _1, _2, _3));
			backendInsertAssetVersionConnection = insertRequestAssetVersionSignal.connect(boost::bind(&InsertService::backendInsertAssetVersionRequested, this, _1, _2, _3));
		}
	}

} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/ContentId.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetBaseCategoryUrl(&InsertService::setBaseCategoryUrl, "SetBaseCategoryUrl", "baseSetsUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetUserCategoryUrl(&InsertService::setUserCategoryUrl, "SetUserCategoryUrl", "userSetsUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(float)> func_SetTrustLevel(&InsertService::setTrustLevel_reflected, "SetTrustLevel", "trustLevel", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetBaseSetUrl(&InsertService::setBaseSetsUrl_reflected, "SetBaseSetsUrl", "baseSetsUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetUserSetUrl(&InsertService::setUserSetsUrl_reflected, "SetUserSetsUrl", "userSetsUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetFreeModelSetUrl(&InsertService::setFreeModelUrl_reflected, "SetFreeModelUrl", "freeModelUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetFreeDecalSetUrl(&InsertService::setFreeDecalUrl_reflected, "SetFreeDecalUrl", "freeDecalUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetCollectionUrl(&InsertService::setCollectionUrl_reflected, "SetCollectionUrl", "collectionUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetAssetUrl(&InsertService::setAssetUrl_reflected, "SetAssetUrl", "assetUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(std::string)> func_SetAssetVersionUrl(&InsertService::setAssetVersionUrl_reflected, "SetAssetVersionUrl", "assetVersionUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<InsertService, void(int)> func_ApproveAssetId(&InsertService::backendApproveAssetId, "ApproveAssetId", "assetId", Security::None);
static Reflection::BoundFuncDesc<InsertService, void(int)> func_ApproveAssetVersionId(&InsertService::backendApproveAssetVersionId, "ApproveAssetVersionId", "assetVersionId", Security::None);
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>(std::string, int)> func_GetFreeModels(&InsertService::getFreeModels, "GetFreeModels", "searchText", "pageNum", Security::None);
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>(std::string, int)> func_GetFreeDecals(&InsertService::getFreeDecals, "GetFreeDecals", "searchText", "pageNum", Security::None);
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>()> func_GetDefaultSets(&InsertService::getBaseSets, "GetBaseSets", Security::None);
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>(int)> func_GetUserSets(&InsertService::getUserSets, "GetUserSets", "userId", Security::None);
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>()> func_GetDefaultCategories(&InsertService::getBaseCategories, "GetBaseCategories", Security::None, Reflection::Descriptor::Attributes::deprecated(func_GetDefaultSets));
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>(int)> func_GetUserCategories(&InsertService::getUserCategories, "GetUserCategories", "userId", Security::None, Reflection::Descriptor::Attributes::deprecated(func_GetUserSets));
static Reflection::BoundFuncDesc<InsertService, void(bool, bool)> func_SetAdvancedResults(&InsertService::setAdvancedResults, "SetAdvancedResults", "enable", "user", false, Security::LocalUser);
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>(int)> func_GetCollectionObjects(&InsertService::getCollection, "GetCollection", "categoryId", Security::None);
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<RBX::Instance>(int)> func_LoadAsset(&InsertService::loadAsset, "LoadAsset", "assetId", Security::None);
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<RBX::Instance>(int)> func_LoadAssetDep(&InsertService::loadAsset_2013, "loadAsset", "assetId", Security::None, Reflection::Descriptor::Attributes::deprecated(func_LoadAsset));
static Reflection::BoundYieldFuncDesc<InsertService, boost::shared_ptr<RBX::Instance>(int)> func_LoadAssetVersion(&InsertService::loadAssetVersion, "LoadAssetVersion", "assetVersionId", Security::None);
static Reflection::BoundFuncDesc<InsertService, void(boost::shared_ptr<RBX::Instance>)> func_Insert(&InsertService::insert_reflected, "Insert", "instance", Security::None);

void InsertService::setBaseCategoryUrl(std::string arg1)
{
	STUB(0x7f0000a7);
}

void InsertService::setUserCategoryUrl(std::string arg1)
{
	STUB(0x7f0000a8);
}

void InsertService::setTrustLevel_reflected(float arg1)
{
	STUB(0x7f0000a9);
}

void InsertService::setBaseSetsUrl_reflected(std::string arg1)
{
	STUB(0x7f0000aa);
}

void InsertService::setUserSetsUrl_reflected(std::string arg1)
{
	STUB(0x7f0000ab);
}

void InsertService::setFreeModelUrl_reflected(std::string arg1)
{
	STUB(0x7f0000ac);
}

void InsertService::setFreeDecalUrl_reflected(std::string arg1)
{
	STUB(0x7f0000ad);
}

void InsertService::setCollectionUrl_reflected(std::string arg1)
{
	STUB(0x7f0000ae);
}

void InsertService::setAssetUrl_reflected(std::string arg1)
{
	STUB(0x7f0000af);
}

void InsertService::setAssetVersionUrl_reflected(std::string arg1)
{
	STUB(0x7f0000b0);
}

void InsertService::backendApproveAssetId(int arg1)
{
	STUB(0x7f0000b1);
}

void InsertService::backendApproveAssetVersionId(int arg1)
{
	STUB(0x7f0000b2);
}

// FUNCTION: PLAYER 0x007d9a90
// FUNCTION: STUDIO 0x00875830
void InsertService::getFreeModels(std::string arg1, int arg2, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (freeModelUrl.empty())
		errorFunction("No freeModelUrl set");
	else
		dispatchRequest(RBX::format(freeModelUrl.c_str(), arg1.c_str(), arg2, 21), resumeFunction, errorFunction);
}

// STUB: PLAYER 0x007d9cd0
// STUB: STUDIO 0x00875a70
void InsertService::getFreeDecals(std::string arg1, int arg2, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (freeDecalUrl.empty())
		errorFunction("No freeDecalUrl set");
	else
		dispatchRequest(RBX::format(freeDecalUrl.c_str(), arg1.c_str(), arg2, 21), resumeFunction, errorFunction);
}

// FUNCTION: PLAYER 0x007d9f10
// FUNCTION: STUDIO 0x00875cb0
void InsertService::getBaseSets(boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (baseSetsUrl.empty())
		errorFunction("No baseSetsUrl set");
	else
		dispatchRequest(baseSetsUrl, resumeFunction, errorFunction);
}

// FUNCTION: PLAYER 0x007da0b0
// FUNCTION: STUDIO 0x00875e50
void InsertService::getUserSets(int arg1, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (userSetsUrl.empty())
		errorFunction("No userSetsUrl set");
	else
		dispatchRequest(RBX::format(userSetsUrl.c_str(), arg1), resumeFunction, errorFunction);
}

void InsertService::getBaseCategories(boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7f0000b5);
}

void InsertService::getUserCategories(int arg1, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7f0000b6);
}

void InsertService::setAdvancedResults(bool arg1, bool arg2)
{
	STUB(0x7f0000b7);
}

// FUNCTION: PLAYER 0x007da2c0
// FUNCTION: STUDIO 0x00876060
void InsertService::getCollection(int arg1, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (collectionUrl.empty())
		errorFunction("No collectionUrl set");
	else
		dispatchRequest(RBX::format(collectionUrl.c_str(), arg1), resumeFunction, errorFunction);
}

void InsertService::loadAsset(int id, boost::function<void(boost::shared_ptr<RBX::Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7e00014c);
}

void InsertService::loadAsset_2013(int arg1, boost::function<void(boost::shared_ptr<RBX::Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7f0000b8);
}

// FUNCTION: PLAYER 0x007d7db0
// FUNCTION: STUDIO 0x00873860
void InsertService::loadAssetVersion(int id, boost::function<void(boost::shared_ptr<RBX::Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	privateLoadAsset(id, true, resumeFunction, errorFunction);
}

// STUB: STUDIO 0x008724d0
void InsertService::insert_reflected(boost::shared_ptr<RBX::Instance> arg1)
{
	insert(arg1);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::RemoteEventDesc<InsertService, void (std::string, RBX::ContentId)> event_InsertRequest(&InsertService::insertRequestSignal, "InsertRequest", "key", "contentId", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<InsertService, void (std::string, int, int)> event_InsertRequestAsset(&InsertService::insertRequestAssetSignal, "InsertRequestAsset", "key", "assetId", "userId", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<InsertService, void (std::string, int, int)> event_InsertRequestAssetVersion(&InsertService::insertRequestAssetVersionSignal, "InsertRequestAssetVersion", "key", "assetVersionId", "userId", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<InsertService, void (std::string, boost::shared_ptr<RBX::Instance>)> event_InsertReady(&InsertService::insertReadySignal, "InsertReady", "key", "instance", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<InsertService, void (std::string, std::string)> event_InsertError(&InsertService::insertErrorSignal, "InsertError", "key", "message", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);

}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ModelInstance.h"

#include "V8DataModel/RootInstance.h"
#include "Util/LuaWebService.h"
#include "V8Xml/WebParser.h"
#include "V8DataModel/Script.h"
#include "Tool/DragUtilities.h"



#include "Util/RobloxGoogleAnalytics.h"
#include <sstream>
#include "decomp.h"
namespace RBX {
// STUB: PLAYER 0x007d98d0
// STUB: STUDIO 0x00875670
void InsertService::dispatchRequest(const std::string& url, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	try
	{
		if (LuaWebService* webService = ServiceProvider::create<LuaWebService>(this))
			webService->asyncRequest(url, 50.0f, resumeFunction, errorFunction);
		else
			errorFunction("Shutting down");
	}
	catch (...)
	{
		errorFunction("Error during dispatch");
	}
}

void InsertService::insertResultsReady(std::string key, shared_ptr<Instance> container)
{
	boost::function<void(shared_ptr<Instance>)> resumeFunction = NULL;


	{
		boost::recursive_mutex::scoped_lock lock(callbackSync);
		CallbackLibrary::iterator iter = callbackLibrary.find(key);
		if(iter != callbackLibrary.end()){
			resumeFunction = iter->second.resumeFunction;
			callbackLibrary.erase(iter);
		}
	}
	if(resumeFunction){
		resumeFunction(container);
	}
}

void InsertService::insertResultsError(std::string key, std::string message)
{
	boost::function<void(std::string)> errorFunction = NULL;
	{
		boost::recursive_mutex::scoped_lock lock(callbackSync);
		CallbackLibrary::iterator iter = callbackLibrary.find(key);
		if(iter != callbackLibrary.end()){
			errorFunction = iter->second.errorFunction;
			callbackLibrary.erase(iter);
		}
	}
	if(errorFunction){
		errorFunction(message);
	}
}

void InsertService::getLatestAssetVersionSuccess(std::string result, boost::function<void(int)> resumeFunction,			
									  boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d0001d2);
}

void InsertService::getLatestAssetVersionError(std::string error, boost::function<void(std::string)> errorFunction)
{
	errorFunction( RBX::format("InsertService getLatestAssetVersion : Request Failed because %s", error.c_str()) );
}

void InsertService::getLatestAssetVersion(int id, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d0001d1);
}

// STUB: PLAYER 0x007d7220
// STUB: STUDIO 0x00872cd0
void InsertService::privateLoadAsset(int id, bool isAssetVersion, boost::function<void(shared_ptr<Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d0001d0);
}

void InsertService::internalDelete(shared_ptr<Instance> instance)
{
	STUB(0x7d0001cf);
}

//Runs in a write task
//- void InsertService::backendInsertReady(std::string key, shared_ptr<Instance> pseudoRoot, AsyncHttpQueue::RequestResult requestResult, shared_ptr<std::exception> requestError)
//- {
//- STUB(0x7d0001ce);
//- }

//- void InsertService::BackendInsertReadyHelper(weak_ptr<InsertService> insertService, std::string key, shared_ptr<Instance> pseudoRoot, AsyncHttpQueue::RequestResult requestResult, shared_ptr<std::exception> requestError)
//- {
//- STUB(0x7d0001cd);
//- }

//- void InsertService::RemoteInsertItemsLoadedHelper(
//- weak_ptr<InsertService> insertService,
//- weak_ptr<ContentProvider> cp,
//- AsyncHttpQueue::RequestResult requestResult,
//- shared_ptr<Instances> instances,
//- shared_ptr<std::exception> requestError,
//- boost::function<void(shared_ptr<Instance>, AsyncHttpQueue::RequestResult, shared_ptr<std::exception>)> resultFunction)
//- {
//- STUB(0x7d0001cc);
//- }

//- void InsertService::remoteInsertItemsLoaded(
//- weak_ptr<ContentProvider> weakCp,
//- AsyncHttpQueue::RequestResult requestResult,
//- shared_ptr<Instances> instances,
//- shared_ptr<std::exception> requestError,
//- boost::function<void(shared_ptr<Instance>, AsyncHttpQueue::RequestResult requestResult, shared_ptr<std::exception>)> resultFunction)
//- {
//- STUB(0x7d0001cb);
//- }

// add URL parameters that help govern security around inserts
void InsertService::populateExtraInsertUrlParams(std::stringstream& url, bool clientInsert)
{
	STUB(0x7d0001ca);
}

//- void InsertService::safeInsert(
//- ContentId asset,
//- bool clientInsert,
//- boost::function<void(shared_ptr<Instance>, AsyncHttpQueue::RequestResult, shared_ptr<std::exception>)> callback)
//- {
//- STUB(0x7d0001c9);
//- }

std::string InsertService::addBaseUrl(const std::string& urlPiece)
{
	{
		return ::trim_trailing_slashes(ServiceProvider::find<ContentProvider>(this)->getBaseUrl()) + urlPiece;
	}
}

std::string InsertService::addBaseUrlAndId(const std::string& urlPiece, int id)
{
	std::ostringstream s;
	s << addBaseUrl(urlPiece) << id;
	return s.str();
}

std::string InsertService::addBaseUrlAndQuery(const std::string& urlPiece, const std::string& query, int page)
{
	std::ostringstream s;
	s << addBaseUrl(urlPiece) << query << "&pg=" << page;
	return s.str();
}

void InsertService::setAllowInsertFreeModels(bool value)
{
	STUB(0x7d0001f0);
}
}
// --- end of 2016 members ---
