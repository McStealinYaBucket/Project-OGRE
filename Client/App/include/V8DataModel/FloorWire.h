/* V8DataModel/FloorWire.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<FloorWire, GuiBase3d> 0x366C1E;
     sFloorWire = "FloorWire".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/FloorWire.h */

#pragma once

#include "V8DataModel/GuiBase3d.h"
#include "V8DataModel/PartInstance.h"

namespace RBX {

	extern const char* const sFloorWire;

	class FloorWire
		: public DescribedCreatable<FloorWire, GuiBase3d, sFloorWire>
	{
	public:
		FloorWire();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_88[0x30];
		G3D::Vector2 textureSize;	// +0xb8
		float velocity;	// +0xc0
		float studsBetweenTextures;	// +0xc4
		float cycleOffset;	// +0xc8
		float wireRadius;	// +0xcc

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
		float getWireRadius() const;
		void setWireRadius(float value);
	};

} // namespace RBX
