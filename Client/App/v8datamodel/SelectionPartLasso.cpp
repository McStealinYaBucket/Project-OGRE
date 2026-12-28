/* App/v8datamodel/SelectionPartLasso.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/SelectionPartLasso.h"

namespace RBX {
	const char* const sSelectionPartLasso = "SelectionPartLasso";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00938f30
// STUB: STUDIO 0x009625b0
SelectionPartLasso::SelectionPartLasso() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::RefPropDescriptor<SelectionPartLasso, RBX::PartInstance> prop_Part("Part", "Data", &SelectionPartLasso::getPart, &SelectionPartLasso::setPart);

RBX::PartInstance* SelectionPartLasso::getPart() const
{
	return NULL;
}

// STUB: STUDIO 0x00961b30
void SelectionPartLasso::setPart(RBX::PartInstance* value)
{
}
}
