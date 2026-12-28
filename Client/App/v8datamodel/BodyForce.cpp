/* App/v8datamodel/BodyForce.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BodyForce.h"

namespace RBX {
	const char* const sBodyForce = "BodyForce";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::BodyForce);
}

namespace RBX {
// STUB: PLAYER 0x00927640
// STUB: STUDIO 0x0094fa00
BodyForce::BodyForce() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<G3D::Vector3> prop_ForceDeprecated("force", "Goals", &BodyForce::getBodyForce);

}
