/* App/v8datamodel/Pants.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Pants.h"

namespace RBX {
	const char* const sPants = "Pants";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0076cdc0
// STUB: STUDIO 0x008a1f90
Pants::Pants() {}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Pants, RBX::TextureId> prop_PantsTemplate("PantsTemplate", "Appearance", &Pants::getTemplate, &Pants::setTemplate);

RBX::TextureId Pants::getTemplate() const
{
	STUB(0x7f000085);
	return RBX::TextureId();
}

// STUB: PLAYER 0x0076b440
// STUB: STUDIO 0x008a07a0
void Pants::setTemplate(RBX::TextureId value)
{
	STUB(0x8a07a0);
}
}
