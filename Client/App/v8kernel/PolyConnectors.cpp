/* PolyConnectors.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "decomp.h"

#include "V8Kernel/PolyConnectors.h"
#include "V8Kernel/Body.h"
#include "Util/Math.h"

namespace RBX {



//////////////////////////////////////////////////////////////////////////////////////////

/*
	Position == position in world coordinates of deepest penetration point.
	Length == (negative) value - amount of penetration
	Normal == points "away" from the b0 object, into the b1 object
*/

// FUNCTION: PLAYER 0x009a4340
// FUNCTION: STUDIO 0x00a5bdf0
void BallPlaneConnector::updateContactPoint() 
{
	const Vector3& p0 = geoPair.body0->getPosFast();
	const CoordinateFrame& c1 = geoPair.body1->getCoordinateFrameFast();

	Vector3 p1 = c1.pointToWorldSpace(offset);
//	contactPoint.normal = -Math::getWorldNormal(normalId1, c1);
	contactPoint.normal = -c1.vectorToWorldSpace(normal);			// points "away from b0"

	Vector3 delta = p1 - p0;			// vector from p1 to p0, edge point to center of ball
	Vector3 centerToPlanePoint = contactPoint.normal * contactPoint.normal.dot(delta);	
	contactPoint.position = p0 + centerToPlanePoint;
	contactPoint.length = centerToPlanePoint.length() - radius;
	ContactConnector::updateContactPoint();
}


// FUNCTION: PLAYER 0x009a4560
// FUNCTION: STUDIO 0x00a5c010
void BallEdgeConnector::updateContactPoint() 
{
	const Vector3& p0 = geoPair.body0->getPosFast();
	const CoordinateFrame& c1 = geoPair.body1->getCoordinateFrameFast();

	Vector3 p1 = c1.pointToWorldSpace(offset);
	Vector3 edgeNormal = c1.vectorToWorldSpace(normal);
	Vector3 delta = p1 - p0;	// vector from p0 to p1, center of ball to edge point
	Vector3 projection = edgeNormal * edgeNormal.dot(delta);
	contactPoint.normal = delta - projection;			// right now normal is not unitized
	contactPoint.position = p0 + contactPoint.normal;
	contactPoint.length = contactPoint.normal.unitize() - radius;
	ContactConnector::updateContactPoint();
}


// FUNCTION: PLAYER 0x009a4730
// FUNCTION: STUDIO 0x00a5c1e0
void BallVertexConnector::updateContactPoint() 
{
	const Vector3& pCenter = geoPair.body0->getPosFast();
	contactPoint.position = geoPair.body1->getCoordinateFrameFast().pointToWorldSpace(offset);
	contactPoint.normal = contactPoint.position - pCenter;
	contactPoint.length = contactPoint.normal.unitize() - radius;
	ContactConnector::updateContactPoint();
}

//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////


// FUNCTION: PLAYER 0x009a4840
// FUNCTION: STUDIO 0x00a5c2f0
void FaceVertexConnector::updateContactPoint()
{
	Plane planeInWorld = geoPair.body0->getCoordinateFrameFast().toWorldSpace(facePlane);

	contactPoint.position = geoPair.body1->getCoordinateFrameFast().pointToWorldSpace(vertexOffset);

	contactPoint.normal = planeInWorld.normal();
	contactPoint.length = planeInWorld.distance(contactPoint.position);
	ContactConnector::updateContactPoint();
}
// Closest points of two lines; false (and the lines' own points) when they are parallel. Name is ours.
// STUB: STUDIO 0x00a5c470
bool closestPointsOnLines(const Line& line0, const Line& line1, Vector3& point0, Vector3& point1)
{
	Vector3 pa = line0.point();
	Vector3 pb = line1.point();

	Vector3 ua = line0.direction();
	Vector3 ub = line1.direction();

	Vector3 p = pb - pa;
	float uaub = ua.dot(ub);
	float q1 = ua.dot(p);
	float q2 = -ub.dot(p);
	float d = 1 - uaub*uaub;

	if (d > 1e-6f)
	{
		d = 1.0f / d;
		float alpha = (q1 + uaub*q2)*d;
		float beta = (uaub*q1 + q2)*d;
		point0 = pa + alpha * ua;
		point1 = pb + beta * ub;
		return true;
	}

	point0 = pa;
	point1 = pb;
	return false;
}

// STUB: PLAYER 0x009a4be0
// STUB: STUDIO 0x00a5c690
void FaceEdgeConnector::updateContactPoint()
{
	const CoordinateFrame& c0 = geoPair.body0->getCoordinateFrameFast();
	const CoordinateFrame& c1 = geoPair.body1->getCoordinateFrameFast();

	Line faceLineWorld = c0.toWorldSpace(faceLine);
	Line edgeLineWorld = c1.toWorldSpace(edgeLine);

	Vector3 pa(0.0f, 0.0f, 0.0f);
	Vector3 pb(0.0f, 0.0f, 0.0f);
	bool crossing = closestPointsOnLines(faceLineWorld, edgeLineWorld, pa, pb);

	contactPoint.position = pa;

	if (crossing)
	{
		contactPoint.normal = pa - pb;
		contactPoint.length = -contactPoint.normal.unitize(1e-20f);

		if (contactPoint.normal.dot(c0.vectorToWorldSpace(facePlane.normal())) > 0.0f)
		{
#line 146
			RBXASSERT(contactPoint.length <= 0.0);
		}
		else
		{
			contactPoint.normal = -contactPoint.normal;
			contactPoint.length = -contactPoint.length;
#line 151
			RBXASSERT(contactPoint.length >= 0.0);
		}
	}
	else
	{
		contactPoint.normal = c0.vectorToWorldSpace(facePlane.normal());
		contactPoint.length = 0.0f;
	}

	ContactConnector::updateContactPoint();
}

// STUB: PLAYER 0x009a4f70
// STUB: STUDIO 0x00a5ca20
void EdgeEdgeConnector::updateContactPoint()
{
	const CoordinateFrame& c0 = geoPair.body0->getCoordinateFrameFast();
	const CoordinateFrame& c1 = geoPair.body1->getCoordinateFrameFast();

	Line line0World = c0.toWorldSpace(edgeLine0);
	Line line1World = c1.toWorldSpace(edgeLine1);

	Vector3 pa = line0World.point();
	Vector3 pb = line1World.point();

	Vector3 ua = line0World.direction();
	Vector3 ub = line1World.direction();

	Vector3 p = pb - pa;
	float uaub = ua.dot(ub);
	float q1 = ua.dot(p);
	float q2 = -ub.dot(p);
	float d = 1 - uaub*uaub;
	if (d > 1e-6f) {
		d = 1.0f / d;
		float alpha = (q1 + uaub*q2)*d;
		float beta = (uaub*q1 + q2)*d;
		pa = pa + alpha * ua;
		pb = pb + beta * ub;

//		contactPoint.position = 0.5 * (pa + pb);
//		contactPoint.normal = pa - pb;
//		contactPoint.length = -params.normal.unitize();

		contactPoint.position = pa;
		contactPoint.normal = pa - pb;		// backwards
		contactPoint.length = -contactPoint.normal.unitize();














































































		Vector3 b0ToB1 = c1.translation - c0.translation;
		if (contactPoint.normal.dot(b0ToB1) > 0.0) {			// lines are overlapping
			RBXASSERT(contactPoint.length <= 0.0);
		}
		else {
			contactPoint.normal = -contactPoint.normal;		// not overlapping
			contactPoint.length = -contactPoint.length;
			RBXASSERT(contactPoint.length >= 0.0);
		}
	}
	else {
		contactPoint.position = pa;
		contactPoint.normal = ua;
		contactPoint.length = 0.0;	// hopefully will blow out;
	}
	ContactConnector::updateContactPoint();
}


} // namespace