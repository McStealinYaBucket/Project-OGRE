/* App/v8datamodel/ManualSurfaceJointInstance.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ManualSurfaceJointInstance.h"

namespace RBX {
	const char* const sManualSurfaceJointInstance = "ManualSurfaceJointInstance";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// FUNCTION: PLAYER 0x007fe1a0
ManualSurfaceJointInstance::ManualSurfaceJointInstance() {}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<ManualSurfaceJointInstance, int> prop_Surface0("Surface0", "Data", &ManualSurfaceJointInstance::getSurface0, &ManualSurfaceJointInstance::setSurface0, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<ManualSurfaceJointInstance, int> prop_Surface1("Surface1", "Data", &ManualSurfaceJointInstance::getSurface1, &ManualSurfaceJointInstance::setSurface1, Reflection::PropertyDescriptor::STREAMING);

// STUB: PLAYER 0x007fab70
// STUB: STUDIO 0x007a0880
int ManualSurfaceJointInstance::getSurface0() const
{
	STUB(0x7a0880);
	return int();
}

// STUB: PLAYER 0x007faa70
// STUB: STUDIO 0x007a0780
void ManualSurfaceJointInstance::setSurface0(int value)
{
	STUB(0x7a0780);
}

// STUB: PLAYER 0x007fabc0
// STUB: STUDIO 0x007a08d0
int ManualSurfaceJointInstance::getSurface1() const
{
	STUB(0x7a08d0);
	return int();
}

// STUB: PLAYER 0x007faaf0
// STUB: STUDIO 0x007a0800
void ManualSurfaceJointInstance::setSurface1(int value)
{
	STUB(0x7a0800);
}
}
