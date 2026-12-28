/* App/v8datamodel/ClickDetector.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ClickDetector.h"

namespace RBX {
	const char* const sClickDetector = "ClickDetector";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x008b5030
// STUB: STUDIO 0x0093b5e0
ClickDetector::ClickDetector() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::RemoteEventDesc<ClickDetector, void (boost::shared_ptr<RBX::Instance>)> event_MouseClick(&ClickDetector::mouseClickSignal, "MouseClick", "playerWhoClicked", Security::None, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<ClickDetector, void (boost::shared_ptr<RBX::Instance>)> event_mouseClick(&ClickDetector::mouseClickSignal, "mouseClick", "playerWhoClicked", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<ClickDetector, void (boost::shared_ptr<RBX::Instance>)> event_MouseHoverEnter(&ClickDetector::mouseHoverEnterSignal, "MouseHoverEnter", "playerWhoHovered", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ClickDetector, void (boost::shared_ptr<RBX::Instance>)> event_MouseHoverLeave(&ClickDetector::mouseHoverLeaveSignal, "MouseHoverLeave", "playerWhoHovered", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::BoundProp<float> prop_MaxActivationDistance("MaxActivationDistance", "Data", &ClickDetector::maxActivationDistance);

}
