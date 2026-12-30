/* V8DataModel/ScriptInformationProvider.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<ScriptInformationProvider> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "ScriptInformationProvider" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ScriptInformationProvider.h */

#pragma once

#include "V8Tree/Instance.h"
#include "Util/HeartbeatInstance.h"
#include "V8Tree/Service.h"

#include "Util/AsyncHttpQueue.h"

#include <boost/function.hpp>
#include <boost/thread/mutex.hpp>
#include <string>

namespace RBX {

	template<typename CachedContent, bool Log> class AsyncHttpCache;

	extern const char* const sScriptInformationProvider;

	class ScriptInformationProvider
		: public DescribedNonCreatable<ScriptInformationProvider, Instance, sScriptInformationProvider>
		, public Service
		, public HeartbeatInstance
	{
	public:
		ScriptInformationProvider();

		// iOS name and type; Game::Game calls it with baseUrl + "/asset/".
		void setAssetUrl(std::string url);

		// 2013 values, unnamed: 1 is a fetched answer, 2 a failed fetch, 3 an answer that was already cached.
		enum RequestResult { RR_Unknown = 0, RR_Fetched_unk0x1 = 1, RR_Failed_unk0x2 = 2, RR_Cached_unk0x3 = 3 };

		// The answer of GetScriptState.ashx: three flags and a number, in the order it sends them.
		struct CachedScriptInfo
		{
			bool m_unk0x0;
			bool m_unk0x1;
			float m_unk0x4;
			bool m_unk0x8;

			CachedScriptInfo() : m_unk0x0(false), m_unk0x1(true), m_unk0x4(0.0f), m_unk0x8(false) {}
			CachedScriptInfo(boost::shared_ptr<const std::string> response, boost::shared_ptr<const std::string> filename);
		};

		typedef boost::function<void(RequestResult, bool, bool, float, bool)> ScriptInfoCallback;

		// True when the answer was cached.
		bool getScriptInfo(
			const std::string& hash,
			bool accurateFlag,
			float priority,
			ScriptInfoCallback onFinish,
			bool memberFlag);	// STUDIO 0x008a6c80
		bool isEnabled() const { return !assetUrl.empty(); }
		/*override*/ void onHeartbeat(const Heartbeat& event);
	private:
		static bool findLocalFile(const std::string& url, std::string* filename);
		static void gotScriptInfo(boost::weak_ptr<ScriptInformationProvider> weakSelf,
			AsyncHttpQueue::RequestResult result, std::string url, ScriptInfoCallback onFinish);

		boost::shared_ptr<AsyncHttpCache<CachedScriptInfo, false> > scriptInfoCache;	// 0x6c
		boost::mutex hashUrlMutex;							// 0x74
		SizeEnforcedLRUCache<std::string, std::string> hashUrls;	// 0x7c
		std::string assetUrl;	// 0xac setAssetUrl STUDIO 0x007cb930
		std::string accessKey;	// 0xc8 setAccessKey STUDIO 0x008a3ae0

	public:
		void setAssetUrl_reflected(std::string arg1);
		void setAccessKey(std::string arg1);
	};

} // namespace RBX
