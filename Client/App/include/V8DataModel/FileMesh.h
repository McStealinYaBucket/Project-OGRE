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
		MeshId meshId;		// 0xac
				
	public:
		FileMesh();

		const MeshId& getMeshId() const {return meshId;}
		const TextureId& getTextureId() const {return textureId;}
		
		// These are made virtual because SpecialMesh automatically changes the enum type if this is called
		virtual void setMeshId(const MeshId& value);
		virtual void setTextureId(const TextureId& value);
		
		

	};
}