/* App/v8datamodel/DynamicRotate.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DynamicRotate.h"

namespace RBX {
	const char* const sDynamicRotate = "DynamicRotate";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<DynamicRotate, float> prop_BaseAngle("BaseAngle", "Data", &DynamicRotate::getBaseAngle, &DynamicRotate::setBaseAngle);

// STUB: STUDIO 0x007a0cf0
float DynamicRotate::getBaseAngle() const
{
	return float();
}

// STUB: STUDIO 0x007a0d00
void DynamicRotate::setBaseAngle(float value)
{
}
}
