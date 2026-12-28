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

ClickDetector::~ClickDetector()
{
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::RemoteEventDesc<ClickDetector, void (boost::shared_ptr<RBX::Instance>)> desc_MouseClick(&ClickDetector::mouseClickSignal, "MouseClick", "playerWhoClicked", Security::None, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<ClickDetector, void (boost::shared_ptr<RBX::Instance>)> dep_MouseClick(&ClickDetector::mouseClickSignal, "mouseClick", "playerWhoClicked", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<ClickDetector, void (boost::shared_ptr<RBX::Instance>)> desc_MouseHoverEnter(&ClickDetector::mouseHoverSignal, "MouseHoverEnter", "playerWhoHovered", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ClickDetector, void (boost::shared_ptr<RBX::Instance>)> desc_MouseHoverLeave(&ClickDetector::mouseHoverLeaveSignal, "MouseHoverLeave", "playerWhoHovered", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::BoundProp<float> propMaxActivationDistance("MaxActivationDistance", "Data", &ClickDetector::maxActivationDistance);

}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
