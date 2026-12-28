/* V8DataModel/SurfaceSelection.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<SurfaceSelection, PartAdornment> 0x366832 (Creator 0x4B9176); sSurfaceSelection="SurfaceSelection";
     sSurfaceSelection = "SurfaceSelection".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/SurfaceSelection.h */

#pragma once

#include "V8DataModel/PartAdornment.h"

namespace RBX {

	extern const char* const sSurfaceSelection;

	class SurfaceSelection
		: public DescribedCreatable<SurfaceSelection, PartAdornment, sSurfaceSelection>
	{
	public:
		SurfaceSelection();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_88[0x8];
		RBX::NormalId targetSurface;	// +0x90

	public:
		RBX::NormalId getTargetSurface() const;
		void setTargetSurface(RBX::NormalId value);
	};

} // namespace RBX
