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
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		RBX::TextureId skyboxUp;	// +0x60
		char unk_7c[0x4];
		RBX::TextureId skyboxLf;	// +0x80
		char unk_9c[0x4];
		RBX::TextureId skyboxRt;	// +0xa0
		char unk_bc[0x4];
		RBX::TextureId skyboxBk;	// +0xc0
		char unk_dc[0x4];
		RBX::TextureId skyboxFt;	// +0xe0
		char unk_fc[0x4];
		RBX::TextureId skyboxDn;	// +0x100
		char unk_11c[0x4];
		bool celestialBodiesShown;	// +0x120
		char unk_121[0x3];
		int starCount;	// +0x124

	public:
		int getStarCount() const;
		void setStarCount(int value);
	};

} // namespace RBX
