/* App/v8datamodel/PartAdornment.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/PartAdornment.h"

namespace RBX {
	const char* const sPartAdornment = "PartAdornment";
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
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::RefPropDescriptor<PartAdornment, RBX::PartInstance> prop_partAdornee("Adornee", "Data", &PartAdornment::getAdorneeDangerous, &PartAdornment::setAdornee);

RBX::PartInstance* PartAdornment::getAdorneeDangerous() const
{
	STUB(0x7f0000cb);
	return NULL;
}

// STUB: PLAYER 0x00953560
// STUB: STUDIO 0x00987270
void PartAdornment::setAdornee(RBX::PartInstance* value)
{
	STUB(0x987270);
}
}
