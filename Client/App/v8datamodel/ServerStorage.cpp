/* App/v8datamodel/ServerStorage.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ServerStorage.h"

namespace RBX {
	const char* const sServerStorage = "ServerStorage";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// FUNCTION: PLAYER 0x00707fd0
// FUNCTION: STUDIO 0x008171f0
ServerStorage::ServerStorage()
{
	setName(sServerStorage);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8DataModel/GameBasicSettings.h"
#include "network/Players.h"
#include "decomp.h"
namespace RBX {
// STUB: PLAYER 0x00707f10
// STUB: STUDIO 0x008170d0
bool ServerStorage::askAddChild(const Instance* instance) const
{
	return RBX::Network::Players::backendProcessing(this) || RBX::GameBasicSettings::singleton().inStudioMode();
}
}
// --- end of 2016 members ---
