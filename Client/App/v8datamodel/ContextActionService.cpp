/* App/v8datamodel/ContextActionService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ContextActionService.h"

namespace RBX {
	const char* const sContextActionService = "ContextActionService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x008419e0
// STUB: STUDIO 0x0099e3b0
ContextActionService::ContextActionService() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<ContextActionService, bool> prop_ContextButtonEnabled("ContextButtonEnabled", "Behavior", &ContextActionService::getContextButtonEnabled, &ContextActionService::setContextButtonEnabled, Reflection::PropertyDescriptor::SCRIPTING);
static Reflection::BoundFuncDesc<ContextActionService, std::string()> func_GetCurrentLocalToolIcon(&ContextActionService::getCurrentLocalToolIcon, "GetCurrentLocalToolIcon", Security::None);
static Reflection::BoundFuncDesc<ContextActionService, void()> func_ActivateLocalTool(&ContextActionService::activateLocalTool, "ActivateLocalTool", Security::RobloxScript);
static Reflection::BoundFuncDesc<ContextActionService, void()> func_DeactivateLocalTool(&ContextActionService::deactivateLocalTool, "DeactivateLocalTool", Security::RobloxScript);
static Reflection::EventDesc<ContextActionService, void (boost::shared_ptr<RBX::Instance>)> event_LocalToolEquipped(&ContextActionService::localToolEquippedSignal, "LocalToolEquipped", "toolEquipped", Security::None);
static Reflection::EventDesc<ContextActionService, void (boost::shared_ptr<RBX::Instance>)> event_LocalToolUnequipped(&ContextActionService::localToolUnequippedSignal, "LocalToolUnequipped", "toolUnequipped", Security::None);

bool ContextActionService::getContextButtonEnabled() const
{
	return contextButtonEnabled;
}

// FUNCTION: STUDIO 0x0099d5f0
void ContextActionService::setContextButtonEnabled(bool value)
{
	if (contextButtonEnabled != value)
	{
		contextButtonEnabled = value;
		raisePropertyChanged(prop_ContextButtonEnabled);
	}
}

// STUB: STUDIO 0x0099e530
std::string ContextActionService::getCurrentLocalToolIcon()
{
	return std::string();
}

// STUB: STUDIO 0x0099e8b0
void ContextActionService::activateLocalTool()
{
}

// STUB: STUDIO 0x0099e8a0
void ContextActionService::deactivateLocalTool()
{
}
}
