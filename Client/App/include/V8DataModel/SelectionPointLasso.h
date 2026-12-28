/* V8DataModel/SelectionPointLasso.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<SelectionPointLasso, SelectionLasso> 0x47EBB4;
     sSelectionPointLasso = "SelectionPointLasso".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/SelectionPointLasso.h */

#pragma once

#include "V8DataModel/SelectionLasso.h"

namespace RBX {

	extern const char* const sSelectionPointLasso;

	class SelectionPointLasso
		: public DescribedCreatable<SelectionPointLasso, SelectionLasso, sSelectionPointLasso>
	{
	public:
		SelectionPointLasso();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_88[0x8];
		G3D::Vector3 point;	// +0x90

	public:
		G3D::Vector3 getPoint() const;
		void setPoint(G3D::Vector3 value);
	};

} // namespace RBX
