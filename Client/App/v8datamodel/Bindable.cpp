/* Bindable.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2011 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Bindable.h"
#include "FastLog.h"
#include "V8DataModel/BindableEvent.h"
#include "V8DataModel/BindableFunction.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<BindableEvent, void(boost::shared_ptr<const RBX::Reflection::Tuple>)> func_Fire(&BindableEvent::fire, "Fire", "arguments", Security::None);
static Reflection::EventDesc<BindableEvent, void (boost::shared_ptr<const RBX::Reflection::Tuple>)> event_Event(&BindableEvent::event, "Event", "arguments", Security::None);
static Reflection::BoundYieldFuncDesc<BindableFunction, boost::shared_ptr<const RBX::Reflection::Tuple>(boost::shared_ptr<const RBX::Reflection::Tuple>)> func_Invoke(&BindableFunction::invoke, "Invoke", "arguments", Security::None);
}

namespace RBX {

	const char* const sBindableFunction = "BindableFunction";

#if 0
	const char* const sPropertyInstance = "Property";
#endif

	const char* const sBindableEvent = "BindableEvent";

	void BindableFunction::processQueue(const OnInvokeCallback& oldValue)
	{
		if (onInvoke.empty())
			return;

		while (!queue.empty())
		{
			// Copy it to the stack to avoid re-entrancy bugs
			const Invocation invocation = queue.front();
			queue.pop();

            onInvoke(invocation.arguments, invocation.resumeFunction, invocation.errorFunction);
		}
	}

	// STUB: PLAYER 0x0093c110
// STUB: STUDIO 0x0096a4e0
void BindableFunction::invoke(shared_ptr<const Reflection::Tuple> arguments, boost::function<void(shared_ptr<const Reflection::Tuple>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (onInvoke.empty())
		{
			Invocation invocation = {arguments, resumeFunction, errorFunction};
			queue.push(invocation);
			return;
		}

        onInvoke(arguments, resumeFunction, errorFunction);
	}

	bool BindableFunction::askSetParent( const Instance* instance ) const
	{
		return true;
	}

	// FUNCTION: PLAYER 0x0093cd90
// FUNCTION: STUDIO 0x0096b240
void BindableEvent::fire(boost::shared_ptr<const RBX::Reflection::Tuple> arguments)
{
		event(arguments);

}

	bool BindableEvent::askSetParent( const Instance* instance ) const
	{
		return true;
	}

#if 0
	void PropertyInstance::fireValueChanged()
	{
		valueChanged(getCallback());
	}
	Reflection::Variant PropertyInstance::getValue()
	{
		return getCallback();
	}
	void PropertyInstance::setValue(const Reflection::Variant& value)
	{
		setCallback(value);
	}
#endif

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x0078b7f0
// FUNCTION: STUDIO 0x00739ef0
//- BindableEvent::BindableEvent()
//- {
//- STUB(0x7d0002f9);
//- }
}
