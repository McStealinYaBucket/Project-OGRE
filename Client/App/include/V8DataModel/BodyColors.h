/* V8DataModel/BodyColors.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<BodyColors, LegacyCharacterAppearance> 0x2A8310;
     sBodyColors = "BodyColors".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/BodyColors.h */

#pragma once

#include "V8DataModel/LegacyCharacterAppearance.h"
#include "Util/BrickColor.h"

namespace RBX {

	extern const char* const sBodyColors;

	class BodyColors
		: public DescribedCreatable<BodyColors, LegacyCharacterAppearance, sBodyColors>
	{
	public:
		BodyColors();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x4];
		RBX::BrickColor headColor;	// +0x64
		RBX::BrickColor leftArmColor;	// +0x68
		RBX::BrickColor rightArmColor;	// +0x6c
		RBX::BrickColor torsoColor;	// +0x70
		RBX::BrickColor leftLegColor;	// +0x74
		RBX::BrickColor rightLegColor;	// +0x78

	public:
		void onHeadColorChanged(const Reflection::PropertyDescriptor&);
		void onLeftArmColorChanged(const Reflection::PropertyDescriptor&);
		void onRightArmColorChanged(const Reflection::PropertyDescriptor&);
		void onTorsoColorChanged(const Reflection::PropertyDescriptor&);
		void onLeftLegColorChanged(const Reflection::PropertyDescriptor&);
		void onRightLegColorChanged(const Reflection::PropertyDescriptor&);
	};

} // namespace RBX
