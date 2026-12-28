/* App/v8datamodel/PVAdornment.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/PVAdornment.h"

namespace RBX {
	const char* const sPVAdornment = "PVAdornment";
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
#include "V8DataModel/PVInstance.h"
namespace RBX {
static Reflection::RefPropDescriptor<PVAdornment, RBX::PVInstance> prop_pvAdornee("Adornee", "Data", &PVAdornment::getAdorneeDangerous, &PVAdornment::setAdornee);

RBX::PVInstance* PVAdornment::getAdorneeDangerous() const
{
	STUB(0x7f000040);
	return NULL;
}

// STUB: PLAYER 0x00953660
// STUB: STUDIO 0x00987370
void PVAdornment::setAdornee(RBX::PVInstance* value)
{
	STUB(0x987370);
}
}
