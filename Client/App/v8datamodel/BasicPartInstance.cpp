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

#include "Util/FastFlags.h"
#include "V8World/Geometry.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<BasicPartInstance, RBX::BasicPartInstance::LegacyPartType> prop_shapeXml("shape", "Part ", &BasicPartInstance::getLegacyPartType, &BasicPartInstance::setLegacyPartTypeUi, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<BasicPartInstance, RBX::BasicPartInstance::LegacyPartType> prop_shapeUi("Shape", "Part ", &BasicPartInstance::getLegacyPartType, &BasicPartInstance::setLegacyPartTypeUi, Reflection::PropertyDescriptor::UI);

RBX::BasicPartInstance::LegacyPartType BasicPartInstance::getLegacyPartType() const
{
	STUB(0x7f0000c1);
	return RBX::BasicPartInstance::LegacyPartType();
}

void BasicPartInstance::setLegacyPartTypeUi(RBX::BasicPartInstance::LegacyPartType value)
{
	STUB(0x7f0000c2);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
