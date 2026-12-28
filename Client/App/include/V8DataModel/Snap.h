/* V8DataModel/Snap.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Snap, JointInstance> 0x3670CE;
     sSnap = "Snap".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Snap.h */

#pragma once

#include "V8DataModel/JointInstance.h"

namespace RBX {

	extern const char* const sSnap;

	class Snap
		: public DescribedCreatable<Snap, JointInstance, sSnap>
	{
	public:
		Snap();
	private:
		char unk_88[0x4];	// 2013 size 0x8c (create<Snap>, PLAYER 0x5935d0); fields not decompiled
	};

} // namespace RBX
