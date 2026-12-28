/* App/v8datamodel/VirtualUser.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/VirtualUser.h"

namespace RBX {
	const char* const sVirtualUser = "VirtualUser";
	VirtualUser::VirtualUser() {}
}

#include "Util/KeyCode.h"
#include "V8DataModel/InputObject.h"
#include "V8DataModel/UserController.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<VirtualUser, void()> func_StartRecording(&VirtualUser::startRecording, "StartRecording", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, std::string()> func_StopRecording(&VirtualUser::stopRecording, "StopRecording", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void()> func_CaptureController(&VirtualUser::captureInputDevice, "CaptureController", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_PressKey(&VirtualUser::pressKey, "TypeKey", "key", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_SetKeyDown(&VirtualUser::setKeyDown, "SetKeyDown", "key", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_SetKeyUp(&VirtualUser::setKeyUp, "SetKeyUp", "key", Security::LocalUser);

// STUB: PLAYER 0x00912fa0
// STUB: STUDIO 0x0093e220
void VirtualUser::startRecording()
{
	STUB(0x93e220);
}

// STUB: PLAYER 0x00912a00
// STUB: STUDIO 0x0093dd40
std::string VirtualUser::stopRecording()
{
	STUB(0x93dd40);
	return std::string();
}

// STUB: PLAYER 0x009139b0
// STUB: STUDIO 0x0093ec30
void VirtualUser::captureInputDevice()
{
	STUB(0x93ec30);
}

// STUB: PLAYER 0x00913f60
// STUB: STUDIO 0x0093f1e0
void VirtualUser::pressKey(std::string key)
{
		setKeyDown(key);
		setKeyUp(key);

}

// STUB: PLAYER 0x00913de0
// STUB: STUDIO 0x0093f060
void VirtualUser::setKeyDown(std::string arg1)
{
	STUB(0x93f060);
}

// STUB: PLAYER 0x00913ea0
// STUB: STUDIO 0x0093f120
void VirtualUser::setKeyUp(std::string arg1)
{
	STUB(0x93f120);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {





}
