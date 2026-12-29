/* SkateboardPlatform.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/SkateboardPlatform.h"

#include "V8World/KernelJoint.h"
#include "GfxBase/IAdornable.h"

#include "V8DataModel/Workspace.h"
#include "V8DataModel/CollectionService.h"
#include "Util/GameMode.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/DataModelJob.h"
#include "V8DataModel/UserController.h"
#include "V8DataModel/SkateboardController.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/GeometryService.h"
#include "V8Datamodel/ModelInstance.h"
#include "Humanoid/Humanoid.h"
#include "V8World/World.h"
#include "V8World/Mechanism.h"
#include "V8World/RotateJoint.h"
#include "AppDraw/DrawAdorn.h"
#include "Gui/Adorn.h"
#include "V8Kernel/Body.h"
#include "Util/Rect.h"
#include "util/standardout.h"
#include "reflection/enumconverter.h"
#include "decomp.h"
#include "V8DataModel/Humanoid.h"
#include "V8Tree/Instance.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::EventDesc<SkateboardPlatform, void(SkateboardPlatform::MoveState, SkateboardPlatform::MoveState)> event_MoveStateChanged(&SkateboardPlatform::moveStateChangedSignal, "MoveStateChanged", "newState", "oldState", Security::None);
static Reflection::EventDesc<SkateboardPlatform, void(shared_ptr<Instance>, shared_ptr<Instance>)> event_equipped(&SkateboardPlatform::equippedSignal, "equipped", "humanoid", "skateboardController", Security::None);
static Reflection::EventDesc<SkateboardPlatform, void(shared_ptr<Instance>)> event_unequipped(&SkateboardPlatform::unequippedSignal, "unequipped", "humanoid", Security::None);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<SkateboardPlatform, int> propThrottle("Throttle", "Control", &SkateboardPlatform::getThrottle, &SkateboardPlatform::setThrottle);
static Reflection::PropDescriptor<SkateboardPlatform, int> propSteer("Steer", "Control", &SkateboardPlatform::getSteer, &SkateboardPlatform::setSteer);
static Reflection::PropDescriptor<SkateboardPlatform, bool> propStickyWheels("StickyWheels", "Control", &SkateboardPlatform::getStickyWheels, &SkateboardPlatform::setStickyWheels);
static Reflection::EnumPropDescriptor<SkateboardPlatform, RBX::SkateboardPlatform::MoveState> propMoveState("MoveState", "Control", &SkateboardPlatform::getMoveState, &SkateboardPlatform::setMoveState, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::RefPropDescriptor<SkateboardPlatform, RBX::SkateboardController> prop_Controller("Controller", "Control", &SkateboardPlatform::getController, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::RefPropDescriptor<SkateboardPlatform, RBX::Humanoid> prop_ControllingHumanoid("ControllingHumanoid", "Control", &SkateboardPlatform::getControllingHumanoid, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundFuncDesc<SkateboardPlatform, void(G3D::Vector3)> desc_ApplySpecificImpulse(&SkateboardPlatform::applySpecificImpulse, "ApplySpecificImpulse", "impulseWorld", Security::None);
}

namespace RBX {

namespace Reflection {
// FUNCTION: PLAYER 0x00933490
// FUNCTION: STUDIO 0x0095b700
template<>
EnumDesc<SkateboardPlatform::MoveState>::EnumDesc()
	: EnumDescriptor("MoveState", typeid(SkateboardPlatform::MoveState))
{
	addPair(SkateboardPlatform::STOPPED, "Stopped");
	addPair(SkateboardPlatform::COASTING, "Coasting");
	addPair(SkateboardPlatform::PUSHING, "Pushing");
	addPair(SkateboardPlatform::STOPPING, "Stopping");
	addPair(SkateboardPlatform::AIR_FREE, "AirFree");
}
}//namespace Reflection
const char* const sSkateboardPlatform = "SkateboardPlatform";
SkateboardPlatform::SkateboardPlatform() 
: world(NULL)
, moveState(STOPPED)
, motor6D(NULL)
, humanoid(NULL)
, steer(0)
, turnRate(0)
, gyroConvergeSpeed(0)
, forwardVelocity(0)
, numWheelsGrounded(0)
, stickyWheels(true)
, maxPushVelocity(40.0f)
, maxPushForce(2000.0f)
, stopForceMultiplier(1.5f)
, maxTurnVelocity(2.5f)
, maxTurnTorque(25000.0f)
, turnTorqueGain(25000.0f)		// if deltaV == 1, apply maxTorque essentially
{
	setName(sSkateboardPlatform);
	RBXASSERT(Edge::getPrimitive(0) == NULL);
	RBXASSERT(Edge::getPrimitive(1) == NULL);
	createPlatformMotor6DSignal.connect(boost::bind(static_cast<void (SkateboardPlatform::*)(shared_ptr<Instance>)>(&SkateboardPlatform::createPlatformMotor6DInternal), this, _1));
	destroyPlatformMotor6DSignal.connect(boost::bind(&SkateboardPlatform::findAndDestroyPlatformMotor6DInternal, this));
}
// STUB: PLAYER 0x009336d0
// STUB: STUDIO 0x0095b940
SkateboardPlatform::~SkateboardPlatform() {
	RBXASSERT(world == NULL);
	RBXASSERT(Edge::getPrimitive(0) == NULL);
	RBXASSERT(Edge::getPrimitive(1) == NULL);
}



// Creates the joint - related to whoever is simulating the seat
// Setting the primitive of the 
// STUB: PLAYER 0x00934a50
// STUB: STUDIO 0x0095cd40
void SkateboardPlatform::onPlatformStandingChanged(bool platformed, Humanoid* humanoid)
{
	// 1. Clear out the controller
	if(myController)
	{
		myController->setParent(NULL);
		myController.reset();
	}

	// 2.  If local, handle camera and controller
	if (humanoid && (humanoid == Humanoid::getLocalHumanoidFromContext(this))) {
		if (platformed) {
			onLocalPlatformStanding(humanoid);
		}
		else {
			onLocalNotPlatformStanding(humanoid);
		}
		setThrottle(0);
		setSteer(0);
	}
}

// STUB: PLAYER 0x00933a70
// STUB: STUDIO 0x0095bce0
void SkateboardPlatform::onLocalPlatformStanding(Humanoid* humanoid)
{
	Workspace* workspace = ServiceProvider::find<Workspace>(this);
	ControllerService* service = ServiceProvider::create<ControllerService>(this);
	myController = Creatable<Instance>::create<SkateboardController>();
	myController->setSkateboardPlatform(this);
	myController->setParent(service);


	workspace->getCamera()->setCameraSubject(this);
	workspace->getCamera()->setCameraType(Camera::CUSTOM_CAMERA);

	this->humanoid = humanoid;

	// put the board in the humanoid.
	ModelInstance* figure = Instance::fastDynamicCast<ModelInstance>(humanoid->getParent());
	ModelInstance* board = Instance::fastDynamicCast<ModelInstance>(this->getParent());
	if(board && !board->getIsParentLocked() && figure)
	{
		board->setParent(figure);

		equippedSignal(shared_from(humanoid), myController);
	}
	else
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_ERROR, "Error mounting skateboard platform. Both Humanoid and SkateboardPlatform must be direct children of a Model");
	}
}

void SkateboardPlatform::delayedReparentToWorkspace(weak_ptr<ModelInstance> weakBoard, weak_ptr<ModelInstance> weakFigure)
{
	shared_ptr<ModelInstance> board = weakBoard.lock();
	shared_ptr<ModelInstance> figure = weakFigure.lock();
	if(board && figure && board->getParent() == figure.get()) // make sure we are still parented like we though. if not, take no action.
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(figure.get());

		// if not in workspace, whole tree probably deleted.
		if(workspace)
		{
			board->setParent(workspace);
		}
	}

}


void SkateboardPlatform::onLocalNotPlatformStanding(Humanoid* humanoid)
{
	Workspace* workspace = ServiceProvider::find<Workspace>(this);
	workspace->getCamera()->setCameraSubject(humanoid);
	workspace->getCamera()->setCameraType(Camera::CUSTOM_CAMERA);

	unequippedSignal(shared_from(humanoid));
	
	// make sure humanoid is not standing. this is important if the joint gets destroyed unknown to the humanoid.
	humanoid->setPlatformStanding(false);

	// remove board from figure.
	ModelInstance* figure = Instance::fastDynamicCast<ModelInstance>(humanoid->getParent());
	ModelInstance* board = Instance::fastDynamicCast<ModelInstance>(this->getParent());
	DataModel* dataModel = DataModel::get(workspace);
	if(dataModel && board && figure && board->getParent() == figure)
	{
		dataModel->submitTask(boost::bind(&delayedReparentToWorkspace, weak_from(board), weak_from(figure)), DataModelJob::Write);
	}

	this->humanoid = NULL;
}


// FUNCTION: PLAYER 0x00936ba0
// FUNCTION: STUDIO 0x0095ef70
void SkateboardPlatform::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	Super::onServiceProvider(oldProvider, newProvider);
}
// Into / out of the world
// STUB: PLAYER 0x009314a0
// STUB: STUDIO 0x009598e0
void SkateboardPlatform::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);		// Note - moved this to first

	World* newWorld = Workspace::getWorldIfInWorkspace(this);

	if (newWorld != world) 
	{
		if(myController)
		{
			myController->setParent(NULL); // should we re-link? 
			myController.reset();
			humanoid = NULL;
		}

		if (world) {
			world->removeJoint(this);
			setPrimitive(0, NULL);
			setPrimitive(1, NULL);
		}

		world = newWorld;

		if (world) {
			setPrimitive(0, getPartPrimitive());
			setPrimitive(1, world->getGroundPrimitive());
			world->insertJoint(this);
		}
	}
}


Body* SkateboardPlatform::getEngineBody()
{
	Primitive* myPrim = getPartPrimitive();
	return myPrim->getBody()->getRoot();
}
static const float minStopVelocity = 0.1f;
static const float deltaTurnRate = 0.002f;
static const float minTurnRate = 0.005f;	// 
static const float maxTurnRate = 1.0f;
bool SkateboardPlatform::isFullyGrounded()
{
	return numWheelsGrounded == wheels.size();
}
void SkateboardPlatform::countGroundedWheels()
{
	const CoordinateFrame& boardCFrame = getCoordinateFrame();
	// check if grounded
	Vector3 downforceDir = boardCFrame.normalToWorldSpace(Vector3::unitY() * -1.0f);
	GeometryService *geom = ServiceProvider::create<GeometryService>(humanoid);
	numWheelsGrounded = 0;
	if(humanoid && geom)
	{
		for(int i = 0; i < wheels.size(); ++i)
		{
			RBX::RbxRay caster( wheels[i].joint->getJointWorldCoord(1).translation, downforceDir* 2.0f); // search 2 stud
			Primitive* hitPrim = NULL;
			geom->getHitLocationFilterStairs(humanoid->getParent(), caster, &hitPrim);
			if(hitPrim)
			{
				wheels[i].grounded = true;
				numWheelsGrounded++;
			}
			else
			{
				wheels[i].grounded = false;
			}
		}
	}
}
// STUB: PLAYER 0x00936770
// STUB: STUDIO 0x0095eb40
bool SkateboardPlatform::stepUi(double distributedGameTime)
{
	if ((throttle != 0) || (steer != 0)) {	
		world->ticklePrimitive(getPartPrimitive(), true);
	}
	loadWheels();
	countGroundedWheels();
	///////////////// simple set state here to get started
	if (getControllingHumanoid())
	{
		if(isFullyGrounded())
		{
			if (throttle > 0) {
				setMoveState(PUSHING);
			}
			else if (throttle < 0) {
				setMoveState(STOPPING);
			}
			else if (fabs(forwardVelocity) > 1.0f) {
				setMoveState(COASTING);
			}
			else {
				setMoveState(STOPPED);
			}
		}
		else
		{
			setMoveState(AIR_FREE);
		}
	}
	motor6D = findPlatformMotor6D();
	if (motor6D) {
		RBXASSERT(humanoidFromMotor6D(motor6D) == this->humanoid);
		RBXASSERT(humanoidFromMotor6D(motor6D) == this->humanoid);
	}

/*	if(false)
	{
		Body* root = getEngineBody();
		if (root->getCoordinateFrame().rotation.getColumn(1).y < 0.2) {
			if (Motor6D* motor6D = findPlatformMotor6D()) {
				if (Humanoid* humanoid = humanoidFromMotor6D(motor6D)) {
					humanoid->setJump(1);								// jump off
				}
			}
		}
	}*/


	/*Motor6D* motor6D = findPlatformMotor6D();
	if(motor6D)
	{
		Vector3 torqueObj = boardCFrame.normalToObjectSpace(torque);
		Vector3 torqueFace = motor6D->getC0().normalToObjectSpace(torqueObj);

		float angle = asin(torqueFace.unitize() / fabs(gravityForce.y));
		{
			Vector3 axis;
			if(angle > 0.001)
			{
				axis = torqueFace;
				axis.unitize();
			}
			else
			{
				axis = Vector3::UNIT_Z;
				angle = 0;
			}

			angle = std::min(0.5f, angle); // max lean.
			
			CachedPose pose(Vector3::ZERO, axis * angle);
			motor6D->applyPose(pose);
		}
	}*/

	return false;
}


void SkateboardPlatform::loadWheels() 
{
	wheels.fastClear();

	Primitive* primitive = getPartPrimitive();
	if (Assembly* assembly = primitive->getAssembly()) {
		if (!assembly->computeIsGrounded()) {
			assembly->visitPrimitives(boost::bind(&SkateboardPlatform::doLoadWheels, this, _1));
		}
	}
}

// only test all primitives and their child joints in the assembly
void SkateboardPlatform::doLoadWheels(Primitive* primitive)
{
	for (int i = 0; i < primitive->numChildren(); ++i) {
		Primitive* child = primitive->getTypedChild<Primitive>(i);
		SpanningEdge* edge = child->getEdgeToParent();
		Joint* joint = rbx_static_cast<Joint*>(edge);
		if (Joint::getJointType(joint) == Joint::ROTATE_JOINT) {
			Wheel w;
			w.joint = rbx_static_cast<RotateJoint*>(joint);
			wheels.append(w);
		}
	}
}


void SkateboardPlatform::computeForce(bool throttling)
{
	STUB(0x7d000051);
}


void SkateboardPlatform::doTurn(float yRotVelocity)
{
	Body* root = getEngineBody();

	if (fabs(turnRate) > minTurnRate) {

		float desiredYRotVelocity = turnRate * maxTurnVelocity;
		float deltaVelocity = desiredYRotVelocity - yRotVelocity;

		float torque = G3D::clamp( deltaVelocity * turnTorqueGain, -maxTurnTorque, maxTurnTorque);

		Vector3 torqueInBody = Vector3(0.0f, torque, 0.0f);
		Vector3 torqueInWorld = root->getCoordinateFrame().vectorToWorldSpace(torqueInBody);

		root->accumulateTorque(torqueInWorld);
	}
}



void SkateboardPlatform::doPush(float forwardVelocity)
{
	if (forwardVelocity < 0.0) {
		applyForwardForce(maxPushForce * stopForceMultiplier);
	}
	else if (forwardVelocity < maxPushVelocity) {
		applyForwardForce(maxPushForce);
	}
}

void SkateboardPlatform::doStop(float forwardVelocity)
{
	if (forwardVelocity > minStopVelocity) {
		applyForwardForce(-maxPushForce * stopForceMultiplier);
	}
}

void SkateboardPlatform::applyForwardForce(float force)
{
	Body* root = getEngineBody();
	Vector3 forceInBody = Vector3(0.0f, 0.0f, -force);
	Vector3 forceInWorld = root->getCoordinateFrame().vectorToWorldSpace(forceInBody);
	root->accumulateForceAtBranchCofm(forceInWorld);
}





bool SkateboardPlatform::shouldRender2d() const
{
	return false;
}

void SkateboardPlatform::render2d(Adorn* adorn)
{
}
// STUB: PLAYER 0x00930880
// STUB: STUDIO 0x00958dc0
/*
	float speed = getPartPrimitive()->getPV()->velocity.linear.magnitude();

	renderGauge(adorn, 0, "Speed", speed, -20.0f, 20.0f);
	renderGauge(adorn, 1, "TurnRate", turnRate, -1.0f, 1.0f); 
	renderGauge(adorn, 2, "TurnRate", turnRate, -1.0f, 1.0f); 
}

void SkateboardPlatform::renderGuange(
	Rect2D viewPort = adorn->getViewport();
	Vector2 center = viewPort.center();
	center.y += 60.0;

	


	float speedDraw = std::min(speed, 100.0f) * 10;
	Rect speedo = Rect::fromCenterSize(center, Vector2(speedDraw, 20));
	adorn->rect2d(speedo.toRect2D(), Color3::blue());	// note RBX color

	std::string speedText = "Speed: " + StringConverter<int>::convertToString(static_cast<int>(speed));
	adorn->drawFont2D(
					speedText,
					speedo.positionPoint(Rect::CENTER, Rect::BOTTOM),
					12,
					Color3::blue(),
					Color4::clear(),
					Text::FONT_LEGACY,
					Text::XALIGN_CENTER,
					Text::YALIGN_TOP);
}
*/


// Set primitive - already in the engine, this will turn it on/off for simulation
// Basically pulls out of the engine if no throttle
void SkateboardPlatform::setThrottle(int value)
{
	if (throttle != value) {
		throttle = G3D::iClamp(value, -1, 1);
		raisePropertyChanged(propThrottle);
	}
}

// STUB: PLAYER 0x009308d0
// STUB: STUDIO 0x00958e10
void SkateboardPlatform::setSteer(int value)
{
	if (steer != value) {
		steer = G3D::iClamp(value, -1, 1);
		raisePropertyChanged(propSteer);
	}
}

// STUB: PLAYER 0x00930920
// STUB: STUDIO 0x00958e60
void SkateboardPlatform::setStickyWheels(bool value)
{
	if (stickyWheels != value) {
		stickyWheels = value;
		raisePropertyChanged(propStickyWheels);
	}
}

// STUB: PLAYER 0x009335d0
// STUB: STUDIO 0x0095b840
void SkateboardPlatform::setMoveState(const MoveState& value)
{
	if (moveState != value) {
		MoveState oldState = moveState;
		moveState = value;
		raisePropertyChanged(propMoveState);
		moveStateChangedSignal(moveState, oldState);
	}
}


///////////////////////////////////////////////////////////////////////////////////////////////
//  CameraSubject stuff


// Ignore everything in the same assembly if moving
//

static void gatherPrimitivesInSeatAssembly(Primitive* p, std::vector<const Primitive*>& primitives)
{
	primitives.push_back(p);
}

void SkateboardPlatform::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
{
	Primitive* p = getPartPrimitive();
	if (Assembly* a = p->getAssembly()) {
		if (!a->computeIsGrounded()) {
			a->visitPrimitives(boost::bind(&gatherPrimitivesInSeatAssembly, _1, boost::ref(primitives)));
		}
	}
}

// STUB: PLAYER 0x00930b50
// STUB: STUDIO 0x00958e90
void SkateboardPlatform::applySpecificImpulse(Vector3 impulseWorld)
{
	specificImpulseAccumulator += impulseWorld;
}

void SkateboardPlatform::applySpecificImpulse(Vector3 impulseWorld, Vector3 worldPos)
{
	// ignore rot impulse for now.
	applySpecificImpulse(impulseWorld);
}


float SkateboardPlatform::getGroundSpeed()
{
	return 1.0f;
}

void SkateboardPlatform::createPlatformMotor6D(Humanoid *h)
{
	STUB(0x7d000137);
}

void SkateboardPlatform::findAndDestroyPlatformMotor6D()
{
	STUB(0x7d000136);
}

/*bool SkateboardPlatform::findLip(Adorn* adorn)
{
	const CoordinateFrame& boardCoord = getCoordinateFrame();
	Vector3 rayDir = boardCoord.lookVector();

	if(getGroundSpeed() < 0)
	{
		rayDir = rayDir * -1.0f;
	}

	GeometryService *geom = ServiceProvider::create<GeometryService>(humanoid);
	
	Color3 color = Color3::orange();	// only when rendering

	float samples = {0.05f, 0.1f, 0.5f};

	for (int i = 0; i < ARRAYSIZE(samples); i++) 
	{
		float distanceFromBottom = samples[i];
		Vector3 originOnTorso(0, -lowLadderSearch() + distanceFromBottom, 0);
		Ray caster;
		caster.origin = torsoCoord.translation + originOnTorso;
		caster.direction = torsoLook * ladderSearchDistance();

		Primitive* hitPrim = NULL;
		Vector3 hitLoc = geom->getHitLocationFilterStairs(humanoid->getParent(), caster, &hitPrim);

		// make trusses climbable.
		if (hitPrim) 
		{
			PartInstance *p = PartInstance::fromPrimitive(hitPrim);
			if (p)
			{
				if (p->getPartType() == RBX::TRUSS_PART) return true;
			}
		}

		float mag = (hitLoc - caster.origin).magnitude();

		if (mag < searchDepth()) {
			// this is a step or rung
			if (look_for_space) 
			{
				// we were looking for a space and now we've found the end of it
				first_space = distanceFromBottom;
				look_for_space = false;
				look_for_step = true;
				color = Color3::green();
			}
		} else
		{
			// this is a space
			if (look_for_step)
			{
				// we were looking for a step and now we've found the end of it
				first_step = distanceFromBottom - first_space;
				look_for_step = false;
				color = Color3::red();
			}
		}
		if (adorn) {
			adorn->setObjectToWorldMatrix(torsoCoord.translation);
			Ray rayInPart = Ray::fromOriginAndDirection(	caster.origin - torsoCoord.translation, 
															hitLoc - caster.origin	);
			adorn->ray( rayInPart, color, 1.0 );
		}
	}

	if (first_space < maxClimbDistance() &&
		first_step > 0.0f &&
		first_step < maxClimbDistance()) 
	{
		if (adorn) {
			DrawAdorn::cylinder(adorn, CoordinateFrame(torsoCoord.translation + Vector3(0,5,0)), 1, 0.2, 1.0, Color3::purple());
		}
		return true;
	}

	return false;
}
*/

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x00930840
// STUB: STUDIO 0x00958d80
//- int SkateboardPlatform::getThrottle() const
//- {
//- STUB(0x958d80);
//- return int();
//- }

//- int SkateboardPlatform::getSteer() const
//- {
//- STUB(0x7f00008b);
//- return int();
//- }

// STUB: PLAYER 0x00930860
// STUB: STUDIO 0x00958da0
//- bool SkateboardPlatform::getStickyWheels() const
//- {
//- STUB(0x958da0);
//- return bool();
//- }

// STUB: PLAYER 0x00930850
// STUB: STUDIO 0x00958d90
//- RBX::SkateboardPlatform::MoveState SkateboardPlatform::getMoveState() const
//- {
//- STUB(0x958d90);
//- return RBX::SkateboardPlatform::MoveState();
//- }

// STUB: PLAYER 0x00930c90
// STUB: STUDIO 0x00958fd0
//- RBX::SkateboardController* SkateboardPlatform::getController() const
//- {
//- STUB(0x958fd0);
//- return NULL;
//- }

// STUB: PLAYER 0x00930870
// STUB: STUDIO 0x00958db0
//- RBX::Humanoid* SkateboardPlatform::getControllingHumanoid() const
//- {
//- STUB(0x958db0);
//- return NULL;
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<SkateboardPlatform::MoveState> EnumRegistrar<SkateboardPlatform::MoveState>::registrar(0);
template<> TypeRegistrar<SkateboardPlatform::MoveState> TypeRegistrar<SkateboardPlatform::MoveState>::registrar(0);
} }
