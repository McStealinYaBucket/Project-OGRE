/* App/v8datamodel/ScriptInformationProvider.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ScriptInformationProvider.h"

namespace RBX {
	const char* const sScriptInformationProvider = "ScriptInformationProvider";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"

namespace RBX {

	// Not written yet (assigns the string member at +0xac). STUB body so callers pair.
	// FUNCTION: PLAYER 0x00652d70
	// FUNCTION: STUDIO 0x007cb930
	void ScriptInformationProvider::setAssetUrl(std::string url)
	{
		assetUrl = url;
	}

} // namespace RBX

namespace RBX {
// STUB: PLAYER 0x007e1c80
// STUB: STUDIO 0x008a71b0
ScriptInformationProvider::ScriptInformationProvider() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<ScriptInformationProvider, void(std::string)> func_setAssetUrl(&ScriptInformationProvider::setAssetUrl_reflected, "SetAssetUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<ScriptInformationProvider, void(std::string)> func_setAccessKey(&ScriptInformationProvider::setAccessKey, "SetAccessKey", "access", Security::Roblox);

void ScriptInformationProvider::setAssetUrl_reflected(std::string arg1)
{
	STUB(0x7f0000d5);
}

// FUNCTION: PLAYER 0x007de4f0
// FUNCTION: STUDIO 0x008a3ae0
void ScriptInformationProvider::setAccessKey(std::string arg1)
{
	accessKey = arg1;
}
}

#include "decomp.h"
namespace RBX {
	// Reached through the HeartbeatInstance vftable (2013 RTTI: base at +0x60).
	void ScriptInformationProvider::onHeartbeat(const Heartbeat& event)
	{
		STUB(0x7d0001f0);
	}
}
