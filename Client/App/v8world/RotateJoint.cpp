/* App/v8world/RotateJoint.cpp -- October 2013 RBX::RotateJoint statics.
 *
 * 0x59833E  RotateJoint::surfaceTypeToJoint(SurfaceType, Primitive*,
 *             Primitive*, CF const&, CF const&)                        542B
 * 0x598DF0  sub_598DF0 (file-static frame-coincidence helper)          287B
 *
 * surfaceTypeToJoint, verbatim:
 *     if (surfaceType == ROTATE) {                       // cmp ebx, 6
 *         RotateJoint* j = new(0xD0) RotateJoint();      // 0D0h at 0x598358
 *         MultiJoint(p0, p1, c0, c1, 2);                 // 14h slot = 2
 *         j->vptr[0] = off_EEEF88; j->vptr[+32] = off_EEEFF0;
 *         return j;
 * Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8world/RotateJoint.cpp */
#include "stdafx.h"
#include "V8Kernel/Kernel.h"
#include "V8Kernel/Connector.h"
#include "V8Kernel/Point.h"

#include "V8World/MultiJoint.h"
#include "V8World/RotateConnector.h"
#include "V8World/Primitive.h"
#include "Util/Math.h"
#include "Util/Face.h"
#include "rbx/Debug.h"
namespace RBX {
	static bool jointFramesCoincide(
		const G3D::Vector3& centerA,
		const G3D::Vector3& centerB,
		const G3D::Vector3& normalA,
		const G3D::Vector3& normalB)
	{
		static const float kCoincideToleranceSq = 0.0025f;
		static const float kLeverArm[2] = { -1.0f, +1.0f };
		if ((centerB - centerA).squaredLength() > kCoincideToleranceSq)
			return false;
		for (int i = 0; i < 2; ++i)
		{
			float v = (i == 0) ? kLeverArm[1] : kLeverArm[0];
			G3D::Vector3 steppedB = centerB + normalB * v;
			G3D::Vector3 steppedA = centerA - normalA * v;
			if ((steppedB - steppedA).squaredLength() > kCoincideToleranceSq)
				return false;
		}
		return true;
	}
	// STUB: PLAYER 0x00974d90
	// STUB: STUDIO 0x009c06a0
	Joint* RotateJoint::surfaceTypeToJoint(
		SurfaceType surfaceType,
		Primitive* p0,
		Primitive* p1,
		const G3D::CoordinateFrame& c0,
		const G3D::CoordinateFrame& c1)
	{
		if (surfaceType == ROTATE)
		{
			return new RotateJoint(p0, p1, c0, c1);
		}
		G3D::Vector3 unused = G3D::Vector3::zero();
		float angle = RotateConnector::computeJointAngle(
			p0->getCoordinateFrame(), p1->getCoordinateFrame(),
			c0, c1, unused);
		if (surfaceType == ROTATE_V)
		{
			RotateVJoint* joint = new RotateVJoint(p0, p1, c0, c1);
			joint->angle = angle;
			joint->int212 = 0;
			joint->int216 = 0;
			return joint;
		}
		if (surfaceType == ROTATE_P)
		{
			RotatePJoint* joint = new RotatePJoint(p0, p1, c0, c1);
			joint->angle = angle;
			joint->int212 = 0;
			joint->int216 = 0;
			return joint;
		}
		RBXASSERT(0);
		return NULL;
	}

	// mac: 0x59855C (2196B).  Factory returning Joint* (NULL when the pair cannot
	// carry a rotate joint).  Structure, in source order:
	//
	//   1. Guard: at least one of the two touching surfaces is a rotate
	//      surface (s-6 < 3 unsigned, i.e. IsRotate).  Otherwise NULL.
	//   2. The two face world-normals must be near-opposite:
	//      angle(N0, -N1) <= 0.025.  The normals are sign*column(n%3) with
	//      sign = +1 for n<3, -1 for n>=3 (the (-2*(n/3))|1 idiom).
	//   3. hasOverlap(f0, f1, 0.35) && overlapWithinPlanes(f0, f1, 0.05).
	//   4. contains1 = f1 contains center(f0) in 0.05 extrusion;
	//      contains0 = IsRotate(s1) && f0 contains center(f1) in 0.05.
	//      either = IsRotate(s0) && contains1.  NULL if neither.
	//   5. A/B assignment: no swap (A=p0) iff either && (!contains0 ||
	//      sizeSum(p1) <= sizeSum(p0)); else swap (A=p1).  sizeSum is
	//      x+y+z of getSize().  sA (the surface passed to surfaceTypeToJoint)
	//      is the rotate surface the taken branch proved: s0 on no-swap
	//      (either requires IsRotate(s0)), s1 on swap (contains0 requires
	//      IsRotate(s1)).
	//   6. c0 = A's face frame in A's object space; the world face center;
	//      the center in B's object space (rotation-transpose by hand);
	//      c1 = (normalIdToMatrix3(opposite(nB)), toGrid(relInB, 0.1)).
	//      Two attempts: grid-snapped first, then raw.  Each attempt passes
	//      (worldCenterA, c1World, NA_world, NB_world) through
	//      jointFramesCoincide; the first pass builds via surfaceTypeToJoint.
	//
	// DELTA, v57: the prologue computes a dead ±1.0 float from n0
	// ((-2*(n0/3))|1, stored then never read).  It was likely a leftover
	// angle local; the port omits it.
	static float sizeSum(const G3D::Vector3& s)
	{
		return s.x + s.y + s.z;
	}

	// STUB: PLAYER 0x00974f60
	// STUB: STUDIO 0x009c0870
	Joint* RotateJoint::canBuildJoint(
		Primitive* p0,
		Primitive* p1,
		NormalId n0,
		NormalId n1)
	{
		SurfaceType s0 = p0->getSurfaceType(n0);
		SurfaceType s1 = p1->getSurfaceType(n1);
		if (!IsRotate(s0) && !IsRotate(s1))
			return NULL;

		G3D::CoordinateFrame cf0 = p0->getCoordinateFrame();
		G3D::CoordinateFrame cf1 = p1->getCoordinateFrame();
		int a0 = (int)n0;
		int a1 = (int)n1;
		float sign0 = (a0 < 3) ? 1.0f : -1.0f;
		float sign1 = (a1 < 3) ? 1.0f : -1.0f;
		G3D::Vector3 N0 = sign0 * cf0.rotation.column(a0 % 3);
		G3D::Vector3 N1 = sign1 * cf1.rotation.column(a1 % 3);
		if (Math::angle(N0, -N1) > 0.025f)
			return NULL;

		Face f0 = p0->getFaceInWorld(n0);
		Face f1 = p1->getFaceInWorld(n1);
		if (!Face::hasOverlap(f0, f1, 0.35f))
			return NULL;
		if (!Face::overlapWithinPlanes(f0, f1, 0.05f))
			return NULL;

		G3D::Vector3 center0 = f0.center();
		G3D::Vector3 center1 = f1.center();
		bool contains1 = f1.fuzzyContainsInExtrusion(center0, 0.05f);
		bool contains0 = IsRotate(s1) && f0.fuzzyContainsInExtrusion(center1, 0.05f);
		bool either = IsRotate(s0) && contains1;
		if (!either && !contains0)
			return NULL;

		Primitive* A;
		Primitive* B;
		NormalId nA;
		NormalId nB;
		SurfaceType sA;
		G3D::Vector3 NA;
		G3D::Vector3 NB;
		if (either && (!contains0 || sizeSum(p1->getSize()) <= sizeSum(p0->getSize())))
		{
			A = p0; B = p1; nA = n0; nB = n1; sA = s0;
			NA = N0; NB = N1;
		}
		else
		{
			A = p1; B = p0; nA = n1; nB = n0; sA = s1;
			NA = N1; NB = N0;
		}

		G3D::CoordinateFrame c0 = A->getFaceCoordInObject(nA);
		G3D::CoordinateFrame cfA = A->getCoordinateFrame();
		G3D::CoordinateFrame cfB = B->getCoordinateFrame();
		// pointToWorldSpace, not operator*: our (frozen, vendor) G3D has no
		// CF*Vector3 overload, and the binary does this transform as flat
		// lane arithmetic anyway (0x5989A7: elt-by-elt multiply-adds).
		G3D::Vector3 worldCenter = cfA.pointToWorldSpace(c0.translation);
		G3D::Vector3 rel = worldCenter - cfB.translation;
		const G3D::Matrix3& RB = cfB.rotation;
		G3D::Vector3 relInB(
			RB.column(0).dot(rel),
			RB.column(1).dot(rel),
			RB.column(2).dot(rel));
		G3D::Matrix3 Rj(normalIdToMatrix3(normalIdOpposite(nB)));

		// Attempt 1: the B-local center snapped to a 0.1 grid.
		G3D::CoordinateFrame c1snapped(Rj, Math::toGrid(relInB, 0.1f));
		if (jointFramesCoincide(worldCenter, cfB.pointToWorldSpace(c1snapped.translation), NA, NB))
			return surfaceTypeToJoint(sA, A, B, c0, c1snapped);

		// Attempt 2: the raw B-local center.
		G3D::CoordinateFrame c1raw(Rj, relInB);
		if (jointFramesCoincide(worldCenter, cfB.pointToWorldSpace(c1raw.translation), NA, NB))
			return surfaceTypeToJoint(sA, A, B, c0, c1raw);

		return NULL;
	}

} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}

namespace RBX {

// STUB: STUDIO 0x009c1050
void RotateJoint::putInKernel(Kernel* kernel)
{
	MultiJoint::putInKernel(kernel);

	Body* b0 = getPrimitive(0)->getBody();
	Body* b1 = getPrimitive(1)->getBody();

	for (int i = 0; i < 2; ++i)
	{
		float sign = i == 0 ? -1.0f : 1.0f;

		G3D::Vector3 p0 = getJointCoord0().pointToWorldSpace(G3D::Vector3::unitZ() * sign);
		G3D::Vector3 p1 = getJointCoord1().pointToWorldSpace(G3D::Vector3::unitZ() * sign);

		Point* point0 = getKernel()->newPointLocal(b0, p0);
		Point* point1 = getKernel()->newPointLocal(b1, p1);

		addToMultiJoint(point0, point1, new PointToPointBreakConnector(point0, point1, getJointK(), Math::inf()));
	}
}

// FUNCTION: STUDIO 0x009c0250
void RotateJoint::removeFromKernel()
{
#line 187
	RBXASSERT(getKernel());

	MultiJoint::removeFromKernel();
}

} // namespace RBX
