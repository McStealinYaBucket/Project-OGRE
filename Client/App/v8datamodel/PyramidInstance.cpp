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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<PyramidInstance, RBX::PyramidInstance::NumSidesEnum> prop_sidesXML("sides", "Part ", &PyramidInstance::GetNumSides, &PyramidInstance::SetNumSides, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<PyramidInstance, RBX::PyramidInstance::NumSidesEnum> prop_sidesUI("Sides", "Part ", &PyramidInstance::GetNumSides, &PyramidInstance::SetNumSides, Reflection::PropertyDescriptor::UI);

RBX::PyramidInstance::NumSidesEnum PyramidInstance::GetNumSides() const
{
	STUB(0x7f00000f);
	return RBX::PyramidInstance::NumSidesEnum();
}

void PyramidInstance::SetNumSides(RBX::PyramidInstance::NumSidesEnum value)
{
	STUB(0x7f000010);
}
}
