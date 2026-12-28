/* App/v8datamodel/RemoteFunction.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"
#include "decomp.h"

#include "V8DataModel/RemoteFunction.h"

namespace RBX {
	const char* const sRemoteFunction = "RemoteFunction";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0094a730
// STUB: STUDIO 0x00978b70
RemoteFunction::RemoteFunction()
	: DescribedCreatable<RemoteFunction, Instance, sRemoteFunction>("RemoteFunction")
{
	STUB(0x978b70);
}

RemoteFunction::~RemoteFunction()
{
}
}

#include "Network/Player.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundYieldFuncDesc<RemoteFunction, boost::shared_ptr<const RBX::Reflection::Tuple>(boost::shared_ptr<const RBX::Reflection::Tuple>)> func_InvokeServer(&RemoteFunction::invokeServer, "InvokeServer", "arguments", Security::None);
static Reflection::BoundYieldFuncDesc<RemoteFunction, boost::shared_ptr<const RBX::Reflection::Tuple>(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<const RBX::Reflection::Tuple>)> func_InvokeClient(&RemoteFunction::invokeClient, "InvokeClient", "player", "arguments", Security::None);
static Reflection::RemoteEventDesc<RemoteFunction, void (int, boost::shared_ptr<RBX::Instance>, boost::shared_ptr<const RBX::Reflection::Tuple>)> event_RemoteOnInvokeServer(&RemoteFunction::remoteOnInvokeServer, "RemoteOnInvokeServer", "id", "player", "arguments", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<RemoteFunction, void (int, boost::shared_ptr<const RBX::Reflection::Tuple>)> event_RemoteOnInvokeClient(&RemoteFunction::remoteOnInvokeClient, "RemoteOnInvokeClient", "id", "arguments", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<RemoteFunction, void (int, boost::shared_ptr<const RBX::Reflection::Tuple>)> event_RemoteOnInvokeSuccess(&RemoteFunction::remoteOnInvokeSuccess, "RemoteOnInvokeSuccess", "id", "arguments", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<RemoteFunction, void (int, std::string)> event_RemoteOnInvokeError(&RemoteFunction::remoteOnInvokeError, "RemoteOnInvokeError", "id", "arguments", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);

// STUB: PLAYER 0x0094d8b0
// STUB: STUDIO 0x0097bc70
void RemoteFunction::invokeServer(boost::shared_ptr<const RBX::Reflection::Tuple> arg1, boost::function<void(boost::shared_ptr<const RBX::Reflection::Tuple>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x97bc70);
}

// STUB: PLAYER 0x0094bfc0
// STUB: STUDIO 0x0097a380
void RemoteFunction::invokeClient(boost::shared_ptr<RBX::Instance> arg1, boost::shared_ptr<const RBX::Reflection::Tuple> arg2, boost::function<void(boost::shared_ptr<const RBX::Reflection::Tuple>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x97a380);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {



}
