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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_formFactorUi("FormFactor", "Part ", &FormFactorPart::getFormFactor, &FormFactorPart::setFormFactorUi, Reflection::PropertyDescriptor::UI);
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_FormFactorLegacy("formFactor", "Part ", &FormFactorPart::getFormFactor, &FormFactorPart::setFormFactorUi, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_FormFactorData("formFactorRaw", "Part ", &FormFactorPart::getFormFactorRaw, &FormFactorPart::setFormFactorXml, Reflection::PropertyDescriptor::STREAMING);

RBX::PartInstance::FormFactor FormFactorPart::getFormFactor() const
{
	STUB(0x7f000086);
	return RBX::PartInstance::FormFactor();
}

void FormFactorPart::setFormFactorUi(RBX::PartInstance::FormFactor value)
{
	STUB(0x7f000087);
}

RBX::PartInstance::FormFactor FormFactorPart::getFormFactorRaw() const
{
	STUB(0x7f000088);
	return RBX::PartInstance::FormFactor();
}

// STUB: PLAYER 0x00793bf0
// STUB: STUDIO 0x0079f160
void FormFactorPart::setFormFactorXml(RBX::PartInstance::FormFactor value)
{
	STUB(0x79f160);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
