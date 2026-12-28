/* App/v8datamodel/HopperBin.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/HopperBin.h"

namespace RBX {
	const char* const sHopperBin = "HopperBin";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::EnumPropDescriptor<HopperBin, RBX::HopperBin::BinType> prop_BinType("BinType", "Data", &HopperBin::getBinType, &HopperBin::setBinType);
static Reflection::BoundFuncDesc<HopperBin, void()> func_ToggleSelect(&HopperBin::toggleSelect, "ToggleSelect", Security::RobloxScript);
static Reflection::BoundFuncDesc<HopperBin, void()> func_Disable(&HopperBin::disable, "Disable", Security::RobloxScript);

RBX::HopperBin::BinType HopperBin::getBinType() const
{
	return RBX::HopperBin::BinType();
}

// STUB: STUDIO 0x007b3040
void HopperBin::setBinType(RBX::HopperBin::BinType value)
{
}

void HopperBin::toggleSelect()
{
}

// STUB: STUDIO 0x007b36b0
void HopperBin::disable()
{
}
}
