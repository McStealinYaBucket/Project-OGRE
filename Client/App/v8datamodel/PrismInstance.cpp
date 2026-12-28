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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<PrismInstance, RBX::PrismInstance::NumSidesEnum> prop_sidesXML("sides", "Part ", &PrismInstance::GetNumSides, &PrismInstance::SetNumSides, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<PrismInstance, RBX::PrismInstance::NumSidesEnum> prop_sidesUI("Sides", "Part ", &PrismInstance::GetNumSides, &PrismInstance::SetNumSides, Reflection::PropertyDescriptor::UI);

RBX::PrismInstance::NumSidesEnum PrismInstance::GetNumSides() const
{
	STUB(0x7f0000a5);
	return RBX::PrismInstance::NumSidesEnum();
}

void PrismInstance::SetNumSides(RBX::PrismInstance::NumSidesEnum value)
{
	STUB(0x7f0000a6);
}
}
