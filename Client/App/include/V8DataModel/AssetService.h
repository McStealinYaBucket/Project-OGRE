/* V8DataModel/AssetService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<AssetService> from DataModel::initializeContents
     0x2D3336 (created LAST in initializeContents (function tail).); "AssetService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/AssetService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "reflection/Type.h"

namespace RBX {

	extern const char* const sAssetService;

	class AssetService
		: public DescribedNonCreatable<AssetService, Instance, sAssetService>
		, public Service
	{
	public:
		enum AccessType
		{
			ME = 0,
			FRIENDS = 1,
			EVERYONE = 2,
			INVITEONLY = 3,
		};

		AssetService() {}
	private:
		char unk_64[0x54];	// 2013 size 0xb8 (create<AssetService>); fields not decompiled

	public:
		void setPlaceAccessUrl(std::string arg1);
		void setAssetRevertUrl(std::string arg1);
		void setAssetVersionsUrl(std::string arg1);
		void revertAsset(int arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void setPlacePermissions(int arg1, RBX::AssetService::AccessType arg2, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> arg3, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getCreatorAssetID(int arg1, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction);
	};

} // namespace RBX
