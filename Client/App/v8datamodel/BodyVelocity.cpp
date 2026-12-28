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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<float> prop_P("P", "Goals", &BodyVelocity::p);
static Reflection::BoundProp<G3D::Vector3> prop_maxForce("maxForce", "Goals", &BodyVelocity::maxForce);
static Reflection::BoundProp<G3D::Vector3> prop_velocity("velocity", "Goals", &BodyVelocity::velocity);
static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3()> func_lastForce(&BodyVelocity::lastForce, "lastForce", Security::None);
static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3()> func_GetLastForce(&BodyVelocity::getLastForce, "GetLastForce", Security::None);

G3D::Vector3 BodyVelocity::lastForce()
{
	return G3D::Vector3();
}

G3D::Vector3 BodyVelocity::getLastForce()
{
	return G3D::Vector3();
}
}
