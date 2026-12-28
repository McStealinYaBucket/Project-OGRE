/* App/v8datamodel/ExtrudedPartInstance.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ExtrudedPartInstance.h"

namespace RBX {
	const char* const sExtrudedPart = "TrussPart";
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
static Reflection::EnumPropDescriptor<ExtrudedPartInstance, RBX::ExtrudedPartInstance::VisualTrussStyle> prop_styleXml("style", "Part ", &ExtrudedPartInstance::getVisualTrussStyle, &ExtrudedPartInstance::setVisualTrussStyle, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<ExtrudedPartInstance, RBX::ExtrudedPartInstance::VisualTrussStyle> prop_styleUi("Style", "Part ", &ExtrudedPartInstance::getVisualTrussStyle, &ExtrudedPartInstance::setVisualTrussStyle, Reflection::PropertyDescriptor::UI);

RBX::ExtrudedPartInstance::VisualTrussStyle ExtrudedPartInstance::getVisualTrussStyle() const
{
	STUB(0x7f000055);
	return RBX::ExtrudedPartInstance::VisualTrussStyle();
}

void ExtrudedPartInstance::setVisualTrussStyle(RBX::ExtrudedPartInstance::VisualTrussStyle value)
{
	STUB(0x7f000056);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
