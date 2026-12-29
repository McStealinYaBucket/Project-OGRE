/* V8DataModel/ServerScriptService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: referenced from DataModel::clearContents 0x2CF1D0 / doCloseDataModel
     0x2D3952 (clearContents 0x2CF1D0 references it.); "ServerScriptService" string check TODO per service.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ServerScriptService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "decomp.h"
#include "V8Tree/Service.h"
#include "V8DataModel/IScriptFilter.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	class BaseScript;

	extern const char* const sServerScriptService;

	class ServerScriptService
		: public DescribedCreatable<ServerScriptService, Instance, sServerScriptService>
		, public Service
		, public IScriptFilter
	{
	public:
		ServerScriptService();
		//	// 2013 size 0x68 (create<ServerScriptService>, PLAYER 0x44b330, STUDIO 0x478c70); fields not decompiled
	public:
		bool askForbidChild(const Instance* instance) const;
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		/*override*/ bool scriptShouldRun(BaseScript* script);
		bool getLoadStringEnabled() const {
	STUB(0x7d000003);
	return bool();
}
		void setLoadStringEnabled(bool value);
		bool askSetParent(const Instance* instance) const { return false; }
		bool askForbidParent(const Instance* instance) const { return !askSetParent(instance); }
		bool askAddChild(const Instance* instance) const;
	// --- end of 2016 members ---
	};

} // namespace RBX
