/* V8DataModel/CylinderMesh.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<CylinderMesh, BevelMesh> 0x2CD2D0;
     sCylinderMesh = "CylinderMesh".
   TODO: full decompile (mesh geometry surface).
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/CylinderMesh.h */

#pragma once

#include "V8DataModel/BevelMesh.h"

namespace RBX {

	extern const char* const sCylinderMesh;

	class CylinderMesh
		: public DescribedCreatable<CylinderMesh, BevelMesh, sCylinderMesh>
	{
	public:
		CylinderMesh();
	private:
		char unk_60[0x38];	// 2013 size 0x98 (create<CylinderMesh>, PLAYER 0x4cd590, STUDIO 0x56d770); fields not decompiled
	};

} // namespace RBX
