/* App/v8datamodel/BodyPosition.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BodyPosition.h"

namespace RBX {
	const char* const sBodyPosition = "BodyPosition";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::BodyPosition);
}

namespace RBX {
// STUB: PLAYER 0x00927130
// STUB: STUDIO 0x0094f510
BodyPosition::BodyPosition() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<float> prop_P("P", "Goals", &BodyPosition::p);
static Reflection::BoundProp<float> prop_D("D", "Goals", &BodyPosition::d);
static Reflection::BoundProp<G3D::Vector3> prop_maxForce("maxForce", "Goals", &BodyPosition::maxForce);
static Reflection::BoundProp<G3D::Vector3> prop_position("position", "Goals", &BodyPosition::position, &BodyPosition::onpositionChanged);
static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3()> func_lastForce(&BodyPosition::lastForce, "lastForce", Security::None);
static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3()> func_GetLastForce(&BodyPosition::getLastForce, "GetLastForce", Security::None);

// STUB: STUDIO 0x00948a50
void BodyPosition::onpositionChanged(const Reflection::PropertyDescriptor&)
{
}

G3D::Vector3 BodyPosition::lastForce()
{
	return G3D::Vector3();
}

G3D::Vector3 BodyPosition::getLastForce()
{
	return G3D::Vector3();
}
}
