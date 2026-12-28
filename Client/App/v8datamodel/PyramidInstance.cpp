/* App/v8datamodel/PyramidInstance.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/PyramidInstance.h"

namespace RBX {
	const char* const sPyramid = "PyramidPart";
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
static Reflection::EnumPropDescriptor<PyramidInstance, RBX::PyramidInstance::NumSidesEnum> prop_sides("sides", "Part ", &PyramidInstance::getSides, &PyramidInstance::setSides, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<PyramidInstance, RBX::PyramidInstance::NumSidesEnum> prop_Sides("Sides", "Part ", &PyramidInstance::getSides, &PyramidInstance::setSides, Reflection::PropertyDescriptor::UI);

RBX::PyramidInstance::NumSidesEnum PyramidInstance::getSides() const
{
	return RBX::PyramidInstance::NumSidesEnum();
}

void PyramidInstance::setSides(RBX::PyramidInstance::NumSidesEnum value)
{
}
}
