/* App/v8datamodel/Button.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/Button.h"

namespace RBX {
	const char* const sButton = "Button";
	Button::Button() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<Button, void(bool)> func_SetActive(&Button::setActive, "SetActive", "active", Security::LocalUser);

// STUB: STUDIO 0x007f9a50
void Button::setActive(bool arg1)
{
}
}
