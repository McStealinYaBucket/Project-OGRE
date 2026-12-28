/* AdvLuaDragTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"
#include "Tool/AdvLuaDragTool.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8Datamodel/ChangeHistory.h"
#include "V8DataModel/GameBasicSettings.h"
LOGGROUP(DragProfile)
DYNAMIC_FASTFLAG(RestoreTransparencyOnToolChange)
namespace RBX {
// This must be a human-readable name. It will be used for such things as undo/redo:
const char* const sAdvLuaDragTool = "Drag";
// STUB: PLAYER 0x009a9f00
// STUB: STUDIO 0x00a390c0
AdvLuaDragTool::AdvLuaDragTool(	PartInstance* mousePart,
							const Vector3& hitPointWorld,
							const std::vector<weak_ptr<PartInstance> >& partArray,
							Workspace* workspace,
							shared_ptr<Instance> selectIfNoDrag
							)
	: Named<AdvArrowToolBase, sAdvLuaDragTool>(workspace)
	, selectIfNoDrag(selectIfNoDrag)
	, cursor("advCursor-default")
    , dragging(false)
{
	advLuaDragger = Creatable<Instance>::create<AdvLuaDragger>();
	advLuaDragger->mouseDown(	shared_from<PartInstance>(mousePart),
							mousePart->getCoordinateFrame().pointToObjectSpace(hitPointWorld),
							partArray	);
}
AdvLuaDragTool::~AdvLuaDragTool()
{
	RBX::GameBasicSettings::singleton().setCanMousePan(true);
}
// STUB: PLAYER 0x009aa230
// STUB: STUDIO 0x00a393f0
shared_ptr<MouseCommand> AdvLuaDragTool::onMouseDown(const UIEvent& uiEvent)
{
	if(PartInstance* part = getUnlockedPart(uiEvent))
		if(!part->getDragUtilitiesSupport())
			return shared_ptr<MouseCommand>();
	capture();
	setCursor("advClosed-hand");
	RBX::GameBasicSettings::singleton().setCanMousePan(false);
    downPoint2d = uiEvent.mousePosition;
	return shared_from(this);
}
bool AdvLuaDragTool::canDrag(const UIEvent& uiEvent) const
{   
    // Adding some tolerance so that selection and move are farther apart as acitons.
    if (!dragging)
    {
        if (((Vector2(uiEvent.mousePosition) - downPoint2d).length() >= 8))
            return true;
        else
            return false;
    }
    return true;
}
// STUB: PLAYER 0x009a9da0
// STUB: STUDIO 0x00a38f60
void AdvLuaDragTool::onMouseMove(const UIEvent& uiEvent)
{
    if (canDrag(uiEvent))
        dragging = true;
    else
        return;
	FASTLOG(FLog::DragProfile, "AdvLuaDragTool - mouse move received");
	Super::onMouseMove(uiEvent);
	RBXASSERT(this->captured());
	advLuaDragger->mouseMove(MouseCommand::getUnitMouseRay(uiEvent, workspace));
}


// STUB: PLAYER 0x009a9e50
// STUB: STUDIO 0x00a39010
void AdvLuaDragTool::onMouseIdle(const UIEvent& uiEvent)
{
    if (canDrag(uiEvent))
        dragging = true;
}


// STUB: PLAYER 0x009aa4d0
// STUB: STUDIO 0x00a39690
shared_ptr<MouseCommand> AdvLuaDragTool::onMouseUp(const UIEvent& uiEvent)
{
	RBXASSERT(this->captured());
	advLuaDragger->mouseUp();
    dragging = false;
    
	

	RBX::GameBasicSettings::singleton().setCanMousePan(true);
	if (!advLuaDragger->didDrag())
	{
		if (shared_ptr<Instance> instance = selectIfNoDrag.lock())
		{
			ServiceClient< Selection > selection(workspace);

			shared_ptr<Instances> instances(new Instances());
			instances->push_back(instance);
			selection->setSelection(instances);
		}
	}

	releaseCapture();
	
	if (DragUtilities::anyPartAlive(advLuaDragger->getParts())) {
		workspace->setInsertPoint(DragUtilities::computeExtents(advLuaDragger->getParts()).topCenter());
	}

	Super::onMouseUp(uiEvent);

	if (advLuaDragger->didDrag())
		ChangeHistoryService::requestWaypoint(getName().c_str(), workspace);

	return shared_ptr<MouseCommand>();
}

// STUB: PLAYER 0x009aa350
// STUB: STUDIO 0x00a39510
shared_ptr<MouseCommand> AdvLuaDragTool::onKeyDown(const UIEvent& uiEvent)
{
	Super::onKeyDown(uiEvent);

	if (advLuaDragger->isDragging()) {
		switch (uiEvent.key)
		{
		case SDLK_r: // _R_otate 90 about snap face z axis
			{
				advLuaDragger->rotateOnSnapFace(Vector3::Z_AXIS, Math::matrixRotateY());
				break;
			}
		case SDLK_t: // _T_ilt 90 about snap face x axis
			{
				advLuaDragger->rotateOnSnapFace(Vector3::X_AXIS, Math::matrixTiltZ());
				break;
			}
		case SDLK_e: // Align part to grid (_E_ject ???)
			{
				advLuaDragger->alignPartToGrid();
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
