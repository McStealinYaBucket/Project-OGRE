/* App/v8datamodel/ShirtGraphic.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ShirtGraphic.h"

namespace RBX {
	const char* const sShirtGraphic = "ShirtGraphic";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0076c910
// STUB: STUDIO 0x008a1b10
ShirtGraphic::ShirtGraphic() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<RBX::TextureId> prop_Graphic("Graphic", "Appearance", &ShirtGraphic::graphic, &ShirtGraphic::onGraphicChanged);

void ShirtGraphic::onGraphicChanged(const Reflection::PropertyDescriptor&)
{
}
}
