/* App/v8datamodel/BasicPartInstance.cpp — October 2013 STUB (sName + empty reflection).
   TODO: full decompile (legacy part-type surface). */

#include "stdafx.h"

#include "V8DataModel/BasicPartInstance.h"

namespace RBX {
	const char* const sBasicPart = "Part";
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
static Reflection::EnumPropDescriptor<BasicPartInstance, RBX::BasicPartInstance::LegacyPartType> prop_shape("shape", "Part ", &BasicPartInstance::getShape, &BasicPartInstance::setShape, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<BasicPartInstance, RBX::BasicPartInstance::LegacyPartType> prop_Shape("Shape", "Part ", &BasicPartInstance::getShape, &BasicPartInstance::setShape, Reflection::PropertyDescriptor::UI);

RBX::BasicPartInstance::LegacyPartType BasicPartInstance::getShape() const
{
	return RBX::BasicPartInstance::LegacyPartType();
}

void BasicPartInstance::setShape(RBX::BasicPartInstance::LegacyPartType value)
{
}
}
