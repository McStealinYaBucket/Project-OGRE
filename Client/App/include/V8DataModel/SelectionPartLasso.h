/* V8DataModel/SelectionPartLasso.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<SelectionPartLasso, SelectionLasso> (Creator 0x47E86A);
     sSelectionPartLasso = "SelectionPartLasso".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/SelectionPartLasso.h */

#pragma once

#include "V8DataModel/SelectionLasso.h"
#include "V8DataModel/PartInstance.h"

namespace RBX {

	extern const char* const sSelectionPartLasso;

	class SelectionPartLasso
		: public DescribedCreatable<SelectionPartLasso, SelectionLasso, sSelectionPartLasso>
	{
	public:
		SelectionPartLasso();
	private:
		char unk_88[0x10];	// 2013 size 0x98 (create<SelectionPartLasso>, PLAYER 0x780380, STUDIO 0x72bac0); fields not decompiled

	public:
		RBX::PartInstance* getPartDangerous() const;
		void setPart(RBX::PartInstance* value);
	};

} // namespace RBX
