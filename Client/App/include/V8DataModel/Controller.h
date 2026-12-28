/* Controller.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"
#include "Util/IStepped.h"
#include "V8DataModel/Button.h"

namespace RBX {

	extern const char* const sController;

	class Controller
		: public Reflection::Described<Controller, sController, Instance>
		, public IStepped
	{
	public:
		// Names and values: EnumDesc ctor STUDIO 0x00813ea0.
		enum Button { JUMP_BUTTON = 32, DISMOUNT_BUTTON = 8 };
		Controller();
		~Controller();
		/*override*/ void onStepped(const Stepped& event) {}
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_6c[0x1c];
		rbx::signal<void (RBX::Controller::Button)> buttonChangedSignal;	// +0x88

	public:
		void bindButton(RBX::Controller::Button arg1, std::string arg2);
		void bindButton_2013(RBX::Controller::Button arg1, std::string arg2);
		void unbindButton(RBX::Controller::Button arg1);
		bool getButton(RBX::Controller::Button arg1);
		bool getButton_2013(RBX::Controller::Button arg1);
	};

} // namespace RBX
