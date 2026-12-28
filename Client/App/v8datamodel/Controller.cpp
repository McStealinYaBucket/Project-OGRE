/* App/v8datamodel/Controller.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/Controller.h"

namespace RBX {
	const char* const sController = "Controller";
	Controller::Controller() {}

Controller::~Controller()
{
}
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

#include "rbx/DenseHashSet.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Button.h"
namespace RBX {
static Reflection::BoundFuncDesc<Controller, void(RBX::Controller::Button, std::string)> func_BindButton(&Controller::bindButton, "BindButton", "button", "caption", Security::None);
static Reflection::BoundFuncDesc<Controller, void(RBX::Controller::Button, std::string)> dep_bindButton(&Controller::bindButton_2013, "bindButton", "button", "caption", Security::None, Reflection::Descriptor::Attributes::deprecated(func_BindButton));
static Reflection::BoundFuncDesc<Controller, void(RBX::Controller::Button)> controller_unbindButton(&Controller::unbindButton, "UnbindButton", "button", Security::None);
static Reflection::BoundFuncDesc<Controller, bool(RBX::Controller::Button)> controller_getButton(&Controller::getButton, "GetButton", "button", Security::None);
static Reflection::BoundFuncDesc<Controller, bool(RBX::Controller::Button)> dep_getButton(&Controller::getButton_2013, "getButton", "button", Security::None, Reflection::Descriptor::Attributes::deprecated(controller_getButton));
static Reflection::EventDesc<Controller, void (RBX::Controller::Button)> event_ButtonChanged(&Controller::buttonChangedSignal, "ButtonChanged", "button", Security::None);

void Controller::bindButton(RBX::Controller::Button arg1, std::string arg2)
{
	STUB(0x7f0000bb);
}

void Controller::bindButton_2013(RBX::Controller::Button arg1, std::string arg2)
{
	STUB(0x7f0000bc);
}

// STUB: PLAYER 0x006e5b90
// STUB: STUDIO 0x008136e0
void Controller::unbindButton(RBX::Controller::Button arg1)
{
	STUB(0x8136e0);
}

bool Controller::getButton(RBX::Controller::Button arg1)
{
	STUB(0x7f0000bd);
	return bool();
}

bool Controller::getButton_2013(RBX::Controller::Button arg1)
{
	STUB(0x7f0000be);
	return bool();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {



}
