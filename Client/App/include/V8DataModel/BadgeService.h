/* V8DataModel/BadgeService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<BadgeService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "BadgeService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/BadgeService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sBadgeService;

	class BadgeService
		: public DescribedCreatable<BadgeService, Instance, sBadgeService>
		, public Service
	{
	public:
		BadgeService();
		~BadgeService();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_64[0xf4];
		rbx::remote_signal<void (std::string)> badgeAwardedSignal;	// +0x158
		char unk_15c[0x4];

	public:
		void userHasBadge(int arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void awardBadge(int arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void isDisabled(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void isLegal(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void setHasBadgeCooldown(int arg1);
		void setPlaceId(int arg1);
		void setAwardBadgeUrl(std::string arg1);
		void setHasBadgeUrl(std::string arg1);
		void setIsBadgeDisabledUrl(std::string arg1);
		void setIsBadgeLegalUrl(std::string arg1);
	};

} // namespace RBX
