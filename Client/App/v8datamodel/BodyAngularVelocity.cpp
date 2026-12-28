/* App/v8datamodel/BodyAngularVelocity.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BodyAngularVelocity.h"

namespace RBX {
	const char* const sBodyAngularVelocity = "BodyAngularVelocity";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::BodyAngularVelocity);
}

namespace RBX {
// STUB: PLAYER 0x00927500
// STUB: STUDIO 0x0094f8e0
BodyAngularVelocity::BodyAngularVelocity() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<float> prop_kP("P", "Goals", &BodyAngularVelocity::kP);
static Reflection::BoundProp<G3D::Vector3> prop_maxTorqueDeprecated("maxTorque", "Goals", &BodyAngularVelocity::getMaxTorque);
static Reflection::BoundProp<G3D::Vector3> prop_angularvelocityDeprecated("angularvelocity", "Goals", &BodyAngularVelocity::getAngularVelocity);

}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
