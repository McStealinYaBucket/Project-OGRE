/* V8DataModel/TextureTrail.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<TextureTrail, GuiBase3d> 0x676CAC;
     sTextureTrail = "TextureTrail".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/TextureTrail.h */

#pragma once

#include "V8DataModel/GuiBase3d.h"
#include "V8DataModel/PartInstance.h"

namespace RBX {

	extern const char* const sTextureTrail;

	class TextureTrail
		: public DescribedCreatable<TextureTrail, GuiBase3d, sTextureTrail>
	{
	public:
		TextureTrail();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_88[0x30];
		G3D::Vector2 textureSize;	// +0xb8
		float velocity;	// +0xc0
		float studsBetweenTextures;	// +0xc4
		float cycleOffset;	// +0xc8

	public:
		RBX::PartInstance* getFrom() const;
		void setFrom(RBX::PartInstance* value);
		RBX::PartInstance* getTo() const;
		void setTo(RBX::PartInstance* value);
		RBX::TextureId getTexture() const;
		void setTexture(RBX::TextureId value);
		G3D::Vector2 getTextureSize() const;
		void setTextureSize(G3D::Vector2 value);
		float getVelocity() const;
		void setVelocity(float value);
		float getStudsBetweenTextures() const;
		void setStudsBetweenTextures(float value);
		float getCycleOffset() const;
		void setCycleOffset(float value);
	};

} // namespace RBX
