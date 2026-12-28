/* V8DataModel/ContextActionService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<ContextActionService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "ContextActionService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ContextActionService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sContextActionService;

	class ContextActionService
		: public DescribedNonCreatable<ContextActionService, Instance, sContextActionService>
		, public Service
	{
	public:
		ContextActionService();
		~ContextActionService();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> equippedToolSignal;	// +0x64
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> unequippedToolSignal;	// +0x68
		char unk_6c[0xc];
		bool contextButtonEnabled;	// +0x78
		char unk_79[0x3];

	public:
		bool getContextButtonEnabled() const;
		void setContextButtonEnabled(bool value);
		std::string getCurrentLocalToolIcon();
		void activateLocalTool();
		void deactivateLocalTool();
	};

} // namespace RBX
