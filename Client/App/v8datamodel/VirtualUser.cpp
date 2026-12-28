/* App/v8datamodel/VirtualUser.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/VirtualUser.h"

namespace RBX {
	const char* const sVirtualUser = "VirtualUser";
	VirtualUser::VirtualUser() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<VirtualUser, void()> func_StartRecording(&VirtualUser::startRecording, "StartRecording", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, std::string()> func_StopRecording(&VirtualUser::stopRecording, "StopRecording", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void()> func_CaptureController(&VirtualUser::captureController, "CaptureController", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_TypeKey(&VirtualUser::typeKey, "TypeKey", "key", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_SetKeyDown(&VirtualUser::setKeyDown, "SetKeyDown", "key", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_SetKeyUp(&VirtualUser::setKeyUp, "SetKeyUp", "key", Security::LocalUser);

// STUB: STUDIO 0x0093e220
void VirtualUser::startRecording()
{
}

// STUB: STUDIO 0x0093dd40
std::string VirtualUser::stopRecording()
{
	return std::string();
}

// STUB: STUDIO 0x0093ec30
void VirtualUser::captureController()
{
}

// STUB: STUDIO 0x0093f1e0
void VirtualUser::typeKey(std::string arg1)
{
}

// STUB: STUDIO 0x0093f060
void VirtualUser::setKeyDown(std::string arg1)
{
}

// STUB: STUDIO 0x0093f120
void VirtualUser::setKeyUp(std::string arg1)
{
}
}
