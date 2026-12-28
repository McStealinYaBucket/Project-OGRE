/* App/v8datamodel/FaceInstance.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/FaceInstance.h"

namespace RBX {
	const char* const sFaceInstance = "FaceInstance";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<FaceInstance, RBX::NormalId> prop_Face("Face", "Data", &FaceInstance::getFace, &FaceInstance::setFace);

RBX::NormalId FaceInstance::getFace() const
{
	STUB(0x7f000057);
	return RBX::NormalId();
}

// STUB: PLAYER 0x0075b760
// STUB: STUDIO 0x0089a540
void FaceInstance::setFace(RBX::NormalId value)
{
	STUB(0x89a540);
}
}
