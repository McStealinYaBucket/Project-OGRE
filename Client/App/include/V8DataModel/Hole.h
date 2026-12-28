/* V8DataModel/Hole.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Hole, Feature> 0x3665D6;
     sHole = "Hole".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Hole.h */

#pragma once

#include "V8DataModel/Feature.h"

namespace RBX {

	extern const char* const sHole;

	class Hole
		: public DescribedCreatable<Hole, Feature, sHole>
	{
	public:
		Hole();
	private:
		char unk_60[0x28];	// 2013 size 0x88 (create<Hole>, PLAYER 0x77b1b0, STUDIO 0x7255b0); fields not decompiled
	};

} // namespace RBX
