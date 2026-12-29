/* PartDragTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "Tool/PartDragTool.h"
#include "Tool/MegaDragger.h"
#include "Tool/RunDragger.h"
#include "Tool/ToolsArrow.h"
#include "V8DataModel/PartInstance.h"
#include "FastLog.h"
LOGGROUP(MouseCommandLifetime)
#include "V8DataModel/Workspace.h"
#include "V8DataModel/Camera.h"
#include "Util/UIEvent.h"
#include "V8Datamodel/ChangeHistory.h"
#include "SelectState.h"
namespace RBX {
const char* const sPartDragTool = "PartDragTool";
// ToDo - should the parts all be shared pointers as part of a multiplayer dragging redo?
PartDragTool::PartDragTool(	PartInstance* mousePart,
							const Vector3& hitPointWorld,
							Workspace* workspace,
							shared_ptr<Instance> selectIfNoDrag)
	: Named<MouseCommand, sPartDragTool>(workspace)
	, hitWorld(hitPointWorld)
	, dragging(false)
	, selectIfNoDrag(selectIfNoDrag)
{
	FASTLOG1(FLog::MouseCommandLifetime, "PartDragTool created: %p", this);
	RBXASSERT(mousePart);
//	RBXASSERT(mousePart->isTopLevelPVInstance());

	runDragger.reset(new RunDragger());
	std::vector<PVInstance*> pvInstances;
	pvInstances.push_back(mousePart);
	megaDragger.reset(new MegaDragger(	mousePart, 
										pvInstances, 
										workspace));
}
// FUNCTION: PLAYER 0x009a6380
// FUNCTION: STUDIO 0x00a5f9b0
shared_ptr<MouseCommand> PartDragTool::onMouseDown(const UIEvent& uiEvent)
{
	downPoint = uiEvent.mousePosition;
	capture();
	return shared_from(this);
}
// STUB: PLAYER 0x009a5ca0
// STUB: STUDIO 0x00a5f190
void PartDragTool::onMouseMove(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());
	if (Vector2(uiEvent.mousePosition - downPoint).length() > 4) {
		onMouseDelta(uiEvent);
	}
	else {
		onMouseIdle(uiEvent);
	}
}
// FUNCTION: PLAYER 0x009a5dd0
// FUNCTION: STUDIO 0x00a5f2c0
void PartDragTool::onMouseDelta(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());

	if (	(!dragging)
		&&	megaDragger->mousePartAlive()
		)
	{
		dragging = true;
		megaDragger->startDragging();
		runDragger->init(	workspace,
							megaDragger->getMousePart(), 
							hitWorld	);
	}
	onMouseIdle(uiEvent);
}
// FUNCTION: PLAYER 0x009a5e70
// FUNCTION: STUDIO 0x00a5f360
void PartDragTool::onMouseIdle(const UIEvent& uiEvent)
{
	RBXASSERT(captured());

	if (	captured() 
		&&	dragging 
		&&	megaDragger->mousePartAlive())
	{
		megaDragger->continueDragging();			// do this every time - multiplayer

		runDragger->snap(getUnitMouseRay(uiEvent));
	}
}
// FUNCTION: PLAYER 0x009a65c0
// FUNCTION: STUDIO 0x00a5fbf0
shared_ptr<MouseCommand> PartDragTool::onMouseUp(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());

	if (dragging) {
		if (megaDragger->mousePartAlive()) {
			runDragger->snap(getUnitMouseRay(uiEvent));		// final snap
		}
		megaDragger->finishDragging();
		dragging = false;
		ChangeHistoryService::requestWaypoint(getName().c_str(), workspace);
	}
	else {
		if (selectIfNoDrag) {
			ServiceClient< Selection > selection(workspace);
			selection->clearSelection();
			selection->addToSelection(selectIfNoDrag);
		}
	}
	releaseCapture();
	return shared_ptr<MouseCommand>();
}



// FUNCTION: PLAYER 0x009a6450
// FUNCTION: STUDIO 0x00a5fa80
shared_ptr<MouseCommand> PartDragTool::onKeyDown(const UIEvent& uiEvent)
{
	if (megaDragger->mousePartAlive()) {
		if (dragging) {
			shared_ptr<PartInstance> mousePart(megaDragger->getMousePart().lock());
			switch (uiEvent.key)
			{
			case SDLK_r:	
				{
					runDragger->rotatePart90DegAboutSnapFaceAxis(Vector3::Z_AXIS);
					break;
				}
			case SDLK_t:
				{
					runDragger->rotatePart90DegAboutSnapFaceAxis(Vector3::X_AXIS);
					break;
				}
            default:
                break;
			}
		}
		return shared_from(this);
	}
	else {
		return shared_ptr<MouseCommand>();
	}
}


void PartDragTool::render3dAdorn(Adorn* adorn)
{
	Super::render3dAdorn(adorn);

	if (megaDragger->mousePartAlive()) 
	{
		megaDragger->getMousePart().lock()->render3dSelect(adorn, SELECT_NORMAL);
	}
}



PartDragTool::~PartDragTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "PartDragTool destroyed: %p", this);
}


} // namespace
