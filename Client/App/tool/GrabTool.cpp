/* GrabTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "Tool/GrabTool.h"

#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/UserInputService.h"
#include "Tool/DragTool.h"
#include "FastLog.h"
LOGGROUP(MouseCommandLifetime)

namespace RBX {

const char* const sGrabTool = "Grab";

// FUNCTION: PLAYER 0x00980f60
// FUNCTION: STUDIO 0x00a4b100
GrabTool::GrabTool(Workspace* workspace) 
	: Named<MouseCommand, sGrabTool>(workspace)
	, cursor("ArrowCursor")
{
	FASTLOG1(FLog::MouseCommandLifetime, "GrabTool created: %p", this);
}

void GrabTool::onMouseIdle(const UIEvent& uiEvent)
{
	onMouseHover(uiEvent);
}

// STUB: PLAYER 0x00981010
// STUB: STUDIO 0x00a4b1b0
void GrabTool::onMouseHover(const UIEvent& uiEvent)
{
	PartInstance* foundPart = getUnlockedPartByLocalCharacter(uiEvent);

	UserInputService* userInputService = RBX::ServiceProvider::find<UserInputService>(workspace);

	if (!foundPart)
	{
		if (userInputService)
		{
			cursor = userInputService->getDefaultMouseCursor(false).toString();
		}
	}
	else if (foundPart->getPartLocked()) 
	{
		if (userInputService)
		{
			cursor = userInputService->getDefaultMouseCursor(true).toString();
		}
	}
	else 
	{
		cursor = "DragCursor";
	}
}

// FUNCTION: PLAYER 0x00981140
// FUNCTION: STUDIO 0x00a4b2e0
shared_ptr<MouseCommand> GrabTool::onMouseDown(const UIEvent& uiEvent)
{
	Vector3 hitPointWorld;
	if (PartInstance* dragPart = getUnlockedPartByLocalCharacter(uiEvent, hitPointWorld)) 
	{
		std::vector<Instance*> dragInstances;

		Instance* topSelectable = getTopSelectable3d(dragPart);
		if( !topSelectable ) return shared_ptr<MouseCommand>();

		dragInstances.push_back(topSelectable);

		return DragTool::onMouseDown(	dragPart, 
										hitPointWorld,
										dragInstances,				// will either be the part, or the model the part is in
										uiEvent,
										workspace,
										shared_ptr<Instance>());
	}

	return shared_ptr<MouseCommand>();
}

// FUNCTION: PLAYER 0x00980e90
// FUNCTION: STUDIO 0x00a4b030
GrabTool::~GrabTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "GrabTool destroyed: %p", this);
}

} // namespace
