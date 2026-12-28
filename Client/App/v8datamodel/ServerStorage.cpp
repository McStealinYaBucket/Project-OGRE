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
