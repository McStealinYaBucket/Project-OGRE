/* V8DataModel/MotorFeature.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<MotorFeature, Feature> 0x371DA4;
     sMotorFeature = "MotorFeature".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/MotorFeature.h */

#pragma once

#include "V8DataModel/Feature.h"

namespace RBX {

	extern const char* const sMotorFeature;

	class MotorFeature
		: public DescribedCreatable<MotorFeature, Feature, sMotorFeature>
	{
	public:
		MotorFeature();
	private:
		char unk_60[0x28];	// 2013 size 0x88 (create<MotorFeature>, PLAYER 0x77ace0, STUDIO 0x7250e0); fields not decompiled
	};

} // namespace RBX
