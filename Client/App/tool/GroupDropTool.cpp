/* GroupDropTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "Tool/GroupDropTool.h"
#include "Tool/MegaDragger.h"
#include "Tool/RunDragger.h"
#include "Tool/ToolsArrow.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/Camera.h"
#include "Util/UIEvent.h"
#include "v8datamodel/changehistory.h"
#include "SelectState.h"


namespace RBX {

const char* const sGroupDropTool = "GroupDropTool";

// ToDo - should the parts all be shared pointers as part of a multiplayer dragging redo?

GroupDropTool::GroupDropTool(	PartInstance* mousePart,
								const PartArray& partArray,
								Workspace* workspace,
								bool suppressAlign)
	: Named<GroupDragTool, sGroupDropTool>(mousePart,Vector3(),partArray,workspace)
{
	capture();
		
	dragging = true;
	megaDragger->startDragging();
	if (!suppressAlign)
		megaDragger->alignAndCleanParts();
	else
		megaDragger->cleanParts();
	lastHit = mousePart->getLocation().translation;

}

// STUB: STUDIO 0x00a57980
/*override*/ shared_ptr<MouseCommand> GroupDropTool::onMouseDown(const UIEvent& uiEvent)
{
	RBXASSERT(0);
	return shared_from(this);
}

// FUNCTION: STUDIO 0x00a576a0
shared_ptr<MouseCommand> GroupDropTool::onMouseUp(const UIEvent& uiEvent)
{
	Super::onMouseUp(uiEvent);
	releaseCapture();
	return shared_ptr<MouseCommand>();
}



// STUB: STUDIO 0x00a57640
shared_ptr<MouseCommand> GroupDropTool::onKeyDown(const UIEvent& uiEvent)
{
	switch (uiEvent.key)
	{
	case SDLK_BACKSPACE:
	case SDLK_DELETE:
	case SDLK_ESCAPE:
		{
			return onCancelOperation();
		}
    default:
        break;
	}
	return Super::onKeyDown(uiEvent);
}


shared_ptr<MouseCommand> GroupDropTool::onCancelOperation()
{
	megaDragger->removeParts();
	dragging = false;
	//Cancel the operation by removing the part from the workspace
	releaseCapture();
	return shared_ptr<MouseCommand>();
}

GroupDropTool::~GroupDropTool()
{
}


} // namespace
