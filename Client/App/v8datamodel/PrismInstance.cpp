/* App/v8datamodel/PrismInstance.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/PrismInstance.h"

namespace RBX {
	const char* const sPrism = "PrismPart";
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
static Reflection::EnumPropDescriptor<PrismInstance, RBX::PrismInstance::NumSidesEnum> prop_sides("sides", "Part ", &PrismInstance::getSides, &PrismInstance::setSides, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<PrismInstance, RBX::PrismInstance::NumSidesEnum> prop_Sides("Sides", "Part ", &PrismInstance::getSides, &PrismInstance::setSides, Reflection::PropertyDescriptor::UI);

RBX::PrismInstance::NumSidesEnum PrismInstance::getSides() const
{
	return RBX::PrismInstance::NumSidesEnum();
}

void PrismInstance::setSides(RBX::PrismInstance::NumSidesEnum value)
{
}
}
