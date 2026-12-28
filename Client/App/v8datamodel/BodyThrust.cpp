/* App/v8datamodel/BodyThrust.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BodyThrust.h"

namespace RBX {
	const char* const sBodyThrust = "BodyThrust";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::BodyThrust);
}

namespace RBX {
// STUB: PLAYER 0x00927780
// STUB: STUDIO 0x0094fb20
BodyThrust::BodyThrust() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<G3D::Vector3> prop_forceDeprecated("force", "Goals", &BodyThrust::getForce);
static Reflection::BoundProp<G3D::Vector3> prop_locationDeprecated("location", "Goals", &BodyThrust::getLocation);

}
