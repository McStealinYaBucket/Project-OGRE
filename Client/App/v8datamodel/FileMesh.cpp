/* FileMesh.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/FileMesh.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<FileMesh, RBX::MeshId> desc_meshId("MeshId", "Data", &FileMesh::getMeshId, &FileMesh::setMeshId);
static Reflection::PropDescriptor<FileMesh, RBX::TextureId> desc_textureId("TextureId", "Data", &FileMesh::getTextureId, &FileMesh::setTextureId);
}

using namespace RBX;

const char* const RBX::sFileMesh = "FileMesh";


// FUNCTION: PLAYER 0x00744430
FileMesh::FileMesh()
{}


// FUNCTION: STUDIO 0x007ff310
void FileMesh::setMeshId(const MeshId& value)
{
	if (meshId!=value)
	{
		meshId = value;
		raisePropertyChanged(desc_meshId);
	}
}

// STUB: PLAYER 0x00743b90
// FUNCTION: STUDIO 0x007ff290
void FileMesh::setTextureId(const TextureId& value)
{
	if (textureId!=value)
	{
		textureId = value;
		raisePropertyChanged(desc_textureId);
	}
}

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x004c47f0
// FUNCTION: STUDIO 0x004633a0
//- RBX::TextureId FileMesh::getTextureId() const
//- {
//- STUB(0x7d000090);
//- }
}
