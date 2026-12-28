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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<ChangeHistoryService, void(bool)> func_SetEnabled(&ChangeHistoryService::setEnabled_reflected, "SetEnabled", "state", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, void(std::string)> func_SetWaypoint(&ChangeHistoryService::requestWaypoint2, "SetWaypoint", "name", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, void()> func_ResetWaypoints(&ChangeHistoryService::resetBaseWaypoint, "ResetWaypoints", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, void()> func_Redo(&ChangeHistoryService::playLua, "Redo", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, void()> func_Undo(&ChangeHistoryService::unplayLua, "Undo", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, boost::shared_ptr<const RBX::Reflection::Tuple>()> func_CanUndo(&ChangeHistoryService::canUnplay2, "GetCanUndo", Security::LocalUser);
static Reflection::BoundFuncDesc<ChangeHistoryService, boost::shared_ptr<const RBX::Reflection::Tuple>()> func_CanRedo(&ChangeHistoryService::canPlay2, "GetCanRedo", Security::LocalUser);

// STUB: PLAYER 0x0083a6a0
// STUB: STUDIO 0x006da750
void ChangeHistoryService::setEnabled_reflected(bool arg1)
{
	STUB(0x6da750);
}

// STUB: PLAYER 0x0083a150
// STUB: STUDIO 0x006da200
void ChangeHistoryService::requestWaypoint2(std::string arg1)
{
	STUB(0x6da200);
}

// STUB: PLAYER 0x0083a1f0
// STUB: STUDIO 0x006da2a0
void ChangeHistoryService::resetBaseWaypoint()
{
	STUB(0x6da2a0);
}

// STUB: PLAYER 0x00838170
// STUB: STUDIO 0x006d7d00
void ChangeHistoryService::playLua()
{
	STUB(0x6d7d00);
}

// STUB: PLAYER 0x00838330
// STUB: STUDIO 0x006d7ec0
void ChangeHistoryService::unplayLua()
{
	STUB(0x6d7ec0);
}

// STUB: PLAYER 0x00837b80
// STUB: STUDIO 0x006d7710
boost::shared_ptr<const RBX::Reflection::Tuple> ChangeHistoryService::canUnplay2()
{
	STUB(0x6d7710);
	return boost::shared_ptr<const RBX::Reflection::Tuple>();
}

// STUB: PLAYER 0x00837d70
// STUB: STUDIO 0x006d7900
boost::shared_ptr<const RBX::Reflection::Tuple> ChangeHistoryService::canPlay2()
{
	STUB(0x6d7900);
	return boost::shared_ptr<const RBX::Reflection::Tuple>();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {













}
