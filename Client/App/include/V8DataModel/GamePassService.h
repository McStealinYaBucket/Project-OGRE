/* V8DataModel/GamePassService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<GamePassService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "GamePassService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/GamePassService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sGamePassService;

	class GamePassService
		: public DescribedNonCreatable<GamePassService, Instance, sGamePassService>
		, public Service
	{
	public:
		GamePassService();
	private:
		char unk_64[0x1c];	// 2013 size 0x80 (create<GamePassService>, PLAYER 0x6361f0, STUDIO 0x756560); fields not decompiled

	public:
		void setPlayerHasPassUrl(std::string arg1);
		void playerHasPass(boost::shared_ptr<RBX::Instance> arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
	};

} // namespace RBX
