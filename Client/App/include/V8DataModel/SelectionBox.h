/* V8DataModel/SelectionBox.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<SelectionBox, PVAdornment> 0x366902;
     sSelectionBox = "SelectionBox".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/SelectionBox.h */

#pragma once

#include "V8DataModel/PVAdornment.h"

namespace RBX {

	extern const char* const sSelectionBox;

	class SelectionBox
		: public DescribedCreatable<SelectionBox, PVAdornment, sSelectionBox>
	{
	public:
		SelectionBox();
	private:
		char unk_88[0x8];	// 2013 size 0x90 (create<SelectionBox>, PLAYER 0x77f040, STUDIO 0x729de0); fields not decompiled
	};

} // namespace RBX
