/* AdvRunDragger.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "decomp.h"
#include "Tool/AdvRunDragger.h"
#include "Tool/Dragger.h"
#include "Tool/ToolsArrow.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "Tool/RunDragger.h"
#include "V8DataModel/MouseCommand.h"
#include "V8DataModel/Filters.h"
#include "V8World/Primitive.h"
#include "V8World/Contact.h"
#include "V8World/World.h"
#include "V8World/ContactManager.h"
#include "V8World/WeldJoint.h"
#include "V8World/MultiJoint.h"
#include "V8World/Tolerance.h"
#include "Util/Units.h"
#include "Util/Math.h"
#include "V8kernel/Body.h"
#include "V8World/Joint.h"
#include "V8World/Geometry.h"
#include "V8World/MegaClusterPoly.h"
#include "V8DataModel/JointInstance.h"
#include "GfxBase/IAdornableCollector.h"
#include "AppDraw/Draw.h"
namespace {
const float mouseRayMinDistance = 0.5f;
} // namespace
namespace RBX {
bool AdvRunDragger::dragMultiPartsAsSinglePart = false;
void AdvRunDragger::SnapInfo::updateSurfaceFromHit()
{
    if( snap )
    {
	    const CoordinateFrame& snapCoord = snap->getCoordinateFrame();
	    Vector3 hitInSnap = snapCoord.pointToObjectSpace(hitWorld);
	    Extents snapExtents(snap->getExtentsLocal());
	    surface = snapExtents.closestFace(hitInSnap); 
        if( !snap->getGeometry()->isTerrain() )
		{
            mySurfaceId = snap->getGeometry()->closestSurfaceToPoint(hitInSnap);
			if (mySurfaceId == (size_t)-1)
				snap = NULL;
		}
    }
}
void AdvRunDragger::SnapInfo::updateHitFromSurface(const RbxRay& mouseRay)
{
	const CoordinateFrame& snapCoord = snap->getCoordinateFrame();
	RbxRay rayInSnap = snapCoord.toObjectSpace(mouseRay);
    if( snap->getGeometry()->isTerrain() )
    {
        Vector3 snapHitPoint;
        int surfId;
		CoordinateFrame surfaceCoordInTerrain;
        if( static_cast<MegaClusterPoly*>(const_cast<Geometry*>(snap->getGeometry()))->hitTestTerrain(mouseRay, snapHitPoint, surfId, surfaceCoordInTerrain) )
        {
            mySurfaceId = (size_t)surfId;
            hitWorld = snapHitPoint;
        }
    }
    else
    {
	    Plane plane = snap->getGeometry()->getPlaneFromSurface(mySurfaceId);
	    Vector3 hitInSnap;
	    bool ok = Math::intersectRayPlane(rayInSnap, plane, hitInSnap);
	    if (ok) 
        {
		    hitWorld = snapCoord.pointToWorldSpace(hitInSnap);
	    }
	    else 
        {
		    RBXASSERT(0);
		    ok = Math::intersectRayPlane(rayInSnap, plane, hitInSnap);
	    }

	    // Debugging - record last good one
	    static RbxRay lastRay = rayInSnap;
	    static Plane lastPlane = plane;
    }
}
float AdvRunDragger::SnapInfo::hitOutsideExtents()
{
	Extents snapExtents(snap->getExtentsLocal());
	const CoordinateFrame& snapCoord = snap->getCoordinateFrame();
	Vector3 hitInSnap = snapCoord.pointToObjectSpace(hitWorld);
	Vector3 clipInSnap = snapExtents.clip(hitInSnap);
	return (hitInSnap - clipInSnap).magnitude();
}
AdvRunDragger::AdvRunDragger()
	: isAdornable(false)
	, workspace(NULL)
	, drag(NULL)
	, snapGridOriginNeedsUpdating(true)
	, gridMode(DRAG::ONE_STUD)
	, jointCreateMode(true)
{}
AdvRunDragger::~AdvRunDragger()
{
	if( workspace && isAdornable)
		workspace->getAdornableCollector()->onRenderableDescendantRemoving(this);
}



// FUNCTION: PLAYER 0x009a03a0
// FUNCTION: STUDIO 0x00a3f050
void AdvRunDragger::snapInfoFromSnapPart()
{



	RBXASSERT(!dragPart.expired());



	RBXASSERT(dragPart.lock()->getPartPrimitive() == drag);
	RBXASSERT(PartInstance::nonNullInWorkspace(dragPart.lock()));
	shared_ptr<PartInstance> part = snapPart.lock();
	if (PartInstance::nonNullInWorkspace(part))
		snapInfo.snap = part->getPartPrimitive();
	else
		snapInfo.snap = NULL;
}






// FUNCTION: PLAYER 0x009a2890
// FUNCTION: STUDIO 0x00a41540
void AdvRunDragger::snapPartFromSnapInfo()
{
	if (snapInfo.snap) {
		snapPart = shared_from(PartInstance::fromPrimitive(snapInfo.snap));
		RBXASSERT(Workspace::getWorldIfInWorkspace(snapPart.lock().get()) == workspace->getWorld());
	}
	else {
		snapPart.reset();
	}
}
// FUNCTION: PLAYER 0x009a21d0
// FUNCTION: STUDIO 0x00a40e80
void AdvRunDragger::initLocal(Workspace* _workspace, weak_ptr<PartInstance> _dragPart, const Vector3& _dragPointLocal, WeakParts _dragParts)
{


	RBXASSERT(!_dragPart.expired());
	RBXASSERT(PartInstance::nonNullInWorkspace(_dragPart.lock()));
	workspace = _workspace;
	dragPart = _dragPart;
	weakDragParts = _dragParts;
	for (size_t i = 0; i < _dragParts.size(); ++i)
	{
		weak_ptr<PartInstance> partFromGroup = _dragParts[i];







		RBXASSERT(!partFromGroup.expired());



		RBXASSERT(PartInstance::nonNullInWorkspace(partFromGroup.lock()));
		shared_ptr<PartInstance> part = partFromGroup.lock();
		if (PartInstance::nonNullInWorkspace(part))
			dragParts.push_back(part->getPartPrimitive());
	}
	shared_ptr<PartInstance> part = dragPart.lock();
	drag = part->getPartPrimitive();
	dragPointLocal = _dragPointLocal;
	dragOriginalRotation = drag->getCoordinateFrame().rotation;
	drag->setVelocity(Velocity::zero());
	snapInfo = SnapInfo();












	RBXASSERT(Workspace::getWorldIfInWorkspace(dragPart.lock().get()) == workspace->getWorld());
	workspace->getAdornableCollector()->onRenderableDescendantAdded(this);
	isAdornable = true;
}

























/*
*/
// STUB: PLAYER 0x0099f7c0
// STUB: STUDIO 0x00a3e470
AdvRunDragger::SnapInfo AdvRunDragger::createSnapSurface(Primitive* snap, G3D::Array<size_t> *ignore)
{
	RBXASSERT(snap);
	SnapInfo answer;
	answer.snap = snap;
	const CoordinateFrame& snapCoord = snap->getCoordinateFrame();	
	RbxRay rayInSnap = snapCoord.toObjectSpace(mouseRay);
    bool found = false;
    if( snap->getGeometry()->isTerrain() )
    {
        Vector3 snapHitPoint;
        int surfId;
		CoordinateFrame surfaceCoordInTerrain;
		if( static_cast<MegaClusterPoly*>(const_cast<Geometry*>(snap->getGeometry()))->hitTestTerrain(mouseRay, snapHitPoint, surfId, surfaceCoordInTerrain) )
        {
            answer.mySurfaceId = (size_t)surfId;
            answer.hitWorld = snapHitPoint;
            found = true;
        }
    }
    else
    {
	    float bestDistance = 0.0;
	    int numSurf = snap->getGeometry()->getNumSurfaces();
	    for (int i = 0; i < numSurf; ++i) {
		    size_t nS = static_cast<size_t>(i);
		    if (!ignore || (ignore->find(nS) == ignore->end())) {
			    Plane plane = snap->getGeometry()->getPlaneFromSurface(nS);
			    if (plane.halfSpaceContainsFinite(rayInSnap.origin())) {
				    Vector3 hitInSnap;
				    if (Math::intersectRayPlane(rayInSnap, plane, hitInSnap)) {
					    Vector3 hitInWorld = snapCoord.pointToWorldSpace(hitInSnap);
					    float distanceFromMouse = (mouseRay.origin() - hitInWorld).magnitude();
					    if (distanceFromMouse > bestDistance) {
						    bestDistance = distanceFromMouse;
						    answer.mySurfaceId = nS;
						    answer.hitWorld = hitInWorld;
						    found = true;
					    }
				    }
			    }
		    }
        }
    }
	return found ? answer : SnapInfo();
}

















// STUB: PLAYER 0x009a0b20
// STUB: STUDIO 0x00a3f7d0
bool AdvRunDragger::moveDragPart()
{
	if (!snapInfo.snap || !drag)
		return false;
	const Matrix3& snapRotation = snapInfo.snap->getCoordinateFrame().rotation;
	CoordinateFrame snapSurface = getSnapSurfaceCoord();
	Vector3 snapNormal = snapSurface.vectorToWorldSpace(Vector3::unitZ());
	// start each move from the rotation the drag began with
	drag->setCoordinateFrame(CoordinateFrame(dragOriginalRotation, drag->getCoordinateFrame().translation));
	Matrix3 dragInWorld = drag->getCoordinateFrame().rotation;



	RBXASSERT(Math::isOrthonormal(dragInWorld));
	RBXASSERT(Math::isOrthonormal(snapRotation));
	// turn the face that best opposes the snap surface flat against it
	myDragSurfaceId = drag->getGeometry()->getMostAlignedSurface(-snapNormal, dragInWorld);
	CoordinateFrame dragSurfaceCoord = drag->getCoordinateFrame() * drag->getGeometry()->getSurfaceCoordInBody(myDragSurfaceId);
	Vector3 dragNormal = dragSurfaceCoord.vectorToWorldSpace(Vector3::unitZ());
	Vector3 dragNormalInDrag = drag->getCoordinateFrame().vectorToObjectSpace(dragNormal);
	Vector3 snapNormalInDrag = drag->getCoordinateFrame().vectorToObjectSpace(snapNormal);
	Matrix3 align = Math::fromVectorToVectorRotation(dragNormalInDrag, -snapNormalInDrag);
	CoordinateFrame dragCoord(dragInWorld * align, drag->getCoordinateFrame().translation);
	drag->setCoordinateFrame(dragCoord);

	// then turn it about that normal to the nearest quarter turn of the surface's axes
	dragSurfaceCoord = dragCoord * drag->getGeometry()->getSurfaceCoordInBody(myDragSurfaceId);
	Vector3 snapY = snapSurface.vectorToWorldSpace(Vector3::unitY());
	Vector3 dragY = dragSurfaceCoord.vectorToWorldSpace(Vector3::unitY());
	Vector3 axis = dragCoord.vectorToObjectSpace(dragY.cross(snapY));
	Matrix3 turn = Matrix3::identity();
	if (axis.magnitude() > 1e-3)
	{
		axis /= axis.magnitude();
		float angle = acos(dragY.dot(snapY) / (dragY.magnitude() * snapY.magnitude()));
		const float quarterPi = 0.78539816f;
		if (angle > quarterPi && angle < 3.0f * quarterPi)
			angle -= 2.0f * quarterPi;
		else if (angle >= 3.0f * quarterPi)
			angle -= 4.0f * quarterPi;
		if (fabs(angle) < 1e-3)
			angle = 0.0f;
		turn = Math::fromRotationAxisAndAngle(axis, angle);
	}
	Math::orthonormalizeIfNecessary(turn);
	dragCoord.rotation *= turn;
	drag->setCoordinateFrame(dragCoord);

	// put the point where the mouse ray leaves the part on the point it hits
	Vector3 grabbed = dragCoord.pointToWorldSpace(dragPointLocal);
	RbxRay rayInDrag = dragCoord.toObjectSpace(RbxRay::fromOriginAndDirection(grabbed, mouseRay.direction()));
	Extents extents = drag->getExtentsLocal();
	Plane plane = drag->getGeometry()->getPlaneFromSurface(myDragSurfaceId);
	Math::intersectLinePlane(Line::fromPointAndDirection(rayInDrag.origin(), rayInDrag.direction()), plane, dragHitLocal);
	// but never further than two part sizes away from it
	Vector3 clamped = dragHitLocal.clamp(extents.min() * 2.0f, extents.max() * 2.0f);
	dragCoord.translation = snapInfo.hitWorld + (dragCoord.translation - dragCoord.pointToWorldSpace(clamped));
	dragPart.lock()->setCoordinateFrame(dragCoord);
	return snapDragPart();
}

























bool AdvRunDragger::snapDragPart()
{
	CoordinateFrame snapSurface = getSnapSurfaceCoord();
	CoordinateFrame dragSurface = drag->getCoordinateFrame() * drag->getGeometry()->getSurfaceCoordInBody(myDragSurfaceId);
	Vector3 origin = dragSurface.translation;
	Vector3 originInSnap = snapSurface.pointToObjectSpace(origin);
	Vector3 snapped = Math::iRoundVector3(originInSnap);
	if (AdvArrowTool::advGridMode == DRAG::OFF)
		snapped = originInSnap;
	else if (AdvArrowTool::advGridMode == DRAG::QUARTER_STUD)
	{
		snapped = Math::iRoundVector3(originInSnap * 5.0f);
		snapped *= 0.2f;
	}
	Vector3 move = snapSurface.pointToWorldSpace(snapped) - origin;
	CoordinateFrame dragCoord = drag->getCoordinateFrame();
	dragCoord.translation += move;
	dragPart.lock()->setCoordinateFrame(dragCoord);

	dragSurface = drag->getCoordinateFrame() * drag->getGeometry()->getSurfaceCoordInBody(myDragSurfaceId);
	if ((dragSurface.translation - snapGridOrigin).magnitude() > 2.0f * drag->getGeometry()->getRadius())
		snapGridOriginNeedsUpdating = true;
	if (snapGridOriginNeedsUpdating)
	{
		snapGridOrigin = dragSurface.translation;
		snapGridOriginNeedsUpdating = false;
	}
	if (snapped != snapInfo.lastDragSnap)
	{
		snapInfo.lastDragSnap = snapped;
		return true;
	}
	return false;
}























// FUNCTION: PLAYER 0x0099fbf0
// FUNCTION: STUDIO 0x00a3e8a0
bool AdvRunDragger::notTried(Primitive* check, const G3D::Array<Primitive*>& tried)
{
	RBXASSERT(check != drag);
	return (check && (tried.find(check) == tried.end()));
}

bool AdvRunDragger::adjacent(Primitive* p0, Primitive* p1)
{
	Contact* c = p0->getFirstContact();

	while (c) {
		if (c->otherPrimitive(p0) == p1) {
			return c->computeIsAdjacentUi(Tolerance::maxOverlapOrGap());

		}
		c = p0->getNextContact(c);
	}
	return false;
}



AdvRunDragger::SnapInfo AdvRunDragger::rayHitsPart(const G3D::Array<Primitive*>& triedSnap, bool forceAdjacent)
{
	SnapInfo answer;
	PartByLocalCharacter filter(workspace);
	if (PartInstance* part = MouseCommand::getMousePart(mouseRay, *workspace->getWorld()->getContactManager(), drag, &filter, answer.hitWorld))
	{
		answer.snap = part->getPartPrimitive();
		if (notTried(answer.snap, triedSnap) && (!forceAdjacent || adjacent(answer.snap, drag)))
		{
			answer.updateSurfaceFromHit();
			return answer;
		}
	}
	return SnapInfo();
}



























// FUNCTION: STUDIO 0x00a3e930
AdvRunDragger::SnapInfo AdvRunDragger::bestProximatePart(const G3D::Array<Primitive*>& triedSnap, Contact::ProximityTest proximityTest)
{
	SnapInfo answer;
	for (Contact* contact = drag->getFirstContact(); contact; contact = drag->getNextContact(contact))
	{
		if (!(contact->*proximityTest)(Tolerance::maxOverlapOrGap()))
			continue;

		Primitive* other = contact->getPrimitive(0) == drag ? contact->getPrimitive(1) : contact->getPrimitive(0);
		if (notTried(other, triedSnap))
		{
			SnapInfo snap = createSnapSurface(other);
			if (snap.snap && snap.hitOutsideExtents() < FLT_MAX)
				answer = snap;
		}
	}
	return answer;
}

bool AdvRunDragger::fallOffEdge()
{
	// the dragger performs much more reliably if we provide a tolerance for face overlap.
	// passing 1.1 into the function below adds a 10% buffer to the face dimensions
    if( !snapInfo.snap->getGeometry()->isTerrain() )
	    return !Joint::FacesOverlapped(snapInfo.snap, snapInfo.mySurfaceId, drag, myDragSurfaceId, 1.1f);
    else
        return false;
}

// STUB: PLAYER 0x009a1770
// STUB: STUDIO 0x00a40420
bool AdvRunDragger::fallOffPart(bool& snapped)
{
    if( snapInfo.snap->getGeometry()->isTerrain() )
        return false;

	G3D::Array<size_t> triedSurfaces;

	while ((snapInfo.snap != NULL) && fallOffEdge()) 
	{
		triedSurfaces.append(snapInfo.mySurfaceId);
		snapInfo = createSnapSurface(snapInfo.snap, &triedSurfaces);	// ignore this surface
		if (snapInfo.snap) 
        {
			snapped = moveDragPart();
		}
	}
	return (snapInfo.snap == NULL);
}


bool AdvRunDragger::colliding()
{
	return workspace->getWorld()->getContactManager()->intersectingOthers(drag, Tolerance::maxOverlapOrGap());
}
bool AdvRunDragger::rayHitsCloserPart()
{
	G3D::Array<Primitive*> tried;
	SnapInfo answer = rayHitsPart(tried, false);
	if (answer.snap && answer.snap != snapInfo.snap)
	{
		float answerDistance = (answer.hitWorld - mouseRay.origin()).magnitude();
		float snapDistance = (snapInfo.hitWorld - mouseRay.origin()).magnitude();
		if (answerDistance < snapDistance)
			return true;
	}
	return false;
}
bool AdvRunDragger::tooCloseToCamera()
{
	Vector3 dragHitWorld = drag->getCoordinateFrame().pointToWorldSpace(dragPointLocal);
	float currentDistance = (dragHitWorld - mouseRay.origin()).magnitude();
    return (currentDistance < mouseRayMinDistance);
}
// FUNCTION: PLAYER 0x009a0190
// FUNCTION: STUDIO 0x00a3ee40
AdvRunDragger::SnapInfo AdvRunDragger::findSnap(const G3D::Array<Primitive*>& triedSnap)
{
	SnapInfo answer;
	// 1. Ray hits an adjancent part
	answer = rayHitsPart(triedSnap, true);
	if (answer.snap) {
		return answer;
	}
	// 2. Get the best adjacent part, if any
	answer = bestProximatePart(triedSnap, &Contact::computeIsAdjacentUi);	
	if (answer.snap)
    {
		return answer;
	}
	// 3. Get the best colliding part, if any
	answer = bestProximatePart(triedSnap, &Contact::computeIsCollidingUi);		
	if (answer.snap) 
    {
		return answer;
	}
	// 4. Ray hits any part
	answer = rayHitsPart(triedSnap, false);
	if (answer.snap) 
    {
		return answer;
	}
	return SnapInfo();
}
// STUB: PLAYER 0x009a2780
// STUB: STUDIO 0x00a41430
void AdvRunDragger::findNoSnapPosition(const CoordinateFrame& original)
{
	dragPart.lock()->setCoordinateFrame(original);
	snapInfo.mySurfaceId = (size_t)-1;
	findSafeY();
	RBXASSERT(!colliding());
}

















// Note: will NOT update dragOriginalRotation
void AdvRunDragger::turnUpright(PartInstance* part)
{
	RBXASSERT(part);
	if (part->isStandardPart()) {
		CoordinateFrame dragCoord = part->getCoordinateFrame();
		// Angled surface ... (nothing done here yet)
		NormalId upInWorld = Math::getClosestObjectNormalId(Vector3::unitY(), dragCoord.rotation);
		if (upInWorld != NORM_Y) {
			dragCoord.rotation = Matrix3::identity();
			part->setCoordinateFrame(dragCoord);
		}
	}
}
// Note: will NOT update dragOriginalRotation
void AdvRunDragger::rotatePart(PartInstance* part)
{
	STUB(0x7d000006);
}
void AdvRunDragger::rotatePart90DegAboutSnapFaceAxis( Vector3::Axis axis )
{
	rotatePartAboutSnapFaceAxis(axis, Math::piHalff());
}
void AdvRunDragger::rotatePartAboutSnapFaceAxis( Vector3::Axis axis, const float& angleInRads )
{
	if( !snapInfo.snap || !drag )
		return;
	Vector3 rotAxis = Vector3::unitX();
	if( axis == Vector3::Y_AXIS )
		rotAxis = Vector3::unitY();
	else if( axis == Vector3::Z_AXIS )
		rotAxis = Vector3::unitZ();
	CoordinateFrame snapSurfaceCoordInWorld = getSnapSurfaceCoord();
    //snapInfo.snap->getCoordinateFrame() * snapInfo.snap->getGeometry()->getSurfaceCoordInBody(snapInfo.mySurfaceId);
	Vector3 snapFaceAxisInWorld = snapSurfaceCoordInWorld.vectorToWorldSpace(rotAxis);
	CoordinateFrame dragCoord = drag->getCoordinateFrame();
	Vector3 snapFaceAxisInDrag = dragCoord.vectorToObjectSpace(snapFaceAxisInWorld);
	Matrix3 dragRotation = Math::fromRotationAxisAndAngle(snapFaceAxisInDrag, angleInRads);
	Math::orthonormalizeIfNecessary(dragRotation);
	dragCoord.rotation *= dragRotation;
	drag->setCoordinateFrame(dragCoord);
    dragOriginalRotation = dragCoord.rotation;
}
// Note: will NOT update dragOriginalRotation
void AdvRunDragger::tiltPart(PartInstance* part, const CoordinateFrame& camera)
{
	RBXASSERT(part);
	CoordinateFrame dragCoord = part->getCoordinateFrame();
	// Angled surface testing...
	NormalId normId = Math::getClosestObjectNormalId(camera.rightVector(), dragCoord.rotation);
	Vector3 axis = Math::getWorldNormal(normId, dragCoord);
	RBXASSERT(0); // test: are we even hitting this?
	size_t surfId = part->getPartPrimitive()->getGeometry()->getMostAlignedSurface(camera.rightVector(), dragCoord.rotation);
	axis = dragCoord.vectorToWorldSpace(part->getPartPrimitive()->getGeometry()->getSurfaceNormalInBody(surfId));
	Matrix3 tiltM = Matrix3::fromAxisAngleFast(axis, Math::piHalff());
	dragCoord.rotation = tiltM * dragCoord.rotation;
	part->setCoordinateFrame(dragCoord);
}
// safely move the drag primitive up until it's not colliding with anything
// STUB: PLAYER 0x009a1d10
// STUB: STUDIO 0x00a409c0
void AdvRunDragger::findSafeY()
{
	if (colliding()) 
    {
		PartInstance* part = PartInstance::fromPrimitive(drag);
		G3D::Array<Primitive*> temp;
		temp.append(part->getPartPrimitive());

		Vector3 moved = Dragger::safeMoveNoDrop(temp, Vector3::zero(), *workspace->getWorld()->getContactManager());
		RBXASSERT(moved.x == 0.0);
		RBXASSERT(moved.y != 0.0);

		CoordinateFrame newC = drag->getCoordinateFrame();
		newC.translation += moved;
		dragPart.lock()->setCoordinateFrame(newC);
	}
	else
	{
		G3D::Array<Primitive*> primitives;
		primitives.push_back(drag);
		Vector3 currentLoc = PartInstance::fromPrimitive(drag)->getCoordinateFrame().translation;
		Vector3 hitPoint;
		if (Math::intersectRayPlane(MouseCommand::getSearchRay(mouseRay),Plane(Vector3::unitY(), Vector3::zero()), hitPoint))
		{
			PartArray empty;
			hitPoint = DragUtilities::hitObjectOrPlane(	empty, mouseRay, *workspace->getWorld()->getContactManager());
			hitPoint = DragUtilities::toGrid(hitPoint);
			Vector3 delta = DragUtilities::toGrid(hitPoint - currentLoc);
			delta = delta - delta.dot(Vector3::unitY()) * Vector3::unitY();
			Dragger::safeMoveYDrop(primitives, delta, *workspace->getWorld()->getContactManager());
		}
	}
}

// STUB: PLAYER 0x009a2a20
// STUB: STUDIO 0x00a416d0
bool AdvRunDragger::snap(const RbxRay& _mouseRay)
{
	snapInfoFromSnapPart();
	mouseRay = _mouseRay;
	CoordinateFrame original = drag->getCoordinateFrame();
	G3D::Array<Primitive*> tried;
	if (snapInfo.snap)
		snapInfo.updateHitFromSurface(mouseRay);
	else
		snapInfo = findSnap(tried);
	while (snapInfo.snap && tried.find(snapInfo.snap) == tried.end())
	{
		tried.append(snapInfo.snap);
		bool snapped = moveDragPart();
		if (fallOffPart(snapped) || colliding() || rayHitsCloserPart() || tooCloseToCamera())
			snapInfo = findSnap(tried);
		else
		{
			snapPartFromSnapInfo();
			return snapped;
		}
	}
	findNoSnapPosition(original);
	snapPartFromSnapInfo();
	return false;
}


























/* Disable until we have a means in Studio to toggle the grid
void AdvRunDragger::render3dAdorn(Adorn* adorn)
{
	if( !snapInfo.snap || !drag )
		return;

    CoordinateFrame snapSurfaceCoords = getSnapSurfaceCoord();
    float snapSurfaceZDotWithWorldY = snapSurfaceCoords.vectorToWorldSpace(Vector3::unitZ()).dot(Vector3::unitY());
    bool snapSurfaceHorizontalMeasure = fabs(snapSurfaceZDotWithWorldY - 1.0f) > 0.001;
    if( dragParts.size() > 1 && snapSurfaceHorizontalMeasure )
        return;

	int boxesPerStud = 0;
	if( AdvArrowTool::advGridMode == DRAG::ONE_STUD )
		boxesPerStud = 1;
	else if( AdvArrowTool::advGridMode == DRAG::QUARTER_STUD )
		boxesPerStud = 5;

	G3D::Color3	color = Color3::gray();
    snapSurfaceCoords.translation = snapGridOrigin;

	float effectiveRadius = 2.0f * drag->getGeometry()->getRadius();
	Vector4 bounds(effectiveRadius, effectiveRadius, -effectiveRadius, -effectiveRadius);
	DrawAdorn::surfaceGridAtCoord(adorn, snapSurfaceCoords, bounds, Vector3::unitX(), Vector3::unitY(), color, boxesPerStud);
}
*/

CoordinateFrame AdvRunDragger::getSnapSurfaceCoord()
{
	STUB(0x7d000005);
	return CoordinateFrame();
}




#ifdef DEBUG_MULTIPLE_PARTS_DRAG
	void AdvRunDragger::render3dAdorn(Adorn* adorn)
	{
		if (dragPart.lock())
			RBX::Draw::selectionBox(dragPart.lock()->getPart(), adorn, Color4(Color3::orange()));
	}
#endif

/*
	Mouse Down:  Get drag part details
		dragPart			// set by the mouse down
		dragPointLocal		// set by the down point
		headPart			// if exists, set a mouse down

	Mouse Move:
		
		Array< tried snap parts this step >
			append current part if any

		If snap part too far – set to NULL

		Existing Snap Part?
			NO - If no snap part, try to find one + snap surface
				snap
				snapSurface
				
				1.	Shoot a ray - find part.  If drag part adjacent, use it.

				2.	Check other adjacent parts - use point that is closest to the 
					surface on the other adjacent parts
					dragSurface
					dragInSnap

				3.  Check other colliding parts

				4.	If not adjacent, shoot a ray (if head – make sure close enough)

				5.	NULL – no snap part found

				Confirm the part is not too far away if head


		Found a Snap Part?

			Move dragPart() along snap part / snap surface

			Check Edges
				if (off the edge) {
					try other surfaces (this edge first)

				if (still off the edge) {
					find another snap (fell off this part)
					try again;

			Check Collisions
				if (colliding with a different part) {
					if not used,
						make this the snap part
						find snap surface on this part
					try again
				}
			


	If no snap part
		1. old position relative to old snap part? - use it ==  old position global? 

		3. float? - use it

		4. find safe position
*/

} // namespace

