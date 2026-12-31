/* AxisMoveTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "Tool/AxisMoveTool.h"

#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "Tool/Dragger.h"
#include "V8World/World.h"
#include "V8World/ContactManager.h"
#include "Util/Math.h"
#include "Util/HitTest.h"
#include "Util/Sound.h"
#include "AppDraw/DrawAdorn.h"
#include "v8datamodel/changehistory.h"
#include "RbxG3D/RbxRay.h"

namespace RBX {

///////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////

// FUNCTION: PLAYER 0x00988090
// FUNCTION: STUDIO 0x00a52450
AxisToolBase::AxisToolBase(Workspace* workspace) 
	: ArrowToolBase(workspace)
	, dragging(false)
	, cursor("ArrowCursor")
{}
void AxisToolBase::onMouseHover(const UIEvent& uiEvent)
{
	onMouseIdle(uiEvent);
}
// FUNCTION: PLAYER 0x00988e90
// FUNCTION: STUDIO 0x00a53060
void AxisToolBase::onMouseIdle(const UIEvent& uiEvent)
{
	Super::onMouseIdle(uiEvent);
	if (this->captured()) {
		cursor = "DragCursor";
	}
	else if (getOverHandle(uiEvent)) {
		cursor = "ResizeCursor";
	}
	else {
		cursor = Super::getCursorName();
	}
}
// FUNCTION: PLAYER 0x009889a0
// FUNCTION: STUDIO 0x00a52b70
shared_ptr<MouseCommand> AxisToolBase::onMouseDown(const UIEvent& uiEvent)
{
	NormalId normalId;
	Vector3 tempPt;
	if (getOverHandle(uiEvent, tempPt, normalId)) {
		downPoint2d = uiEvent.mousePosition;
		dragAxis = (int)(normalId) % 3;
		lastPoint3d = DragUtilities::toGrid(tempPt);
		dragRay = RbxRay::fromOriginAndDirection(lastPoint3d, normalIdToVector3(normalId));
		capture();
		return shared_from(this);
	}
	else {
		return Super::onMouseDown(uiEvent);		
	}
}
// STUB: PLAYER 0x00988200
// STUB: STUDIO 0x00a52590
void AxisToolBase::onMouseMove(const UIEvent& uiEvent)
{
	RBXASSERT(captured());

	if ( !dragging 
		&&	Vector2(uiEvent.mousePosition - downPoint2d).length() > 4)
	{
		ServiceClient< FilteredSelection<PVInstance> > pvSelection(this->workspace);
		megaDragger.reset(new MegaDragger(	NULL, 
											pvSelection->items(), 
											workspace));

		megaDragger->startDragging();
		megaDragger->alignAndCleanParts();
		dragging = true;
	}

	if (	dragging
		&&	megaDragger->anyDragPartAlive()) 
	{
		Vector3 closePoint = Math::closestPointOnRay(dragRay, getUnitMouseRay(uiEvent));
		closePoint = DragUtilities::toGrid(closePoint);				// snapped

		Vector3 delta = DragUtilities::toGrid(closePoint - lastPoint3d);
		RBXASSERT(delta[(dragAxis + 1) % 3] == 0.0f);
		RBXASSERT(delta[(dragAxis + 2) % 3] == 0.0f);

		if (delta != Vector3::zero()) {
			megaDragger->continueDragging();			// do this every time - multiplayer
			Vector3 move = (getDragType() == HANDLE_MOVE) 
									? megaDragger->safeMoveAlongLine(delta)
									: megaDragger->safeRotateAlongLine(delta);
			if (move != Vector3::zero()) {
				lastPoint3d = DragUtilities::toGrid(lastPoint3d + move);
			}
		}
	}
}

// FUNCTION: PLAYER 0x00988180
// FUNCTION: STUDIO 0x00a52530
shared_ptr<MouseCommand> AxisToolBase::onMouseUp(const UIEvent& uiEvent)
{
	if (dragging) 
	{
		megaDragger->finishDragging();
		megaDragger.release();
		dragging = false;
		ChangeHistoryService::requestWaypoint(getName().c_str(), workspace);
	}
	releaseCapture();
	return shared_ptr<MouseCommand>();
}

void AxisToolBase::render2d(Adorn* adorn)
{
	Extents worldExtents;

	if (getExtents(worldExtents)) {

		RBX::DrawAdorn::handles2d(
			worldExtents.size(),
			CoordinateFrame(worldExtents.center()),
			*(workspace->getConstCamera()),
			adorn,
			getDragType(),
			getHandleColor()); 
	}
}

void AxisToolBase::render3dAdorn(Adorn* adorn)
{
    renderHoverOver(adorn);

	Extents worldExtents;
	
	if (getExtents(worldExtents)) {

		RBX::DrawAdorn::handles3d(
			worldExtents.size(),
			CoordinateFrame(worldExtents.center()),
			adorn, 
			getDragType(),
			workspace->getConstCamera()->coordinateFrame().translation,
			Color3::orange());
	}
}

bool AxisToolBase::getExtents(Extents& extents) const
{
	ServiceClient<Selection> selection(workspace);

	std::vector<Primitive*> primitives;
	std::for_each(
			selection->begin(), 
			selection->end(), 
			boost::bind(	&DragUtilities::getPrimitives2, 
							_1, 
							boost::ref(primitives))
							);
	if (primitives.size() > 0) 
	{
		extents = Dragger::computeExtents(primitives);
		return true;
	}
	else {
		return false;
	}
}
bool AxisToolBase::getOverHandle(const UIEvent& uiEvent) const
{
	Vector3 tempV;
	NormalId tempN;
	return getOverHandle(uiEvent, tempV, tempN);
}
// FUNCTION: PLAYER 0x00988820
// FUNCTION: STUDIO 0x00a529f0
bool AxisToolBase::getOverHandle(const UIEvent& uiEvent, Vector3& hitPointWorld, NormalId& normalId) const
{
	RBXASSERT(!captured());

	Extents extents;
    bool result = false;

	if (getExtents(extents)) 
    {
        if ( getDragType() == HANDLE_MOVE )
        {
            result = HandleHitTest::hitTestMoveHandleWorld(	
                extents,			                                  
				getUnitMouseRay(uiEvent),
				hitPointWorld, 
				normalId);
        }
        else
        {
            result = HandleHitTest::hitTestHandleWorld(	
                extents,
			    getDragType(),
			    getUnitMouseRay(uiEvent),
			    hitPointWorld, 
			    normalId );
        }
	}

	return result;
}

} // namespace
