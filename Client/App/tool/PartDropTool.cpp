/* PartDropTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "Tool/PartDropTool.h"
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

const char* const sPartDropTool = "PartDropTool";
// ToDo - should the parts all be shared pointers as part of a multiplayer dragging redo?
PartDropTool::PartDropTool(	PartInstance* mousePart,
							const Vector3& hitLocal,
							Workspace* workspace,
							shared_ptr<Instance> selectWhenDone)
	: Named<PartDragTool, sPartDropTool>(mousePart,Vector3(0,0,0),workspace,selectWhenDone)
	, hitLocal(hitLocal)
{
	 capture();
	 dragging = true;
	 megaDragger->startDragging();
	 runDragger->initLocal(	workspace,
							megaDragger->getMousePart(), 
							hitLocal );
}
// FUNCTION: STUDIO 0x00a57450
/*override*/ shared_ptr<MouseCommand> PartDropTool::onMouseDown(const UIEvent& uiEvent)
{
	RBXASSERT(0);
	return shared_from(this);
}
//MouseCommand* PartDropTool::onMouseUp(const UIEvent& uiEvent)
//{
//	Super::onMouseUp(uiEvent);
//	releaseCapture();
//	return NULL;
//}
// FUNCTION: STUDIO 0x00a57350
void PartDropTool::onMouseDelta(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());

	if (	(!dragging)
		&&	megaDragger->mousePartAlive()
		)
	{
		dragging = true;
		megaDragger->startDragging();
		runDragger->initLocal(	workspace,
								megaDragger->getMousePart(), 
								hitLocal );
	}

	onMouseIdle(uiEvent);
}


// FUNCTION: STUDIO 0x00a57070
shared_ptr<MouseCommand> PartDropTool::onKeyDown(const UIEvent& uiEvent)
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


shared_ptr<MouseCommand> PartDropTool::onCancelOperation()
{
	megaDragger->removeParts();
	//Cancel the operation by removing the part from the workspace
	releaseCapture();
	return shared_ptr<MouseCommand>();
}

PartDropTool::~PartDropTool()
{
}


} // namespace
