/* App/v8datamodel/ChangeHistoryService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ChangeHistoryService.h"

namespace RBX {
	const char* const sChangeHistoryService = "ChangeHistoryService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {

// mac: 0x2CF1D0 calls clearWaypoints (waypoint list at +29/+116). TODO: body.
void ChangeHistoryService::clearWaypoints()
{
}

// mac: 0x2D3952: doCloseDataModel setEnabled(false). TODO: body.
void ChangeHistoryService::setEnabled(bool enabled)
{
	(void)enabled;
}

} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<ChangeHistoryService, void(bool)> func_SetEnabled(&ChangeHistoryService::setEnabled_reflected, "SetEnabled", "state", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, void(std::string)> func_SetWaypoint(&ChangeHistoryService::setWaypoint, "SetWaypoint", "name", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, void()> func_ResetWaypoints(&ChangeHistoryService::resetWaypoints, "ResetWaypoints", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, void()> func_Redo(&ChangeHistoryService::redo, "Redo", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, void()> func_Undo(&ChangeHistoryService::undo, "Undo", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, boost::shared_ptr<const RBX::Reflection::Tuple>()> func_GetCanUndo(&ChangeHistoryService::getCanUndo, "GetCanUndo", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, boost::shared_ptr<const RBX::Reflection::Tuple>()> func_GetCanRedo(&ChangeHistoryService::getCanRedo, "GetCanRedo", Security::LocalUser);

// STUB: STUDIO 0x006da750
void ChangeHistoryService::setEnabled_reflected(bool arg1)
{
}

// STUB: STUDIO 0x006da200
void ChangeHistoryService::setWaypoint(std::string arg1)
{
}

// STUB: STUDIO 0x006da2a0
void ChangeHistoryService::resetWaypoints()
{
}

// STUB: STUDIO 0x006d7d00
void ChangeHistoryService::redo()
{
}

// STUB: STUDIO 0x006d7ec0
void ChangeHistoryService::undo()
{
}

// STUB: STUDIO 0x006d7710
boost::shared_ptr<const RBX::Reflection::Tuple> ChangeHistoryService::getCanUndo()
{
	return boost::shared_ptr<const RBX::Reflection::Tuple>();
}

// STUB: STUDIO 0x006d7900
boost::shared_ptr<const RBX::Reflection::Tuple> ChangeHistoryService::getCanRedo()
{
	return boost::shared_ptr<const RBX::Reflection::Tuple>();
}
}
