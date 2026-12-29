/* App/v8datamodel/NotificationBox.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/NotificationBox.h"

namespace RBX {
	const char* const sNotificationBox = "NotificationBox";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x006c4320
// STUB: STUDIO 0x00856d80
NotificationBox::NotificationBox() {}
}

#include "decomp.h"

namespace RBX {
	// Reached through the HeartbeatInstance vftable, STUDIO 0x00857000.
	void NotificationBox::onHeartbeat(const Heartbeat& event)
	{
		STUB(0x00857000);
	}
}
