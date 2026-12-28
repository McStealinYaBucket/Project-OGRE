/* V8DataModel/TeleportService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<TeleportService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "TeleportService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/TeleportService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sTeleportService;

	class TeleportService
		: public DescribedNonCreatable<TeleportService, Instance, sTeleportService>
		, public Service
	{
	public:
		TeleportService();
	private:
		char unk_64[0x44];	// 2013 size 0xa8 (create<TeleportService>, PLAYER 0x636370, STUDIO 0x7566e0); fields not decompiled

	public:
		void teleportToSpawnByName(int arg1, std::string arg2);
		void teleport(int arg1);
		void teleportImpl(int arg1, std::string arg2);
		void teleportCancel();
	};

} // namespace RBX
