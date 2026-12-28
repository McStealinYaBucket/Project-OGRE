/* V8DataModel/CustomEvent.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<CustomEvent, Instance> 0x34C33C (receiver side has no symbols — deferred);
     sCustomEvent = "CustomEvent".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/CustomEvent.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sCustomEvent;

	class CustomEvent
		: public DescribedCreatable<CustomEvent, Instance, sCustomEvent>
	{
	public:
		CustomEvent();
		~CustomEvent();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0xc];
		float currentValue;	// +0x6c
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> receiverConnected;	// +0x70
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> receiverDisconnected;	// +0x74

	public:
		float getPersistedCurrentValue() const;
		void setPersistedCurrentValue(float value);
		void setCurrentValue(float arg1);
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getAttachedReceivers();
	};

} // namespace RBX
