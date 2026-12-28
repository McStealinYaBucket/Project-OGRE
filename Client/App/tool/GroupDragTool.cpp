/* GroupDragTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "Tool/GroupDragTool.h"
#include "Tool/MegaDragger.h"
#include "Tool/Dragger.h"
#include "Tool/ToolsArrow.h"
#include "V8DataModel/PartInstance.h"
#include "FastLog.h"
LOGGROUP(MouseCommandLifetime)
#include "V8DataModel/Workspace.h"
#include "Util/UIEvent.h"
#include "v8datamodel/changehistory.h"

namespace RBX {

const char* const sGroupDragTool = "GroupDragTool";

// STUB: STUDIO 0x00a61030
GroupDragTool::GroupDragTool(	PartInstance* mousePart,
								const Vector3& hitPointWorld,
								const PartArray& partArray,
								Workspace* workspace)
	: Named<MouseCommand, sGroupDragTool>(workspace)
	, dragging(false)
{
	FASTLOG1(FLog::MouseCommandLifetime, "GroupDragTool created: %p", this);
	RBXASSERT(mousePart);
	megaDragger.reset(new MegaDragger(	mousePart, 
										partArray, 
										workspace));
}


// STUB: STUDIO 0x00a61620
shared_ptr<MouseCommand> GroupDragTool::onMouseDown(const UIEvent& uiEvent)
{
	downPoint = uiEvent.mousePosition;
	capture();
	return shared_from(this);
}

// STUB: STUDIO 0x00a61170
void GroupDragTool::onMouseMove(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());

	if (!dragging) {
		if (Vector2(uiEvent.mousePosition - downPoint).length() > 4) {
			dragging = true;
			megaDragger->startDragging();
			megaDragger->alignAndCleanParts();
			lastHit = megaDragger->hitObjectOrPlane(uiEvent);
		}
	}

	onMouseIdle(uiEvent);
}


// STUB: STUDIO 0x00a61250
void GroupDragTool::onMouseIdle(const UIEvent& uiEvent)
{
	RBXASSERT(captured());

	Vector3 hit;

	if (	captured() 
		&&	dragging 
		&&	megaDragger->mousePartAlive()
		&&	Math::intersectRayPlane(getSearchRay(uiEvent),
									Plane(Vector3::unitY(), Vector3::zero()), 
									hit))
	{
		hit = megaDragger->hitObjectOrPlane(uiEvent);

		megaDragger->continueDragging();			// do this every time - multiplayer

		Vector3 hitSnapped = DragUtilities::toGrid(hit);

		Vector3 delta = DragUtilities::toGrid(hitSnapped - lastHit);

		lastHit = hitSnapped;
		
		if (delta != Vector3::zero())
		{
			megaDragger->safeMoveYDrop(delta);
			megaDragger->safeMoveToMinimumHeight(hit.y);
		}
	}
}

// STUB: STUDIO 0x00a61470
shared_ptr<MouseCommand> GroupDragTool::onMouseUp(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());

	if (dragging) {
		megaDragger->finishDragging();
		dragging = false;
		ChangeHistoryService::requestWaypoint(getName().c_str(), workspace);
	}
	releaseCapture();
	return shared_ptr<MouseCommand>();
}


// STUB: STUDIO 0x00a616f0
shared_ptr<MouseCommand> GroupDragTool::onKeyDown(const UIEvent& uiEvent)
{
	if (dragging) {
		switch (uiEvent.key)
		{
		case SDLK_r:	
			{
				megaDragger->safeRotate(Math::matrixRotateY());
				break;
			}
		case SDLK_t:
			{
				megaDragger->safeRotate(Math::matrixTiltZ());
				break;
			}
        default:
            break;
		}
		return shared_from(this);
	}
	else {
		RBXASSERT(0);		// when did this happen
		return shared_ptr<MouseCommand>();
	}
}


// STUB: STUDIO 0x00a61520
GroupDragTool::~GroupDragTool()
{
	if (dragging) {
		RBXASSERT(0);		// shouldn't ever get here....
	}
	FASTLOG1(FLog::MouseCommandLifetime, "GroupDragTool destroyed: %p", this);
}

} // namespace
