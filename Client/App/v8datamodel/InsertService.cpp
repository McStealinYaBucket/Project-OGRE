/* App/v8datamodel/InsertService.cpp -- October 2013. Setters, ctor, implicit dtor and onServiceProvider
   (its assert on the 2013 line 178) from the PLAYER bytes (0x007cfb40..0x007de310); the insert, asset-
   loading, web-request and reflection bodies are not written yet. Layout evidence in the header. */

#include "stdafx.h"

#include "V8DataModel/InsertService.h"
#include "V8DataModel/DataModel.h"
#include "reflection/Event.h"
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
#include "Network/Player.h"
#include <sstream>
#include "V8DataModel/ModelInstance.h"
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
	// STUB: STUDIO 0x008724d0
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


static Reflection::RemoteEventDesc<InsertService, void (std::string, RBX::ContentId)> event_InsertRequest(&InsertService::insertRequestSignal, "InsertRequest", "key", "contentId", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<InsertService, void (std::string, int, int)> event_InsertRequestAsset(&InsertService::insertRequestAssetSignal, "InsertRequestAsset", "key", "assetId", "userId", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<InsertService, void (std::string, int, int)> event_InsertRequestAssetVersion(&InsertService::insertRequestAssetVersionSignal, "InsertRequestAssetVersion", "key", "assetVersionId", "userId", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<InsertService, void (std::string, boost::shared_ptr<RBX::Instance>)> event_InsertReady(&InsertService::insertReadySignal, "InsertReady", "key", "instance", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<InsertService, void (std::string, std::string)> event_InsertError(&InsertService::insertErrorSignal, "InsertError", "key", "message", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);

	__declspec(noinline) void InsertService::safeInsert(ContentId asset, boost::function<void(shared_ptr<Instance>)> callback)
	{
		STUB(0x00879950);
	}

	// FUNCTION: PLAYER 0x007d7650
	// FUNCTION: STUDIO 0x00873100
	void InsertService::backendInsertReady(std::string key, shared_ptr<Instance> container)
	{
		try
		{
			container->setParent(this);
		}
		catch (...)
		{
			container = Creatable<Instance>::create<ModelInstance>();
			container->setParent(this);
		}
		event_InsertReady.fireAndReplicateEvent(this, key, container);
	}

	// FUNCTION: PLAYER 0x007d7780
	// FUNCTION: STUDIO 0x00873230
	void InsertService::backendInsertReadyHelper(boost::weak_ptr<InsertService> weakSelf, std::string key, shared_ptr<Instance> container)
	{
		if (shared_ptr<InsertService> self = weakSelf.lock())
			self->backendInsertReady(key, container);
	}

	// STUB: PLAYER 0x007ddf70
	// FUNCTION: STUDIO 0x00879ba0
	void InsertService::backendInsertRequested(std::string key, ContentId contentId)
	{
		safeInsert(contentId, boost::bind(&InsertService::backendInsertReadyHelper, weak_from(this), key, _1));
	}

	// FUNCTION: PLAYER 0x007de070
	// FUNCTION: STUDIO 0x00879ca0
	void InsertService::backendInsertAssetVersionRequested(std::string key, int assetVersionId, int userId)
	{
		if (assetVersionUrl.size() == 0)
			event_InsertError.fireAndReplicateEvent(this, key, "No assetVersionUrl set");
		else
		{
			ContentId contentId(RBX::format(assetVersionUrl.c_str(), assetVersionId));
			backendInsertRequested(key, contentId);
		}
	}

	// FUNCTION: PLAYER 0x007de1c0
	// FUNCTION: STUDIO 0x00879df0
	void InsertService::backendInsertAssetRequested(std::string key, int assetId, int userId)
	{
		if (assetUrl.size() == 0)
			event_InsertError.fireAndReplicateEvent(this, key, "No assetUrl set");
		else
		{
			ContentId contentId(RBX::format(assetUrl.c_str(), assetId));
			backendInsertRequested(key, contentId);
		}
	}

	// Only the backend (server) listens for insert requests. Instance::onServiceProvider is empty
	// and inline, so Super adds no call.
	// STUB: PLAYER 0x007de310
	// STUB: STUDIO 0x00879f40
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
static Reflection::BoundFuncDesc<InsertService, void(boost::shared_ptr<RBX::Instance>)> func_Insert(&InsertService::insert, "Insert", "instance", Security::None);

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

}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {

}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8DataModel/PartInstance.h"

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
	std::stringstream stream;

	int userId = -1;
	if (Network::Player* player = Network::Players::findLocalPlayer(this))
	{
		userId = player->getUserID();
		stream << userId << '+';
	}
	stream << id << '+' << loadCount++;
	std::string key = stream.str();

	{
		boost::recursive_mutex::scoped_lock lock(callbackSync);
		callbackLibrary[key].resumeFunction = resumeFunction;
		callbackLibrary[key].errorFunction = errorFunction;
	}

	if (!frontendInsertReadyConnection.connected())
	{
		frontendInsertReadyConnection = insertReadySignal.connect(boost::bind(&InsertService::insertResultsReady, this, _1, _2));
		frontendInsertErrorConnection = insertErrorSignal.connect(boost::bind(&InsertService::insertResultsError, this, _1, _2));
	}

	if (Network::Players::frontendProcessing(this) && !Network::Players::backendProcessing(this))
	{
		if (isAssetVersion)
			event_InsertRequestAssetVersion.replicateEvent(this, key, id, userId);
		else
			event_InsertRequestAsset.replicateEvent(this, key, id, userId);
	}
	else if (isAssetVersion)
	{
		if (assetVersionUrl.size() == 0)
			errorFunction("No assetVersionUrl set");
		else
			event_InsertRequestAssetVersion.fireAndReplicateEvent(this, key, id, userId);
	}
	else
	{
		if (assetUrl.size() == 0)
			errorFunction("No assetUrl set");
		else
			event_InsertRequestAsset.fireAndReplicateEvent(this, key, id, userId);
	}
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

// Template bodies this object emits that are the 2013 instructions (compared one by one, operands masked).

// TEMPLATE: STUDIO 0x00516c90
// ??0?$storage2@V?$value@V?$weak_ptr@VInsertService@RBX@@@boost@@@_bi@boost@@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@@_bi@boost@@QAE@V?$value@V?$weak_ptr@VInsertService@RBX@@@boost@@@12@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@12@@Z

// TEMPLATE: PLAYER 0x0058aeb0
// TEMPLATE: STUDIO 0x0062f520
// ??_G_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@std@@QAEPAXI@Z

// TEMPLATE: STUDIO 0x007c7a20
// ??0?$BoundYieldFuncDesc@VInsertService@RBX@@$$A6A?AV?$shared_ptr@$$CBV?$vector@VVariant@Reflection@RBX@@V?$allocator@VVariant@Reflection@RBX@@@std@@@std@@@boost@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@H@ZV34@$01@Reflection@RBX@@QAE@P8InsertService@2@AEXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@HV?$function@$$A6AXV?$shared_ptr@$$CBV?$vector@VVariant@Reflection@RBX@@V?$allocator@VVariant@Reflection@RBX@@@std@@@std@@@boost@@@Z@boost@@V?$function@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z@7@@ZPBD44W4Permissions@Security@2@UAttributes@Descriptor@12@@Z

// TEMPLATE: STUDIO 0x007d4880
// ??0?$YieldFuncDesc@VInsertService@RBX@@@Reflection@RBX@@IAE@PBDW4Permissions@Security@2@UAttributes@Descriptor@12@@Z

// TEMPLATE: PLAYER 0x007d0060
// TEMPLATE: STUDIO 0x0086ba20
// ?_Dec@const_iterator@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@std@@QAEXXZ

// TEMPLATE: PLAYER 0x007d0890
// TEMPLATE: STUDIO 0x0086c2c0
// ??R?$mf2@XVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@_mfi@boost@@QBEXPAVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@2@@Z

// TEMPLATE: PLAYER 0x007d0970
// TEMPLATE: STUDIO 0x0086c3a0
// ??R?$mf2@XVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V34@@_mfi@boost@@QBEXPAVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@1@Z

// TEMPLATE: PLAYER 0x007d0a90
// TEMPLATE: STUDIO 0x0086c4c0
// ??$?RV?$mf2@XVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@_mfi@boost@@V?$list2@AAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAV?$shared_ptr@VInstance@RBX@@@boost@@@_bi@2@@?$list3@V?$value@PAVInsertService@RBX@@@_bi@boost@@U?$arg@$00@3@U?$arg@$01@3@@_bi@boost@@QAEXV?$type@X@12@AAV?$mf2@XVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@_mfi@2@AAV?$list2@AAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAV?$shared_ptr@VInstance@RBX@@@boost@@@12@H@Z

// TEMPLATE: PLAYER 0x007d0b20
// TEMPLATE: STUDIO 0x0086c550
// ??$?RV?$mf2@XVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V34@@_mfi@boost@@V?$list2@AAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAV12@@_bi@2@@?$list3@V?$value@PAVInsertService@RBX@@@_bi@boost@@U?$arg@$00@3@U?$arg@$01@3@@_bi@boost@@QAEXV?$type@X@12@AAV?$mf2@XVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V34@@_mfi@2@AAV?$list2@AAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAV12@@12@H@Z

// TEMPLATE: PLAYER 0x007d0ed0
// TEMPLATE: STUDIO 0x0086ca30
// ??0?$storage3@V?$value@V?$weak_ptr@VInsertService@RBX@@@boost@@@_bi@boost@@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@U?$arg@$00@3@@_bi@boost@@QAE@V?$value@V?$weak_ptr@VInsertService@RBX@@@boost@@@12@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@12@U?$arg@$00@2@@Z

// TEMPLATE: PLAYER 0x007d1d20
// TEMPLATE: STUDIO 0x0086d880
// ?call@?$callable@Vslot@?$signal@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@Z@signals@rbx@@V?$bind_t@XV?$mf2@XVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@_mfi@boost@@V?$list3@V?$value@PAVInsertService@RBX@@@_bi@boost@@U?$arg@$00@3@U?$arg@$01@3@@_bi@3@@_bi@boost@@$01$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@7@@Z@rbx@@UAEXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@Z

// TEMPLATE: PLAYER 0x007d1dd0
// TEMPLATE: STUDIO 0x0086d930
// ?call@?$callable@Vslot@?$signal@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@Z@signals@rbx@@V?$bind_t@XV?$mf2@XVInsertService@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V34@@_mfi@boost@@V?$list3@V?$value@PAVInsertService@RBX@@@_bi@boost@@U?$arg@$00@3@U?$arg@$01@3@@_bi@3@@_bi@boost@@$01$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@Z@rbx@@UAEXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@Z

// TEMPLATE: PLAYER 0x007d1f70
// TEMPLATE: STUDIO 0x0086dac0
// ?_Buynode@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@std@@IAEPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@2@PAU342@00ABU?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@2@D@Z

// TEMPLATE: PLAYER 0x007d2700
// TEMPLATE: STUDIO 0x0086e0f0
// ?_Insert@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@std@@IAE?AViterator@12@_NPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@2@ABU?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@2@@Z

// TEMPLATE: PLAYER 0x007d2990
// TEMPLATE: STUDIO 0x0086e380
// ??$bind@XV?$weak_ptr@VInsertService@RBX@@@boost@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@2@V12@V34@U?$arg@$00@2@@boost@@YA?AV?$bind_t@XP6AXV?$weak_ptr@VInsertService@RBX@@@boost@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@2@@ZV?$list3@V?$value@V?$weak_ptr@VInsertService@RBX@@@boost@@@_bi@boost@@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@U?$arg@$00@3@@_bi@2@@_bi@0@P6AXV?$weak_ptr@VInsertService@RBX@@@0@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@0@@Z01U?$arg@$00@0@@Z

// TEMPLATE: PLAYER 0x007d3700
// TEMPLATE: STUDIO 0x0086f0f0
// ?insert@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@std@@QAE?AU?$pair@Viterator@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@std@@_N@2@ABU?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@2@@Z

// TEMPLATE: PLAYER 0x007d4730
// TEMPLATE: STUDIO 0x008700d0
// ?insert@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@$0A@@std@@@std@@QAE?AViterator@12@Vconst_iterator@12@ABU?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@2@@Z

// TEMPLATE: PLAYER 0x007d5550
// TEMPLATE: STUDIO 0x00870ef0
// ??A?$map@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCallback@InsertService@RBX@@@std@@@2@@std@@QAEAAUCallback@InsertService@RBX@@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

// TEMPLATE: PLAYER 0x007d5710
// TEMPLATE: STUDIO 0x008711c0
// ?replicateEvent@?$RemoteEventDescImpl@$01VInsertService@RBX@@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@ZV?$remote_signal@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@Z@rbx@@@Reflection@RBX@@QAEXPAVDescribedBase@23@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@Z

// TEMPLATE: PLAYER 0x007d5850
// TEMPLATE: STUDIO 0x00871300
// ?fireEvent@?$EventDescImpl@$01VInsertService@RBX@@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@ZV?$remote_signal@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@Z@rbx@@PQ12@V78@@Reflection@RBX@@QBEXPAVInsertService@3@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@Z

// TEMPLATE: PLAYER 0x007d5930
// TEMPLATE: STUDIO 0x008713e0
// ?replicateEvent@?$RemoteEventDescImpl@$01VInsertService@RBX@@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@ZV?$remote_signal@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@Z@rbx@@@Reflection@RBX@@QAEXPAVDescribedBase@23@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@1@Z

// TEMPLATE: PLAYER 0x007d5a40
// TEMPLATE: STUDIO 0x008714f0
// ?fireEvent@?$EventDescImpl@$01VInsertService@RBX@@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@ZV?$remote_signal@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@Z@rbx@@PQ12@V56@@Reflection@RBX@@QBEXPAVInsertService@3@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@1@Z

// TEMPLATE: PLAYER 0x007d6b60
// TEMPLATE: STUDIO 0x00872610
// ?fireAndReplicateEvent@?$RemoteEventDescImpl@$01VInsertService@RBX@@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@ZV?$remote_signal@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@Z@rbx@@@Reflection@RBX@@QAEXPAVInsertService@3@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VInstance@RBX@@@boost@@@Z

// TEMPLATE: PLAYER 0x007d6ca0
// TEMPLATE: STUDIO 0x00872750
// ?fireAndReplicateEvent@?$RemoteEventDescImpl@$01VInsertService@RBX@@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@ZV?$remote_signal@$$A6AXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@Z@rbx@@@Reflection@RBX@@QAEXPAVInsertService@3@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@1@Z
