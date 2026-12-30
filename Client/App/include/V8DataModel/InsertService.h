/* V8DataModel/InsertService.h -- October 2013.
   2013 layout from the PLAYER bytes: ctor 0x007db980 (STUDIO 0x008775b0), implicit dtor 0x007dbbf0,
   `new 0x188` in FactoryProduct<InsertService>::Creator::create 0x00565c70, the eight setters
   0x007cfb40..0x007cfd40 (their member offsets) and onServiceProvider 0x007de310 (which connection
   takes which signal). The class is Described<InsertService, sInsertService,
   FactoryProduct<InsertService, Instance, sInsertService, Instance>, 3 (INTERNAL), 0> (mangled name
   of classDescriptor 0x0078a0f0, out-of-line Described ctor 0x007d8030), plus Service at 0x60.
   Signal signatures from iOS 10-29 (EventDesc/RemoteEventDesc<InsertService, ...>); the Callback
   map from iOS std::map<std::string, InsertService::Callback>::operator[]; the url members from
   iOS setFreeModelUrl/... (2016 keeps the setters but drops the members).
   Where 2013 disagrees with 2016: INTERNAL, not PERSISTENT_HIDDEN; seven url strings and a
   trustLevel float; no internalDeleteSignal, backendInternalDeleteConnection, holder or
   allowInsertFreeModels (the object ends at 0x188 with loadCount). */

#pragma once

#include "V8Tree/Instance.h"
#include "decomp.h"
#include "V8Tree/Service.h"
#include "Util/ContentId.h"
#include "rbx/signal.h"
#include "rbx/atomic.h"
#include "boost/thread/recursive_mutex.hpp"
#include <map>
#include "reflection/Type.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	extern const char* const sInsertService;

	// SIZE 0x188
	class InsertService
		: public DescribedCreatable<InsertService, Instance, sInsertService, Reflection::ClassDescriptor::INTERNAL>
		, public Service	// 0x60 (isPublic, ctor stores 1)
	{
		typedef DescribedCreatable<InsertService, Instance, sInsertService, Reflection::ClassDescriptor::INTERNAL> Super;

	public:
		InsertService();

		// SYNTHETIC: PLAYER 0x007dbbf0
		// SYNTHETIC: STUDIO 0x00877820
		// RBX::InsertService::~InsertService

		// SYNTHETIC: PLAYER 0x007dbe40
		// SYNTHETIC: STUDIO 0x00877a70
		// RBX::InsertService::`scalar deleting destructor'

		rbx::remote_signal<void(std::string, ContentId)> insertRequestSignal;				// 0x64
		rbx::remote_signal<void(std::string, int, int)> insertRequestAssetSignal;			// 0x6c
		rbx::remote_signal<void(std::string, int, int)> insertRequestAssetVersionSignal;	// 0x74
		rbx::remote_signal<void(std::string, shared_ptr<Instance>)> insertReadySignal;		// 0x7c
		rbx::remote_signal<void(std::string, std::string)> insertErrorSignal;				// 0x84

		void insert(shared_ptr<Instance> instance);

		void setTrustLevel(float value);
		void setFreeModelUrl(std::string value);
		void setFreeDecalUrl(std::string value);
		void setBaseSetsUrl(std::string value);
		void setUserSetsUrl(std::string value);
		void setCollectionUrl(std::string value);
		void setAssetUrl(std::string value);
		void setAssetVersionUrl(std::string value);

	private:
		std::string freeModelUrl;		// 0x8c  setFreeModelUrl 0x007cfb60
		std::string freeDecalUrl;		// 0xa8  setFreeDecalUrl 0x007cfbb0
		std::string baseSetsUrl;		// 0xc4  setBaseSetsUrl 0x007cfc00
		std::string userSetsUrl;		// 0xe0  setUserSetsUrl 0x007cfc50
		std::string collectionUrl;		// 0xfc  setCollectionUrl 0x007cfca0
		std::string assetUrl;			// 0x118 setAssetUrl 0x007cfcf0
		std::string assetVersionUrl;	// 0x134 setAssetVersionUrl 0x007cfd40
		float trustLevel;				// 0x150 setTrustLevel 0x007cfb40; ctor 0.5

		/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);

		void backendInsertRequested(std::string key, ContentId contentId);
		void backendInsertAssetVersionRequested(std::string key, int assetVersionId, int userId);
		void backendInsertAssetRequested(std::string key, int assetId, int userId);
		static void backendInsertReadyHelper(boost::weak_ptr<InsertService> weakSelf, std::string key, shared_ptr<Instance> container);
		void backendInsertReady(std::string key, shared_ptr<Instance> container);
		void safeInsert(ContentId asset, boost::function<void(shared_ptr<Instance>)> callback);	// STUDIO 0x00879950

		rbx::signals::connection backendInsertConnection;				// 0x154 insertRequestSignal
		rbx::signals::connection backendInsertAssetConnection;			// 0x158 insertRequestAssetSignal
		rbx::signals::connection backendInsertAssetVersionConnection;	// 0x15c insertRequestAssetVersionSignal
		rbx::signals::connection frontendInsertReadyConnection;			// 0x160
		rbx::signals::connection frontendInsertErrorConnection;			// 0x164

		boost::recursive_mutex callbackSync;	// 0x168 (the dtor's CloseHandle reads +0x174)

		struct Callback
		{
			boost::function<void(shared_ptr<Instance>)> resumeFunction;
			boost::function<void(std::string)> errorFunction;
		};
		typedef std::map<std::string, Callback> CallbackLibrary;
		CallbackLibrary callbackLibrary;	// 0x178 (node _Isnil at +0x71: Callback is 8-aligned)
		rbx::atomic<int> loadCount;			// 0x184

	public:
		void setBaseCategoryUrl(std::string arg1);
		void setUserCategoryUrl(std::string arg1);
		void setTrustLevel_reflected(float arg1);
		void setBaseSetsUrl_reflected(std::string arg1);
		void setUserSetsUrl_reflected(std::string arg1);
		void setFreeModelUrl_reflected(std::string arg1);
		void setFreeDecalUrl_reflected(std::string arg1);
		void setCollectionUrl_reflected(std::string arg1);
		void setAssetUrl_reflected(std::string arg1);
		void setAssetVersionUrl_reflected(std::string arg1);
		void backendApproveAssetId(int arg1);
		void backendApproveAssetVersionId(int arg1);
		void getFreeModels(std::string arg1, int arg2, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getFreeDecals(std::string arg1, int arg2, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getBaseSets(boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getUserSets(int arg1, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getBaseCategories(boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getUserCategories(int arg1, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void setAdvancedResults(bool arg1, bool arg2);
		void getCollection(int arg1, boost::function<void(boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void loadAsset(int arg1, boost::function<void(boost::shared_ptr<RBX::Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void loadAsset_2013(int arg1, boost::function<void(boost::shared_ptr<RBX::Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void loadAssetVersion(int arg1, boost::function<void(boost::shared_ptr<RBX::Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction);
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		void getLatestAssetVersion(int id, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void internalDelete(shared_ptr<Instance> instance);
		enum InsertRequestType { ASSET, ASSET_VERSION };
		//- void safeInsert(ContentId asset, bool clientInsert, boost::function<void(shared_ptr<Instance>, AsyncHttpQueue::RequestResult requestResult, shared_ptr<std::exception> requestError)> callback);
		//- void safeInsert(InsertRequestType requestType, int id, bool clientInsert, boost::function<void(shared_ptr<Instance>, AsyncHttpQueue::RequestResult requestResult, shared_ptr<std::exception> requestError)> callback);
		bool getAllowInsertFreeModels() const {
	STUB(0x7d000050);
	return bool();
}
		void setAllowInsertFreeModels(bool value);
		void dispatchRequest(const std::string& url, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void privateLoadAsset(int id, bool isAssetVersion, boost::function<void(shared_ptr<Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void populateExtraInsertUrlParams(std::stringstream& url, bool clientInsert);
		void getLatestAssetVersionSuccess(std::string result, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getLatestAssetVersionError(std::string error, boost::function<void(std::string)> errorFunction);
		//- void backendInsertReady(
//- std::string key,
//- shared_ptr<Instance> pseudoRoot,
//- AsyncHttpQueue::RequestResult requestResult,
//- shared_ptr<std::exception> requestError);
		//- static void BackendInsertReadyHelper(
//- weak_ptr<InsertService> insertService,
//- std::string key,
//- shared_ptr<Instance> pseudoRoot,
//- AsyncHttpQueue::RequestResult requestResult,
//- shared_ptr<std::exception> requestError);
		//- void remoteInsertItemsLoaded(
//- weak_ptr<ContentProvider> weakCp,
//- AsyncHttpQueue::RequestResult requestResult,
//- shared_ptr<Instances> instances,
//- shared_ptr<std::exception> requestError,
//- boost::function<void(shared_ptr<Instance>, AsyncHttpQueue::RequestResult, shared_ptr<std::exception>)> resultFunction);
		//- static void RemoteInsertItemsLoadedHelper(
//- weak_ptr<InsertService> insertService,
//- weak_ptr<ContentProvider> cp,
//- AsyncHttpQueue::RequestResult requestResult,
//- shared_ptr<Instances> instances,
//- shared_ptr<std::exception> requestError,
//- boost::function<void(shared_ptr<Instance>, AsyncHttpQueue::RequestResult, shared_ptr<std::exception>)> resultFunction);
		void insertResultsReady(std::string key, shared_ptr<Instance> container);
		void insertResultsError(std::string key, std::string message);
		std::string addBaseUrl(const std::string& urlPiece);
		std::string addBaseUrlAndId(const std::string& urlPiece, int id);
		std::string addBaseUrlAndQuery(const std::string& urlPiece, const std::string& query, int page);
	// --- end of 2016 members ---
	};

} // namespace RBX

// TEMPLATE: PLAYER 0x007d8030
// TEMPLATE: STUDIO 0x00873ae0
// ??0?$Described@VInsertService@RBX@@$E?sInsertService@2@3QBDBV?$FactoryProduct@VInsertService@RBX@@VInstance@2@$E?sInsertService@2@3QBDBV32@@2@$02$0A@@Reflection@RBX@@QAE@XZ
