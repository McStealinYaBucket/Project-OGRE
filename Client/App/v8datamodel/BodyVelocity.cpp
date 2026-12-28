/* App/v8datamodel/BodyVelocity.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BodyVelocity.h"

namespace RBX {
	const char* const sBodyVelocity = "BodyVelocity";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::BodyVelocity);
}

namespace RBX {
// STUB: PLAYER 0x009273b0
// STUB: STUDIO 0x0094f7a0
BodyVelocity::BodyVelocity() {}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<float> prop_kP("P", "Goals", &BodyVelocity::kP);
static Reflection::BoundProp<G3D::Vector3> prop_maxForceDeprecated("maxForce", "Goals", &BodyVelocity::getMaxForce);
static Reflection::BoundProp<G3D::Vector3> prop_velocityDeprecated("velocity", "Goals", &BodyVelocity::getVelocity);
static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3()> func_getLastForceVOld(&BodyVelocity::lastForce, "lastForce", Security::None);
static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3()> func_getLastForceV(&BodyVelocity::getLastForce, "GetLastForce", Security::None);

G3D::Vector3 BodyVelocity::lastForce()
{
	STUB(0x7f000022);
	return G3D::Vector3();
}

G3D::Vector3 BodyVelocity::getLastForce()
{
	STUB(0x7f000023);
	return G3D::Vector3();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
