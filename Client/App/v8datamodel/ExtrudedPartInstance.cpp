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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<ExtrudedPartInstance, RBX::ExtrudedPartInstance::VisualTrussStyle> prop_style("style", "Part ", &ExtrudedPartInstance::getStyle, &ExtrudedPartInstance::setStyle, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<ExtrudedPartInstance, RBX::ExtrudedPartInstance::VisualTrussStyle> prop_Style("Style", "Part ", &ExtrudedPartInstance::getStyle, &ExtrudedPartInstance::setStyle, Reflection::PropertyDescriptor::UI);

RBX::ExtrudedPartInstance::VisualTrussStyle ExtrudedPartInstance::getStyle() const
{
	return RBX::ExtrudedPartInstance::VisualTrussStyle();
}

void ExtrudedPartInstance::setStyle(RBX::ExtrudedPartInstance::VisualTrussStyle value)
{
}
}
