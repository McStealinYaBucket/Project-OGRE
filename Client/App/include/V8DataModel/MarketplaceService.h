/* V8DataModel/MarketplaceService.h — October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<MarketplaceService> from DataModel::
     initializeContents 0x2D3336; "MarketplaceService" string in both 2013 PEs.
   Bases (DescribedCreatable + Service) carried from March 2016 header.
   TODO: full decompile (product-info/purchase machinery).
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/MarketplaceService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sMarketplaceService;

	class MarketplaceService
		: public DescribedCreatable<MarketplaceService, Instance, sMarketplaceService, Reflection::ClassDescriptor::RUNTIME>
		, public Service
	{
	public:
		enum CurrencyType
		{
			CURRENCY_DEFAULT = 0,
			CURRENCY_ROBUX = 1,
			CURRENCY_TIX = 2,
		};

		MarketplaceService() {}
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_64[0x38];
		rbx::remote_signal<void (boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> promptProductPurchaseRequested;	// +0x9c
		char unk_a0[0x4];
		rbx::remote_signal<void (int, int, bool)> promptProductPurchaseFinished;	// +0xa4
		char unk_a8[0x4];
		rbx::remote_signal<void (boost::shared_ptr<RBX::Instance>, int, bool)> promptPurchaseFinished;	// +0xac
		char unk_b0[0x4];
		rbx::remote_signal<void (boost::shared_ptr<RBX::Instance>, int, bool, RBX::MarketplaceService::CurrencyType)> promptPurchaseRequested;	// +0xb4
		char unk_b8[0x4];
		rbx::remote_signal<void (std::string, int, int)> clientPurchaseSuccess;	// +0xbc
		char unk_c0[0xc];

	public:
		void setProductInfoUrl(std::string arg1);
		void setPlayerOwnsAssetUrl(std::string arg1);
		void signalPromptProductPurchaseFinished(int arg1, int arg2, bool arg3);
		void signalPromptPurchaseFinished(boost::shared_ptr<RBX::Instance> arg1, int arg2, bool arg3);
		void signalClientPurchaseSuccess(std::string arg1, int arg2, int arg3);
		void playerOwnsAsset(boost::shared_ptr<RBX::Instance> arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void promptPurchase(boost::shared_ptr<RBX::Instance> arg1, int arg2, bool arg3, RBX::MarketplaceService::CurrencyType arg4);
		void promptProductPurchase(boost::shared_ptr<RBX::Instance> arg1, int arg2, bool arg3, RBX::MarketplaceService::CurrencyType arg4);
	public:
		bool isValidPlayer(const shared_ptr<Instance> player, const std::string& funcName, boost::function<void(std::string)> errorFunction);
	};

} // namespace RBX
