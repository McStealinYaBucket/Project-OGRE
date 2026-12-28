/* V8DataModel/Shirt.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Shirt, Clothing> 0x2A8F10;
     sShirt = "Shirt".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Shirt.h */

#pragma once

#include "V8DataModel/Clothing.h"

namespace RBX {

	extern const char* const sShirt;

	class Shirt
		: public DescribedCreatable<Shirt, Clothing, sShirt>
	{
	public:
		Shirt();
	private:
		char unk_60[0x44];	// 2013 size 0xa4 (create<Shirt>, PLAYER 0x4c9d70, STUDIO 0x598eb0); fields not decompiled

	public:
		RBX::TextureId getShirtTemplate() const;
		void setShirtTemplate(RBX::TextureId value);
	};

} // namespace RBX
