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
TeleportService::TeleportService() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<TeleportService, void(int, std::string)> func_TeleportToSpawnByName(&TeleportService::teleportToSpawnByName, "TeleportToSpawnByName", "placeId", "spawnName", Security::None);
static Reflection::BoundFuncDesc<TeleportService, void(int)> func_Teleport(&TeleportService::teleport, "Teleport", "placeId", Security::None);
static Reflection::BoundFuncDesc<TeleportService, void(int, std::string)> func_TeleportImpl(&TeleportService::teleportImpl, "TeleportImpl", "placeId", "spawnName", Security::RobloxScript);
static Reflection::BoundFuncDesc<TeleportService, void()> func_TeleportCancel(&TeleportService::teleportCancel, "TeleportCancel", Security::RobloxScript);

// STUB: STUDIO 0x007ce910
void TeleportService::teleportToSpawnByName(int arg1, std::string arg2)
{
}

// STUB: STUDIO 0x007cea00
void TeleportService::teleport(int arg1)
{
}

// STUB: STUDIO 0x007cf6c0
void TeleportService::teleportImpl(int arg1, std::string arg2)
{
}

// STUB: STUDIO 0x007ce420
void TeleportService::teleportCancel()
{
}
}
