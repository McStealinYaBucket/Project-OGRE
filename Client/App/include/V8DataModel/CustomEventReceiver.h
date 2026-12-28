/* V8DataModel/CustomEventReceiver.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<CustomEventReceiver, Instance> 0x34D38A (Creator 0x671C44);
     sCustomEventReceiver = "CustomEventReceiver".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/CustomEventReceiver.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sCustomEventReceiver;

	class CustomEventReceiver
		: public DescribedCreatable<CustomEventReceiver, Instance, sCustomEventReceiver>
	{
	public:
		CustomEventReceiver();
		~CustomEventReceiver();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x10];
		rbx::signal<void (float)> sourceValueChanged;	// +0x70
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> eventConnected;	// +0x74
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> eventDisconnected;	// +0x78

	public:
		RBX::Instance* getSource() const;
		void setSource(RBX::Instance* value);
		float getCurrentValue();
	};

} // namespace RBX
