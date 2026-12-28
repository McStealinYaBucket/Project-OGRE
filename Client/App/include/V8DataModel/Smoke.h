/* V8DataModel/Smoke.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Smoke, Instance>;
     sSmoke = "Smoke" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Smoke.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sSmoke;

	class Smoke
		: public DescribedCreatable<Smoke, Instance, sSmoke>
	{
	public:
		Smoke();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x4];
		bool enabled;	// +0x64
		char unk_65[0x3];
		G3D::Color3 color;	// +0x68
		float size;	// +0x74
		float opacity;	// +0x78
		float riseVelocity;	// +0x7c

	public:
		G3D::Color3 getColor() const;
		void setColor(G3D::Color3 value);
		float getSizeRaw() const;
		void setSizeUi(float value);
		float getOpacityRaw() const;
		void setOpacityUi(float value);
		float getRiseVelocityRaw() const;
		void setRiseVelocityUi(float value);
		float getSize_xml() const;
		void setSize(float value);
		float getOpacity_xml() const;
		void setOpacity(float value);
		float getRiseVelocity_xml() const;
		void setRiseVelocity(float value);
	};

} // namespace RBX
