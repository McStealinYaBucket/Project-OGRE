/* App/v8datamodel/Shirt.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Shirt.h"

namespace RBX {
	const char* const sShirt = "Shirt";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0076cd10
// STUB: STUDIO 0x008a1f20
Shirt::Shirt() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Shirt, RBX::TextureId> prop_ShirtTemplate("ShirtTemplate", "Appearance", &Shirt::getShirtTemplate, &Shirt::setShirtTemplate);

RBX::TextureId Shirt::getShirtTemplate() const
{
	return RBX::TextureId();
}

// STUB: STUDIO 0x008a0740
void Shirt::setShirtTemplate(RBX::TextureId value)
{
}
}
