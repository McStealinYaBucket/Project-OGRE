/* App/v8datamodel/SelectionLasso.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/SelectionLasso.h"

namespace RBX {
	const char* const sSelectionLasso = "SelectionLasso";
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
#include "V8DataModel/Humanoid.h"
namespace RBX {
static Reflection::RefPropDescriptor<SelectionLasso, RBX::Humanoid> prop_Humanoid("Humanoid", "Data", &SelectionLasso::getHumanoidDangerous, &SelectionLasso::setHumanoid);

RBX::Humanoid* SelectionLasso::getHumanoidDangerous() const
{
	STUB(0x7f0000ba);
	return NULL;
}

// STUB: PLAYER 0x00938500
// STUB: STUDIO 0x00961a30
void SelectionLasso::setHumanoid(RBX::Humanoid* value)
{
	STUB(0x961a30);
}
}
