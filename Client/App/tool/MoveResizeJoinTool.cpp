/* MoveResizeJoinTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "Tool/MoveResizeJoinTool.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ChangeHistory.h"
#include "Tool/Dragger.h"
#include "V8World/World.h"
#include "V8World/ContactManager.h"
#include "Util/Math.h"
#include "Util/HitTest.h"
#include "Util/SoundService.h"
#include "AppDraw/DrawAdorn.h"
#include "V8DataModel/Camera.h"
#include "V8World/Tolerance.h"

DYNAMIC_FASTFLAG(RestoreTransparencyOnToolChange)
DYNAMIC_FASTFLAG(DraggerUsesNewPartOnDuplicate)
FASTFLAGVARIABLE(StudioUseDraggerGrid, true)

	//Deprecate FormFactor
DYNAMIC_FASTFLAG(FormFactorDeprecated)

namespace RBX {

const char* const sMoveResizeJoinTool = "MoveResizeJoin";

/////////////////////////////////////////////////////////////////////
//
// MoveResizeJoin TOOL
//

weak_ptr<PVInstance> MoveResizeJoinTool::scalingPart;

void MoveResizeJoinTool::findTargetPV(const UIEvent& uiEvent)
{
	ServiceClient< Selection > selection(this->workspace);

	Instances::const_iterator it;

	for (it = selection->begin(); it != selection->end(); ++it) {
		if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(it->get())) {

			RbxRay gridRay(getUnitMouseRay(uiEvent));
			if (HandleHitTest::hitTestHandleLocal(	part->getPartPrimitive()->getExtentsLocal(),
													part->getLocation(),
													HANDLE_RESIZE,
													gridRay, 
													hitPointGrid, 
													localNormalId,
													part->getResizeHandleMask().normalIdMask))
			{
				targetPV = shared_from(part);
				
				return;
			}
		}
	}
	targetPV.reset();
};

void MoveResizeJoinTool::render3dAdorn(Adorn* adorn)
{
    renderHoverOver(adorn);

	ServiceClient< Selection > selection(this->workspace);
	shared_ptr<PartInstance> hoveredPart = targetPV.expired() ? shared_ptr<PartInstance>() : shared_polymorphic_downcast<PartInstance>(targetPV.lock());

	Instances::const_iterator it;

	for (it = selection->begin(); it != selection->end(); ++it) {
		if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(it->get())) {

			RBX::DrawAdorn::handles3d(
				part->getPartSizeXml(),
				part->getCoordinateFrame(),
				adorn, 
				HANDLE_RESIZE,
				workspace->getConstCamera()->coordinateFrame().translation,
				DrawAdorn::resizeColor(),
                true,
				part->getResizeHandleMask().normalIdMask,
				hoveredPart.get() == part ? localNormalId : NORM_UNDEFINED,
				Color3(0.3f, 0.7f, 1.0f));
		}
	}
}

void MoveResizeJoinTool::render2d(Adorn* adorn)
{
	//Super::render2d(adorn);


	ServiceClient< Selection > selection(this->workspace);
	shared_ptr<PartInstance> hoveredPart = targetPV.expired() ? shared_ptr<PartInstance>() : shared_polymorphic_downcast<PartInstance>(targetPV.lock());

	Instances::const_iterator it;

	for (it = selection->begin(); it != selection->end(); ++it) {
		if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(it->get())) {

				DrawAdorn::handles2d(
					part->getPartSizeXml(),
					part->getCoordinateFrame(),
					*(workspace->getConstCamera()),
					adorn, 
					HANDLE_RESIZE,
					DrawAdorn::resizeColor(),
                    true,
					part->getResizeHandleMask().normalIdMask);

            
		}
	}
}








































































































































// FUNCTION: PLAYER 0x00984550
// FUNCTION: STUDIO 0x00a4e600
void MoveResizeJoinTool::onMouseHover(const UIEvent& uiEvent)
{
	RBXASSERT(!captured());

	findTargetPV(uiEvent);
	overHandle = (!targetPV.expired());

	Super::onMouseHover(uiEvent);
}
	
// STUB: PLAYER 0x00981dc0
// STUB: STUDIO 0x00a4bf60
void MoveResizeJoinTool::onMouseIdle(const UIEvent& uiEvent)
{
	Super::onMouseIdle(uiEvent);
	
	if (dragging) {
		;
	}
	else if (captured()) {
		cursor = "advClosed-hand";
	}
	else if (overHandle) {
		cursor = "advCursor-openedHand";
	}
	else {
		cursor = Super::getCursorName();
	}
}

// STUB: PLAYER 0x009845d0
// STUB: STUDIO 0x00a4e680
shared_ptr<MouseCommand> MoveResizeJoinTool::onMouseDown(const UIEvent& uiEvent)
{
	findTargetPV(uiEvent);
	if ( targetPV.expired()) 
	{
		return Super::onMouseDown(uiEvent);		
	}
	else
	{
		down = uiEvent.mousePosition;
		movePerp = 0;
		overHandle = true;
		shared_ptr<PartInstance> part = shared_polymorphic_downcast<PartInstance>(targetPV.lock());
		// try to prevent the part from moving due to physics effects during the resize operation
		part->setDragging(true);
		// set this based on Grid setting
		origPartPosition = part->getCoordinateFrame();
		origPartSize = part->getPartSizeUi();
		// if collision checks are turned off then, make part transparent
		if (!RBX::AdvArrowTool::advCollisionCheckMode)
		{
			{
				origPartTransparency = part->getTransparencyUi();
				part->setTransparency(0.5);
			}
		}
		capture();
		return shared_from(this);	// captured is true....
	}
}

float MoveResizeJoinTool::moveIncrement( void )
{
	switch( AdvArrowTool::advGridMode )
	{
	case DRAG::OFF:
		return 0.01f;
	case DRAG::QUARTER_STUD:
		return 0.2f;
	case DRAG::ONE_STUD:
	default:
		{
			
			shared_ptr<PartInstance> part = shared_polymorphic_downcast<PartInstance>(targetPV.lock());
			switch(part->getFormFactor())
			{
			case PartInstance::BRICK:
				return localNormalId % 3 == 1 ? 1.2f : 1.0f;
			case PartInstance::PLATE:
				return localNormalId % 3 == 1 ? 0.4f : 1.0f;
			default:
				return 1.0f;
			}
		}
	}
}

int MoveResizeJoinTool::smallGridBoxesPerStud( void )
{
	switch( AdvArrowTool::advGridMode )
	{
	case DRAG::OFF:
		return 0;
	case DRAG::QUARTER_STUD:
		return 5;
	case DRAG::ONE_STUD:
	default:
		return 1;
	}
}

shared_ptr<MouseCommand> MoveResizeJoinTool::onKeyDown(const UIEvent& uiEvent)
{
	Super::onKeyDown(uiEvent);

	return shared_from(this);
}


// STUB: PLAYER 0x00982440
// STUB: STUDIO 0x00a4c4f0
void MoveResizeJoinTool::onMouseMove(const UIEvent& uiEvent)
{
	Super::onMouseMove(uiEvent);

	
	
	if (!targetPV.expired()) {
		Vector3 worldNormal = Math::getWorldNormal(localNormalId, targetPV.lock()->getLocation());
		RbxRay axisRay = RbxRay::fromOriginAndDirection(hitPointGrid, worldNormal);
		RbxRay gridRay = getUnitMouseRay(uiEvent);
		Vector3 closePoint = RBX::Math::closestPointOnRay(axisRay, gridRay);
		Vector3 handleToCurrent = closePoint - hitPointGrid;
		float distanceAlongAxis = axisRay.direction().dot(handleToCurrent);

    	capturedDrag(distanceAlongAxis);
	}

	// During drag set the grid adornment based on current grid setting
	dragging = true;

}

// STUB: PLAYER 0x00982010
// STUB: STUDIO 0x00a4c1b0
shared_ptr<MouseCommand> MoveResizeJoinTool::onMouseUp(const UIEvent& uiEvent)
{
	dragging = false;
	
	shared_ptr<PartInstance> part = shared_polymorphic_downcast<PartInstance>(targetPV.lock());
	if( part )
	{
		if (!RBX::AdvArrowTool::advCollisionCheckMode)
			part->setTransparency(origPartTransparency);
        // resize is done.  Let physics take effect again.
		part->setDragging(false);
		origPartPosition = part->getCoordinateFrame();
		origPartSize = part->getPartSizeUi();
	}

	if (captured()) {

		releaseCapture();


		// Save the undo/redo state - if deleted in the process, then don't
		if (!targetPV.expired()) {
			workspace->getDataState().setDirty(true);
		}
	}

	//baseclass will take care of setting waypoint for undo/redo
	Super::onMouseUp(uiEvent);

	return shared_ptr<MouseCommand>();
}



// STUB: PLAYER 0x009822d0
// STUB: STUDIO 0x00a4c380
void MoveResizeJoinTool::capturedDrag(float axisDelta)
{
	if (targetPV.expired()) {
		RBXASSERT(0);	// should be caught higher up
	}
	else {
		// Debug version confirms the dynamic_cast of targetInstance
		shared_ptr<PartInstance> part = shared_polymorphic_downcast<PartInstance>(targetPV.lock());

		resizeFloat(part, localNormalId, axisDelta, RBX::AdvArrowTool::advCollisionCheckMode);
	}
}


bool MoveResizeJoinTool::resizeFloat(shared_ptr<PartInstance> part, NormalId localNormalId, float amount, bool checkIntersection)
{
	part->destroyJoints();
	bool result = advResizeImpl(part, localNormalId, amount, checkIntersection);
	part->join();
	return result;
}


bool MoveResizeJoinTool::advResizeImpl(shared_ptr<PartInstance> part, NormalId localNormalId, float amount, bool checkIntersection)
{
    amount = G3D::iRound(amount / moveIncrement()) * moveIncrement();

	Vector3 originalSizeXml = origPartSize;
    CoordinateFrame originalPosition = origPartPosition;

	Vector3 deltaSizeUi; 
	float posNeg = (localNormalId < NORM_X_NEG) ? 1.0f : -1.0f;

	if (part->hasThreeDimensionalSize())
    {
		deltaSizeUi[localNormalId % 3] = amount;
	}
	else
    {
		RBXASSERT(part->getFormFactor() == PartInstance::SYMETRIC);
		deltaSizeUi = amount * Vector3(originalSizeXml.x / originalSizeXml.y, 1, originalSizeXml.z / originalSizeXml.y);
	}

	Vector3 newSizeUi = originalSizeXml + deltaSizeUi;

    if (!part->hasThreeDimensionalSize())
    {
        if (fabs(newSizeUi.x) < fabs(newSizeUi.z) && fabs(newSizeUi.x) < fabs(newSizeUi.y))
        {
            float minDimension = part->getMinimumXOrZDimension();
            if (newSizeUi.x < minDimension)
                newSizeUi = Vector3(minDimension, minDimension, minDimension) * Vector3(1.0f, originalSizeXml.y / originalSizeXml.x, originalSizeXml.z / originalSizeXml.x);
        }
        else if (fabs(newSizeUi.z) < fabs(newSizeUi.y))
        {
            float minDimension = part->getMinimumXOrZDimension();
            if (newSizeUi.z < minDimension)
                newSizeUi = Vector3(minDimension, minDimension, minDimension) * Vector3(originalSizeXml.x / originalSizeXml.z, originalSizeXml.y / originalSizeXml.z, 1.0f);
        }
        else
        {
            float minDimension = part->getMinimumYDimension();
            if (newSizeUi.y < minDimension)
                newSizeUi = Vector3(minDimension, minDimension, minDimension) * Vector3(originalSizeXml.x / originalSizeXml.y, 1.0f, originalSizeXml.z / originalSizeXml.y);
        }
    }
    else
    {
		{
			newSizeUi.x = newSizeUi.x < part->getMinimumXOrZDimension() ? part->getMinimumXOrZDimension() : newSizeUi.x;
			newSizeUi.y = newSizeUi.y < part->getMinimumYDimension() ? part->getMinimumYDimension() : newSizeUi.y;
			newSizeUi.z = newSizeUi.z < part->getMinimumXOrZDimension() ? part->getMinimumXOrZDimension() : newSizeUi.z;
		}
    }

    Vector3 deltaSizeXml = newSizeUi - originalSizeXml;
	Vector3 deltaSizeWorld = originalPosition.rotation * deltaSizeXml;

    Vector3 newTranslation;
    
    if (!part->hasThreeDimensionalSize())
    {
        Vector3 direction;
        direction[localNormalId % 3] = 1.0f;
    	Vector3 deltaSizeWorldY = originalPosition.rotation * (deltaSizeXml * direction);
        newTranslation = originalPosition.translation;
        newTranslation = newTranslation + 0.5 * deltaSizeWorldY * posNeg;
    }
    else
    {
        newTranslation = originalPosition.translation + 0.5f * deltaSizeWorld * posNeg;
    }

	CoordinateFrame newCoord(originalPosition.rotation, newTranslation);

    Vector3 preCollisionSizeXml = part->getPartSizeXml();
    CoordinateFrame preCollisionPosition = part->getCoordinateFrame();
     
	part->setCoordinateFrame(newCoord);
	part->setPartSizeXml(newSizeUi);

	if (checkIntersection)
	{
		if (ContactManager* contactManager = Workspace::getContactManagerIfInWorkspace(part.get())) {
			if (Dragger::intersectingWorldOrOthers(	*part, 
													*contactManager, 
													Tolerance::maxOverlapAllowedForResize(),
													Dragger::maxDragDepth())) {
					
				part->setCoordinateFrame(preCollisionPosition);
				part->setPartSizeXml(preCollisionSizeXml);
				return false;
			}
		}
	}

	return true;
}

void MoveResizeJoinTool::setSelection(shared_ptr<RBX::Instance> oldSelection, shared_ptr<RBX::Instance> newSelection)
{
	if (shared_ptr<RBX::PVInstance> partInstance = RBX::Instance::fastSharedDynamicCast<RBX::PVInstance>(oldSelection))
	{
		if (partInstance == scalingPart.lock())
		{
			if (shared_ptr<RBX::PVInstance> pvInstance = RBX::Instance::fastSharedDynamicCast<RBX::PVInstance>((newSelection)))
			{
				scalingPart = pvInstance;
				
			}
		}
	}
}


} // namespace
