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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<BackpackItem, RBX::TextureId> desc_TextureId("TextureId", "Data", &BackpackItem::getTextureId, &BackpackItem::setTextureId);

// STUB: PLAYER 0x006c88c0
// STUB: STUDIO 0x007b0f30
RBX::TextureId BackpackItem::getTextureId() const
{
	STUB(0x7b0f30);
	return RBX::TextureId();
}

// STUB: PLAYER 0x006c8f30
// STUB: STUDIO 0x007b1260
void BackpackItem::setTextureId(RBX::TextureId value)
{
	STUB(0x7b1260);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

// STUB: PLAYER 0x006c8870
// STUB: STUDIO 0x007b0ee0
int BackpackItem::getBinId() const
{
	if (const Instance* parent = getParent()) {
		return parent->findChildIndex(this);
	}
	else {
		RBXASSERT(0);
		return -1;
	}
}

}
