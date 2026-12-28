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
		char unk_7c[0x4];
		RBX::TextureId getSkyboxLf;	// +0x80
		char unk_9c[0x4];
		RBX::TextureId getSkyboxRt;	// +0xa0
		char unk_bc[0x4];
		RBX::TextureId getSkyboxBk;	// +0xc0
		char unk_dc[0x4];
		RBX::TextureId getSkyboxFt;	// +0xe0
		char unk_fc[0x4];
		RBX::TextureId getSkyboxDn;	// +0x100
		char unk_11c[0x4];
		bool drawCelestialBodies;	// +0x120
		char unk_121[0x3];
		int numStars;	// +0x124

	public:
		int getNumStars() const;
		void setNumStars(int value);
	};

} // namespace RBX
