/* MotorJoint.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
 /* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "V8World/MotorJoint.h"
#include "V8World/Primitive.h"
#include "V8World/Assembly.h"
#include "V8World/World.h"
#include "V8Kernel/Body.h"
#include "V8Kernel/Link.h"

#include "boost/functional/hash/hash.hpp"
namespace RBX {
MotorJoint::MotorJoint()
: maxVelocity(0.0f)
, desiredAngle(0.0f)
, currentAngle(0.0f)
, link(new RevoluteLink())
, poseAngleDelta(0.0f)
, poseMaskWeight(1.0f)
, poseFreshness(0)
{}
// STUB: PLAYER 0x0095f8a0
// STUB: STUDIO 0x009c2a60
MotorJoint::~MotorJoint()
{
	delete link;
}
// TODO: Big hack
// In a reverse polarity situation, where the joint polarity (set by P0, P1)
// is different than the assembly polarity, for now use the JOINT polarity
// to make kinematic adjustments.
// In the case where polarity == -1, we must move the ROOT body to make this adjustment.
// Only do this if the root is not anchored.
//
// FUNCTION: PLAYER 0x0095f330
// FUNCTION: STUDIO 0x009c24f0
int MotorJoint::getParentId() const
{
	const Body* b0 = getConstPrimitive(0)->getConstBody();
	const Body* b1 = getConstPrimitive(1)->getConstBody();
	int parentId = (b1->getConstParent() == b0) ? 0 : 1;
	RBXASSERT((parentId == 0) || (b0->getConstParent() == b1));

	return parentId;
}
// STUB: PLAYER 0x0095f180
// STUB: STUDIO 0x009c2340
void MotorJoint::setJointAngle(float value)
{
	RBXASSERT(link);
	
	link->setJointAngle(value);	// Parent id == 0: value
}


// FUNCTION: PLAYER 0x0095f3a0
// FUNCTION: STUDIO 0x009c2560
Link* MotorJoint::resetLink()
{
	int parentId = getParentId();
	int childId = (parentId == 1) ? 0 : 1;

	link->reset(	getJointCoord(parentId),
					getJointCoord(childId)	);

	// 	link->setJointAngle(currentAngle);
	setJointAngle(currentAngle);

	return link;
}

// FUNCTION: PLAYER 0x0095f3f0
// FUNCTION: STUDIO 0x009c25b0
bool MotorJoint::stepUi(double distributedGameTime)
{
	float maxVel = fabs(maxVelocity);

	float delta = (desiredAngle - currentAngle);

	float scriptedAngle;

	if (fabs(delta) < maxVel) {
		scriptedAngle = desiredAngle;
	}
	else if (delta > 0.0f) {
		scriptedAngle = currentAngle + maxVel;
	}
	else {
		scriptedAngle = currentAngle - maxVel;
	}

	if(poseFreshness > 0) 
	{
		poseFreshness--;
	}
	else if (poseMaskWeight < 1.0f || poseAngleDelta > 0) // pose expired, fade back to normal.
	{
		poseMaskWeight = std::min(1.0f, poseMaskWeight+ (1.0f/poseDuration));
		poseAngleDelta = std::max(0.0f, poseAngleDelta * (1.0f - (1.0f / poseDuration)) - 0.01f);
	}

	return setCurrentAngle(scriptedAngle * poseMaskWeight + poseAngleDelta);
}

CoordinateFrame MotorJoint::getMeInOther(Primitive* me)
{
	STUB(0x7d000035);
	return CoordinateFrame();
}


// FUNCTION: PLAYER 0x0095f2b0
// FUNCTION: STUDIO 0x009c2470
bool MotorJoint::setCurrentAngle(float value)
{
	if (currentAngle != value) {
		currentAngle = value;

		if (World* world = this->findWorld()) {
			setJointAngle(value);

			world->ticklePrimitive(getPrimitive(0), true);
			world->ticklePrimitive(getPrimitive(1), true);
		}
		return true;
	}
	return false;
}

void MotorJoint::applyPose(float poseAngle, float poseWeight, float maskWeight)
{
	// here we are essentially pre-lerping the pose inflence to the joint.
	poseAngleDelta = poseAngle * poseWeight;
	poseMaskWeight = maskWeight;
	poseFreshness = MotorJoint::poseDuration;
}

size_t MotorJoint::hashCode() const
{
	STUB(0x7d000034);
	return size_t();
}

// FUNCTION: PLAYER 0x0095f220
// FUNCTION: STUDIO 0x009c23e0
bool MotorJoint::isAligned()
{
	CoordinateFrame baseWorld = getJointWorldCoord(0);
	CoordinateFrame rotorWorld = getJointWorldCoord(1);

	return	(	Math::fuzzyEq(baseWorld.translation, rotorWorld.translation)
			&&	Math::fuzzyEq(baseWorld.rotation.column(2), rotorWorld.rotation.column(2))	);
}	


} // namespace
