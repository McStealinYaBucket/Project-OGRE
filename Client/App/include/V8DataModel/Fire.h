/* V8DataModel/Fire.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Fire, Instance>;
     sFire = "Fire" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Fire.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sFire;

	class Fire
		: public DescribedCreatable<Fire, Instance, sFire>
	{
	public:
		Fire();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x4];
		bool enabled;	// +0x64
		char unk_65[0x3];
		G3D::Color3 color;	// +0x68
		G3D::Color3 secondaryColor;	// +0x74
		float size;	// +0x80
		float heat;	// +0x84

	public:
		G3D::Color3 getColor() const;
		void setColor(G3D::Color3 value);
		G3D::Color3 getSecondaryColor() const;
		void setSecondaryColor(G3D::Color3 value);
		float getSizeRaw() const;
		void setSizeUi(float value);
		float getHeatRaw() const;
		void setHeatUi(float value);
		float getSize_xml() const;
		void setSize(float value);
		float getHeat_xml() const;
		void setHeat(float value);
	};

} // namespace RBX
