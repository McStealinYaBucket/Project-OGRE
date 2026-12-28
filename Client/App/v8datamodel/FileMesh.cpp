/* App/v8datamodel/FileMesh.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/FileMesh.h"

namespace RBX {
	const char* const sFileMesh = "FileMesh";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00744430
FileMesh::FileMesh() {}

FileMesh::~FileMesh()
{
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<FileMesh, RBX::TextureId> desc_textureId("TextureId", "Data", &FileMesh::getTextureId, &FileMesh::setTextureId);

// STUB: PLAYER 0x004c47f0
// STUB: STUDIO 0x004633a0
RBX::TextureId FileMesh::getTextureId() const
{
	return textureId;
}

void FileMesh::setTextureId(RBX::TextureId value)
{
	if (textureId!=value)
	{
		textureId = value;
		raisePropertyChanged(desc_textureId);
	}
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
