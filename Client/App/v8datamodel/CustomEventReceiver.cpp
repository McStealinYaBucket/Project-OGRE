/* App/v8datamodel/CustomEventReceiver.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/CustomEventReceiver.h"

namespace RBX {
	const char* const sCustomEventReceiver = "CustomEventReceiver";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0078aef0
// STUB: STUDIO 0x00739040
CustomEventReceiver::CustomEventReceiver() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::RefPropDescriptor<CustomEventReceiver, RBX::Instance> prop_Source("Source", "Data", &CustomEventReceiver::getSource, &CustomEventReceiver::setSource);
static Reflection::EventDesc<CustomEventReceiver, void (float)> event_SourceValueChanged(&CustomEventReceiver::sourceValueChangedSignal, "SourceValueChanged", "newValue", Security::None);
static Reflection::BoundFuncDesc<CustomEventReceiver, float()> func_GetCurrentValue(&CustomEventReceiver::getCurrentValue, "GetCurrentValue", Security::None);
static Reflection::EventDesc<CustomEventReceiver, void (boost::shared_ptr<RBX::Instance>)> event_EventConnected(&CustomEventReceiver::eventConnectedSignal, "EventConnected", "event", Security::None);
static Reflection::EventDesc<CustomEventReceiver, void (boost::shared_ptr<RBX::Instance>)> event_EventDisconnected(&CustomEventReceiver::eventDisconnectedSignal, "EventDisconnected", "event", Security::None);

// STUB: STUDIO 0x0093be30
RBX::Instance* CustomEventReceiver::getSource() const
{
	return NULL;
}

// STUB: STUDIO 0x0093c310
void CustomEventReceiver::setSource(RBX::Instance* value)
{
}

float CustomEventReceiver::getCurrentValue()
{
	return float();
}
}
