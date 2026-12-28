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

#include "Util/FastFlags.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<float> prop_kP("P", "Goals", &BodyPosition::kP);
static Reflection::BoundProp<float> prop_kD("D", "Goals", &BodyPosition::kD);
static Reflection::BoundProp<G3D::Vector3> prop_maxForceDeprecated("maxForce", "Goals", &BodyPosition::getMaxForce);
static Reflection::BoundProp<G3D::Vector3> prop_positionDeprecated("position", "Goals", &BodyPosition::getPosition, &BodyPosition::setPosition);
static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3()> func_getLastForceOld(&BodyPosition::lastForce, "lastForce", Security::None);
static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3()> func_getLastForce(&BodyPosition::getLastForce, "GetLastForce", Security::None);

// STUB: PLAYER 0x00920890
// STUB: STUDIO 0x00948a50
void BodyPosition::setPosition(const Reflection::PropertyDescriptor&)
{
	STUB(0x948a50);
}

G3D::Vector3 BodyPosition::lastForce()
{
	STUB(0x7f000050);
	return G3D::Vector3();
}

G3D::Vector3 BodyPosition::getLastForce()
{
	STUB(0x7f000051);
	return G3D::Vector3();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
