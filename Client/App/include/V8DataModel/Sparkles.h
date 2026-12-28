/* V8DataModel/Sparkles.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Sparkles, Instance>;
     sSparkles = "Sparkles" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Sparkles.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sSparkles;

	class Sparkles
		: public DescribedCreatable<Sparkles, Instance, sSparkles>
	{
	public:
		Sparkles();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x4];
		bool enabled;	// +0x64
		char unk_65[0x3];
		G3D::Color3 sparkleColor;	// +0x68

	public:
		G3D::Color3 getSparkleColor() const;
		void setSparkleColor(G3D::Color3 value);
		G3D::Color3 getColor() const;
		void setColor(G3D::Color3 value);
	};

} // namespace RBX
