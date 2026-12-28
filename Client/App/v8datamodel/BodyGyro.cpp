/* App/v8datamodel/BodyGyro.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BodyGyro.h"

namespace RBX {
	const char* const sBodyGyro = "BodyGyro";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::BodyGyro);
}

namespace RBX {
// STUB: PLAYER 0x00926fb0
// STUB: STUDIO 0x0094f3b0
BodyGyro::BodyGyro() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<float> prop_kP("P", "Goals", &BodyGyro::kP);
static Reflection::BoundProp<float> prop_kD("D", "Goals", &BodyGyro::kD);
static Reflection::BoundProp<G3D::Vector3> prop_maxTorqueDeprecated("maxTorque", "Goals", &BodyGyro::getMaxTorque);
static Reflection::BoundProp<G3D::CoordinateFrame> prop_cframeDeprecated("cframe", "Goals", &BodyGyro::getCFrame);

}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
