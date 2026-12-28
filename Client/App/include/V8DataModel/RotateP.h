/* V8DataModel/RotateP.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<RotateP, DynamicRotate> 0x367196;
     sRotateP = "RotateP".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/RotateP.h */

#pragma once

#include "V8DataModel/DynamicRotate.h"

namespace RBX {

	extern const char* const sRotateP;

	class RotateP
		: public DescribedCreatable<RotateP, DynamicRotate, sRotateP>
	{
	public:
		RotateP();
	private:
		char unk_88[0x4];	// 2013 size 0x8c (create<RotateP>, PLAYER 0x595780); fields not decompiled
	};

} // namespace RBX
