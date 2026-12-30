/* App/v8world/Assembly.cpp -- October 2013 (C2 + null-safe lookups).
   Bodies: C2 0x554424 / getPrimitiveAssembly 0x554C50 /
     getConstPrimitiveAssembly 0x554C82 (batch202). */
#include "stdafx.h"
#include "V8World/Assembly.h"
#include "V8World/AssemblyHistory.h"
#include "V8World/Clump.h"
#include "V8World/Primitive.h"
#include "V8World/Joint.h"
#include "V8World/MotorJoint.h"
#include "V8World/Motor6DJoint.h"
#include <algorithm>
#include "V8World/Contact.h"
#include "Network/CompactCFrame.h"
#include "V8World/IMoving.h"
#include "V8Kernel/Body.h"
#include <boost/bind.hpp>
namespace RBX {

	// mac: 0x554424 (243B).  Member order mirrors the C2 init order.
	Assembly::Assembly()
		: flag56(false), flag57(false), history(NULL)
		, state(Sim::ANCHORED), simJob(NULL), unknown104(-1), recursiveDepth(-1), filterPhase(6)
		, maxRadius(0.0f), flag120(true), self124(this)
		, radiusCallback(NULL)  // DELTA: binary stores &computeAssemblyMaxRadius (see header).
		, unknown132(0)
	{
	}





	// D2 (batch241).
	// FUNCTION: PLAYER 0x007b1cd0
	// FUNCTION: STUDIO 0x008cdd60
	Assembly::~Assembly()
	{
		RBXASSERT(history == NULL);
		RBXASSERT(state == Sim::ANCHORED);
		RBXASSERT(simJob == NULL);
		RBXASSERT(recursiveDepth == -1);
	}





	// FUNCTION: PLAYER 0x007b15b0
	// FUNCTION: STUDIO 0x008cd640
	void Assembly::reset(Sim::AssemblyState newState)
	{
		RBXASSERT(state != newState);

		if (state != Sim::ANCHORED) {
			RBXASSERT(history);
			delete history;
			history = NULL;
		}

		state = newState;

		if (newState != Sim::ANCHORED) {
			RBXASSERT(!history);
			history = new AssemblyHistory(this);
		}
	}
























	// mac: 0x554ABE (128B, batch259).
	// FUNCTION: PLAYER 0x007b1390
	// FUNCTION: STUDIO 0x008cd420
	Sim::AssemblyState Assembly::getAssemblyState() const
	{
		RBXASSERT((state == Sim::ANCHORED) || (getCurrentStage()->getStageType() >= IStage::HUMANOID_STAGE));
		return state;
	}
	// FUNCTION: PLAYER 0x007b18e0
	// FUNCTION: STUDIO 0x008cd970
	Primitive* Assembly::getAssemblyPrimitive()
	{
		Primitive* answer = getTypedLower<Clump>()->getTypedLower<Primitive>();
		RBXASSERT(answer);
		return answer;
	}
	// FUNCTION: PLAYER 0x007b1940
	// FUNCTION: STUDIO 0x008cd9d0
	const Primitive* Assembly::getConstAssemblyPrimitive() const {
		const Primitive* answer = getConstTypedLower<Clump>()->getConstTypedLower<Primitive>();
		RBXASSERT(answer);
		return answer;
	}

	// mac: 0x554C50 (50B).
	Assembly* Assembly::getPrimitiveAssembly(Primitive* prim)
	{
		if (prim == NULL)
			return NULL;
		IndexedMesh* first = prim->getMesh()->getComputedUpper();
		if (first == NULL)
			return NULL;
		IndexedMesh* second = first->getComputedUpper();
		if (second == NULL)
			return NULL;
		return reinterpret_cast<Assembly*>(
			reinterpret_cast<char*>(second) - 8);
	}

	// mac: 0x554C82 (50B, symmetric).
	// (0x008f9070 is IndexedMesh::getComputedUpper, 8b 41 24 c3: not this function.)
	const Assembly* Assembly::getConstPrimitiveAssembly(const Primitive* prim)
	{
		if (prim == NULL)
			return NULL;
		const IndexedMesh* first = prim->getMesh()->getConstComputedUpper();
		if (first == NULL)
			return NULL;
		const IndexedMesh* second = first->getConstComputedUpper();
		if (second == NULL)
			return NULL;
		return reinterpret_cast<const Assembly*>(
			reinterpret_cast<const char*>(second) - 8);
	}

	// (batch242: grounded iff an anchor joint touches the root prim).
	bool Assembly::computeIsGrounded() const
	{
		return Joint::findConstJoint(getConstAssemblyPrimitive(), Joint::ANCHOR_JOINT) != NULL;
	}

	// Batch260 (0x554A04).
	// FUNCTION: PLAYER 0x007b1e70
	// FUNCTION: STUDIO 0x008cdf00
	void Assembly::wakeUp()
	{
		getAssemblyPrimitive()->setNetworkIsSleeping(false);
		if (history != NULL)
			history->wakeUp();
	}

	// Batch257.
	// FUNCTION: PLAYER 0x007b1a40
	// FUNCTION: STUDIO 0x008cdad0
	bool Assembly::getCanThrottle() const
	{
		return getConstAssemblyPrimitive()->getCanThrottle();
	}

	// Batch257 (member per the mangling; no this-use).
	// STUB: PLAYER 0x007b1a50
	// STUB: STUDIO 0x008cdae0
	bool Assembly::computeCanThrottle(Edge* edge)
	{
		const Primitive* p0 = getConstPrimitiveAssembly(edge->getPrim0())->getConstAssemblyPrimitive();
		if (p0->getCanThrottle())
		{
			const Primitive* p1 = getConstPrimitiveAssembly(edge->getPrim1())->getConstAssemblyPrimitive();
			return p1->getCanThrottle();
		}
		return false;
	}






























































	// STUB: PLAYER 0x007b19a0
	// STUB: STUDIO 0x008cda30
	bool Assembly::isAssemblyRootPrimitive(const Primitive* p)
	{
		bool answer = false;
		if (p != NULL)
		{
			const Clump* clump = p->getMesh()->getConstTypedUpper<Clump>();
			if (clump != NULL && clump->getConstTypedUpper<Assembly>() != NULL)
				answer = true;
		}
		RBXASSERT(!answer || (getConstPrimitiveAssembly(p)->getConstTypedLower<Clump>()->getConstTypedLower<Primitive>() == p));
		return answer;
	}
	// FUNCTION: PLAYER 0x007b14c0
	// FUNCTION: STUDIO 0x008cd550
	Assembly* Assembly::otherAssembly(Edge* e) {
		Assembly* a0 = e->getPrim0()->getAssembly();
		Assembly* a1 = e->getPrim1()->getAssembly();
		RBXASSERT(a0 != a1);
		return (a0 == this) ? a1 : a0;
	}

	// mac: 0x554CB4 (12B, batch273: flag120 = 1, invalidating the maxRadius
	// cache highVelocityNewTouch recomputes through +128).
	// FUNCTION: PLAYER 0x007b1700
	// FUNCTION: STUDIO 0x008cd790
	void Assembly::onLowersChanged()
	{
		flag120 = true;
	}

	// 2016 shapes (maxRadius engine; binary stores the callback at +128
	// and highVelocityNewTouch funnels through it -- direct call here,
	// same value, indirection as DELTA).
	static void computeAssemblyPrimitiveMaxRadius(Primitive* prim,
		const G3D::Vector3& cofm, float& answer)
	{
		G3D::Vector3 offsetCenter = Math::vector3Abs(prim->getBody()->getPos() - cofm);
		G3D::Vector3 offsetCorner = prim->getSize() * 0.5f;
		float offset = (offsetCenter + offsetCorner).length();
		answer = std::max(answer, offset);
	}

	float Assembly::computeAssemblyMaxRadius()
	{
		Primitive* assemblyPrim = getAssemblyPrimitive();
		G3D::Vector3 cofm(assemblyPrim->getBody()->getBranchCofmPos());
		float answer = 0.0f;
		visitPrimitives(boost::bind(&computeAssemblyPrimitiveMaxRadius, _1,
			boost::cref(cofm), boost::ref(answer)));
		return answer;
	}

	// 2016 shape (free function; owner notify + contact reset fan).
	void notifyAssemblyPrimitiveMoved(Primitive* prim, bool resetContacts)
	{
		prim->getOwner()->notifyMoved();
		if (resetContacts)
		{
			for (int i = 0; i < prim->getNumContacts(); ++i)
				static_cast<Contact*>(prim->getContact(i))->primitiveMovedExternally();
		}
	}

	// mac: 0x555420 (batch299: assembly-prim assert + moved fan).
	void Assembly::notifyMovedFromExternal()
	{
		Primitive* assemblyPrim = getAssemblyPrimitive();
		RBXASSERT(assemblyPrim != NULL);  // Assembly.h:203 "p"
		visitPrimitivesImpl(boost::bind(&notifyAssemblyPrimitiveMoved, _1, true), assemblyPrim);
	}

} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {






}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8World/MotorJoint.h"
#include "V8World/Motor6DJoint.h"
#include "V8World/RigidJoint.h"
#include "V8Kernel/Kernel.h"
#include "util/standardout.h"
#include "V8DataModel/JointInstance.h"
#include "decomp.h"
namespace RBX {
bool Assembly::sampleAndNotMoving()
{
	RBXASSERT(history);
	return history->sampleAndNotMoving(this);
}

// STUB: STUDIO 0x008cd410
bool Assembly::preventNeighborSleep()
{
	return history->preventNeighborSleep();
}

// STUB: PLAYER 0x007b13f0
// STUB: STUDIO 0x008cd480
Assembly* Assembly::getPrimitiveAssemblyFast(Primitive* p)
{
	IndexedMesh* clump = p->getComputedUpper();
	RBXASSERT(clump);
	Assembly* answer = static_cast<Assembly*>(clump->getComputedUpper());
	RBXASSERT_IF_VALIDATING(!answer || dynamic_cast<Assembly*>(answer));
	return answer;
}

//- Clump* Assembly::getAssemblyClump()
//- {
//- STUB(0x7d000086);
//- return 0;
//- }

//- const Clump* Assembly::getConstAssemblyClump() const
//- {
//- STUB(0x7d000085);
//- return 0;
//- }

namespace {
// STUB: STUDIO 0x008cd520
bool compareMotors(const Joint* a, const Joint* b)
{
	return static_cast<const SpanningEdge*>(a)->isLighterThan(static_cast<const SpanningEdge*>(b));
}
}

// 2013 has this out of line: getConstAssemblyMotors without the flag (STUDIO 0x008ce920).
namespace {
__declspec(noinline) void loadSortedMotors(const Assembly* assembly, G3D::Array<const Joint*>& motors)
{
	motors.fastClear();
	const Clump* clump = static_cast<const Clump*>(const_cast<Assembly*>(assembly)->getComputedUpper());
	RBXASSERT(clump);
	clump->loadConstMotors(motors);
	std::sort(motors.begin(), motors.end(), &compareMotors);
}
}

// STUB: STUDIO 0x008ce9d0
void Assembly::getPhysics(G3D::Array<CompactCFrame>& motorAngles) const
{
	G3D::Array<const Joint*> motors;
	loadSortedMotors(this, motors);

	motorAngles.resize(motors.size());
	for (int i = 0; i < motorAngles.size(); ++i)
	{
		const Joint* joint = motors[i];
		if (Joint::isJoint(joint) && joint->getJointType() == Joint::MOTOR_1D_JOINT)
		{
			const MotorJoint* motor = static_cast<const MotorJoint*>(joint);
			motorAngles[i] = CompactCFrame(Vector3::zero(), Vector3::unitZ(), motor->getCurrentAngle());
		}
		else
		{
			const Motor6DJoint* motor = static_cast<const Motor6DJoint*>(joint);
			motorAngles[i] = CompactCFrame(motor->getCurrentOffset(), motor->getCurrentAngle());
		}
	}
}

//- void Assembly::setPhysics(const G3D::Array<CompactCFrame>& motorAngles, const PV& pv)
//- {
//- STUB(0x7d000083);
//- }

const Assembly* Assembly::otherConstAssembly(const Edge* edge) const
{
	const Assembly* a0 = edge->getConstPrimitive(0)->getConstAssembly();
	const Assembly* a1 = edge->getConstPrimitive(1)->getConstAssembly();
	RBXASSERT(a0 != a1);
	return (a0 == this) ? a1 : a0;
}

Vector2 Assembly::get2dPosition() const
{
	return getConstAssemblyPrimitive()->getCoordinateFrame().translation.xz();
}

void Assembly::getAssemblyMotors(G3D::Array<Joint*>& motors, bool nonAnimatedOnly)
{
	STUB(0x7d000082);
}

void Assembly::getConstAssemblyMotors(G3D::Array<const Joint*>& motors, bool nonAnimatedOnly) const
{
	STUB(0x7d000081);
}

// STUB: PLAYER 0x007b2180
// STUB: STUDIO 0x008ce210
void Assembly::gatherPrimitiveExternalEdges(Primitive* p)
{
	RBXASSERT(p->getAssembly() == this);

	for (Edge* e = p->getFirstEdge(); e != NULL; e = p->getNextEdge(e))
	{
		Primitive* other = e->otherPrimitive(p);
		if (other && other->getAssembly() != this)
			edges.append(e);
	}
}

// STUB: PLAYER 0x007b2500
// STUB: STUDIO 0x008ce590
const G3D::Array<Edge*>& Assembly::getAssemblyEdges()
{
	RBXASSERT(this->getCurrentStage()->getStageType() >= IStage::TREE_STAGE);

	edges.resize(0, false);
	visitPrimitives(boost::bind(&Assembly::gatherPrimitiveExternalEdges, this, _1));
	return edges;
}

bool Assembly::computeIsGroundingPrimitive(const Primitive* p)
{
	if (Joint::findConstJoint(p, Joint::ANCHOR_JOINT) != NULL) {
		return true;
	}
	else {
		return false;
	}
}

void Assembly::notifyMovedFromInternalPhysics()
{
	this->visitPrimitives(boost::bind(&notifyAssemblyPrimitiveMoved, _1, false));
}
}
// --- end of 2016 members ---
