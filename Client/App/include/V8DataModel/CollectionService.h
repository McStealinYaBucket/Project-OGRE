/* V8DataModel/CollectionService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<CollectionService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "CollectionService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/CollectionService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sCollectionService;

	class CollectionService
		: public DescribedNonCreatable<CollectionService, Instance, sCollectionService>
		, public Service
	{
	public:
		CollectionService();
		~CollectionService();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> itemAddedSignal;	// +0x64
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> itemRemovedSignal;	// +0x68
		char unk_6c[0xc];

	public:
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getCollection(std::string arg1);
	};

} // namespace RBX
