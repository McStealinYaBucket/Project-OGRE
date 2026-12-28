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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::RefPropDescriptor<SelectionPartLasso, RBX::PartInstance> prop_Part("Part", "Data", &SelectionPartLasso::getPartDangerous, &SelectionPartLasso::setPart);

RBX::PartInstance* SelectionPartLasso::getPartDangerous() const
{
	STUB(0x7f0000c0);
	return NULL;
}

// STUB: PLAYER 0x00938600
// STUB: STUDIO 0x00961b30
void SelectionPartLasso::setPart(RBX::PartInstance* value)
{
	STUB(0x961b30);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
