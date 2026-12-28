/* App/v8datamodel/RemoteEvent.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/RemoteEvent.h"

namespace RBX {
	const char* const sRemoteEvent = "RemoteEvent";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0094c7d0
// STUB: STUDIO 0x0097ab90
RemoteEvent::RemoteEvent()
	: DescribedCreatable<RemoteEvent, Instance, sRemoteEvent>("RemoteEvent")
{
}
}

#include "Network/Player.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<RemoteEvent, void(boost::shared_ptr<const RBX::Reflection::Tuple>)> func_FireServer(&RemoteEvent::fireServer, "FireServer", "arguments", Security::None);
static Reflection::BoundFuncDesc<RemoteEvent, void(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<const RBX::Reflection::Tuple>)> func_FireClient(&RemoteEvent::fireClient, "FireClient", "player", "arguments", Security::None);
static Reflection::BoundFuncDesc<RemoteEvent, void(boost::shared_ptr<const RBX::Reflection::Tuple>)> func_FireAllClients(&RemoteEvent::fireAllClients, "FireAllClients", "arguments", Security::None);

// STUB: PLAYER 0x0094c910
// STUB: STUDIO 0x0097acd0
void RemoteEvent::fireServer(boost::shared_ptr<const RBX::Reflection::Tuple> arg1)
{
	STUB(0x97acd0);
}

// STUB: PLAYER 0x0094cb30
// STUB: STUDIO 0x0097aef0
void RemoteEvent::fireClient(boost::shared_ptr<RBX::Instance> arg1, boost::shared_ptr<const RBX::Reflection::Tuple> arg2)
{
	STUB(0x97aef0);
}

// STUB: PLAYER 0x0094cd40
// STUB: STUDIO 0x0097b100
void RemoteEvent::fireAllClients(boost::shared_ptr<const RBX::Reflection::Tuple> arg1)
{
	STUB(0x97b100);
}
}
