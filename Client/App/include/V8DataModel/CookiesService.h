/* V8DataModel/CookiesService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<CookiesService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents (note: 2016 has CookiesEngineService — renamed?).); "CookiesService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/CookiesService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sCookiesService;

	class CookiesService
		: public DescribedNonCreatable<CookiesService, Instance, sCookiesService>
		, public Service
	{
	public:
		CookiesService();
	private:
		char unk_64[0x1c];	// 2013 size 0x80 (create<CookiesService>, PLAYER 0x6362f0, STUDIO 0x756660); fields not decompiled

	public:
		void setCookieValue(std::string arg1, std::string arg2);
		std::string getCookieValue(std::string arg1);
		void deleteCookieValue(std::string arg1);
	};

} // namespace RBX
