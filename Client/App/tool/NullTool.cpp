/* NullTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "Tool/NullTool.h"
#include "Humanoid/Humanoid.h"
#include "V8DataModel/Filters.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/UserController.h"
#include "Util/UserInputBase.h"
#include "Util/NavKeys.h"
#include "V8DataModel/ClickDetector.h"
#include "v8datamodel/UserInputService.h"
#include "Network/Players.h"

LOGGROUP(MouseCommandLifetime)
FASTFLAGVARIABLE(UseFixedRightMouseClickBehaviour, true)

namespace RBX {

const char* const sNewNullTool = "NewNullTool";

// FUNCTION: STUDIO 0x009f9c20
NullTool::NullTool(Workspace* workspace)
	: Named<MouseCommand, sNullTool>(workspace)
{
	FASTLOG1(FLog::MouseCommandLifetime, "NullTool created: %p", this);
}

// FUNCTION: STUDIO 0x009f9a70
NullTool::~NullTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "NullTool destroyed: %p", this);
}

NewNullTool::NewNullTool(Workspace* workspace) 
	: Named<MouseCommand, sNewNullTool>(workspace)
	, cursor("ArrowCursor")
	, hasWaypoint(false)
{
}



NewNullTool::~NewNullTool()
{}

bool NewNullTool::isInFirstPerson()
{
	// check to see if we're in first person or not
	if (ModelInstance* character = RBX::Network::Players::findLocalCharacter(workspace))
	{
		if (Humanoid* humanoid = Humanoid::modelIsCharacter(character))
		{
			if (PartInstance *head = humanoid->getHeadSlow())
			{
				if(head->getLocalTransparencyModifier() >= 0.99f)
				{
					// when the character's head is transparency = 1, means he's transparent due to close camera
					// = in fps
					return true;
				}
			}
		}
	}
	return false;
}

void NewNullTool::getIndicatedPart(const UIEvent& uiEvent,
		const bool& raiseClickEvent, PartInstance** instance,
		bool* clickable, Vector3* waypoint)
{
    FilterInvisibleNonColliding invisibleNonColliding;
    RBX::Network::Player* localPlayer = RBX::Network::Players::findLocalPlayer(DataModel::get(workspace));
    *instance = getPartByLocalCharacter(workspace, uiEvent, &invisibleNonColliding, *waypoint);
    *clickable = ClickDetector::isClickable(shared_from(*instance), distanceToCharacter(*waypoint), raiseClickEvent,localPlayer);
}




// STUB: PLAYER 0x008db060
// STUB: STUDIO 0x009fa070
void NewNullTool::onMouseIdle(const UIEvent& uiEvent)
{
	RBXASSERT(uiEvent.eventType == UIEvent::MOUSE_IDLE);
	PartInstance* foundPart;
	bool clickable;
	getIndicatedPart(uiEvent, false /*click event*/,
			&foundPart, &clickable, &waypoint);
	UserInputService* userInputService = RBX::ServiceProvider::find<UserInputService>(workspace);
	if(foundPart && clickable)
	{
		cursor = "DragCursor";
	}
	else if (!MouseCommand::isAdvArrowToolEnabled())
	{
		if (userInputService)
		{
			cursor = userInputService->getDefaultMouseCursor(false, true).toString();
		}
	}
	else 
	{
		shared_ptr<Network::Player> player = Network::Players::findAncestorPlayer(foundPart);
		RBX::Network::Player* localPlayer = RBX::Network::Players::findLocalPlayer(DataModel::get(workspace));
		if (localPlayer || player || RBX::Network::Players::serverIsPresent(DataModel::get(workspace)))
		{
			if (userInputService)
			{
				cursor = userInputService->getDefaultMouseCursor(false, true).toString();
			}
		}
		else
		{
			if (userInputService)
			{
				cursor = userInputService->getDefaultMouseCursor(true, true).toString();
			}
		}
	}
}
void NewNullTool::updateClickDetectorHover(const UIEvent& uiEvent)
{
	if( RBX::Network::Player* player = RBX::Network::Players::findLocalPlayer(DataModel::get(workspace)) )
	{
		if(PartInstance* newHoverPart = getPartByLocalCharacter(workspace, uiEvent))
		{
			if(newHoverPart != lastHoverPart.get()) // we were hovering on another part, tell that part we stopped hovering
			{
				ClickDetector::stopHover(lastHoverPart, player);
				ClickDetector::isHovered(newHoverPart, distanceToCharacter(newHoverPart->getTranslationUi()), true, player);
				lastHoverPart = shared_from(newHoverPart);
			}
		}
		else if (lastHoverPart) // we were hovering, but now we can't find a part, stop hovering
		{
			ClickDetector::stopHover(lastHoverPart, player);
			lastHoverPart = shared_ptr<PartInstance>();
		}
	}
}
// i.e. - mouse move
// STUB: PLAYER 0x008db330
// STUB: STUDIO 0x009fa340
void NewNullTool::onMouseHover(const UIEvent& uiEvent)
{
	RBXASSERT(uiEvent.eventType == UIEvent::MOUSE_MOVE);

    {
	if(rightMouseClickPart)
	{
		PartInstance* potentialNewRightMousePart = getPartByLocalCharacter(workspace, uiEvent);
		if(potentialNewRightMousePart != rightMouseClickPart.get()) // if we move the right mouse over another object in the middle of click, we reset rightmouse object
			rightMouseClickPart = shared_ptr<PartInstance>();
	}
    }

	updateClickDetectorHover(uiEvent);
	
	PartInstance* foundPart;
	bool clickable;
	getIndicatedPart(uiEvent, false /*click event*/,
			&foundPart, &clickable, &waypoint);

	UserInputService* userInputService = RBX::ServiceProvider::find<UserInputService>(workspace);

	if(foundPart && clickable)
	{
		cursor = "DragCursor";
	}
	else if (!MouseCommand::isAdvArrowToolEnabled())
	{
		if (userInputService)
		{
			cursor = userInputService->getDefaultMouseCursor(false, true).toString();
		}
	}
	else
	{
		RBX::Network::Player* localPlayer = RBX::Network::Players::findLocalPlayer(DataModel::get(workspace));
		shared_ptr<Network::Player> player = Network::Players::findAncestorPlayer(foundPart);

		if (localPlayer || player || RBX::Network::Players::serverIsPresent(DataModel::get(workspace)))
		{
			if (userInputService)
			{
				cursor = userInputService->getDefaultMouseCursor(false, true).toString();;
			}
		}
		else if (userInputService)
		{
			cursor = userInputService->getDefaultMouseCursor(true, true).toString();;
		}
	}
		
	hasWaypoint = false;
}

// STUB: PLAYER 0x008db4f0
// STUB: STUDIO 0x009fa500
shared_ptr<MouseCommand> NewNullTool::onRightMouseDown(const UIEvent& uiEvent)
{
    {
	if(PartInstance* part = getPartByLocalCharacter(workspace, uiEvent))
		rightMouseClickPart = shared_from(part);
    }
	return Super::onRightMouseDown(uiEvent);
}

// FUNCTION: PLAYER 0x008db5b0
// FUNCTION: STUDIO 0x009fa5c0
shared_ptr<MouseCommand> NewNullTool::onMouseDown(const UIEvent& uiEvent)
{
	PartInstance* foundPart;
	bool clickable;
	Vector3 hitPoint;
	getIndicatedPart(uiEvent, true /*click event*/,
			&foundPart, &clickable, &hitPoint);
	if (clickable) 
		return shared_from(this); // no click to move on a clickable brick

	return shared_from(this);
}

// STUB: PLAYER 0x008db6d0
// STUB: STUDIO 0x009fa6e0
shared_ptr<MouseCommand> NewNullTool::onRightMouseUp(const UIEvent& uiEvent)
{
    {
	if(rightMouseClickPart)
	{
		RBX::Network::Player* localPlayer = RBX::Network::Players::findLocalPlayer(workspace);
		bool clickable = ClickDetector::isClickable(rightMouseClickPart, distanceToCharacter(rightMouseClickPart->getTranslationUi()), true, localPlayer);
		rightMouseClickPart = shared_ptr<PartInstance>();
		if(clickable)
			return shared_from(this);
	}
	return Super::onRightMouseUp(uiEvent);
}
}

void NewNullTool::render3dAdorn(Adorn* adorn)
{
	Super::render3dAdorn(adorn);
}

} // namespace
