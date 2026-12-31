/* GameTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "Tool/GameTool.h"

#include "Tool/RunDragger.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "Tool/PartDragTool.h"
#include "FastLog.h"
LOGGROUP(MouseCommandLifetime)
#include "v8datamodel/UserInputService.h"
#include "Util/Sound.h"

namespace RBX {

const char* const sGameTool = "GameTool";

// FUNCTION: PLAYER 0x009819d0
// FUNCTION: STUDIO 0x00a4bb70
GameTool::GameTool(Workspace* workspace) 
	: Named<MouseCommand, sGameTool>(workspace)
{
	FASTLOG1(FLog::MouseCommandLifetime, "GameTool created: %p", this);	
}


void GameTool::onMouseIdle(const UIEvent& uiEvent)
{
	onMouseHover(uiEvent);
}

bool GameTool::draggablePart(const PartInstance* part, const Vector3& hitPoint) const
{
	return 	(	!part->getPartLocked() 
			&&	!part->lockedInPlace()
			&&	characterCanReach(hitPoint));
}

// STUB: PLAYER 0x00981ac0
// STUB: STUDIO 0x00a4bc60
void GameTool::onMouseHover(const UIEvent& uiEvent)
{
	if (uiEvent.windowSize.x==0 || uiEvent.windowSize.y==0)
		return;

	Vector3 hitPoint;
	PartInstance* foundPart = getUnlockedPartByLocalCharacter(uiEvent, hitPoint);

	UserInputService* userInputService = RBX::ServiceProvider::find<UserInputService>(workspace);
		
	if (!foundPart) 
	{
		if (userInputService)
		{
			cursor = userInputService->getDefaultMouseCursor(false).toString();
		}
	}
	else if (!draggablePart(foundPart, hitPoint)) 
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


// STUB: PLAYER 0x00981c20
// STUB: STUDIO 0x00a4bdc0
shared_ptr<MouseCommand> GameTool::onMouseDown(const UIEvent& uiEvent)
{
	Vector3 hitPointWorld;
	PartInstance* dragPart = getUnlockedPartByLocalCharacter(uiEvent, hitPointWorld);

	if (dragPart && draggablePart(dragPart, hitPointWorld)) 
	{
		shared_ptr<PartDragTool> partTool = Creatable<MouseCommand>::create<PartDragTool>(	dragPart,
													hitPointWorld,
													workspace,
													shared_ptr<Instance>());
		return partTool->onMouseDown(uiEvent);
	}

	return shared_ptr<MouseCommand>();
}

// FUNCTION: PLAYER 0x00981930
// FUNCTION: STUDIO 0x00a4bad0
GameTool::~GameTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "GameTool destroyed: %p", this);	
}

} // namespace
