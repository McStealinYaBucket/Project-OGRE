/* FileMesh.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"

#include "DataModelMesh.h"
#include "decomp.h"
#include "Util/ContentId.h"
#include "Util/ContentId.h"

namespace RBX
{
	extern const char* const sFileMesh;
	class FileMesh
		: public DescribedCreatable<FileMesh, DataModelMesh, sFileMesh>
	{	
	protected :
		TextureId textureId;
		//- MeshId meshId;
				
	public:
		FileMesh();

		//- const MeshId& getMeshId() const {
//- STUB(0x7d000094);
//- static MeshId value; return value;
//- }
		const TextureId& getTextureId() const {return textureId;}
		
		// These are made virtual because SpecialMesh automatically changes the enum type if this is called
//- virtual void setMeshId(const MeshId& value);
		virtual void setTextureId(const TextureId& value);
		
		

	private:
		char m_unplaced[32];		// 2013 size (operator new); fields not placed
	};
}