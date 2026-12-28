/* V8DataModel/Sky.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Sky, Instance>;
     sSky = "Sky" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Sky.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sSky;

	class Sky
		: public DescribedCreatable<Sky, Instance, sSky>
	{
	public:
		Sky();
		~Sky();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		RBX::TextureId getSkyboxUp;	// +0x60
		RBX::TextureId getSkyboxLf;	// +0x80
		RBX::TextureId getSkyboxRt;	// +0xa0
		RBX::TextureId getSkyboxBk;	// +0xc0
		RBX::TextureId getSkyboxFt;	// +0xe0
		RBX::TextureId getSkyboxDn;	// +0x100
		bool drawCelestialBodies;	// +0x120
		char unk_121[0x3];
		int numStars;	// +0x124

	public:
		int getNumStars() const;
		void setNumStars(int value);
	};

} // namespace RBX
