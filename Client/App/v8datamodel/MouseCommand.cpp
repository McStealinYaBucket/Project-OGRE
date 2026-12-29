/* MouseCommand.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/MouseCommand.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/Filters.h"
#include "Humanoid/Humanoid.h"
#include "V8World/Primitive.h"
#include "V8World/ContactManager.h"
#include "V8World/World.h"

#include "decomp.h"
namespace RBX {
Vector3 MouseCommand::ignoreVector3;
bool MouseCommand::advArrowToolEnabled = false;//should be false by default

MouseCommand::MouseCommand(Workspace* workspace) :
	workspace(workspace),
	capturedMouse(false),
	rightMouseClickPart(),
	lastHoverPart()
{}
MouseCommand::~MouseCommand()
{}


// FUNCTION: PLAYER 0x0082d010
// FUNCTION: STUDIO 0x007caac0
Instance* MouseCommand::getTopSelectable3d(PartInstance* part) const
{
	RBXASSERT(part);

	if (!part->isSelectable3d())
		return NULL;

	Instance* top = part;
	for (Instance* instance = part->getParent(); instance && instance != workspace; instance = instance->getParent())
	{
		Selectable* selectable = dynamic_cast<Selectable*>(instance);
		if (selectable && selectable->isSelectable3d())
			top = instance;
	}
	return top;
}
// STUB: PLAYER 0x0082d0c0
// STUB: STUDIO 0x007cab70
TextureId MouseCommand::getCursorId() const
{
	std::string asset = "Textures/" + getCursorName() + ".png";
	if (getCursorName() == "StudsCursor" ||
		getCursorName() == "InletCursor" ||
		getCursorName() == "UniversalCursor") {
		asset = "Textures/FlatCursor.png";
	}
	return ContentId::fromAssets(asset.c_str());
}
// FUNCTION: PLAYER 0x0082d600
// FUNCTION: STUDIO 0x007cb090
void MouseCommand::capture() 
{
	RBXASSERT(!workspace->getCurrentMouseCommand()->captured());
	capturedMouse = true;
}

float MouseCommand::distanceToCharacter(const Vector3& hitPoint) const
{
	if (const PartInstance* head = Humanoid::getConstLocalHeadFromContext(workspace)) {
		Vector3 delta = head->getCoordinateFrame().translation - hitPoint;
		return delta.magnitude();
	}
	return 0;
}

bool MouseCommand::characterCanReach(const Vector3& hitPoint) const
{
	return (Humanoid::getConstLocalHeadFromContext(workspace) && distanceToCharacter(hitPoint) < 60.0);
}

Surface MouseCommand::getSurface(Workspace* workspace, const UIEvent& uiEvent, const HitTestFilter* filter,
								   PartInstance*& part, 
								   int& surfaceId)
{
	if ((part = getPart(workspace, uiEvent, filter))) {
		RBX::RbxRay gridRay = getUnitMouseRay(uiEvent, workspace);
		return part->getSurface(gridRay, surfaceId);
	}
	return Surface();
}


Surface MouseCommand::getSurface(Workspace* workspace, const UIEvent& uiEvent, const HitTestFilter* filter)
{
	PartInstance* part;
	int surfaceId;
	return getSurface(workspace, uiEvent, filter, part, surfaceId);
}

// FUNCTION: STUDIO 0x007cb310
RbxRay MouseCommand::getUnitMouseRay(const UIEvent& uiEvent, ICameraOwner* _workspace)
{
	return _workspace->getConstCamera()->worldRay(
		uiEvent.mousePosition.x,
		uiEvent.mousePosition.y,
		G3D::Rect2D(Vector2(uiEvent.windowSize.x, uiEvent.windowSize.y)));
}



// FUNCTION: PLAYER 0x0082d3d0
// FUNCTION: STUDIO 0x007cae80
RbxRay MouseCommand::getSearchRay(const RbxRay& unitRay)
{
	RBXASSERT(unitRay.direction().isUnit());

	return RbxRay::fromOriginAndDirection(unitRay.origin(), unitRay.direction() * maxSearch());
}


RbxRay MouseCommand::getSearchRay(const UIEvent& uiEvent, ICameraOwner* _workspace)
{
	RbxRay unitRay = getUnitMouseRay(uiEvent, _workspace);

	return getSearchRay(unitRay);
}

RbxRay MouseCommand::getUnitMouseRay(const UIEvent& uiEvent) const 
{
	return getUnitMouseRay(uiEvent, workspace);
}

RbxRay MouseCommand::getSearchRay(const UIEvent& uiEvent) const	
{
	return getSearchRay(uiEvent, workspace);
}


///////////////////////////////////////////////////////////////////////////////

PartInstance* MouseCommand::getPartByLocalCharacter(Workspace* workspace, const UIEvent& uiEvent, const HitTestFilter* filter, Vector3& hitWorld)
{
    PartByLocalCharacter characterFilter(workspace);
    MergedFilter mergedFilter(&characterFilter, filter);
    return getPart(workspace, uiEvent, &mergedFilter, hitWorld);
}

///////////////////////////////////////////////////////////////////////////////

PartInstance* MouseCommand::getUnlockedPartByLocalCharacter(const UIEvent& uiEvent, Vector3& hitWorld)
{
	UnlockedPartByLocalCharacter filter(workspace);
	return getPart(workspace, uiEvent, &filter, hitWorld);
}

///////////////////////////////////////////////////////////////////////////////

PartInstance* MouseCommand::getUnlockedPart(const UIEvent& uiEvent, Vector3& hitWorld)
{
	PartInstance* part = getPart(workspace, uiEvent, NULL, hitWorld);
	if(part && !part->getPartLocked())
		return part;
	else
		return NULL;
}

///////////////////////////////////////////////////////////////////////////////

PartInstance* MouseCommand::getPart(
	Workspace* workspace,
	const UIEvent& uiEvent, 
	const HitTestFilter* filter,
	Vector3& hitWorld)
{
	RbxRay unitRay = getUnitMouseRay(uiEvent, workspace);
	if (unitRay.direction().y != unitRay.direction().y)	// fending against #INV camera direction
		return NULL;
    ContactManager* contactManager = NULL;
    if(workspace && workspace->getWorld())
    {
        contactManager = workspace->getWorld()->getContactManager();
    }
    
    if (!contactManager)
        return NULL;
    

	std::vector<const Primitive *> ignorePrims;
	if (Camera *cam = workspace->getCamera())
    {
		if (CameraSubject *sub = cam->getCameraSubject())
        {
			sub->getSelectionIgnorePrimitives(ignorePrims);
		}
	}

	PartInstance* bestPart = getMousePart(	unitRay,
											*contactManager,
											ignorePrims,
											filter,
											hitWorld);

	if (!bestPart)
    {
		hitWorld = unitRay.origin() + 10000.0f * unitRay.direction();
	}
	return bestPart;
}

///////////////////////////////////////////////////////////////////////////////

PartInstance* MouseCommand::getMousePart(
							const RbxRay& unitRay,
							const ContactManager& contactManager,
							const std::vector<const Primitive*> &ignore,
							const HitTestFilter* filter,
							Vector3& hitPoint,
							float maxSearchGrid)
{
	if (!unitRay.direction().isUnit())
		return NULL;
	RbxRay searchRay = RbxRay::fromOriginAndDirection(unitRay.origin(), unitRay.direction() * maxSearch());
	
	Primitive* bestPrimitive = contactManager.getHit(	searchRay,
														&ignore,
														filter,
														hitPoint);

	return bestPrimitive ? PartInstance::fromPrimitive(bestPrimitive) : NULL;
}


PartInstance* MouseCommand::getMousePart(
							const RbxRay& unitRay,
							const ContactManager& contactManager,
							const Primitive* ignore,
							const HitTestFilter* filter,
							Vector3& hitPoint,
							float maxSearchGrid)
{
	std::vector<const Primitive *> ignorePrims;
	ignorePrims.push_back(ignore);
	return getMousePart(unitRay, contactManager, ignorePrims, filter, hitPoint, maxSearchGrid);
}


} // namespace
