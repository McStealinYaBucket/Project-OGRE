/* V8DataModel/BlockMesh.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<BlockMesh, BevelMesh> 0x2877A0;
     sBlockMesh = "BlockMesh".
   TODO: full decompile (mesh geometry surface).
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/BlockMesh.h */

#pragma once

#include "V8DataModel/BevelMesh.h"

namespace RBX {

	extern const char* const sBlockMesh;

	class BlockMesh
		: public DescribedCreatable<BlockMesh, BevelMesh, sBlockMesh>
	{
	public:
		BlockMesh();
	private:
		char unk_60[0x38];	// 2013 size 0x98 (create<BlockMesh>, PLAYER 0x4cd4f0, STUDIO 0x56d6d0); fields not decompiled
	};

} // namespace RBX
