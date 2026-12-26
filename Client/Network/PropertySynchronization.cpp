// Network/PropertySynchronization.cpp -- out-of-line 2013 stand-ins.

#include "stdafx.h"
#include "reflection/object.h"
#include "PropertySynchronization.h"
#include "decomp.h"

namespace RBX {
namespace Network {
namespace PropSync {

// The real body finds the property in Master's map and stores slaveVersion. That map is still
// a placeholder, so keep this separate from ServerReplicator.cpp to avoid same-TU STUB codegen.
// STUB: PLAYER 0x00578df0
// STUB: STUDIO 0x006580a0
__declspec(noinline) void Master::onReceivedAcknowledgement(Reflection::ConstProperty prop, int version)
{
	STUB(0x00578df0);
}

} // namespace PropSync
} // namespace Network
} // namespace RBX
