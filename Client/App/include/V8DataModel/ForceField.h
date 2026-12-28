/* V8DataModel/ForceField.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<ForceField, Instance>;
     sForceField = "ForceField" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ForceField.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sForceField;

	class ForceField
		: public DescribedCreatable<ForceField, Instance, sForceField>
	{
	public:
		ForceField();
	private:
		char unk_60[0x38];	// 2013 size 0x98 (create<ForceField>, PLAYER 0x4b5760, STUDIO 0x544f00); fields not decompiled
	};

} // namespace RBX
