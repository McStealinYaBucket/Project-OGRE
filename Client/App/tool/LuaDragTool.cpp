/* LuaDragTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "Tool/LuaDragTool.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/ChangeHistory.h"
#include "FastLog.h"
LOGGROUP(MouseCommandLifetime)
namespace RBX {
const char* const sLuaDragTool = "LuaDragTool";
// FUNCTION: PLAYER 0x009a9480
// FUNCTION: STUDIO 0x00a38650
const std::string LuaDragTool::getCursorName() const 
{
	return (luaDragger->isDragging()) ? "GrabRotateCursor" : "DragCursor";
}
// FUNCTION: PLAYER 0x009a96e0
// FUNCTION: STUDIO 0x00a388b0
LuaDragTool::LuaDragTool(	PartInstance* mousePart,
							const Vector3& hitPointWorld,
							const std::vector<weak_ptr<PartInstance> >& partArray,
							Workspace* workspace,
							shared_ptr<Instance> selectIfNoDrag
							)
	: Named<MouseCommand, sLuaDragTool>(workspace)
	, selectIfNoDrag(selectIfNoDrag)
{
	FASTLOG1(FLog::MouseCommandLifetime, "LuaDragTool created: %p", this);
	luaDragger = Creatable<Instance>::create<LuaDragger>();
	luaDragger->mouseDown(	shared_from<PartInstance>(mousePart),
							mousePart->getCoordinateFrame().pointToObjectSpace(hitPointWorld),
							partArray	);
}
// FUNCTION: PLAYER 0x009a94b0
// FUNCTION: STUDIO 0x00a38680
LuaDragTool::~LuaDragTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "LuaDragTool destroyed: %p", this);
}
// FUNCTION: PLAYER 0x009a9900
// FUNCTION: STUDIO 0x00a38ad0
shared_ptr<MouseCommand> LuaDragTool::onMouseDown(const UIEvent& uiEvent)
{
	capture();
	return shared_from(this);
}
// FUNCTION: PLAYER 0x009a9590
// FUNCTION: STUDIO 0x00a38760
void LuaDragTool::onMouseMove(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());
	luaDragger->mouseMove(MouseCommand::getUnitMouseRay(uiEvent, workspace));
}
// FUNCTION: PLAYER 0x009a9610
// FUNCTION: STUDIO 0x00a387e0
void LuaDragTool::onMouseIdle(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());
	luaDragger->mouseMove(MouseCommand::getUnitMouseRay(uiEvent, workspace));
}
// FUNCTION: PLAYER 0x009a9ac0
// STUB: STUDIO 0x00a38c90
shared_ptr<MouseCommand> LuaDragTool::onMouseUp(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());
	luaDragger->mouseUp();
	if (!luaDragger->didDrag() && selectIfNoDrag.lock()) {
		ServiceClient< Selection > selection(workspace);
		selection->clearSelection();
		selection->addToSelection(selectIfNoDrag.lock().get());
	}

	releaseCapture();
	
	if (DragUtilities::anyPartAlive(luaDragger->getParts())) {
		workspace->setInsertPoint(DragUtilities::computeExtents(luaDragger->getParts()).topCenter());
	}

	if (luaDragger->didDrag())
		ChangeHistoryService::requestWaypoint("Drag", workspace);
	return shared_ptr<MouseCommand>();
}
// FUNCTION: PLAYER 0x009a99b0
// FUNCTION: STUDIO 0x00a38b80
shared_ptr<MouseCommand> LuaDragTool::onKeyDown(const UIEvent& uiEvent)
{
	if (luaDragger->isDragging()) {
		switch (uiEvent.key)
		{
		case SDLK_r: // _R_otate 90 about snap face z axis
			{
				luaDragger->rotateOnSnapFace(Vector3::Z_AXIS, Math::matrixRotateY());
				break;
			}
		case SDLK_t: // _T_ilt 90 about snap face x axis
			{
				luaDragger->rotateOnSnapFace(Vector3::X_AXIS, Math::matrixTiltZ());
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


} // namespace
