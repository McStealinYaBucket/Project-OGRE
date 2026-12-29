/* Gyro.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "V8DataModel/BodyMover.h"
#include "v8datamodel/Partinstance.h"
#include "V8DataModel/Workspace.h"
#include "V8World/World.h"
#include "V8World/Assembly.h"
#include "V8Kernel/Kernel.h"
#include "V8Kernel/Body.h"
#include "V8Kernel/Constants.h"
#include "FastLog.h"
DYNAMIC_FASTFLAG(PGSWakePrimitivesWithBodyMoverPropertyChanges)
FASTFLAG(PGSUsesConstraintBasedBodyMovers)
LOGGROUP(ISteppedLifetime)
#include "Network/Players.h"
//- #include "solver/Solver.h"
#include "V8DataModel/BodyGyro.h"
#include "V8DataModel/BodyForce.h"
#include "V8DataModel/BodyThrust.h"
#include "V8DataModel/BodyPosition.h"
#include "Util/FastFlags.h"
#include "decomp.h"
#include "V8DataModel/BodyVelocity.h"
#include "decomp.h"
#include "V8DataModel/BodyAngularVelocity.h"
#include "V8DataModel/RocketPropulsion.h"
#include "decomp.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundProp<float> prop_kP("P", "Goals", &BodyGyro::kP);
static Reflection::BoundProp<float> prop_kD("D", "Goals", &BodyGyro::kD);
//- static Reflection::BoundProp<G3D::Vector3> prop_maxTorqueDeprecated("maxTorque", "Goals", &BodyGyro::getMaxTorque);
//- static Reflection::BoundProp<G3D::CoordinateFrame> prop_cframeDeprecated("cframe", "Goals", &BodyGyro::getCFrame);
//- static Reflection::BoundProp<G3D::Vector3> prop_ForceDeprecated("force", "Goals", &BodyForce::getBodyForce);
//- static Reflection::BoundProp<G3D::Vector3> prop_forceDeprecated("force", "Goals", &BodyThrust::getForce);
//- static Reflection::BoundProp<G3D::Vector3> prop_locationDeprecated("location", "Goals", &BodyThrust::getLocation);
static Reflection::BoundProp<float> prop_kP_2("P", "Goals", &BodyPosition::kP);
static Reflection::BoundProp<float> prop_kD_2("D", "Goals", &BodyPosition::kD);
//- static Reflection::BoundProp<G3D::Vector3> prop_maxForceDeprecated("maxForce", "Goals", &BodyPosition::getMaxForce);
//- static Reflection::BoundProp<G3D::Vector3> prop_positionDeprecated("position", "Goals", &BodyPosition::getPosition, &BodyPosition::setPosition);
//- static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3()> func_getLastForceOld(&BodyPosition::lastForce, "lastForce", Security::None);
static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3()> func_getLastForce(&BodyPosition::getLastForce, "GetLastForce", Security::None);
static Reflection::BoundProp<float> prop_kP_3("P", "Goals", &BodyVelocity::kP);
//- static Reflection::BoundProp<G3D::Vector3> prop_maxForceDeprecated_2("maxForce", "Goals", &BodyVelocity::getMaxForce);
//- static Reflection::BoundProp<G3D::Vector3> prop_velocityDeprecated("velocity", "Goals", &BodyVelocity::getVelocity);
//- static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3()> func_getLastForceVOld(&BodyVelocity::lastForce, "lastForce", Security::None);
static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3()> func_getLastForceV(&BodyVelocity::getLastForce, "GetLastForce", Security::None);
static Reflection::BoundProp<float> prop_kP_4("P", "Goals", &BodyAngularVelocity::kP);
//- static Reflection::BoundProp<G3D::Vector3> prop_maxTorqueDeprecated_2("maxTorque", "Goals", &BodyAngularVelocity::getMaxTorque);
//- static Reflection::BoundProp<G3D::Vector3> prop_angularvelocityDeprecated("angularvelocity", "Goals", &BodyAngularVelocity::getAngularVelocity);
static Reflection::RefPropDescriptor<Rocket, RBX::PartInstance> prop_Target("Target", "Goals", &Rocket::getTargetDangerous, &Rocket::setTarget);
static Reflection::BoundFuncDesc<Rocket, void()> func_Fire(&Rocket::fire, "Fire", Security::None);
static Reflection::BoundFuncDesc<Rocket, void()> func_fire(&Rocket::fire_2013, "fire", Security::None, Reflection::Descriptor::Attributes::deprecated(func_Fire));
static Reflection::BoundFuncDesc<Rocket, void()> func_Abort(&Rocket::abort, "Abort", Security::None);
}
const char* const  RBX::sBodyMover = "BodyMover";
const char* const  RBX::sBodyPosition = "BodyPosition";
const char* const  RBX::sBodyVelocity = "BodyVelocity";
const char* const  RBX::sBodyGyro = "BodyGyro";
const char* const  RBX::sBodyAngularVelocity = "BodyAngularVelocity";
const char* const  RBX::sBodyForce = "BodyForce";
const char* const  RBX::sBodyThrust = "BodyThrust";
const char* const  RBX::sRocket = "RocketPropulsion";
static const float PGSSolverSpringConstantScale = 1.0f/19.0f;
void RBX::registerBodyMovers()
{
	BodyGyro::className();
	BodyPosition::className();
	BodyVelocity::className();
	BodyAngularVelocity::className();
	BodyForce::className();
	BodyThrust::className();
	Rocket::className();
}
using namespace RBX;
BodyMover::BodyMover(const char* name)
	: world(NULL)
{
	setName(name);
}
// STUB: PLAYER 0x009212a0
// STUB: STUDIO 0x00949580
BodyMover::~BodyMover()
{
	RBXASSERT(world==NULL);
	RBXASSERT(!part.lock());
}

void BodyMover::putInKernel(Kernel* _kernel)
{
	KernelJoint::putInKernel(_kernel);
}


void BodyMover::removeFromKernel()
{
	KernelJoint::removeFromKernel();
}

// STUB: PLAYER 0x00923180
// STUB: STUDIO 0x0094b560
void BodyMover::computeForce(bool throttling)
{
	RBXASSERT(world);
	RBXASSERT(part.lock());
	RBXASSERT(part.lock()->getPartPrimitive()->getBody());
//	RBXASSERT(part.lock()->getPrimitive()->getAssembly()->inKernel());

	Vector3 force;
	Vector3 torque;
	Body* root;
	computeForce(throttling, root, force, torque);

	//RBXASSERT(root->inKernel());
	root->accumulateForceAtBranchCofm(force);
	root->accumulateTorque(torque);
}

// STUB: PLAYER 0x009214a0
// STUB: STUDIO 0x00949780
void BodyMover::computeForce(bool throttling, Body* &root, Vector3& force, Vector3& torque)
{
    shared_ptr<PartInstance> pi = part.lock();

	RBXASSERT(force == Vector3::zero());
	if ( !pi || !(pi->getPartPrimitive()) ||
		 !(pi->getPartPrimitive()->getBody()) )
		return;

	Body* body = pi->getPartPrimitive()->getBody();

	root = body->getRoot();

	computeForceImpl(throttling, body, root, force, torque);
}

bool different5percent(const Vector3& v0, const Vector3& v1)
{
	RBXASSERT(Math::fuzzyEq(Vector3(1,1,1), Vector3(1.04,1,1), 0.05f));
	RBXASSERT(!Math::fuzzyEq(Vector3(1,1,1), Vector3(1.2,1,1), 0.05f));

	return (!Math::fuzzyEq(v0, v1, 0.05f));	
}

// STUB: PLAYER 0x00921700
// STUB: STUDIO 0x009499e0
void BodyMover::stepWorld()
{
	Vector3 force;
	Vector3 torque;
	Body* root;
	computeForce(false, root, force, torque);

	if (different5percent(force, lastWakeForce) || different5percent(torque, lastWakeTorque))
	{
		lastWakeForce = force;
		lastWakeTorque = torque;
		if(world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
		else
			world->ticklePrimitive(part.lock()->getPartPrimitive(), false);
	}
}

// STUB: PLAYER 0x00921860
// STUB: STUDIO 0x00949b40
Body* BodyMover::getEngineBody() 
{
	if (part.lock()) {
		return part.lock()->getPartPrimitive()->getBody();
	}
	else {
		RBXASSERT(0);
		return NULL;
	}
}




// FUNCTION: PLAYER 0x00920ab0
// FUNCTION: STUDIO 0x00948cb0
bool BodyMover::duplicateBodyMoverExists(Primitive* p0, Primitive* p1)
{
	int pairId = 0;
	Joint* joint = NULL;
	do
	{
		joint = Primitive::getJoint(p0, p1, pairId);
		if (joint && (typeid(*joint) == typeid(*this)))
		{
			//RBXASSERT(0);	// show to DB, then delete
			return true;
		}
		pairId++;
	}
	while (joint);

	return false;
}

// STUB: PLAYER 0x00926390
// STUB: STUDIO 0x0094e720
void BodyMover::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);		// Note - moved this to first

	PartInstance* partInstance = NULL;
	World* newWorld = NULL;

	// 1. Update Part
	if (event.child==this) {
		// Immediate parent of the BodyMover changed
		partInstance = Instance::fastDynamicCast<PartInstance>(event.newParent);
		if (partInstance != NULL) {     // getEngineBody() need part during removeJoint()
			part = shared_from<PartInstance>(partInstance);
			newWorld = part.lock() ? Workspace::getWorldIfInWorkspace(this) : NULL;
		}
	} else
		newWorld = part.lock() ? Workspace::getWorldIfInWorkspace(this) : NULL;

	if (world == newWorld && world != NULL)
	{
		if (this->inPipeline()) {
			world->removeJoint(this);
		}
	}

	if (world != NULL && newWorld == NULL) {
		RBXASSERT(world != NULL); 
		if (this->inPipeline()) {
			if (world) {						// TODO - remove this test after a while - asserting now for safety
				world->removeJoint(this);
			}
		}
		this->setPrimitive(0, NULL);
		this->setPrimitive(1, NULL);
	}

	world = newWorld;

	if (newWorld != NULL)
	{
		RBXASSERT(!this->inPipeline());
		Primitive* p0 = part.lock()->getPartPrimitive();
		Primitive* p1 = world->getGroundPrimitive();
		this->setPrimitive(0, p0);
		this->setPrimitive(1, p1);
		if (!duplicateBodyMoverExists(p0, p1)) {
			world->insertJoint(this);
			RBXASSERT(this->inPipeline());
			if (p0->getWorld()) 
				world->ticklePrimitive(p0, false);
		}
	}

	if (event.child==this && partInstance == NULL)			// immediate parent changed to NULL
		part = shared_from<PartInstance>(partInstance);  
}

bool BodyMover::askSetParent(const Instance* instance) const
{
	return Instance::fastDynamicCast<PartInstance>(instance)!=0;
}




// STUB: PLAYER 0x00926e00
// STUB: STUDIO 0x0094f200
Rocket::Rocket()
	:DescribedCreatable<Rocket, BodyMover, sRocket>(sRocket)
	,maxThrust(4e+003)
	,maxSpeed(30)
	,kThrustP(5.0f)
	,kThrustD(0.001f)
	,kTurnP(3000.0f)
	,kTurnD(500.0f)
	,maxTorque(4e5f, 4e5f, 0)
	,targetOffset(0,0,0)
	,targetRadius(4)
	,firedEvent(false)
	,cartoonFactor(0.7)
	,active(false)
{
	FASTLOG1(FLog::ISteppedLifetime, "Rocket created - %p", this);
}

// STUB: PLAYER 0x009242a0
// STUB: STUDIO 0x0094c680
Rocket::~Rocket()
{
	FASTLOG1(FLog::ISteppedLifetime, "Rocket destroyed - %p", this);
}

void Rocket::onStepped(const Stepped& event)
{
	if (world && part.lock() && active && !firedEvent)
	{
		G3D::Vector3 pos = part.lock()->getCoordinateFrame().translation;
		G3D::Vector3 targetPos = target ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
		float d2 = (pos-targetPos).squaredLength();
		if (d2<=targetRadius*targetRadius)
		{
			reachedTargetSignal();
			firedEvent = true;
		}
	}
}

void Rocket::fire()
{
}

// STUB: PLAYER 0x00921980
// STUB: STUDIO 0x00949c60
void Rocket::abort()
{
}

// STUB: PLAYER 0x00923e40
// STUB: STUDIO 0x0094c220
void Rocket::setTarget(PartInstance* value)
{
	STUB(0x7d000083);
}

// STUB: PLAYER 0x009233f0
// STUB: STUDIO 0x0094b7d0
void Rocket::computeForceImpl(	bool throttling, 
								Body* body, 
								Body* root, 
								Vector3& force, 
								Vector3& torque)
{
	RBXASSERT(world);

	if (!active) {
		return;
	}

	// First determine where we want to go:
	Vector3 targetPos = target ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
	Vector3 targetDeltaP = targetPos - body->getCoordinateFrame().translation;
	Vector3 targetDir = targetDeltaP.fastDirection();

    if( world && world->getUsingPGSSolver() )
    {
        // Apply thrust in the direction opposite to other forces
		force = -root->getBranchForce();

        // Compute the left-over available thrust
        float s = targetDir.dot( force );
        float t = maxThrust * maxThrust - force.dot(force) + s * s;
        if( t > 0.0f )
        {
            t = sqrtf( t ) - s;
        }
        else
        {
            t = 0.0f;
        }

        // Apply thrust in the direction of the target
        force += t * targetDir;

        // Clamp the user set maxSpeed to reasonable values
        float clampedMaxSpeed = std::min( 10000.0f, std::max( maxSpeed, 1.0f ) );

        // Compute drag constant so that the limit velocity is equal to maxSpeed
        float dragK = maxThrust / ( clampedMaxSpeed * clampedMaxSpeed );

        // Drag force is proportional to the square of the velocity
        Vector3 vel = root->getVelocity().linear;
        force -= ( dragK * vel.magnitude() ) * vel;

		force = force.clamp(G3D::Vector3(-maxThrust, -maxThrust, -maxThrust), G3D::Vector3(maxThrust, maxThrust, maxThrust));
    }
    else
    {
	    // P control system
	    const Vector3 pAccel = kThrustP * targetDeltaP;

	    force = root->getBranchMass() * pAccel;

	    // Honor the maxSpeed property
	    double speed2 = root->getVelocity().linear.squaredMagnitude();
	    if (speed2>maxSpeed*maxSpeed)
	    {
		    G3D::Vector3 rocketDirection = root->getVelocity().linear.fastDirection();
		    float component = force.dot(rocketDirection);
		    if (component>0)
		    {
			    // crop the component of force along the rocket's direction of travel
			    force -= rocketDirection * component;
			    // Apply a braking impulse
			    force -= root->getBranchMass() * (root->getVelocity().linear - maxSpeed * rocketDirection) / Constants::kernelDt();
		    }
	    }

	    // D control system	
	    force -= kThrustD * root->getBranchMass() * root->getVelocity().linear;

	    // Overcome current forces on the part:
		force -= root->getBranchForce();

	    Math::fixDenorm(force);

	    force = force.clamp(G3D::Vector3(-maxThrust, -maxThrust, -maxThrust), G3D::Vector3(maxThrust, maxThrust, maxThrust));
    }

	///////////////////////////////////////////////////////////////////////////
	// Now turn the rocket to point in the direction of thrust

	// TODO: Can this be done better?
	Vector3 forceDirection = (force.squaredLength() > 1e-6f) ? force.fastDirection() : Vector3::zero();

	Vector3 dir = cartoonFactor * targetDir + (1.0f - cartoonFactor) * forceDirection;

	torque = computeTorque(body, root, dir.fastDirection());
}


// This is called frequently during simulation, so try to keep it fast!!!!
Vector3 Rocket::computeTorque(Body* body, Body* root, const G3D::Vector3& targetDir)
{
	G3D::Vector3 localZAxis = body->getCoordinateFrame().vectorToObjectSpace(targetDir);

	const Vector3 oldTorqueWorld = root->getBranchTorque();

    float newKP = kTurnP;
    if( world && world->getUsingPGSSolver() )
    {
        newKP = kTurnP * PGSSolverSpringConstantScale;
    }

	// P control system
	const float desiredTorqueX = newKP * root->getBranchIBodyV3().x * localZAxis.y;
	const float desiredTorqueY = - newKP * root->getBranchIBodyV3().y * localZAxis.x;

	Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);

	if (fabs(desiredTorqueX - torqueBody.x) < (maxTorque.x * root->getBranchIBodyV3().x))
		torqueBody.x = desiredTorqueX;
	else
		torqueBody.x += desiredTorqueX;

	if (fabs(desiredTorqueY - torqueBody.y) < (maxTorque.y * root->getBranchIBodyV3().y))
		torqueBody.y = desiredTorqueY;
	else
		torqueBody.y += desiredTorqueY;

    float newKD = kTurnD;
    if( world && world->getUsingPGSSolver() )
    {
        newKD = kTurnD * PGSSolverSpringConstantScale;
    }

	// D control system
	const Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
	torqueBody.x -= newKD * root->getBranchIBodyV3().x * angVelBody.x;
	torqueBody.y -= newKD * root->getBranchIBodyV3().y * angVelBody.y;

	const Vector3 desiredTorqueWorld = body->getCoordinateFrame().vectorToWorldSpace(torqueBody);

	return desiredTorqueWorld - oldTorqueWorld;
}



// FUNCTION: PLAYER 0x00926fb0
// FUNCTION: STUDIO 0x0094f3b0
BodyGyro::BodyGyro(void)
	:DescribedCreatable<BodyGyro, BodyMover, sBodyGyro>(sBodyGyro)
	,kP(3000.0f)
	,kD(500.0f)
	,maxTorque(4e5f, 0, 4e5f)
{
}

BodyGyro::~BodyGyro()
{
	STUB(0x7d000207);
}

void BodyGyro::stepWorld()
{
    if (!world->getUsingPGSSolver() || !FFlag::PGSUsesConstraintBasedBodyMovers)
    {
        BodyMover::stepWorld();
    }
}

void BodyGyro::putInKernel(Kernel* _kernel)
{
	STUB(0x7d000206);
}

void BodyGyro::removeFromKernel()
{
	STUB(0x7d000205);
}

void BodyGyro::update()
{
	STUB(0x7d000204);
}

// STUB: PLAYER 0x00923b00
// STUB: STUDIO 0x0094bee0
void BodyGyro::computeForceImpl(	bool throttling, 
									Body* body, 
									Body* root, 
									Vector3& force, 
									Vector3& torque)
{
	STUB(0x7d000082);
}

static void correctPDValuesForTimeStep( float &p, float &d )
{
    float discriminant = 4.0f * p - d * d;
    if( discriminant >= 0.0f )
    {
        float w = 0.5f * sqrtf( discriminant );

        // Clamp the frequency to maximum we can handle
        static float thresholdAngularStep = 3.14159f/6.0f;
        if( w * Constants::worldDt() > thresholdAngularStep )
        {
            float s = thresholdAngularStep / ( w * Constants::worldDt() );
            d = d * s;
            p = p * ( s * s );
        }
    }
    else
    {
        // Here is the theory behind this condition:
        // If x0 and v0 are initial position and velocity then the solution to the over-damped spring equation is:
        // v(t) = ( v0-w1*x0 ) * w0 * exp( w0*t ) / D + ( x0*w0-v0 ) * w1 * exp( w1*t ) / D
        // where 
        // w0 = ( -d + sqrt(d^2-4p) ) / 2
        // w1 = ( -d - sqrt(d^2-4p) ) / 2
        // D^2 = d^2-4p
        // Taking the Taylor series expansion of this around 0, we have:
        // v(t) = v0( 1 - d*t + 0.5*(d^2 - p)*t^2 +... ) + x0( -p*t + 0.5*d*p*t^2 +... )
        // So our integration step is precisely the first degree terms.
        // For this to be stable, we need the higher degree terms to be smaller than the first degree term:
        // d >> 0.5*(d^2-p)*t
        // p >> 0.5*d*p*t
        // or:
        // 1 >> 0.5*(d-p/d)*t
        // 1 >> 0.5*d*t
        // But since d*t > (d-p/d)*t we only need:
        // 1 >> 0.5*d*t
        //
        // We rescale p and d in such a way to preserve the the property of being over-damped: d->s*d, p->s^2*p

        // Clamp the step to the maximum we can handle
        static float threshold = 0.8f;
        float w = 0.5f * d;
        if( w > threshold / Constants::worldDt() )
        {
            float s = threshold / ( w * Constants::worldDt() );
            d = d * s;
            p = p * ( s * s );
        }
    }
}

// This is called frequently during simulation, so try to keep it fast!!!!
Vector3 BodyGyro::computeBalanceTorque(Body* body, Body* root)
{
	STUB(0x7d000202);
	return Vector3();
}

Vector3 BodyGyro::computeOrientationTorque(Body* body, Body* root)
{
	STUB(0x7d000201);
	return Vector3();
}

void BodyGyro::setMaxTorque(Vector3 value)
{
	if (value != maxTorque)
	{
		maxTorque = value;

		if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);

	}
}

void BodyGyro::setCFrame(CoordinateFrame value)
{
	if (value != cframe)
	{
		cframe = value;

		if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
	}
}

void BodyGyro::onPDChanged(const Reflection::PropertyDescriptor&)
{
	if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
		world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
}


// STUB: PLAYER 0x00927130
// STUB: STUDIO 0x0094f510
// Query for debugging:
// TODO: Can we fix Reflection to allow const member functions???


BodyPosition::BodyPosition(void)
	:DescribedCreatable<BodyPosition, BodyMover, sBodyPosition>(sBodyPosition)
	,kP(1e4f)
	,kD(1250.0f)
	,maxForce(4000.0f, 4000.0f, 4000.0f)
	,position(Vector3(0, 50.0f, 0))
	,firedEvent(false)
{
}

BodyPosition::~BodyPosition()
{
	STUB(0x7d0001ff);
}

void BodyPosition::stepWorld()
{
    if (!world->getUsingPGSSolver() || !FFlag::PGSUsesConstraintBasedBodyMovers)
    {
        BodyMover::stepWorld();
    }
}

void BodyPosition::putInKernel(Kernel* _kernel)
{
	STUB(0x7d0001fe);
}


void BodyPosition::removeFromKernel()
{
	STUB(0x7d0001fd);
}

void BodyPosition::update()
{
	STUB(0x7d0001fc);
}

// This is called frequently during simulation, so try to keep it fast!!!!
// STUB: PLAYER 0x009227a0
// STUB: STUDIO 0x0094aa80
void BodyPosition::computeForceImpl(
									bool throttling, 
									Body* body, 
									Body* root, 
									Vector3& force, 
									Vector3& torque)
{
	RBXASSERT(world);
	RBXASSERT(part.lock());

	if (FFlag::PGSUsesConstraintBasedBodyMovers && world && world->getUsingPGSSolver())
	{
        float p = kP;
        float d = kD;
        correctPDValuesForTimeStep(p,d);

	}
	else
    {
		float newKP = kP;
		float newKD = kD;
		if( world && world->getUsingPGSSolver() )
		{
			newKP = kP * PGSSolverSpringConstantScale;
			newKD = kD * PGSSolverSpringConstantScale;
		}

		// P control system
		const Vector3 pAccel = newKP * (position - body->getCoordinateFrame().translation);

		// D control system
		const Vector3 dAccel = -newKD * body->getVelocity().linear;

		lastForce = body->getRoot()->getBranchMass() * (pAccel + dAccel);
		lastForce = lastForce.clamp(-maxForce, maxForce);
	
		force = lastForce;
	}
}

void BodyPosition::onStepped( const Stepped& event )
{
	static const float BODY_POSITION_TARGET_RADIUS = 0.1;
	if (world && part.lock() && !firedEvent)
	{
		G3D::Vector3 pos = part.lock()->getCoordinateFrame().translation;
		float d2 = (pos - position).squaredLength();
		if (d2 <= BODY_POSITION_TARGET_RADIUS * BODY_POSITION_TARGET_RADIUS)
		{
			reachedTargetSignal();
			firedEvent = true;
		}
	}
}

void BodyPosition::setMaxForce(Vector3 value)
{
	if (value != maxForce)
	{
		maxForce = value;

		if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
	}
}

// STUB: PLAYER 0x00920890
// STUB: STUDIO 0x00948a50
void BodyPosition::setPosition(Vector3 value)
{
	if (value != position)
	{
		position = value;
		firedEvent = false;

		if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
	}
}

void BodyPosition::onPDChanged(const Reflection::PropertyDescriptor&)
{
	if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
		world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
}



// FUNCTION: PLAYER 0x009273b0
// FUNCTION: STUDIO 0x0094f7a0
// Query for debugging:
// TODO: Can we fix Reflection to allow const member functions???

BodyVelocity::BodyVelocity(void)
	:DescribedCreatable<BodyVelocity, BodyMover, sBodyVelocity>(sBodyVelocity)
	,kP(1250.0)
	,maxForce(4000.0f, 4000.0f, 4000.0f)
	,velocity(Vector3(0, 2.0f, 0))
{
}

void BodyVelocity::putInKernel(Kernel* _kernel)
{
	STUB(0x7d000258);
}

void BodyVelocity::removeFromKernel()
{
	STUB(0x7d000257);
}

void BodyVelocity::update()
{
	STUB(0x7d000256);
}

// STUB: PLAYER 0x00920cd0
// STUB: STUDIO 0x00948f90
void BodyVelocity::computeForceImpl(
									bool throttling, 
									Body* body, 
									Body* root, 
									Vector3& force, 
									Vector3& torque)
{
    float newKP = kP;
    if( world && world->getUsingPGSSolver() )
    {
        if( FFlag::PGSUsesConstraintBasedBodyMovers )
        {
            // Clamp newKP to a maximum that's reasonable (90 degrees / step)
            // newKP = std::min( newKP, 0.5f / Constants::worldDt() );
            return;
        }
        else
        {
            newKP = kP * PGSSolverSpringConstantScale;
        }
    }

    // P control system
	RBXASSERT(body->getRoot());
	Vector3 pAccel = newKP * (velocity - body->getRoot()->getBranchVelocity().linear);

	lastForce = body->getRoot()->getBranchMass() * pAccel;
	lastForce = lastForce.clamp(-maxForce, maxForce);
	
	// Note - now accumulates force at the Branch (assembly) cofm to prevent rotational torque
	force = lastForce;
}

void BodyVelocity::setMaxForce(Vector3 value)
{
	if (value != maxForce)
	{
		maxForce = value;

		if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
	}
}

void BodyVelocity::setVelocity(Vector3 value)
{
	if (value != velocity)
	{
		velocity = value;

		if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
	}
}

void BodyVelocity::onPChanged(const Reflection::PropertyDescriptor&)
{
	if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
		world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
}


// FUNCTION: PLAYER 0x00927500
// FUNCTION: STUDIO 0x0094f8e0
BodyAngularVelocity::BodyAngularVelocity(void)
	:DescribedCreatable<BodyAngularVelocity, BodyMover, sBodyAngularVelocity>(sBodyAngularVelocity)
	,kP(1250.0)
	,maxTorque(4000.0f, 4000.0f, 4000.0f)
	,angularvelocity(Vector3(0, 2.0f, 0))
{
}


void BodyAngularVelocity::putInKernel(Kernel* _kernel)
{
	STUB(0x7d000253);
}

void BodyAngularVelocity::removeFromKernel()
{
	STUB(0x7d000252);
}

void BodyAngularVelocity::update()
{
	STUB(0x7d000251);
}

// STUB: PLAYER 0x00922aa0
// STUB: STUDIO 0x0094ad80
void BodyAngularVelocity::computeForceImpl(
											bool throttling, 
											Body* body, 
											Body* root, 
											Vector3& force, 
											Vector3& torque)
{
	RBXASSERT(world);

    float newKP = kP;
    if( world && world->getUsingPGSSolver() )
    {
        if( FFlag::PGSUsesConstraintBasedBodyMovers )
        {
            // Clamp newKP to a maximum that's reasonable (90 degrees / step)
            // newKP = std::min( newKP, 0.5f / Constants::worldDt() );
            return;
        }
        else
        {
            newKP = kP * PGSSolverSpringConstantScale;
        }
    }

	// P control system
	const Vector3 pAccel = newKP * (angularvelocity - body->getVelocity().rotational);

	lastTorque = body->getRoot()->getBranchMass() * pAccel;
	lastTorque = lastTorque.clamp(-maxTorque, maxTorque);
	
	torque = lastTorque;
}

void BodyAngularVelocity::setMaxTorque(Vector3 value)
{
	if (value != maxTorque)
	{
		maxTorque = value;

		if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
	}
}

void BodyAngularVelocity::setAngularVelocity(Vector3 value)
{
	if (value != angularvelocity)
	{
		angularvelocity = value;

		if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
			world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
	}
}

void BodyAngularVelocity::onPChanged(const Reflection::PropertyDescriptor&)
{
	if (DFFlag::PGSWakePrimitivesWithBodyMoverPropertyChanges && world && world->getUsingPGSSolver())
		world->ticklePrimitive(part.lock()->getPartPrimitive(), true);
}


// FUNCTION: PLAYER 0x00927640
// FUNCTION: STUDIO 0x0094fa00
BodyForce::BodyForce(void)
	:DescribedCreatable<BodyForce, BodyMover, sBodyForce>(sBodyForce)
	,bodyForceValue(Vector3::unitY())
{
}


void BodyForce::computeForceImpl(
								bool throttling, 
								Body* body, 
								Body* root, 
								Vector3& force, 
								Vector3& torque)
{
	force = bodyForceValue;
}

void BodyForce::setBodyForce(Vector3 value)
{
	if (value != bodyForceValue)
	{
		bodyForceValue = value;
	}
}


// FUNCTION: PLAYER 0x00927780
// FUNCTION: STUDIO 0x0094fb20
BodyThrust::BodyThrust(void)
	:DescribedCreatable<BodyThrust, BodyMover, sBodyThrust>(sBodyThrust)
	,bodyThrustValue(Vector3::unitY())
	,location(Vector3::zero())
{
}


void BodyThrust::computeForceImpl(
								bool throttling, 
								Body* body, 
								Body* root, 
								Vector3& force, 
								Vector3& torque)
{
	force = body->getCoordinateFrame().vectorToWorldSpace(bodyThrustValue);
	torque = SimBody::computeTorqueFromOffsetForce(	force, 
													root->getBranchCofmPos(),									// computing torque at this location
													body->getCoordinateFrame().pointToWorldSpace(location)	);	// world position of force application

}

void BodyThrust::setForce(Vector3 value)
{
	if (value != bodyThrustValue)
	{
		bodyThrustValue = value;
	}
}

void BodyThrust::setLocation(Vector3 value)
{
	if (value != location)
	{
		location = value;
	}
}

// Ours only (not in the 2016 file)
namespace RBX {
//- G3D::Vector3 BodyPosition::lastForce()
//- {
//- STUB(0x7f000050);
//- return G3D::Vector3();
//- }

//- G3D::Vector3 BodyPosition::getLastForce()
//- {
//- STUB(0x7f000051);
//- return G3D::Vector3();
//- }

//- G3D::Vector3 BodyVelocity::lastForce()
//- {
//- STUB(0x7f000022);
//- return G3D::Vector3();
//- }

//- G3D::Vector3 BodyVelocity::getLastForce()
//- {
//- STUB(0x7f000023);
//- return G3D::Vector3();
//- }

// STUB: PLAYER 0x00920bb0
// STUB: STUDIO 0x00948db0
//- RBX::PartInstance* Rocket::getTargetDangerous() const
//- {
//- STUB(0x948db0);
//- return NULL;
//- }

void Rocket::fire_2013()
{
	STUB(0x7f000073);
}
}

// Class registrars
RBX_REGISTER_CLASS(RBX::BodyAngularVelocity);
RBX_REGISTER_CLASS(RBX::BodyThrust);
RBX_REGISTER_CLASS(RBX::BodyForce);
RBX_REGISTER_CLASS(RBX::BodyVelocity);
RBX_REGISTER_CLASS(RBX::BodyGyro);
RBX_REGISTER_CLASS(RBX::BodyPosition);
RBX_REGISTER_CLASS(RBX::Rocket);
