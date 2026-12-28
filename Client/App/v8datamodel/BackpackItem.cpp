/* App/v8datamodel/BackpackItem.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BackpackItem.h"

namespace RBX {
	const char* const sBackpackItem = "BackpackItem";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<BackpackItem, RBX::TextureId> prop_TextureId("TextureId", "Data", &BackpackItem::getTextureId, &BackpackItem::setTextureId);

// STUB: STUDIO 0x007b0f30
RBX::TextureId BackpackItem::getTextureId() const
{
	return RBX::TextureId();
}

// STUB: STUDIO 0x007b1260
void BackpackItem::setTextureId(RBX::TextureId value)
{
}
}
