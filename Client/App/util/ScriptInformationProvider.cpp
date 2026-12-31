/* App/v8datamodel/ScriptInformationProvider.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ScriptInformationProvider.h"
#include "Util/AsyncHttpCache.h"
#include "Util/Object.h"
#include "rbx/boost.hpp"
#include "RbxFormat.h"
#include <boost/bind.hpp>
#include <sstream>

namespace RBX {
	const char* const sScriptInformationProvider = "ScriptInformationProvider";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"

namespace RBX {

	// Not written yet (assigns the string member at +0xac). STUB body so callers pair.
	// FUNCTION: PLAYER 0x00652d70
	// FUNCTION: STUDIO 0x007cb930
	void ScriptInformationProvider::setAssetUrl(std::string url)
	{
		assetUrl = url;
	}

} // namespace RBX

namespace RBX {
// FUNCTION: PLAYER 0x007e1c80
// FUNCTION: STUDIO 0x008a71b0
ScriptInformationProvider::ScriptInformationProvider()
	: hashUrls(1000)
{
	scriptInfoCache.reset(new AsyncHttpCache<CachedScriptInfo, false>(this, &ScriptInformationProvider::findLocalFile, 2, 500));
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<ScriptInformationProvider, void(std::string)> func_setAssetUrl(&ScriptInformationProvider::setAssetUrl_reflected, "SetAssetUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<ScriptInformationProvider, void(std::string)> func_setAccessKey(&ScriptInformationProvider::setAccessKey, "SetAccessKey", "access", Security::Roblox);

void ScriptInformationProvider::setAssetUrl_reflected(std::string arg1)
{
	STUB(0x7f0000d5);
}

// FUNCTION: PLAYER 0x007de4f0
// FUNCTION: STUDIO 0x008a3ae0
void ScriptInformationProvider::setAccessKey(std::string arg1)
{
	accessKey = arg1;
}
}

#include "decomp.h"
namespace RBX {
	// Reached through the HeartbeatInstance vftable (2013 RTTI: base at +0x60).
	void ScriptInformationProvider::onHeartbeat(const Heartbeat& event)
	{
		STUB(0x7d0001f0);
	}
}

namespace RBX {

bool ScriptInformationProvider::findLocalFile(const std::string& url, std::string* filename)
{
	return true;	// 2013 (0x0078ad10, folded): true and no file name means "fetch it"; false drops the request without an answer
}

// STUB: PLAYER 0x007dd1d0
// FUNCTION: STUDIO 0x008a3be0
ScriptInformationProvider::CachedScriptInfo::CachedScriptInfo(boost::shared_ptr<const std::string> response, boost::shared_ptr<const std::string> filename)
{
#line 99
	RBXASSERT(!filename);

	m_unk0x0 = false;
	m_unk0x1 = true;
	m_unk0x4 = 0.0f;
	m_unk0x8 = false;

	if (response)
	{
		std::istringstream stream(response->c_str());
		stream >> m_unk0x0 >> m_unk0x1 >> m_unk0x4 >> m_unk0x8;
	}
}

// FUNCTION: PLAYER 0x007de540
// FUNCTION: STUDIO 0x008a3b30
static std::string scriptStateUrl_unk0x008a3b30(const std::string& assetUrl, const std::string& hash, bool accurate)
{
	return RBX::format("%sGetScriptState.ashx?ScriptHash=%s&AccurateResults=%s",
		assetUrl.c_str(), hash.c_str(), accurate ? "true" : "false");
}

// FUNCTION: PLAYER 0x007e0e50
// FUNCTION: STUDIO 0x008a6380
void ScriptInformationProvider::gotScriptInfo(boost::weak_ptr<ScriptInformationProvider> weakSelf,
	AsyncHttpQueue::RequestResult result, std::string url, ScriptInfoCallback onFinish)
{
	if (result == AsyncHttpQueue::Succeeded)
	{
		if (boost::shared_ptr<ScriptInformationProvider> self = weakSelf.lock())
		{
			CachedScriptInfo info;
			if (self->scriptInfoCache->findCacheItem(url, &info))
			{
				onFinish(RR_Fetched_unk0x1, info.m_unk0x0, info.m_unk0x1, info.m_unk0x4, info.m_unk0x8);
				return;
			}
		}
		result = AsyncHttpQueue::Failed;
	}

	RequestResult requestResult;
	switch (result)
	{
	case AsyncHttpQueue::Waiting:
		requestResult = RR_Unknown;
		break;
	case AsyncHttpQueue::Succeeded:
		requestResult = RR_Fetched_unk0x1;
		break;
	default:
		requestResult = RR_Failed_unk0x2;
		break;
	}
	onFinish(requestResult, false, true, 0.0f, false);
}

// STUB: PLAYER 0x007e1750
// STUB: STUDIO 0x008a6c80
bool ScriptInformationProvider::getScriptInfo(const std::string& hash, bool accurateFlag, float priority,
	ScriptInfoCallback onFinish, bool memberFlag)
{
	std::string url;
	{
		std::string key = hash + (accurateFlag ? "T" : "F");
		boost::mutex::scoped_lock lock(hashUrlMutex);
		if (!hashUrls.fetch(key, &url))
		{
			url = scriptStateUrl_unk0x008a3b30(assetUrl, hash, accurateFlag);
			hashUrls.insert(key, url);
		}
	}

	CachedScriptInfo info;
	if (scriptInfoCache->findCacheItem(url, &info))
	{
		AsyncHttpQueue::dispatchGenericCallback(
			boost::bind(onFinish, RR_Cached_unk0x3, info.m_unk0x0, info.m_unk0x1, info.m_unk0x4, info.m_unk0x8),
			this, static_cast<AsyncHttpQueue::ResultJob>(memberFlag));
		return true;
	}

	AsyncHttpQueue::RequestCallback callback = boost::bind(&ScriptInformationProvider::gotScriptInfo,
		weak_from(this), _1, url, onFinish);
	scriptInfoCache->asyncRequest(url, priority, &callback, static_cast<AsyncHttpQueue::ResultJob>(memberFlag));
	return false;
}

}

// Template bodies this object emits that are the 2013 instructions (compared one by one, operands masked).

// TEMPLATE: STUDIO 0x00515ce0
// ??1?$storage3@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@@_bi@boost@@QAE@XZ

// TEMPLATE: STUDIO 0x00517740
// ??0?$storage3@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@@_bi@boost@@QAE@ABU012@@Z

// TEMPLATE: STUDIO 0x007c63e0
// ?classDescriptor@?$Described@VScriptInformationProvider@RBX@@$E?sScriptInformationProvider@2@3QBDBV?$NonFactoryProduct@VInstance@RBX@@$E?sScriptInformationProvider@2@3QBDB@2@$0BL@$0A@@Reflection@RBX@@SAAAVClassDescriptor@23@XZ

// TEMPLATE: PLAYER 0x007de820
// TEMPLATE: STUDIO 0x008a3d90
// ??$_Construct@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@U12@@std@@YAXPAU?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@0@ABU10@@Z

// TEMPLATE: PLAYER 0x007de920
// TEMPLATE: STUDIO 0x008a3ef0
// ?_Incsize@?$list@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@V?$allocator@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@@2@@std@@IAEXI@Z

// TEMPLATE: PLAYER 0x007de9e0
// TEMPLATE: STUDIO 0x008a3fb0
// ?_Buynode@?$list@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@V?$allocator@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@@2@@std@@IAEPAU_Node@?$_List_nod@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@V?$allocator@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@@2@@2@PAU342@0ABU?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@2@@Z

// TEMPLATE: PLAYER 0x007deab0
// TEMPLATE: STUDIO 0x008a4040
// ??0?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@QAE@ABV012@@Z

// TEMPLATE: PLAYER 0x007deaf0
// TEMPLATE: STUDIO 0x008a4080
// ??0?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@QAE@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@ABV?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@12@@Z

// TEMPLATE: PLAYER 0x007a8c20
// TEMPLATE: STUDIO 0x008a4160
// ??0?$storage3@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@@_bi@boost@@QAE@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@12@U?$arg@$00@2@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@12@@Z

// TEMPLATE: PLAYER 0x007debd0
// TEMPLATE: STUDIO 0x008a4220
// ??$?RP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@1@@ZV?$list3@AAW4RequestResult@AsyncHttpQueue@RBX@@AAPAV?$basic_istream@DU?$char_traits@D@std@@@std@@AAV?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@@_bi@1@@?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@boost@@QAEXV?$type@X@12@AAP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@2@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZAAV?$list3@AAW4RequestResult@AsyncHttpQueue@RBX@@AAPAV?$basic_istream@DU?$char_traits@D@std@@@std@@AAV?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@@12@H@Z

// TEMPLATE: PLAYER 0x007dec70
// TEMPLATE: STUDIO 0x008a42c0
// ??$assign_functor@V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@@?$basic_vtable1@XPAVDataModel@RBX@@@function@detail@boost@@ABEXV?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@3@AATfunction_buffer@123@U?$bool_@$0A@@mpl@3@@Z

// TEMPLATE: PLAYER 0x007deff0
// TEMPLATE: STUDIO 0x008a44e0
// ?manager@?$functor_manager@V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@@function@detail@boost@@CAXABTfunction_buffer@234@AAT5234@W4functor_manager_operation_type@234@U?$bool_@$0A@@mpl@4@@Z

// TEMPLATE: PLAYER 0x007df150
// TEMPLATE: STUDIO 0x008a4640
// ??$assign_to@V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@@?$basic_vtable1@XPAVDataModel@RBX@@@function@detail@boost@@ABE_NV?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@3@AATfunction_buffer@123@Ufunction_obj_tag@123@@Z

// TEMPLATE: PLAYER 0x007df2f0
// TEMPLATE: STUDIO 0x008a47e0
// ??0?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@boost@@QAE@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@12@U?$arg@$00@2@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@12@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@12@@Z

// TEMPLATE: PLAYER 0x007df550
// TEMPLATE: STUDIO 0x008a4a40
// ??$assign_to@V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@@?$basic_vtable1@XPAVDataModel@RBX@@@function@detail@boost@@QBE_NV?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@3@AATfunction_buffer@123@@Z

// TEMPLATE: PLAYER 0x007df680
// TEMPLATE: STUDIO 0x008a4b70
// ??R?$function5@XW4RequestResult@ScriptInformationProvider@RBX@@_N_NM_N@boost@@QBEXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z

// TEMPLATE: PLAYER 0x007df7d0
// TEMPLATE: STUDIO 0x008a4cc0
// ??$bind@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@W4RequestResult@ScriptInformationProvider@RBX@@_N_NM_N@boost@@YA?AV?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@0@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@0@W4RequestResult@ScriptInformationProvider@RBX@@_N2M2@Z

// TEMPLATE: PLAYER 0x007dfae0
// TEMPLATE: STUDIO 0x008a4fd0
// ??$bind@XV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@V12@U?$arg@$00@2@V67@V82@@boost@@YA?AV?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@0@P6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@0@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@0@@Z0U?$arg@$00@0@23@Z

// TEMPLATE: STUDIO 0x008a5190
// ?manager@?$functor_manager@V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@boost@@@function@detail@boost@@CAXABTfunction_buffer@234@AAT5234@W4functor_manager_operation_type@234@U?$bool_@$0A@@mpl@4@@Z

// TEMPLATE: PLAYER 0x007dfdf0
// TEMPLATE: STUDIO 0x008a52e0
// ??$assign_functor@V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@boost@@@?$basic_vtable3@XW4RequestResult@AsyncHttpQueue@RBX@@PAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@@function@detail@boost@@ABEXV?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@3@AATfunction_buffer@123@U?$bool_@$0A@@mpl@3@@Z

// TEMPLATE: PLAYER 0x007e0230
// TEMPLATE: STUDIO 0x008a5750
// ??$make_pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@YA?AU?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@0@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@0@@Z

// TEMPLATE: PLAYER 0x007e02b0
// TEMPLATE: STUDIO 0x008a5830
// ?remove@?$LRUCache@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCachedScriptInfo@ScriptInformationProvider@RBX@@@RBX@@AAEXABU?$iterator@U?$ptr_node@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$_Iterator@$0A@@?$list@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@V?$allocator@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$pair@KUCachedScriptInfo@ScriptInformationProvider@RBX@@@2@@std@@@2@@2@@std@@@detail@unordered@boost@@@iterator_detail@unordered@boost@@@Z

// TEMPLATE: PLAYER 0x007e03e0
// TEMPLATE: STUDIO 0x008a5960
// ?invoke@?$void_function_obj_invoker1@V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@XPAVDataModel@RBX@@@function@detail@boost@@SAXAATfunction_buffer@234@PAVDataModel@RBX@@@Z

// TEMPLATE: PLAYER 0x007e0410
// TEMPLATE: STUDIO 0x008a5990
// ??$assign_to@V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@boost@@@?$basic_vtable3@XW4RequestResult@AsyncHttpQueue@RBX@@PAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@@function@detail@boost@@ABE_NV?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@3@AATfunction_buffer@123@Ufunction_obj_tag@123@@Z

// TEMPLATE: PLAYER 0x007e06e0
// TEMPLATE: STUDIO 0x008a5c10
// ??$assign_to@V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@@?$function1@XPAVDataModel@RBX@@@boost@@AAEXV?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@1@@Z

// TEMPLATE: PLAYER 0x007e0830
// TEMPLATE: STUDIO 0x008a5d60
// ??$assign_to@V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@boost@@@?$basic_vtable3@XW4RequestResult@AsyncHttpQueue@RBX@@PAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@@function@detail@boost@@QBE_NV?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@3@AATfunction_buffer@123@@Z

// TEMPLATE: PLAYER 0x007e09e0
// TEMPLATE: STUDIO 0x008a5f10
// ?registerContent@?$AsyncHttpCache@UCachedScriptInfo@ScriptInformationProvider@RBX@@$0A@@RBX@@MAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@1@Z

// TEMPLATE: PLAYER 0x007e0b60
// TEMPLATE: STUDIO 0x008a6090
// ?findCacheItem@?$AsyncHttpCache@UCachedScriptInfo@ScriptInformationProvider@RBX@@$0A@@RBX@@QAE_NABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAUCachedScriptInfo@ScriptInformationProvider@2@@Z

// TEMPLATE: PLAYER 0x007e0cd0
// TEMPLATE: STUDIO 0x008a6200
// ??$?0V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@@?$function1@XPAVDataModel@RBX@@@boost@@QAE@V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@1@H@Z

// TEMPLATE: PLAYER 0x007e0dd0
// TEMPLATE: STUDIO 0x008a6300
// ??$assign_to@V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@boost@@@?$function3@XW4RequestResult@AsyncHttpQueue@RBX@@PAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@@boost@@AAEXV?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@1@@Z

// TEMPLATE: PLAYER 0x007e11c0
// TEMPLATE: STUDIO 0x008a66f0
// ?insert@?$LRUCache@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UCachedScriptInfo@ScriptInformationProvider@RBX@@@RBX@@UAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@ABUCachedScriptInfo@ScriptInformationProvider@2@K@Z

// TEMPLATE: PLAYER 0x007e13a0
// TEMPLATE: STUDIO 0x008a68d0
// ??$?0V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@boost@@@?$function@$$A6AXPAVDataModel@RBX@@@Z@boost@@QAE@V?$bind_t@Uunspecified@_bi@boost@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@3@V?$list5@V?$value@W4RequestResult@ScriptInformationProvider@RBX@@@_bi@boost@@V?$value@_N@23@V423@V?$value@M@23@V423@@23@@_bi@1@H@Z

// TEMPLATE: PLAYER 0x007e14a0
// TEMPLATE: STUDIO 0x008a69d0
// ??$?0V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@boost@@@?$function3@XW4RequestResult@AsyncHttpQueue@RBX@@PAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@@boost@@QAE@V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@1@H@Z

// TEMPLATE: PLAYER 0x007e16e0
// TEMPLATE: STUDIO 0x008a6c10
// ??$?0V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@boost@@@?$function@$$A6AXW4RequestResult@AsyncHttpQueue@RBX@@PAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$shared_ptr@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@boost@@@Z@boost@@QAE@V?$bind_t@XP6AXV?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@W4RequestResult@AsyncHttpQueue@RBX@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@2@@ZV?$list4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@2@@_bi@1@H@Z

// TEMPLATE: PLAYER 0x007a8ff0
// TEMPLATE: STUDIO 0x008c51c0
// ??1?$storage4@V?$value@V?$weak_ptr@VScriptInformationProvider@RBX@@@boost@@@_bi@boost@@U?$arg@$00@3@V?$value@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@23@V?$value@V?$function@$$A6AXW4RequestResult@ScriptInformationProvider@RBX@@_N1M1@Z@boost@@@23@@_bi@boost@@QAE@XZ
