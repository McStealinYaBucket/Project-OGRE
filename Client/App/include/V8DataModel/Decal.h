/* V8DataModel/Decal.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Decal, FaceInstance> 0x32DA38;
     sDecal = "Decal" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Decal.h */

#pragma once

#include "V8DataModel/FaceInstance.h"

namespace RBX {

	extern const char* const sDecal;

	class Decal
		: public DescribedCreatable<Decal, FaceInstance, sDecal>
	{
	public:
		Decal();
		~Decal();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x1c];
		RBX::TextureId texture;	// +0x7c
		char unk_98[0x4];
		float specular;	// +0x9c
		float shiny;	// +0xa0
		float transparency;	// +0xa4

	public:
		RBX::TextureId getTexture() const;
		void setTexture(RBX::TextureId value);
		float getSpecular() const;
		void setSpecular(float value);
		float getShiny() const;
		void setShiny(float value);
		float getTransparency() const;
		void setTransparency(float value);
	};

} // namespace RBX
