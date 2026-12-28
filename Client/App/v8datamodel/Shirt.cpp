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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Shirt, RBX::TextureId> prop_ShirtTemplate("ShirtTemplate", "Appearance", &Shirt::getTemplate, &Shirt::setTemplate);

RBX::TextureId Shirt::getTemplate() const
{
	STUB(0x7f000024);
	return RBX::TextureId();
}

// STUB: PLAYER 0x0076b3e0
// STUB: STUDIO 0x008a0740
void Shirt::setTemplate(RBX::TextureId value)
{
	STUB(0x8a0740);
}
}
