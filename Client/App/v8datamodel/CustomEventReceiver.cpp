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

CustomEventReceiver::~CustomEventReceiver()
{
}
}

#include "V8DataModel/CustomEvent.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::RefPropDescriptor<CustomEventReceiver, RBX::Instance> prop_Source("Source", "Data", &CustomEventReceiver::getSource, &CustomEventReceiver::setSource);
static Reflection::EventDesc<CustomEventReceiver, void (float)> event_SourceValueChanged(&CustomEventReceiver::sourceValueChanged, "SourceValueChanged", "newValue", Security::None);
static Reflection::BoundFuncDesc<CustomEventReceiver, float()> func_GetCurrentValue(&CustomEventReceiver::getCurrentValue, "GetCurrentValue", Security::None);
static Reflection::EventDesc<CustomEventReceiver, void (boost::shared_ptr<RBX::Instance>)> event_EventConnected(&CustomEventReceiver::eventConnected, "EventConnected", "event", Security::None);
static Reflection::EventDesc<CustomEventReceiver, void (boost::shared_ptr<RBX::Instance>)> event_EventDisconnected(&CustomEventReceiver::eventDisconnected, "EventDisconnected", "event", Security::None);

// STUB: PLAYER 0x00910940
// STUB: STUDIO 0x0093be30
RBX::Instance* CustomEventReceiver::getSource() const
{
	STUB(0x93be30);
	return NULL;
}

// STUB: PLAYER 0x00910e90
// STUB: STUDIO 0x0093c310
void CustomEventReceiver::setSource(RBX::Instance* value)
{
	STUB(0x93c310);
}

float CustomEventReceiver::getCurrentValue()
{
	STUB(0x7f00004c);
	return float();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}
