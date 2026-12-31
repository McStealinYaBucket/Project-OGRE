/* App/v8world/SleepStage.cpp -- October 2013 (2013 assert path Client\App\V8World\SleepStage.cpp).
   The ctor and dtor are written from the 2013 bytes (layout in the header); the dtor's asserts sit
   on their 2013 lines 64-77. The state-machine bodies further down are still the Mac reconstruction
   and carry no FUNCTION markers. */

#include "stdafx.h"

// PhysicsSettings.AllowSleep (PhysicsSettings.cpp)
extern bool gAllowSleep_unk0x00ef1b44;

#include "V8World/SleepStage.h"
#include "FastLog.h"
DYNAMIC_FASTFLAG(PGSWakeOtherAssemblyForJoints)
#include "decomp.h"
#include "V8World/SimulateStage.h"
#include "V8World/Assembly.h"
#include "V8World/Primitive.h"
#include "V8World/Contact.h"
#include "V8World/World.h"
#include "V8World/Edge.h"
#include "V8World/Joint.h"
#include "V8Kernel/Body.h"
#include "Util/Profiling.h"

namespace RBX {

	// FUNCTION: PLAYER 0x008e7f50
	// FUNCTION: STUDIO 0x00a06180
	SleepStage::SleepStage(IStage* upstream, World* world)
		: IWorldStage(upstream, new SimulateStage(this, world), world)
		, numContactsInStage(0)
		, numContactsInKernel(0)
		, throttling(false)
		, debugReentrant(false)
		, longStepId(-1)
		, recursivePassId(0)
		, externalRecursiveWake(false)
		, profilingCollision(new Profiling::CodeProfiler("Collision"))
		, profilingJointSleep(new Profiling::CodeProfiler("Joint Sleep"))
		, profilingWake(new Profiling::CodeProfiler("Wake"))
		, profilingSleep(new Profiling::CodeProfiler("Sleep"))
	{
	}



















	// STUB: PLAYER 0x008e7160
	// STUB: STUDIO 0x00a053a0
	SleepStage::~SleepStage()
	{
		RBXASSERT(numContactsInStage == 0);
		RBXASSERT(numContactsInKernel == 0);
		RBXASSERT(debugReentrant == 0);

		RBXASSERT(recursiveWakePending.empty());
		RBXASSERT(wakePending.empty());
		RBXASSERT(awake.empty());
		RBXASSERT(sleepingChecking.empty());
		RBXASSERT(sleepingDeeply.empty());
		RBXASSERT(removing.empty());
		RBXASSERT(steppingContacts[Sim::CAN_NOT_THROTTLE].size() == 0);
		RBXASSERT(touchingContacts[Sim::CAN_NOT_THROTTLE].size() == 0);
		RBXASSERT(steppingContacts[Sim::CAN_THROTTLE].size() == 0);
		RBXASSERT(touchingContacts[Sim::CAN_THROTTLE].size() == 0);
	}
















































































































































































































	// 2016 shape (throttlenioskę gate for stepJoints).
	static bool canThrottle(Edge* e)
	{
#line 290
		RBXASSERT(e->getThrottleType() != Sim::UNDEFINED_THROTTLE);
		return e->getThrottleType() == Sim::CAN_THROTTLE;
	}

































































	// stepJoints (batch222: :365 empty-scratch + per-j :372 gate;
	// collect both-assemblies-unmoving joints, sleep them, clear).
	// STUB: PLAYER 0x008e8360
	// STUB: STUDIO 0x00a06590
	void SleepStage::stepJoints()
	{
		Profiling::Mark mark(*profilingJointSleep, false);
		RBXASSERT(toSleepingJoint.empty());
		for (JointSet::iterator it = steppingJoints.begin(); it != steppingJoints.end(); ++it)
		{
			Joint* j = *it;



			RBXASSERT(j->inOrDownstreamOfStage(this));  // :372
			Primitive* p0 = j->getPrimitive(0);
			Primitive* p1 = j->getPrimitive(1);
			if (!throttling || !canThrottle(j))
			{
				Assembly* a0 = p0->getAssembly();
				Assembly* a1 = p1->getAssembly();
				Sim::AssemblyState s0 = a0->getAssemblyState();
				Sim::AssemblyState s1 = a1->getAssemblyState();
				// Binary gate, verbatim: unmoving states are ANCHORED /
				// SLEEPING_* / REMOVING, i.e. (s & ~2) != 1 && s != 2.
				if ((((int)s0 & ~2) != 1 && s0 != Sim::WAKE_PENDING)
					&& (((int)s1 & ~2) != 1 && s1 != Sim::WAKE_PENDING))
					toSleepingJoint.push_back(j);
			}
		}
		changeJointState(toSleepingJoint, Sim::SLEEPING);
		toSleepingJoint.clear();
	}

	// 0x59Fxxx (batch259: per-prim assembly-prim PV lanes vs 1.0;
	// radius lazy through the +116 cache (+120 flag arm recomputes --
	// modeled as computeAssemblyMaxRadius directly, the +128 functor
	// indirection as DELTA). 2016 spells the same flow with
	// highVelocityVector/highVelocityContact helpers.)
	bool SleepStage::highVelocityNewTouch(Contact* contact)
	{
		for (int i = 0; i < 2; ++i)
		{
			Assembly* assembly = contact->getPrimitive(i)->getAssembly();
			const Velocity& v = assembly->getAssemblyPrimitive()->getPV()->velocity;
			if (fabsf(v.linear.x) > 1.0f || fabsf(v.linear.y) > 1.0f || fabsf(v.linear.z) > 1.0f)
				return true;
			float radius = assembly->getMaxRadius();
			if (assembly->needsMaxRadiusRecompute())
			{
				radius = assembly->computeAssemblyMaxRadius();
				assembly->storeMaxRadius(radius);
			}
			G3D::Vector3 spin = v.rotational * radius;
			if (fabsf(spin.x) > 1.0f || fabsf(spin.y) > 1.0f || fabsf(spin.z) > 1.0f)
				return true;
		}
		return false;
	}

	// Edge fan (batch251: both prims' assemblies through wakeEvent).
	void SleepStage::wakeEvent(Edge* edge)
	{
		for (int i = 0; i < 2; ++i)
			wakeEvent(edge->getPrimitive(i)->getAssembly());
	}

	// Assembly gate (batch251: state >= 4 -> WAKE_PENDING).
	void SleepStage::wakeEvent(Assembly* assembly)
	{
		if (assembly->getAssemblyState() >= Sim::SLEEPING_CHECKING)
			changeAssemblyState(assembly, Sim::WAKE_PENDING);
	}

	// Contact fan (batch259: both prims' assemblies through the
	// assembly version).
	void SleepStage::recursiveWakeEvent(Contact* contact)
	{
		for (int i = 0; i < 2; ++i)
			recursiveWakeEvent(contact->getPrimitive(i)->getAssembly());
	}

	// Assembly gate (batch259: state >= 2 -> RECURSIVE_WAKE_PENDING).
	void SleepStage::recursiveWakeEvent(Assembly* assembly)
	{
		if (assembly->getAssemblyState() >= Sim::WAKE_PENDING)
			changeAssemblyState(assembly, Sim::RECURSIVE_WAKE_PENDING);
	}

	// 2016 shape (external wake tickle; EA queued with the stepper).
	// STUB: PLAYER 0x008e8300
	// STUB: STUDIO 0x00a06530
	void SleepStage::onExternalTickleAssembly(Assembly* assembly, bool recursive)
	{
		if (assembly->inPipeline()) {
			if (assembly->inOrDownstreamOfStage(this)) {
				assembly->wakeUp();
				if (recursive) {
					externalRecursiveWake = true;
					recursiveWakeEvent(assembly);
				}
				else {
					wakeEvent(assembly);
				}
			}
		}
	}



































	// A contact affects its assemblies only while it touches; a joint always does.
	// STUB: PLAYER 0x008e6790
	// STUB: STUDIO 0x00a04a90
	bool SleepStage::isAffecting(Edge* e)
	{
		RBXASSERT(e->inOrDownstreamOfStage(this));
		RBXASSERT(e->getEdgeState() != Sim::UNDEFINED);
		Sim::EdgeState state = e->getEdgeState();
		if (e->getEdgeType() == Edge::CONTACT)
			return (state == Sim::CONTACTING) || (state == Sim::CONTACTING_SLEEPING);
		return true;
	}



	// STUB: PLAYER 0x008e9030
	// STUB: STUDIO 0x00a07260
	void SleepStage::wakeEdge(Edge* e)
	{
		RBXASSERT(e->inOrDownstreamOfStage(this));
		RBXASSERT(e->getEdgeState() != Sim::UNDEFINED);
		Sim::EdgeState state = e->getEdgeState();
		if (e->getEdgeType() == Edge::CONTACT) {
			Contact* c = rbx_static_cast<Contact*>(e);
			if (state == Sim::CONTACTING_SLEEPING)
				changeContactState(c, Sim::CONTACTING);
			else if (state == Sim::SLEEPING)
				changeContactState(c, Sim::STEPPING);
		}
		else
		{
			RBXASSERT(Joint::isJoint(e));
			if (state == Sim::SLEEPING)
				changeJointState(rbx_static_cast<Joint*>(e), Sim::STEPPING);
		}
	}






































































































































	// Single (batch257: stepping/touching IndexArrays + kernel + wake +
	// signal; 2016 text).
	// FUNCTION: PLAYER 0x008e8cc0
	// FUNCTION: STUDIO 0x00a06ef0
	void SleepStage::changeContactState(Contact* contact, Sim::EdgeState newState)
	{
		Sim::EdgeState currentState = contact->getEdgeState();
		Sim::ThrottleType throttleType = contact->getThrottleType();
		RBXASSERT(currentState != newState);  // :678

		bool wasInStepping = (currentState == Sim::STEPPING);
		bool wasInTouching = (currentState == Sim::CONTACTING);
		bool desiredInStepping = (newState == Sim::STEPPING);
		bool desiredInTouching = (newState == Sim::CONTACTING);
		if (wasInStepping != desiredInStepping && wasInStepping)
			steppingContacts[throttleType].fastRemove(contact);
		if (wasInTouching != desiredInTouching && wasInTouching)
			touchingContacts[throttleType].fastRemove(contact);
		if (wasInStepping != desiredInStepping && desiredInStepping)
			steppingContacts[throttleType].fastAppend(contact);
		if (wasInTouching != desiredInTouching && desiredInTouching)
			touchingContacts[throttleType].fastAppend(contact);

		bool wasInKernel = (currentState == Sim::CONTACTING);
		bool desiredInKernel = (newState == Sim::CONTACTING);
		if (wasInKernel != desiredInKernel) {
			if (wasInKernel) {
				getDownstreamWS()->onEdgeRemoving(contact);
				numContactsInKernel--;
			}
			else {
				getDownstreamWS()->onEdgeAdded(contact);
				numContactsInKernel++;
			}
		}

		if ((currentState == Sim::STEPPING) && (newState == Sim::CONTACTING)) {
			if (highVelocityNewTouch(contact))
				recursiveWakeEvent(contact);
			else
				wakeEvent(contact);
		}
		else if ((currentState == Sim::CONTACTING) && (newState == Sim::STEPPING)) {
			wakeEvent(contact);
		}

		if ((newState == Sim::CONTACTING) && contact->getNumTouchCycles() < 3)
			getWorld()->onPrimitiveCollided(contact->getPrimitive(0), contact->getPrimitive(1));

		contact->setEdgeState(newState);
	}










	// Single (batch257: :743 currentState != newState; stepping-set
	// erase (:751 num == 1) / insert (:756 ok); downstream vtbl+20/+16
	// are onEdgeRemoving/onEdgeAdded (slot reconciliation, cf. IStage.h
	// note) reached here via the binary-named getDownstreamWS()).
	// RUNTIME PROOF DEFERRED (standalone driver crashes pre-output --
	// see section 159 log; proven with the World-integrated Sleep
	// driver alongside the onEdge pair).
	// STUB: PLAYER 0x008e7830
	// STUB: STUDIO 0x00a05a60
	void SleepStage::changeJointState(Joint* joint, Sim::EdgeState newState)
	{
		Sim::EdgeState currentState = joint->getEdgeState();
		RBXASSERT(currentState != newState);  // :743
		if ((currentState == Sim::STEPPING) != (newState == Sim::STEPPING))
		{
			if (currentState == Sim::STEPPING)
			{
				size_t num = steppingJoints.erase(joint);


				RBXASSERT(num == 1);  // :751
				getDownstreamWS()->onEdgeRemoving(joint);
			}
			else {
				bool ok = steppingJoints.insert(joint).second;
				RBXASSERT(ok);  // :756
				getDownstreamWS()->onEdgeAdded(joint);
			}
		}
		joint->setEdgeState(newState);
	}


	// STUB: PLAYER 0x008e7980
	// STUB: STUDIO 0x00a05bb0
	void SleepStage::changeAssemblyState(Assembly* a, Sim::AssemblyState newState)
	{
		RBXASSERT(!debugReentrant);  // :768
		debugReentrant = true;

		if (!a->inOrDownstreamOfStage(this)) {
			RBXASSERT(a->inStage(IStage::HUMANOID_STAGE));
		}
		else {
			Sim::AssemblyState currentState = a->getAssemblyState();
			RBXASSERT(currentState != newState);  // :776
			RBXASSERT(currentState != Sim::ANCHORED);  // :777

			AssemblySet& oldSet = stateToSet(currentState);
			AssemblySet& newSet = stateToSet(newState);


			size_t num = oldSet.erase(a);
			RBXASSERT(num == 1);  // :784
			bool ok = newSet.insert(a).second;
			RBXASSERT(ok);  // :786

			if (Sim::isSleepingAssemblyState(currentState) && !Sim::isSleepingAssemblyState(newState)) {
				a->getAssemblyPrimitive()->zeroVelocity();
				a->wakeUp();
				a->getAssemblyPrimitive()->getBody()->resetImpulseAccumulators();
			}
			if (newState == Sim::AWAKE) {
				if (!a->downstreamOfStage(this)) {
					Body* b = a->getAssemblyPrimitive()->getBody();
					b->resetForceAccumulators();
					rbx_static_cast<SimulateStage*>(getDownstreamWS())->onAssemblyAdded(a);
				}
			}
			if (Sim::outOfKernelAssemblyState(newState)) {
				if (a->downstreamOfStage(this)) {
					if (Sim::isSleepingAssemblyState(newState))
						a->getAssemblyPrimitive()->getBody()->getRootSimBody()->clearVelocity();
					rbx_static_cast<SimulateStage*>(getDownstreamWS())->onAssemblyRemoving(a);
				}
			}
			a->setAssemblyState(newState);
		}
		debugReentrant = false;
	}
	// STUB: PLAYER 0x008e6860
	// STUB: STUDIO 0x00a04b60
	SleepStage::AssemblySet& SleepStage::stateToSet(Sim::AssemblyState state)
	{
		switch (state)
		{
		case Sim::RECURSIVE_WAKE_PENDING: return recursiveWakePending;
		case Sim::WAKE_PENDING: return wakePending;
		case Sim::AWAKE: return awake;
		case Sim::SLEEPING_CHECKING: return sleepingChecking;
		case Sim::SLEEPING_DEEPLY: return sleepingDeeply;
		case Sim::REMOVING: return removing;
		default:
			RBXASSERT(0);
			return awake;
		}
	}



























































	// STUB: PLAYER 0x008e6e60
	// STUB: STUDIO 0x00a050a0
	void SleepStage::onAssemblyAdded(Assembly* assembly)
	{
		RBXASSERT(!assembly->computeIsGrounded());
		RBXASSERT(assembly->getAssemblyState() == Sim::ANCHORED);

		assembly->getAssemblyPrimitive()->getBody()->resetForceAccumulators();
		assembly->getAssemblyPrimitive()->getBody()->resetImpulseAccumulators();
		assembly->putInStage(this);

		if (assembly->getAssemblyPrimitive()->getNetworkIsSleeping())
		{
			assembly->reset(Sim::SLEEPING_CHECKING);
			bool ok = sleepingChecking.insert(assembly).second;
			RBXASSERT(ok);
			RBXASSERT(assembly->getAssemblyState() == Sim::SLEEPING_CHECKING);
		}
		else
		{
			assembly->reset(Sim::WAKE_PENDING);
			assembly->wakeUp();
			bool ok = wakePending.insert(assembly).second;
			RBXASSERT(ok);
			RBXASSERT(assembly->getAssemblyState() == Sim::WAKE_PENDING); }
	}
	// STUB: PLAYER 0x008e7c90
	// STUB: STUDIO 0x00a05ec0
	void SleepStage::onAssemblyRemoving(Assembly* assembly)
	{
		RBXASSERT(assembly->inOrDownstreamOfStage(this));
		RBXASSERT(assembly->getAssemblyState() != Sim::ANCHORED);
		RBXASSERT(assembly->getAssemblyState() != Sim::REMOVING);

		changeAssemblyState(assembly, Sim::REMOVING);

		size_t num = removing.erase(assembly);
		RBXASSERT(num == 1);
		assembly->removeFromStage(this);
		assembly->reset(Sim::ANCHORED);
	}
	// STUB: PLAYER 0x008e7e00
	// STUB: STUDIO 0x00a06030
	void SleepStage::onEdgeAdded(Edge* e)
	{
		RBXASSERT(!e->inOrDownstreamOfStage(this));  // :932
		RBXASSERT(e->getEdgeState() == Sim::UNDEFINED);  // :933
		RBXASSERT(e->getThrottleType() == Sim::UNDEFINED_THROTTLE);  // :934
		e->setThrottleType(Assembly::computeCanThrottle(e)
			? Sim::CAN_THROTTLE : Sim::CAN_NOT_THROTTLE);
		e->putInStage(this);
		if (e->getEdgeType() == Edge::CONTACT)
		{
			Contact* contact = static_cast<Contact*>(e);
			steppingContacts[contact->getThrottleType()].fastAppend(contact);
			contact->setEdgeState(Sim::STEPPING);
			numContactsInStage++;
		}
		else
		{
			e->setEdgeState(Sim::SLEEPING);
			changeJointState(static_cast<Joint*>(e), Sim::STEPPING);
		}
	}

	// mac: 0x5A00D8 (batch221b: :957/:979-:981 + wake routing + 0/3 reset).
	// STUB: PLAYER 0x008e8e90
	// STUB: STUDIO 0x00a070c0
	void SleepStage::onEdgeRemoving(Edge* e)
	{
		RBXASSERT(e->inOrDownstreamOfStage(this));  // :957
		if (e->getEdgeType() == Edge::CONTACT)
		{
			Sim::EdgeState state = e->getEdgeState();
			if (state == Sim::CONTACTING || state == Sim::CONTACTING_SLEEPING)
				wakeEvent(e);
			if (state != Sim::SLEEPING)
				changeContactState(static_cast<Contact*>(e), Sim::SLEEPING);
			numContactsInStage--;
		}
		else if (e->getEdgeState() == Sim::SLEEPING)
		{
			wakeEvent(e);
		}
		else
		{
			changeJointState(static_cast<Joint*>(e), Sim::SLEEPING);
		}




		RBXASSERT(e->inStage(this));  // :979
		RBXASSERT(e->getEdgeState() == Sim::SLEEPING);  // :980
		RBXASSERT(e->getThrottleType() != Sim::UNDEFINED_THROTTLE);  // :981
		e->setThrottleType(Sim::UNDEFINED_THROTTLE);
		e->setEdgeState(Sim::UNDEFINED);
		e->removeFromStage(this);
	}

	// Vector fan-out (batch257: trivial loop).
	void SleepStage::changeContactState(const std::vector<Contact*>& contacts, Sim::EdgeState newState)
	{
		for (size_t i = 0; i < contacts.size(); ++i)
			changeContactState(contacts[i], newState);
	}

	// Vector fan-out (batch257: trivial loop).
	void SleepStage::changeJointState(const std::vector<Joint*>& joints, Sim::EdgeState newState)
	{
		for (size_t i = 0; i < joints.size(); ++i)
			changeJointState(joints[i], newState);
	}

	// Vector fan-out (batch257: trivial loop).
	void SleepStage::changeAssemblyState(const std::vector<Assembly*>& assemblies, Sim::AssemblyState newState)
	{
		for (size_t i = 0; i < assemblies.size(); ++i)
			changeAssemblyState(assemblies[i], newState);
	}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::SleepStage, 0x14c);

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {




}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8Kernel/Constants.h"
#include "rbx/Debug.h"
#include "rbx/Profiler.h"
#include "V8Kernel/Kernel.h"
#include "decomp.h"
namespace RBX {
/*
Wake up events:

RECURSIVE
	STEPPING -> TOUCHING (touch event)	*High Velocity
	Explosion

NON-RECURSIVE
	STEPPING -> TOUCHING (touch event)	*Low Velocity
	TOUCHING -> STEPPING
	RotateJoint:				
	Humanoid on Floor:			
	Gyro applying different Force
*/

// Stock params:  size ==20, skip==8, tolerance = 0.1


float SleepStage::highVelocityContact()		{return 1.0;}

bool SleepStage::validateJoints()
{
	STUB(0x7d00001e);
	return bool();
}

bool SleepStage::validate()
{
	for (AssemblySetIt aIt = awake.begin(); aIt != awake.end(); ++aIt) 
	{
		Assembly* assembly = *aIt;
		RBXASSERT(assembly->getAssemblyState() == Sim::AWAKE);

		const G3D::Array<Edge*>& edges = assembly->getAssemblyEdges();
		for (int i = 0; i < edges.size(); ++i)
		{
			Edge* e = edges[i];
			if (e->inOrDownstreamOfStage(this)) {
				if (!edgeIsAwake(e)) {
					return false;
				}
				RBXASSERT(edgeIsAwake(e));				
			}
		}
	}
	return true;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
//
//
// 240 Hz
//
int g_onScreenProfiler_unk0x00f91334 = 0;

#define PROFILE_BEGIN(name) \
	if (g_onScreenProfiler_unk0x00f91334 && OnScreenProfiler::GetInst()->m_unk0x11) \
		OnScreenProfiler::GetInst()->BeginMarker(name)
#define PROFILE_END() \
	if (g_onScreenProfiler_unk0x00f91334 && OnScreenProfiler::GetInst()->m_unk0x11) \
		OnScreenProfiler::GetInst()->EndMarker()

// STUB: PLAYER 0x008e9d90
// STUB: STUDIO 0x00a07fc0
void SleepStage::stepSleepStage(int worldStepId, int _longStepId, bool _throttling)
{
	throttling = _throttling;
	longStepId = _longStepId;

	PROFILE_BEGIN("WakePending1");
	wakeAssemblies(recursiveWakePending, 8, Sim::RECURSIVE_WAKE_PENDING);
	wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
	PROFILE_END();

#line 168
	RBXASSERT(wakePending.empty());
	RBXASSERT(recursiveWakePending.empty());

	PROFILE_BEGIN("steppingContacts");
	doContacts(steppingContacts);
	PROFILE_END();

	PROFILE_BEGIN("WakePending2");
	wakeAssemblies(recursiveWakePending, 8, Sim::RECURSIVE_WAKE_PENDING);
	wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
	PROFILE_END();

#line 183
	RBXASSERT(wakePending.empty());
	RBXASSERT(recursiveWakePending.empty());

	PROFILE_BEGIN("stepAssembliesAwake");
	stepAssembliesAwake();
	PROFILE_END();

	if (worldStepId % 4 == 0)
		stepAssembliesSleepingChecking();

#line 200
	RBXASSERT(recursiveWakePending.empty());

	PROFILE_BEGIN("stepAssembliesWakePending");
	wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
	PROFILE_END();

#line 207
	RBXASSERT(wakePending.empty());
	RBXASSERT(recursiveWakePending.empty());

	PROFILE_BEGIN("touchingContacts");
	doContacts(touchingContacts);
	PROFILE_END();

	PROFILE_BEGIN("stepAssembliesRecursiveWakePending");
	wakeAssemblies(recursiveWakePending, 8, Sim::RECURSIVE_WAKE_PENDING);
	wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
	PROFILE_END();

	PROFILE_BEGIN("stepJoints");
	stepJoints();
	PROFILE_END();

#line 224
	RBXASSERT(wakePending.empty());
	RBXASSERT(recursiveWakePending.empty());
}

#undef PROFILE_BEGIN
#undef PROFILE_END

// FUNCTION: STUDIO 0x00a07bf0
void SleepStage::doContacts(ContactList (&contactLists)[Sim::NUM_THROTTLE_TYPE])
{
	Profiling::Mark mark(*profilingCollision, false);

	stepContacts(contactLists[Sim::CAN_NOT_THROTTLE]);

	if (!throttling)
		stepContacts(contactLists[Sim::CAN_THROTTLE]);
}

//- void SleepStage::doContacts(ContactLists& contactLists)
//- {
//- STUB(0x7d00001c);
//- }

void SleepStage::stepAssembliesRecursiveWakePending()
{
    RBXPROFILER_SCOPE("Physics", "stepAssembliesRecursiveWakePending");

	wakeAssemblies(recursiveWakePending, 8, Sim::RECURSIVE_WAKE_PENDING);
}

void SleepStage::stepAssembliesWakePending()
{
    RBXPROFILER_SCOPE("Physics", "stepAssembliesWakePending");

	wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
}

// STUB: PLAYER 0x008e9a40
// STUB: STUDIO 0x00a07c70
void SleepStage::wakeAssemblies(AssemblySet& wakeSet, int maxDepth, Sim::AssemblyState checkState)
{
	RBX::Profiling::Mark mark(*profilingWake, false);
	RBXASSERT_IF_VALIDATING(validate());

	std::deque<Assembly*> aDeque;

	recursivePassId++;

	for (AssemblySetIt it = wakeSet.begin(); it != wakeSet.end(); ++it) 
	{
		Assembly* a = *it;
		RBXASSERT(a->getAssemblyState() == checkState);
		RBXASSERT(a->getRecursiveDepth() == -1);
		a->setRecursivePassId(recursivePassId);
		a->setRecursiveDepth(0);
		aDeque.push_back(a);
	}

	while (!aDeque.empty())
	{
		Assembly* a = aDeque.front();
		aDeque.pop_front();
		RBXASSERT(a->getRecursivePassId() == recursivePassId);
		RBXASSERT(a->getRecursiveDepth() >= 0);
		RBXASSERT(a->getRecursiveDepth() <= maxDepth);
		traverse(a, aDeque, maxDepth);
		a->setRecursiveDepth(-1);	// done - should never visit again because recursivePassId is == recursivePassId;
	}

	externalRecursiveWake = false;	// reset this;

	RBXASSERT_IF_VALIDATING(validate());
}

bool SleepStage::atLeastOneAssemblyMoving(Assembly* a0, Assembly* a1)
{
	return (a0->getAssemblyIsMovingState() || a1->getAssemblyIsMovingState());
}

Sim::EdgeState SleepStage::computeContactState(bool assembliesMoving, bool inContact, bool canCollide, bool wasTouching)
{
	if (assembliesMoving) {
		if (inContact && canCollide) {
			return Sim::CONTACTING;
		}
		else {
			return Sim::STEPPING;
		}
	}
	else {
		if (wasTouching && inContact && canCollide) {
			return Sim::CONTACTING_SLEEPING;
		}
		else {
			return Sim::SLEEPING;
		}
	}
}

// STUB: PLAYER 0x008e9170
// STUB: STUDIO 0x00a073a0
void SleepStage::stepContacts(ContactList& contacts)
{
#line 302
	RBXASSERT(toSleeping.empty());
	RBXASSERT(toStepping.empty());
	RBXASSERT(toContacting.empty());
	RBXASSERT(toContactingSleeping.empty());

	int initialSize = contacts.size();

	for (int i = 0; i < contacts.size(); ++i)
	{
		Contact* c = contacts[i];
		Primitive* p0 = c->getPrimitive(0);
		Primitive* p1 = c->getPrimitive(1);

#line 317
		RBXASSERT(initialSize == contacts.size());
		RBXASSERT(!throttling || !canThrottle(c));
		RBXASSERT(c->inOrDownstreamOfStage(this));
		RBXASSERT(p0);
		RBXASSERT(p1);
		RBXASSERT(p0->getAssembly());
		RBXASSERT(p1->getAssembly());

		bool assembliesMoving = atLeastOneAssemblyMoving(Assembly::getPrimitiveAssemblyFast(p0), Assembly::getPrimitiveAssembly(p1));
		bool inContact = c->step(longStepId);
		bool canCollide = p0->getCanCollide() && p1->getCanCollide();
		bool wasTouching = c->getEdgeState() == Sim::CONTACTING;
		Sim::EdgeState newState = computeContactState(assembliesMoving, inContact, canCollide, wasTouching);

#line 337
		RBXASSERT(c->getEdgeState() != Sim::UNDEFINED);

		if (newState != c->getEdgeState())
		{
			switch (newState)
			{
			case Sim::STEPPING:				toStepping.push_back(c);			break;
			case Sim::SLEEPING:				toSleeping.push_back(c);			break;
			case Sim::CONTACTING:			toContacting.push_back(c);			break;
			case Sim::CONTACTING_SLEEPING:	toContactingSleeping.push_back(c);	break;
			default:						break;
			}
		}
	}

	changeContactState(toSleeping, Sim::SLEEPING);
	changeContactState(toStepping, Sim::STEPPING);
	changeContactState(toContacting, Sim::CONTACTING);
	changeContactState(toContactingSleeping, Sim::CONTACTING_SLEEPING);

	toSleeping.resize(0);
	toStepping.resize(0);
	toContacting.resize(0);
	toContactingSleeping.resize(0);
}

// STUB: PLAYER 0x008e8620
// STUB: STUDIO 0x00a06850
void SleepStage::stepAssembliesAwake()
{
	RBX::Profiling::Mark mark(*profilingWake, false);
	RBXASSERT(toDeep.empty());
	RBXASSERT(toSleepingChecking.empty());

	for (AssemblySetIt it = awake.begin(); it != awake.end(); ++it) 
	{
		Assembly* assembly = *it;
		RBXASSERT(assembly->getAssemblyState() == Sim::AWAKE);

		bool notThrottlingThisAssembly = !(throttling && assembly->getCanThrottle());

		if (notThrottlingThisAssembly && assembly->sampleAndNotMoving())
		{
			switch (computeStateFromNeighbors(assembly))
			{
			case Sim::AWAKE:					break;
			case Sim::SLEEPING_CHECKING:		toSleepingChecking.push_back(assembly); break;
			case Sim::SLEEPING_DEEPLY:			toDeep.push_back(assembly);	break;
            default:
                break;
			}
		}
	}

	changeAssemblyState(toDeep, Sim::SLEEPING_DEEPLY);
	changeAssemblyState(toSleepingChecking, Sim::SLEEPING_CHECKING);

	toDeep.resize(0);
	toSleepingChecking.resize(0);
}

// STUB: PLAYER 0x008e8930
// STUB: STUDIO 0x00a06b60
void SleepStage::stepAssembliesSleepingChecking()
{
	RBX::Profiling::Mark mark(*profilingSleep, false);
	RBXASSERT(toWake.empty());
	RBXASSERT(toDeep.empty());

	for (AssemblySetIt it = sleepingChecking.begin(); it != sleepingChecking.end(); ++it) 
	{
		Assembly* assembly = *it;
		RBXASSERT(assembly->getAssemblyState() == Sim::SLEEPING_CHECKING);

		switch (computeStateFromNeighbors(assembly))
		{
		case Sim::AWAKE:					toWake.push_back(assembly);	break;
		case Sim::SLEEPING_DEEPLY:			toDeep.push_back(assembly);	break;
		case Sim::SLEEPING_CHECKING:		break;
        default:
            break;
		}
	}

	changeAssemblyState(toWake, Sim::WAKE_PENDING);
	changeAssemblyState(toDeep, Sim::SLEEPING_DEEPLY);

	toWake.resize(0);
	toDeep.resize(0);
}

////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////


// STUB: PLAYER 0x008e9820
// STUB: STUDIO 0x00a07a50
void SleepStage::traverse(Assembly* assembly, std::deque<Assembly*>& aDeque, int maxDepth)
{
	Sim::AssemblyState state = assembly->getAssemblyState();
	int currentDepth = assembly->getRecursiveDepth();

	if (state != Sim::ANCHORED) 
	{
		if (state != Sim::AWAKE) {
			changeAssemblyState(assembly, Sim::AWAKE);
		}

		// edges that have both assemblies sleeping
		const G3D::Array<Edge*>& edges = assembly->getAssemblyEdges();
		for (int i = 0; i < edges.size(); ++i)
		{
			Edge* e = edges[i];
			RBXASSERT(e->inPipeline());
			if (e->inOrDownstreamOfStage(this)) 
			{
				wakeEdge(e);
				if (isAffecting(e))	
				{
					Assembly* other = assembly->otherAssembly(e);
					bool visited = (other->getRecursivePassId() == recursivePassId);
					if (currentDepth <  maxDepth) 
					{
						bool pushThrough = externalRecursiveWake ? true : (other->getAssemblyState() != Sim::AWAKE);
						
						if (pushThrough && !visited)
						{
							RBXASSERT(other->getRecursiveDepth() == -1);
							other->setRecursivePassId(recursivePassId);	// if not visited, visit at next depth level
							other->setRecursiveDepth(currentDepth + 1);
							aDeque.push_back(other);
						}
					}
					// If not doing a recursive wake, then set the other assembly if this edge is a Joint to be awakened.
					// This fixes PGS based models with joints that don't wake up due to the inherent stability of PGS.
					else if (DFFlag::PGSWakeOtherAssemblyForJoints && 
							 getKernel()->getUsingPGSSolver() &&
							 e->getEdgeType() == Edge::JOINT && !visited)
					{
						RBXASSERT(other->getRecursiveDepth() == -1);
						other->setRecursivePassId(recursivePassId);
						other->setRecursiveDepth(other->getRecursiveDepth() + 1);
						aDeque.push_back(other);
					}
					else 
					{
						if (other->getAssemblyState() == Sim::SLEEPING_DEEPLY) 
						{		// on the fringe, start checking...
							changeAssemblyState(other, Sim::SLEEPING_CHECKING);
						}
					}
				}
			}
		}
	}
}

/*
						assembliesMoving						assembliesNotMoving
						canCollide			!canCollide			canCollide			!canCollide
wasTouching
	inContact			CONTACTING			STEPPING			CONTACTING_SLEEPING	SLEEPING

	outOfContact		STEPPING			STEPPING			SLEEPING			SLEEPING

wasStepping (!touching)
	inContact			CONTACTING			STEPPING			SLEEPING			SLEEPING
	
	outOfContact		STEPPING			STEPPING			SLEEPING			SLEEPING
*/



bool SleepStage::edgeIsAwake(Edge* e)
{
	Sim::EdgeState state = e->getEdgeState();
	return ((state == Sim::STEPPING) || (state == Sim::CONTACTING));
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

// STUB: PLAYER 0x008e6aa0
// STUB: STUDIO 0x00a04da0
Sim::AssemblyState SleepStage::computeStateFromNeighbors(Assembly* assembly)
{
	if (!gAllowSleep_unk0x00ef1b44)
		return Sim::AWAKE;

	bool hasAwakeNeighbor = false;
	const G3D::Array<Edge*>& edges = assembly->getAssemblyEdges();
	for (int i = 0; i < edges.size(); ++i)
	{
		Edge* e = edges[i];
		if (e->inOrDownstreamOfStage(this) && isAffecting(e))
		{
			Assembly* other = assembly->otherAssembly(e);
			if (other->getAssemblyState() == Sim::AWAKE && other->inOrDownstreamOfStage(this))
			{
				hasAwakeNeighbor = true;
				if (!other->preventNeighborSleep())
					continue;
				return Sim::AWAKE;
			}
		}
	}
	return hasAwakeNeighbor ? Sim::SLEEPING_CHECKING : Sim::SLEEPING_DEEPLY;
}

// FUNCTION: PLAYER 0x008e6bd0
// FUNCTION: STUDIO 0x00a04ed0
int SleepStage::getMetric(IWorldStage::MetricType metricType)
{
	switch (metricType)
	{
	case NUM_CONTACTSTAGE_CONTACTS:
		return numContactsInStage;
	case NUM_STEPPING_CONTACTS:
		return steppingContacts[0].size() + steppingContacts[1].size();
	case NUM_TOUCHING_CONTACTS:
		return numContactsInKernel;
	default:
		return IWorldStage::getMetric(metricType);
	}
}
}
// --- end of 2016 members ---
