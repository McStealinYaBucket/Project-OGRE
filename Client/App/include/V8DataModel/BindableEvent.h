/* V8DataModel/BindableEvent.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<BindableEvent, Instance> 0x347D08;
     sBindableEvent = "BindableEvent".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/BindableEvent.h */

#pragma once

#include "V8Tree/Instance.h"
#include "reflection/Type.h"

namespace RBX {

	extern const char* const sBindableEvent;

	class BindableEvent
		: public DescribedCreatable<BindableEvent, Instance, sBindableEvent>
	{
	public:
		BindableEvent();
		~BindableEvent();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		rbx::signal<void (boost::shared_ptr<const RBX::Reflection::Tuple>)> event;	// +0x60

	public:
		void fire(boost::shared_ptr<const RBX::Reflection::Tuple> arg1);
	};

} // namespace RBX
