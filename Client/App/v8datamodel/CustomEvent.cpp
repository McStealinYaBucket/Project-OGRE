/* CustomEvent.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/CustomEvent.h"
#include "reflection/reflection.h"
#include "V8DataModel/CustomEventReceiver.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
Reflection::PropDescriptor<CustomEvent, float> CustomEvent::prop_PersistedCurrentValue("PersistedCurrentValue", "Data", &CustomEvent::getPersistedCurrentValue, &CustomEvent::setPersistedCurrentValue, Reflection::PropertyDescriptor::STREAMING);
static Reflection::BoundFuncDesc<CustomEvent, void(float)> func_SetValue(&CustomEvent::setCurrentValue, "SetValue", "newValue", Security::None);
static Reflection::BoundFuncDesc<CustomEvent, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetAttachedReceivers(&CustomEvent::getAttachedReceivers, "GetAttachedReceivers", Security::None);
static Reflection::EventDesc<CustomEvent, void (boost::shared_ptr<RBX::Instance>)> event_ReceiverConnected(&CustomEvent::receiverConnected, "ReceiverConnected", "receiver", Security::None);
static Reflection::EventDesc<CustomEvent, void (boost::shared_ptr<RBX::Instance>)> event_ReceiverDisconnected(&CustomEvent::receiverDisconnected, "ReceiverDisconnected", "receiver", Security::None);
}

namespace RBX {

const char* const sCustomEvent = "CustomEvent";





}

// Ours only (not in the 2016 file)
namespace RBX {
//- float CustomEvent::getPersistedCurrentValue() const
//- {
//- STUB(0x7d000082);
//- }

// FUNCTION: PLAYER 0x00911990
// FUNCTION: STUDIO 0x0093cd20
//- void CustomEvent::setPersistedCurrentValue(float newValue)
//- {
//- STUB(0x7d000081);
//- }

// FUNCTION: PLAYER 0x00911aa0
// FUNCTION: STUDIO 0x0093cdb0
//- void CustomEvent::setCurrentValue(float arg1)
//- {
//- STUB(0x93cdb0);
//- }

// FUNCTION: PLAYER 0x00911cc0
// FUNCTION: STUDIO 0x0093cfd0
//- boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> CustomEvent::getAttachedReceivers()
//- {
//- STUB(0x93cfd0);
//- return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
//- }
}
