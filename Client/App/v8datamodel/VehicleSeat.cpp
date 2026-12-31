/* VehicleSeat.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "V8DataModel/VehicleSeat.h"
#include "V8World/KernelJoint.h"
#include "GfxBase/IAdornable.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/CollectionService.h"
#include "Util/GameMode.h"
#include "V8DataModel/UserController.h"
#include "V8DataModel/Camera.h"
#include "Humanoid/Humanoid.h"
#include "V8World/World.h"
#include "V8World/Mechanism.h"
#include "V8World/RotateJoint.h"
#include "AppDraw/DrawAdorn.h"
#include "Gui/Adorn.h"
#include "V8Kernel/Body.h"
#include "Util/Rect.h"
#include "decomp.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<VehicleSeat, bool> propDisabled("Disabled", "Control", &VehicleSeat::getDisabled, &VehicleSeat::setDisabled);
static Reflection::PropDescriptor<VehicleSeat, int> propThrottle("Throttle", "Control", &VehicleSeat::getThrottle, &VehicleSeat::setThrottle);
static Reflection::PropDescriptor<VehicleSeat, int> propSteer("Steer", "Control", &VehicleSeat::getSteer, &VehicleSeat::setSteer);
static Reflection::PropDescriptor<VehicleSeat, float> propMaxSpeed("MaxSpeed", "Control", &VehicleSeat::getMaxSpeed, &VehicleSeat::setMaxSpeed);
static Reflection::PropDescriptor<VehicleSeat, float> propTurnSpeed("TurnSpeed", "Control", &VehicleSeat::getTurnSpeed, &VehicleSeat::setTurnSpeed);
static Reflection::PropDescriptor<VehicleSeat, float> propTorque("Torque", "Control", &VehicleSeat::getTorque, &VehicleSeat::setTorque);
static Reflection::PropDescriptor<VehicleSeat, bool> propEnableHud("HeadsUpDisplay", "Control", &VehicleSeat::getEnableHud, &VehicleSeat::setEnableHud);
static Reflection::PropDescriptor<VehicleSeat, int> propNumHinges("AreHingesDetected", "Control", &VehicleSeat::getNumHinges, NULL, Reflection::PropertyDescriptor::UI);
}
FASTFLAG(UseInGameTopBar)
namespace RBX {
const char* const sVehicleSeat = "VehicleSeat";
// STUB: PLAYER 0x008cc540
VehicleSeat::VehicleSeat() 
: world(NULL)
, steer(0)
, maxSpeed(25.0)
, turnSpeed(1.0)
, torque(10)
, enableHud(true)
{
	setName(sVehicleSeat);
	setDisabled(false);
	RBXASSERT(Edge::getPrimitive(0) == NULL);
	RBXASSERT(Edge::getPrimitive(1) == NULL);
}
// STUB: PLAYER 0x008cb120
// STUB: STUDIO 0x007a7ef0
VehicleSeat::~VehicleSeat() 
{
	RBXASSERT(world == NULL);
	RBXASSERT(Edge::getPrimitive(0) == NULL);
	RBXASSERT(Edge::getPrimitive(1) == NULL);
}

bool VehicleSeat::shouldRender2d() const
{
	return false;
}

// FUNCTION: PLAYER 0x008ca2c0
// FUNCTION: STUDIO 0x007a7160
void VehicleSeat::render2d(Adorn* adorn)
{
	if(!enableHud) return;

	

	Rect2D viewPort = adorn->getViewport();
	Vector2 center = viewPort.center();
	center.y += 60.0;

	float speed = getPartPrimitive()->getPV()->velocity.linear.magnitude();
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

// Creates the joint - related to whoever is simulating the seat
// Setting the primitive of the 
// STUB: PLAYER 0x008cbff0
// STUB: STUDIO 0x007a9340
void VehicleSeat::onSeatedChanged(bool seated, Humanoid* humanoid)
{
	// If local, handle camera and controller
	if (humanoid && (humanoid == Humanoid::getLocalHumanoidFromContext(this))) {
		if (seated) {
			onLocalSeated(humanoid);
		}
		else {
			onLocalUnseated(humanoid);
		}
		setThrottle(0);
		setSteer(0);
	}

	// Flag that we might need to recompute whether canRender2d
	shouldRenderSetDirty();
}


Humanoid* VehicleSeat::getLocalHumanoid()
{
	return Humanoid::getLocalHumanoidFromContext(this);
}

// STUB: PLAYER 0x008cbca0
// STUB: STUDIO 0x007a8ff0
void VehicleSeat::onLocalSeated(Humanoid* humanoid)
{
	Workspace* workspace = ServiceProvider::find<Workspace>(this);

	workspace->getCamera()->setCameraType(Camera::CUSTOM_CAMERA);
	workspace->getCamera()->setCameraSubject(this);

	// Position camera so it is looking the same direction as the humanoid's torso, but about 10 studs above and 15 studs behind
	if(humanoid)
		if(PartInstance* torso = humanoid->getTorsoFast())
		{
			CoordinateFrame torsoCframe = torso->getCoordinateFrame();
			workspace->getCamera()->setCameraCoordinateFrame(CoordinateFrame((-torsoCframe.lookVector() * 15) 
				+ torsoCframe.translation
				+ Vector3(0,10,0)));
		}
}


void VehicleSeat::onLocalUnseated(Humanoid* humanoid)
{
	Workspace* workspace = ServiceProvider::find<Workspace>(this);
	workspace->getCamera()->setCameraSubject(humanoid);
	workspace->getCamera()->setCameraType(Camera::CUSTOM_CAMERA);

	// make sure humanoid is not steated
	humanoid->setSit(false);
}


// FUNCTION: PLAYER 0x008cca30
// STUB: STUDIO 0x007a9ea0
void VehicleSeat::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if(oldProvider){
		oldProvider->create<CollectionService>()->removeInstance(shared_from(this));
	}

	Super::onServiceProvider(oldProvider, newProvider);

	if(newProvider){
		newProvider->create<CollectionService>()->addInstance(shared_from(this));
	}
}
// Into / out of the world
// STUB: PLAYER 0x008ca8c0
// STUB: STUDIO 0x007a76a0
void VehicleSeat::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);		// Note - moved this to first

	World* newWorld = Workspace::getWorldIfInWorkspace(this);
	if (newWorld != world) 
	{
		if (world) {
			RBXASSERT(newWorld == NULL);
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

	raisePropertyChanged(propNumHinges);		// not perfect, but a start - really need to flag any change of assembly/dissassembly
}


Body* VehicleSeat::getEngineBody()
{
	Primitive* myPrim = getPartPrimitive();
	return myPrim->getBody()->getRoot();
}


void VehicleSeat::computeForce(bool throttling)
{
	stepHinges();
}

// FUNCTION: PLAYER 0x008cb4d0
// FUNCTION: STUDIO 0x007a82a0
bool VehicleSeat::stepUi(double distributedGameTime)
{
	loadMotorsAndHinges();

	if ((throttle != 0 || steer != 0) && world)
	{
		for (int i = 0; i < hinges.size(); ++i)
		{
			RotateJoint* hinge = hinges[i];
			world->ticklePrimitive(hinge->getPrimitive(0), true);
			world->ticklePrimitive(hinge->getPrimitive(1), true);
		}
	}
	return false;
}


int VehicleSeat::computeNumHinges()
{
	loadMotorsAndHinges();
	return hinges.size();
}


// FUNCTION: PLAYER 0x008cb560
// FUNCTION: STUDIO 0x007a8330
int VehicleSeat::getNumHinges() const
{
	VehicleSeat* meNotConst = const_cast<VehicleSeat*>(this);		// hack hack hack
	return meNotConst->computeNumHinges();
}


// FUNCTION: PLAYER 0x008cb3c0
// FUNCTION: STUDIO 0x007a8190
void VehicleSeat::loadMotorsAndHinges() 
{
	hinges.fastClear();
	onRights.fastClear();
	axlePointingIns.fastClear();


	Primitive* primitive = getPartPrimitive();
	if (Assembly* assembly = primitive->getAssembly()) {
		if (!assembly->computeIsGrounded()) {
			assembly->visitPrimitives(boost::bind(&VehicleSeat::doLoadHinges, this, _1));
		}
	}
}

// only test all primitives and their child joints in the assembly
void VehicleSeat::doLoadHinges(Primitive* primitive)
{
	STUB(0x7d000165);
}

void VehicleSeat::getJointInfo(RotateJoint* rotateJoint, bool& aligned, bool& onRight, bool& axlePointingIn)
{
	STUB(0x7d000164);
}

/*
void VehicleSeat::stepVelocityMotors()
{
	Primitive* primitive = PartInstance::getPrimitive();
	Vector3 seatRight = primitive->getCoordinateFrame().rightVector();
	
	int left = vehicleSeatLeftPower[throttle+1][steer+1];
	int right = vehicleSeatLeftPower[throttle+1][1-steer];

	for (int i = 0; i < velocityMotors.size(); ++i) {
		RotateVJoint* rotateVJoint = velocityMotors[i];
		Primitive* axlePrim = rotateVJoint->getAxlePrim();
		NormalId normalId = rotateVJoint->getNormalId(0);		// surface of the axle Primitive
		int id2 = (normalId + 1) % 3;
		int id3 = (normalId + 2) % 3;
		Vector3 size = axlePrim->getSize();
		float diameter = std::max(size[id2], size[id3]);
		SurfaceData surfaceData = axlePrim->getSurfaceData(normalId);
		surfaceData.inputType = LegacyController::CONSTANT_INPUT;

		float pointingRight = Math::polarity(seatRight.dot(rotateVJoint->getAxleWorldDirection()));	
		float onRight = Math::polarity(seatRight.dot(	rotateVJoint->getJointWorldCoord(0).translation - primitive->getCoordinateFrame().translation )  );

		float direction = pointingRight * (onRight > 0.0 ? right : left);

		surfaceData.paramB = -3.0f * direction / diameter;
		axlePrim->setSurfaceData(normalId, surfaceData);
	}
}
*/

void VehicleSeat::stepHinges()
{
	STUB(0x7d000163);
}


/*
	+/- 1: Wheel pushes forward/backward
	0:     Wheel locks
*/

const int throttleSteerRightSpeedTurn[3][3][2][2][2] = 
{
	//	Side:	Left			Right
	//	Speed:	OK		Hi   	OK		Hi
	//	Turn:	Lo  Hi  Lo  Hi  Lo  Hi  Lo  Hi
			    0, -1,  0,  0, -1, -1,  0,  0,     // Backward Left
			   -1, -1,  0,  0, -1, -1,  0,  0,     // Backward Center
			   -1, -1,  0,  0,  0,  1,  0,  0,     // Backward Right
			   -1,  0,  0,  0, 	1,  0,  0,  0,     // ZERO Left
				0,  0,  0,  0, 	0,  0,  0,  0,     // ZERO Center
			    1,  0,  0,  0, -1,  0,  0,  0,     // ZERO Right
				0,  1,  0,  0, 	1,  1,  0,  0,     // Forward Left
				1,  1,  0,  0, 	1,  1,  0,  0,     // Forward Center
				1,  1,  0,  0, 	0,  1,  0,  0      // Forward Right
};

int VehicleSeat::lookupFunction(int throttle, int steer, bool onRight, bool overMaxSpeed, bool overTurnSpeed, float jointVelocity)
{
	int th = throttle+1;
	int st = steer+1;
	int ri = onRight ? 1 : 0;
	int sp = overMaxSpeed ? 1 : 0;
	int tu = overTurnSpeed ? 1 : 0;
	int forwardBackward = throttleSteerRightSpeedTurn[th][st][ri][sp][tu];

	if (forwardBackward != 0) {
		int positiveTorque = forwardBackward;
		if (!onRight) {
			positiveTorque = -positiveTorque;
		}
		return positiveTorque;
	}
	else {
		if (jointVelocity > 0) {
			return -1;
		}
		else {
			return 1;
		}
	}
}

// FUNCTION: PLAYER 0x008c9760
// FUNCTION: STUDIO 0x007a65e0
// Set primitive - already in the engine, this will turn it on/off for simulation
// Basically pulls out of the engine if no throttle
void VehicleSeat::setThrottle(int value)
{
	if (throttle != value) {
		throttle = G3D::iClamp(value, -1, 1);
		raisePropertyChanged(propThrottle);
	}
}

// FUNCTION: PLAYER 0x008c97b0
// FUNCTION: STUDIO 0x007a6630
void VehicleSeat::setSteer(int value)
{
	if (steer != value) {
		steer = G3D::iClamp(value, -1, 1);
		raisePropertyChanged(propSteer);
	}
}

// FUNCTION: PLAYER 0x008c9800
// FUNCTION: STUDIO 0x007a6680
void VehicleSeat::setEnableHud(bool value)
{
	if(enableHud != value){
		enableHud = value;
		raisePropertyChanged(propEnableHud);
	}
}

// FUNCTION: PLAYER 0x008c9830
// FUNCTION: STUDIO 0x007a66b0
void VehicleSeat::setMaxSpeed(float value)
{
	if (maxSpeed != value) {
		maxSpeed = value;
		raisePropertyChanged(propMaxSpeed);
	}
}

// FUNCTION: PLAYER 0x008c9860
// FUNCTION: STUDIO 0x007a66e0
void VehicleSeat::setTurnSpeed(float value)
{
	if (turnSpeed != value) {
		turnSpeed = value;
		raisePropertyChanged(propTurnSpeed);
	}
}

// FUNCTION: PLAYER 0x008c9890
// FUNCTION: STUDIO 0x007a6710
void VehicleSeat::setTorque(float value)
{
	if (torque != value) {
		torque = value;
		raisePropertyChanged(propTorque);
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

void VehicleSeat::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
{
	Primitive* p = getPartPrimitive();
	if (Assembly* a = p->getAssembly()) {
		if (!a->computeIsGrounded()) {
			a->visitPrimitives(boost::bind(&gatherPrimitivesInSeatAssembly, _1, boost::ref(primitives)));
		}
	}
}

void VehicleSeat::createSeatWeld(Humanoid *h)
{
	STUB(0x7d000162);
}

void VehicleSeat::findAndDestroySeatWeld()
{
	STUB(0x7d000161);
}

void VehicleSeat::setOccupant(Humanoid* value)
{
	STUB(0x7d000160);
}

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x008c98c0
// FUNCTION: STUDIO 0x007a6940
const bool& VehicleSeat::getDisabled() const
{
	return Super::getDisabled();
}

// STUB: PLAYER 0x008cc330
// STUB: STUDIO 0x007a9770
void VehicleSeat::setDisabled(const bool& value)
{
	Super::setDisabled(value);
}

//- int VehicleSeat::getThrottle() const
//- {
//- STUB(0x7d000131);
//- }

// STUB: PLAYER 0x008c9710
// STUB: STUDIO 0x007a6590
//- int VehicleSeat::getSteer() const
//- {
//- STUB(0x7d000130);
//- }

// FUNCTION: PLAYER 0x008c9720
// FUNCTION: STUDIO 0x007a65a0
//- float VehicleSeat::getMaxSpeed() const
//- {
//- STUB(0x7d00012f);
//- }

// FUNCTION: PLAYER 0x008c9730
// FUNCTION: STUDIO 0x007a65b0
//- float VehicleSeat::getTurnSpeed() const
//- {
//- STUB(0x7d00012e);
//- }

// FUNCTION: PLAYER 0x008c9740
// FUNCTION: STUDIO 0x007a65c0
//- float VehicleSeat::getTorque() const
//- {
//- STUB(0x7d00012d);
//- }

// STUB: PLAYER 0x008c9700
// FUNCTION: STUDIO 0x007a6580
//- bool VehicleSeat::getEnableHud() const
//- {
//- STUB(0x7d00012c);
//- }
}
