/* App/v8datamodel/Skin.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Skin.h"

namespace RBX {
	const char* const sSkin = "Skin";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0076ca90
// STUB: STUDIO 0x008a1c90
Skin::Skin()
	: skinColor(BrickColor::brick_226)
{
	setName("Skin");
}
}

#include "V8DataModel/CharacterAppearance.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
namespace RBX {
static Reflection::BoundProp<RBX::BrickColor> prop_skinColor("SkinColor", "Appearance", &Skin::skinColor, &Skin::dataChanged);

void Skin::dataChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000008);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
