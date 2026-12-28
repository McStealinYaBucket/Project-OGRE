/* App/v8datamodel/SurfaceSelection.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/SurfaceSelection.h"

namespace RBX {
	const char* const sSurfaceSelection = "SurfaceSelection";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00937cd0
// STUB: STUDIO 0x00960110
SurfaceSelection::SurfaceSelection() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<SurfaceSelection, RBX::NormalId> prop_TargetSurface("TargetSurface", "Data", &SurfaceSelection::getTargetSurface, &SurfaceSelection::setTargetSurface);

RBX::NormalId SurfaceSelection::getTargetSurface() const
{
	return targetSurface;
}

// FUNCTION: STUDIO 0x0095fc40
void SurfaceSelection::setTargetSurface(RBX::NormalId value)
{
	if (targetSurface != value)
	{
		targetSurface = value;
		raisePropertyChanged(prop_TargetSurface);
	}
}
}
