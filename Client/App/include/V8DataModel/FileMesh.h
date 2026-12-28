/* V8DataModel/FileMesh.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<FileMesh, DataModelMesh> 0x376FD0;
     sFileMesh = "FileMesh".
   TODO: full decompile (mesh geometry surface).
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/FileMesh.h */

#pragma once

#include "V8DataModel/DataModelMesh.h"

namespace RBX {

	extern const char* const sFileMesh;

	class FileMesh
		: public DescribedCreatable<FileMesh, DataModelMesh, sFileMesh>
	{
	public:
		FileMesh();
		~FileMesh();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x2c];
		RBX::TextureId textureId;	// +0x8c
		char unk_ac[0x20];

	public:
		RBX::TextureId getTextureId() const;
		void setTextureId(RBX::TextureId value);
	};

} // namespace RBX
