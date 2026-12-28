/* V8DataModel/GeometryService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<GeometryService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "GeometryService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/GeometryService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sGeometryService;

	class GeometryService
		: public DescribedNonCreatable<GeometryService, Instance, sGeometryService>
		, public Service
	{
	public:
		GeometryService();
	private:
		char unk_64[0x14];	// 2013 size 0x78 (create<GeometryService>, STUDIO 0x756460); fields not decompiled
	};

} // namespace RBX
