/* V8DataModel/ServerStorage.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: referenced from DataModel::clearContents 0x2CF1D0 / doCloseDataModel
     0x2D3952 (clearContents 0x2CF1D0 references it.); "ServerStorage" string check TODO per service.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ServerStorage.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	extern const char* const sServerStorage;

	class ServerStorage
		: public DescribedCreatable<ServerStorage, Instance, sServerStorage, Reflection::ClassDescriptor::PERSISTENT_LOCAL>
		, public Service
	{
	public:
		ServerStorage();
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		bool askAddChild(const Instance* instance) const;
	// --- end of 2016 members ---
	};

} // namespace RBX
