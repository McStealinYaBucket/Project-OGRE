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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<ManualSurfaceJointInstance, int> prop_Surface0("Surface0", "Data", &ManualSurfaceJointInstance::getSurface0, &ManualSurfaceJointInstance::setSurface0, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<ManualSurfaceJointInstance, int> prop_Surface1("Surface1", "Data", &ManualSurfaceJointInstance::getSurface1, &ManualSurfaceJointInstance::setSurface1, Reflection::PropertyDescriptor::STREAMING);

// STUB: STUDIO 0x007a0880
int ManualSurfaceJointInstance::getSurface0() const
{
	return int();
}

// STUB: STUDIO 0x007a0780
void ManualSurfaceJointInstance::setSurface0(int value)
{
}

// STUB: STUDIO 0x007a08d0
int ManualSurfaceJointInstance::getSurface1() const
{
	return int();
}

// STUB: STUDIO 0x007a0800
void ManualSurfaceJointInstance::setSurface1(int value)
{
}
}
