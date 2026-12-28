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

CustomEvent::~CustomEvent()
{
}
}

#include "V8DataModel/CustomEventReceiver.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<CustomEvent, float> prop_PersistedCurrentValue("PersistedCurrentValue", "Data", &CustomEvent::getPersistedCurrentValue, &CustomEvent::setPersistedCurrentValue, Reflection::PropertyDescriptor::STREAMING);
static Reflection::BoundFuncDesc<CustomEvent, void(float)> func_SetValue(&CustomEvent::setCurrentValue, "SetValue", "newValue", Security::None);
static Reflection::BoundFuncDesc<CustomEvent, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetAttachedReceivers(&CustomEvent::getAttachedReceivers, "GetAttachedReceivers", Security::None);
static Reflection::EventDesc<CustomEvent, void (boost::shared_ptr<RBX::Instance>)> event_ReceiverConnected(&CustomEvent::receiverConnected, "ReceiverConnected", "receiver", Security::None);
static Reflection::EventDesc<CustomEvent, void (boost::shared_ptr<RBX::Instance>)> event_ReceiverDisconnected(&CustomEvent::receiverDisconnected, "ReceiverDisconnected", "receiver", Security::None);

float CustomEvent::getPersistedCurrentValue() const
{
		return currentValue;

}

// FUNCTION: PLAYER 0x00911990
// FUNCTION: STUDIO 0x0093cd20
void CustomEvent::setPersistedCurrentValue(float newValue)
{
		currentValue = G3D::clamp(newValue, 0 , 1);

}

// STUB: PLAYER 0x00911aa0
// STUB: STUDIO 0x0093cdb0
void CustomEvent::setCurrentValue(float arg1)
{
	STUB(0x93cdb0);
}

// STUB: PLAYER 0x00911cc0
// STUB: STUDIO 0x0093cfd0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> CustomEvent::getAttachedReceivers()
{
	STUB(0x93cfd0);
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
