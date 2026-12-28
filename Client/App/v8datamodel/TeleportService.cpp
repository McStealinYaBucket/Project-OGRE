/* App/v8datamodel/TeleportService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/TeleportService.h"

namespace RBX {
	const char* const sTeleportService = "TeleportService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0072a5a0
// STUB: STUDIO 0x007d06f0
TeleportService::TeleportService()
{
	setName("Teleport Service");
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<TeleportService, void(int, std::string)> func_TeleportToSpawnByName(&TeleportService::TeleportToSpawnByName, "TeleportToSpawnByName", "placeId", "spawnName", Security::None);
static Reflection::BoundFuncDesc<TeleportService, void(int)> func_Teleport(&TeleportService::Teleport, "Teleport", "placeId", Security::None);
static Reflection::BoundFuncDesc<TeleportService, void(int, std::string)> func_TeleportImpl(&TeleportService::teleportImpl, "TeleportImpl", "placeId", "spawnName", Security::RobloxScript);
static Reflection::BoundFuncDesc<TeleportService, void()> func_TeleportCancel(&TeleportService::TeleportCancel, "TeleportCancel", Security::RobloxScript);

// STUB: PLAYER 0x007287e0
// STUB: STUDIO 0x007ce910
void TeleportService::TeleportToSpawnByName(int arg1, std::string arg2)
{
	STUB(0x7ce910);
}

// STUB: PLAYER 0x007288d0
// STUB: STUDIO 0x007cea00
void TeleportService::Teleport(int arg1)
{
	STUB(0x7cea00);
}

// STUB: PLAYER 0x007294f0
// STUB: STUDIO 0x007cf6c0
void TeleportService::teleportImpl(int arg1, std::string arg2)
{
	STUB(0x7cf6c0);
}

// STUB: PLAYER 0x00728440
// STUB: STUDIO 0x007ce420
void TeleportService::TeleportCancel()
{
	STUB(0x7ce420);
}
}
