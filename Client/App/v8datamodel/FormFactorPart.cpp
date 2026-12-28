/* App/v8datamodel/FormFactorPart.cpp — October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/FormFactorPart.h"

namespace RBX {
	const char* const sFormFactorPart = "FormFactorPart";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_FormFactor("FormFactor", "Part ", &FormFactorPart::getFormFactor, &FormFactorPart::setFormFactor, Reflection::PropertyDescriptor::UI);
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_formFactor("formFactor", "Part ", &FormFactorPart::getFormFactor, &FormFactorPart::setFormFactor, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_formFactorRaw("formFactorRaw", "Part ", &FormFactorPart::getFormFactorRaw, &FormFactorPart::setFormFactorRaw, Reflection::PropertyDescriptor::STREAMING);

RBX::PartInstance::FormFactor FormFactorPart::getFormFactor() const
{
	return RBX::PartInstance::FormFactor();
}

void FormFactorPart::setFormFactor(RBX::PartInstance::FormFactor value)
{
}

RBX::PartInstance::FormFactor FormFactorPart::getFormFactorRaw() const
{
	return RBX::PartInstance::FormFactor();
}

// STUB: STUDIO 0x0079f160
void FormFactorPart::setFormFactorRaw(RBX::PartInstance::FormFactor value)
{
}
}
