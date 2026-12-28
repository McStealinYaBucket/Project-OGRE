/* App/v8datamodel/UserInputService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/UserInputService.h"

namespace RBX {
	const char* const sUserInputService = "UserInputService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"

namespace RBX {

	// Not written yet (the member at +0x80 is not declared). STUB body so callers pair.
	// STUB: PLAYER 0x0069ff10
	// STUB: STUDIO 0x0083c6d0
	void UserInputService::setProcessToolCommandsSeparately(bool value)
	{
		STUB(0x0069ff10);
	}

} // namespace RBX

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x006a45d0
// FUNCTION: STUDIO 0x00840650
template<>
EnumDesc<UserInputService::SwipeDirection>::EnumDesc()
	: EnumDescriptor("SwipeDirection", typeid(UserInputService::SwipeDirection))
{
	addPair(UserInputService::DIRECTION_RIGHT, "Right");
	addPair(UserInputService::DIRECTION_LEFT, "Left");
	addPair(UserInputService::DIRECTION_UP, "Up");
	addPair(UserInputService::DIRECTION_DOWN, "Down");
}

template<>
const Type& Type::getSingleton<UserInputService::SwipeDirection>()
{
	return EnumDesc<UserInputService::SwipeDirection>::singleton();
}

template<> EnumRegistrar<UserInputService::SwipeDirection> EnumRegistrar<UserInputService::SwipeDirection>::registrar(0);
template<> TypeRegistrar<UserInputService::SwipeDirection> TypeRegistrar<UserInputService::SwipeDirection>::registrar(0);

} // namespace Reflection
} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/InputObject.h"
namespace RBX {
static Reflection::PropDescriptor<UserInputService, bool> prop_TouchEnabled("TouchEnabled", "Data", &UserInputService::getTouchEnabled, NULL);
static Reflection::PropDescriptor<UserInputService, bool> prop_KeyboardEnabled("KeyboardEnabled", "Data", &UserInputService::getKeyboardEnabled, NULL);
static Reflection::PropDescriptor<UserInputService, bool> prop_MouseEnabled("MouseEnabled", "Data", &UserInputService::getMouseEnabled, NULL);
static Reflection::PropDescriptor<UserInputService, bool> prop_GamepadEnabled("GamepadEnabled", "Data", &UserInputService::getGamepadEnabled, NULL);
static Reflection::PropDescriptor<UserInputService, bool> prop_ModalEnabled("ModalEnabled", "Behavior", &UserInputService::getModalEnabled, &UserInputService::setModalEnabled, Reflection::PropertyDescriptor::SCRIPTING);
static Reflection::EventDesc<UserInputService, void (G3D::Vector2)> event_TouchTap(&UserInputService::touchTapSignal, "TouchTap", "position", Security::Roblox);
static Reflection::EventDesc<UserInputService, void (float, float)> event_TouchPinch(&UserInputService::touchPinchSignal, "TouchPinch", "scale", "velocity", Security::Roblox);
static Reflection::EventDesc<UserInputService, void (RBX::UserInputService::SwipeDirection)> event_TouchSwipe(&UserInputService::touchSwipeSignal, "TouchSwipe", "swipeDirection", Security::Roblox);
static Reflection::EventDesc<UserInputService, void (G3D::Vector2)> event_TouchLongPress(&UserInputService::touchLongPressSignal, "TouchLongPress", "position", Security::Roblox);
static Reflection::EventDesc<UserInputService, void (float, float)> event_TouchRotate(&UserInputService::touchRotateSignal, "TouchRotate", "rotation", "velocity", Security::Roblox);
static Reflection::EventDesc<UserInputService, void (RBX::InputObject)> event_TouchStarted(&UserInputService::touchStartedSignal, "TouchStarted", "touch", Security::Roblox);
static Reflection::EventDesc<UserInputService, void (RBX::InputObject)> event_TouchMoved(&UserInputService::touchMovedSignal, "TouchMoved", "touch", Security::Roblox);
static Reflection::EventDesc<UserInputService, void (RBX::InputObject)> event_TouchEnded(&UserInputService::touchEndedSignal, "TouchEnded", "touch", Security::Roblox);

// STUB: STUDIO 0x0083c3e0
bool UserInputService::getTouchEnabled() const
{
	return bool();
}

// STUB: STUDIO 0x0083c460
bool UserInputService::getKeyboardEnabled() const
{
	return bool();
}

// STUB: STUDIO 0x0083c4e0
bool UserInputService::getMouseEnabled() const
{
	return bool();
}

// STUB: STUDIO 0x0083c560
bool UserInputService::getGamepadEnabled() const
{
	return bool();
}

// STUB: STUDIO 0x0083c360
bool UserInputService::getModalEnabled() const
{
	return bool();
}

// STUB: STUDIO 0x0083c2d0
void UserInputService::setModalEnabled(bool value)
{
}
}
