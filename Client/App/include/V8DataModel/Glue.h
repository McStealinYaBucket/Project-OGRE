/* V8DataModel/Glue.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Glue, JointInstance> 0x367326;
     sGlue = "Glue".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Glue.h */

#pragma once

#include "V8DataModel/JointInstance.h"

namespace RBX {

	extern const char* const sGlue;

	class Glue
		: public DescribedCreatable<Glue, JointInstance, sGlue>
	{
	public:
		Glue();
	private:
		char unk_88[0x4];	// 2013 size 0x8c (create<Glue>, PLAYER 0x594de0); fields not decompiled

	public:
		G3D::Vector3 getF0() const;
		void setF0(G3D::Vector3 value);
		G3D::Vector3 getF1() const;
		void setF1(G3D::Vector3 value);
		G3D::Vector3 getF2() const;
		void setF2(G3D::Vector3 value);
		G3D::Vector3 getF3() const;
		void setF3(G3D::Vector3 value);
	};

} // namespace RBX
