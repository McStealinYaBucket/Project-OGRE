/* App/v8datamodel/BindableEvent.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BindableEvent.h"

namespace RBX {
	const char* const sBindableEvent = "BindableEvent";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// FUNCTION: PLAYER 0x0078b7f0
// FUNCTION: STUDIO 0x00739ef0
BindableEvent::BindableEvent()
	: DescribedCreatable<BindableEvent, Instance, sBindableEvent>("Event")
{
}

BindableEvent::~BindableEvent()
{
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<BindableEvent, void(boost::shared_ptr<const RBX::Reflection::Tuple>)> func_Fire(&BindableEvent::fire, "Fire", "arguments", Security::None);
static Reflection::EventDesc<BindableEvent, void (boost::shared_ptr<const RBX::Reflection::Tuple>)> event_Event(&BindableEvent::event, "Event", "arguments", Security::None);

// STUB: PLAYER 0x0093cd90
// FUNCTION: STUDIO 0x0096b240
void BindableEvent::fire(boost::shared_ptr<const RBX::Reflection::Tuple> arguments)
{
		event(arguments);

}
}
