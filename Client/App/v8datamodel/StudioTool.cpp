/* StudioTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/StudioTool.h"

#include "V8DataModel/StudioToolMouseCommand.h"
#include "V8DataModel/Mouse.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Workspace.h"
#include "Network/Players.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<StudioTool, bool> prop_Enabled("Enabled", "State", &StudioTool::getEnabled, &StudioTool::setEnabled);
}

namespace RBX
{

const char *const sStudioTool = "StudioTool";


StudioTool::StudioTool()
	:DescribedNonCreatable<StudioTool, Instance, sStudioTool>(sStudioTool)
	,enabled(false)
{}

// FUNCTION: PLAYER 0x00955e90
// FUNCTION: STUDIO 0x00992230
void StudioTool::setEnabled(bool value)
{
	if(enabled != value){
		enabled = value;
		raisePropertyChanged(prop_Enabled);
	}
}

void StudioTool::activate()
{
	activatedSignal();
}
void StudioTool::deactivate()
{
	deactivatedSignal();
}

shared_ptr<Mouse> StudioTool::onEquipping(Workspace* workspace)
{
	shared_ptr<StudioToolMouseCommand> studioToolMouseCommand = Creatable<MouseCommand>::create<StudioToolMouseCommand>(workspace, shared_from(this));
	workspace->setMouseCommand(studioToolMouseCommand);
	return studioToolMouseCommand->getMouse();
}
void StudioTool::equip(Workspace* workspace)
{
	equippedSignal(onEquipping(workspace));
}

void StudioTool::unequip()
{
	unequippedSignal();
}

}

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: STUDIO 0x00992220
//- bool StudioTool::getEnabled() const
//- {
//- STUB(0x992220);
//- return bool();
//- }
}
