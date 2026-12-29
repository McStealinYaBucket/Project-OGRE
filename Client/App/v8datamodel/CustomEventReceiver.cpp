/* CustomEventReceiver.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/CustomEventReceiver.h"
#include "V8DataModel/CustomEvent.h"
#include "V8DataModel/CollectionService.h"
#include "reflection/reflection.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::RefPropDescriptor<CustomEventReceiver, RBX::Instance> prop_Source("Source", "Data", &CustomEventReceiver::getSource, &CustomEventReceiver::setSource);
static Reflection::EventDesc<CustomEventReceiver, void (float)> event_SourceValueChanged(&CustomEventReceiver::sourceValueChanged, "SourceValueChanged", "newValue", Security::None);
static Reflection::BoundFuncDesc<CustomEventReceiver, float()> func_GetCurrentValue(&CustomEventReceiver::getCurrentValue, "GetCurrentValue", Security::None);
static Reflection::EventDesc<CustomEventReceiver, void (boost::shared_ptr<RBX::Instance>)> event_EventConnected(&CustomEventReceiver::eventConnected, "EventConnected", "event", Security::None);
static Reflection::EventDesc<CustomEventReceiver, void (boost::shared_ptr<RBX::Instance>)> event_EventDisconnected(&CustomEventReceiver::eventDisconnected, "EventDisconnected", "event", Security::None);
}

namespace RBX {

const char* const sCustomEventReceiver = "CustomEventReceiver";





// FUNCTION: PLAYER 0x00910e90
// FUNCTION: STUDIO 0x0093c310
void CustomEventReceiver::setSource(Instance* sourceEvent) {
	shared_ptr<CustomEvent> currentSourceEvent = this->sourceEvent.lock();
	if (sourceEvent == currentSourceEvent.get()) {
		return;
	}

	// disconnect from old sourceEvent if this was connected before
	if (currentSourceEvent.get() != NULL) {
		currentSourceEvent->removeReceiver(this);
		this->sourceEvent.reset();
		// send event only after internal state has been updated
		eventDisconnected(currentSourceEvent);
	}

	// connect to the new sourceEvent if it is not NULL
	if (sourceEvent != NULL) {
		CustomEvent* castSource = Instance::fastDynamicCast<CustomEvent>(sourceEvent);
		debugAssert(castSource != NULL);
		if (castSource != NULL) {
			castSource->addReceiver(this);
			this->sourceEvent = shared_from(castSource);
			if (getCurrentValue() != castSource->getPersistedCurrentValue()) {
				sourceValueChanged(castSource->getPersistedCurrentValue());
			}
			// send event only after internal state is updated
			eventConnected(shared_from(castSource));
		}
	}

	if (sourceEvent == NULL && getCurrentValue() != 0) {
		sourceValueChanged(0);
	}

	raisePropertyChanged(RBX::prop_Source);
}

// FUNCTION: PLAYER 0x009110d0
// FUNCTION: STUDIO 0x0093c550
void CustomEventReceiver::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if(oldProvider)
		oldProvider->create<CollectionService>()->removeInstance(shared_from(this));

	Super::onServiceProvider(oldProvider, newProvider);

	if(newProvider) {
		newProvider->create<CollectionService>()->addInstance(shared_from(this));
	} else {
		setSource(NULL);
	}
}


} // namespace RBX


// Randomized Locations for hackflags
namespace RBX 
{ 
    namespace Security
    {

    };
};

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x00910940
// FUNCTION: STUDIO 0x0093be30
//- RBX::Instance* CustomEventReceiver::getSource() const
//- {
//- STUB(0x93be30);
//- return NULL;
//- }

//- float CustomEventReceiver::getCurrentValue()
//- {
//- STUB(0x7f00004c);
//- return float();
//- }
}
