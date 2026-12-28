/* App/v8datamodel/Seat.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Seat.h"

namespace RBX {
	const char* const sSeat = "Seat";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x008c95e0
// STUB: STUDIO 0x007a6350
Seat::Seat() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Seat, bool> propDisabled("Disabled", "Control", &Seat::getDisabled, &Seat::setDisabled);

// STUB: PLAYER 0x008c7fc0
// STUB: STUDIO 0x007a5290
bool Seat::getDisabled() const
{
	return disabled;
}

// STUB: PLAYER 0x008c9070
// STUB: STUDIO 0x007a5df0
void Seat::setDisabled(bool value)
{
	if (disabled != value)
	{
		disabled = value;
		raisePropertyChanged(propDisabled);
	}
}
}
