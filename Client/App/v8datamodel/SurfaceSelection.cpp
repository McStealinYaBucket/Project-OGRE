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
static Reflection::EnumPropDescriptor<SurfaceSelection, RBX::NormalId> prop_Surface("TargetSurface", "Data", &SurfaceSelection::getSurface, &SurfaceSelection::setSurface);

RBX::NormalId SurfaceSelection::getSurface() const
{
	return surfaceId;
}

// FUNCTION: PLAYER 0x009378b0
// FUNCTION: STUDIO 0x0095fc40
void SurfaceSelection::setSurface(RBX::NormalId value)
{
	if(surfaceId != value){
		surfaceId = value;
		raisePropertyChanged(prop_Surface);
	}
}
}
