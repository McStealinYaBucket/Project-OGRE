/* App/v8datamodel/Controller.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/Controller.h"

namespace RBX {
	const char* const sController = "Controller";
	Controller::Controller() {}
}

#include "reflection/EnumConverter.h"

namespace RBX {
namespace Reflection {
template<>
EnumDesc<Controller::Button>::EnumDesc()
	: EnumDescriptor("Button", typeid(Controller::Button))
{
	addPair(Controller::JUMP_BUTTON, "Jump");
	addPair(Controller::DISMOUNT_BUTTON, "Dismount");
}

template<>
const Type& Type::getSingleton<Controller::Button>()
{
	return EnumDesc<Controller::Button>::singleton();
}

template<> EnumRegistrar<Controller::Button> EnumRegistrar<Controller::Button>::registrar(0);
template<> TypeRegistrar<Controller::Button> TypeRegistrar<Controller::Button>::registrar(0);
} // namespace Reflection
} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Button.h"
namespace RBX {
static Reflection::BoundFuncDesc<Controller, void(RBX::Controller::Button, std::string)> func_BindButton(&Controller::bindButton, "BindButton", "button", "caption", Security::None);
static Reflection::BoundFuncDesc<Controller, void(RBX::Controller::Button, std::string)> func_bindButton(&Controller::bindButton_2013, "bindButton", "button", "caption", Security::None, Reflection::Descriptor::Attributes::deprecated(func_BindButton));
static Reflection::BoundFuncDesc<Controller, void(RBX::Controller::Button)> func_UnbindButton(&Controller::unbindButton, "UnbindButton", "button", Security::None);
static Reflection::BoundFuncDesc<Controller, bool(RBX::Controller::Button)> func_GetButton(&Controller::getButton, "GetButton", "button", Security::None);
static Reflection::BoundFuncDesc<Controller, bool(RBX::Controller::Button)> func_getButton(&Controller::getButton_2013, "getButton", "button", Security::None, Reflection::Descriptor::Attributes::deprecated(func_GetButton));
static Reflection::EventDesc<Controller, void (RBX::Controller::Button)> event_ButtonChanged(&Controller::buttonChangedSignal, "ButtonChanged", "button", Security::None);

void Controller::bindButton(RBX::Controller::Button arg1, std::string arg2)
{
}

void Controller::bindButton_2013(RBX::Controller::Button arg1, std::string arg2)
{
}

// STUB: STUDIO 0x008136e0
void Controller::unbindButton(RBX::Controller::Button arg1)
{
}

bool Controller::getButton(RBX::Controller::Button arg1)
{
	return bool();
}

bool Controller::getButton_2013(RBX::Controller::Button arg1)
{
	return bool();
}
}
