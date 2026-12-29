/* ToolMouseCommand.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "V8DataModel/ToolMouseCommand.h"
#include "V8DataModel/Tool.h"
#include "V8DataModel/Mouse.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ClickDetector.h"
#include "Humanoid/Humanoid.h"
#include "Network/Players.h"


#include "util/standardout.h"

FASTFLAG(UseFixedRightMouseClickBehaviour)

namespace RBX {

const char* const sToolMouseCommand = "ToolMouseCommand";

ToolMouseCommand::ToolMouseCommand(Workspace* workspace, Tool* tool)
	: Named<ScriptMouseCommand, sToolMouseCommand>(workspace)
	,tool(shared_from<Tool>(tool))
	,mouseIsDown(false)
{
	if (tool) {
		toolUnequipped = tool->unequippedSignal.connect(boost::bind(&ToolMouseCommand::onEvent_ToolUnequipped, this));
	}

}

void ToolMouseCommand::onEvent_ToolUnequipped()
{
	toolUnequipped.disconnect();
}

// STUB: PLAYER 0x008b7fe0
// STUB: STUDIO 0x009c6cb0
void ToolMouseCommand::updateTargetPoint(const UIEvent& uiEvent, bool replicate)
{
	Vector3 hitWorld;
	if (Humanoid* h = Humanoid::getLocalHumanoidFromContext(tool.get()))
	{
		if (!getPartByLocalCharacter(workspace, uiEvent, NULL, hitWorld)) 
		{
			RBX::RbxRay ray = getSearchRay(uiEvent);
			PartInstance* head = h->getHeadSlow();
			hitWorld = head ? head->getCoordinateFrame().translation : ray.origin();
			hitWorld += ray.direction();
		}
		if (replicate)
			h->setTargetPoint(hitWorld);
		else
			h->setTargetPointLocal(hitWorld);
	}
}

shared_ptr<MouseCommand> ToolMouseCommand::onRightMouseDown(const UIEvent& uiEvent)
{
	return Super::onRightMouseDown(uiEvent);
}

// STUB: PLAYER 0x008b8350
// STUB: STUDIO 0x009c7020
shared_ptr<MouseCommand> ToolMouseCommand::onMouseDown(const UIEvent& uiEvent)
{
	if(uiEvent.isCtrlEvent())
	{
		if(PartInstance* part = getPartByLocalCharacter(workspace, uiEvent))
			tryClickable(uiEvent,shared_from(part));
		return Super::onMouseUp(uiEvent);
	}

	mouseIsDown = true;
    
    // make sure the mouse has been updated when we fire this event (touch devices may not of updated recently)
    getMouse()->cacheInputObject(uiEvent);

	// These 2 lines needs to be in this order for proper replication,
	// propertyChanged item are added to the front of pending items list if the property belongs to player
	// items are sent from front to back
    //  we need to also update the target point before activate, but only locally (touch platforms need to ensure we have right target point before update)
    updateTargetPoint(uiEvent, false);
    
	tool->activate();
	updateTargetPoint(uiEvent, mouseIsDown);

	if (toolUnequipped.connected())
		return Super::onMouseDown(uiEvent);
	else
		return shared_ptr<MouseCommand>();		// will reset to default
}

// STUB: PLAYER 0x008b8290
// STUB: STUDIO 0x009c6f60
void ToolMouseCommand::onMouseHover(const UIEvent& uiEvent) 
{
    {
        if(rightMouseClickPart)
        {
            PartInstance* potentialNewRightMousePart = getPartByLocalCharacter(workspace, uiEvent);
            if(rightMouseClickPart && (potentialNewRightMousePart != rightMouseClickPart.get())) // if we move the right mouse over another object in the middle of click, we reset rightmouse object
                rightMouseClickPart = shared_ptr<PartInstance>();
        }
    }

	updateTargetPoint(uiEvent, mouseIsDown);

	return Super::onMouseHover(uiEvent);
}

// FUNCTION: PLAYER 0x008b8120
// FUNCTION: STUDIO 0x009c6e10
void ToolMouseCommand::onMouseIdle(const UIEvent& uiEvent) 
{
	updateTargetPoint(uiEvent, mouseIsDown);

	return Super::onMouseIdle(uiEvent);
}

bool ToolMouseCommand::tryClickable(const UIEvent& uiEvent, shared_ptr<PartInstance> part)
{
	bool clickable = false;
	if(part)
	{
		RBX::Network::Player* localPlayer = RBX::Network::Players::findLocalPlayer(tool.get());
		clickable = ClickDetector::isClickable(part, distanceToCharacter(part->getTranslationUi()), true, localPlayer);
	}

	return clickable;
}

// FUNCTION: PLAYER 0x008b8140
// FUNCTION: STUDIO 0x009c6df0
shared_ptr<MouseCommand> ToolMouseCommand::onRightMouseUp(const UIEvent& uiEvent)
{
	return Super::onRightMouseUp(uiEvent);
}

// FUNCTION: PLAYER 0x008b8160
// FUNCTION: STUDIO 0x009c6e30
shared_ptr<MouseCommand> ToolMouseCommand::onMouseUp(const UIEvent& uiEvent) 
{
	mouseIsDown = false;
	// These 2 lines needs to be in this order for proper replication,
	// propertyChanged item are added to the front of pending items list if the property belongs to player
	// items are sent from front to back 
	tool->deactivate();
	updateTargetPoint(uiEvent, true);

	return Super::onMouseUp(uiEvent);
}

} // namespace
