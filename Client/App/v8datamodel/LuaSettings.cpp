/* App/v8datamodel/LuaSettings.cpp -- October 2013 (Lua GC tuning item).
   See include/V8DataModel/LuaSettings.h for evidence. */

#include "stdafx.h"

#include "V8DataModel/LuaSettings.h"
#include "decomp.h"

namespace RBX {
	const char* const sLuaSettings = "LuaSettings";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
// LuaSettings registers in FactoryRegistration.cpp (2013: its classDescriptor copy 0x00788570).
}

namespace RBX {

// Out of line in 2013 (it follows the item ctor 0x0085e220 in LuaSettings.obj), which is why
// that ctor pushes the "LuaSettings" literal.
// FUNCTION: PLAYER 0x0085e360
// FUNCTION: STUDIO 0x00948980
LuaSettings::LuaSettings()
	: gcPause(200)
	, gcStepMul(200)
	, unknown104(0.03)
	, unknown112(2)
	, unknown116(0)
	, unknown120(false)
	, waitingThreadsBudget(0.1f)
{
	Instance::setName("Lua");
}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::LuaSettings, 0x88);

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<int> prop_GcPause("GcPause", "Garbage Collection", &LuaSettings::gcPause);
static Reflection::BoundProp<int> prop_GcStepMul("GcStepMul", "Garbage Collection", &LuaSettings::gcStepMul);
static Reflection::BoundProp<int> prop_GcLimit("GcLimit", "Garbage Collection", &LuaSettings::unknown112);
static Reflection::BoundProp<int> prop_GcFrequency("GcFrequency", "Garbage Collection", &LuaSettings::unknown116);
static Reflection::BoundProp<bool> prop_AreScriptStartsReported("AreScriptStartsReported", "Diagnostics", &LuaSettings::unknown120);
static Reflection::BoundProp<float> prop_WaitingThreadsBudget("WaitingThreadsBudget", "Settings", &LuaSettings::waitingThreadsBudget);

}
