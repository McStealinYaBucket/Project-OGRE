/* App/v8datamodel/CustomEvent.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/CustomEvent.h"

namespace RBX {
	const char* const sCustomEvent = "CustomEvent";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0078b0f0
// STUB: STUDIO 0x00739240
CustomEvent::CustomEvent() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<CustomEvent, float> prop_PersistedCurrentValue("PersistedCurrentValue", "Data", &CustomEvent::getPersistedCurrentValue, &CustomEvent::setPersistedCurrentValue, Reflection::PropertyDescriptor::STREAMING);
static Reflection::BoundFuncDesc<CustomEvent, void(float)> func_SetValue(&CustomEvent::setValue, "SetValue", "newValue", Security::None);
static Reflection::BoundFuncDesc<CustomEvent, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetAttachedReceivers(&CustomEvent::getAttachedReceivers, "GetAttachedReceivers", Security::None);
static Reflection::EventDesc<CustomEvent, void (boost::shared_ptr<RBX::Instance>)> event_ReceiverConnected(&CustomEvent::receiverConnectedSignal, "ReceiverConnected", "receiver", Security::None);
static Reflection::EventDesc<CustomEvent, void (boost::shared_ptr<RBX::Instance>)> event_ReceiverDisconnected(&CustomEvent::receiverDisconnectedSignal, "ReceiverDisconnected", "receiver", Security::None);

float CustomEvent::getPersistedCurrentValue() const
{
	return persistedCurrentValue;
}

// STUB: STUDIO 0x0093cd20
void CustomEvent::setPersistedCurrentValue(float value)
{
	if (persistedCurrentValue != value)
	{
		persistedCurrentValue = value;
		raisePropertyChanged(prop_PersistedCurrentValue);
	}
}

// STUB: STUDIO 0x0093cdb0
void CustomEvent::setValue(float arg1)
{
}

// STUB: STUDIO 0x0093cfd0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> CustomEvent::getAttachedReceivers()
{
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}
}
