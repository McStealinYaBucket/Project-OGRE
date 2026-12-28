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
Skin::Skin() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
namespace RBX {
static Reflection::BoundProp<RBX::BrickColor> prop_SkinColor("SkinColor", "Appearance", &Skin::skinColor, &Skin::onSkinColorChanged);

void Skin::onSkinColorChanged(const Reflection::PropertyDescriptor&)
{
}
}
