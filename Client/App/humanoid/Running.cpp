/* Running.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "Humanoid/Running.h"
#include "Humanoid/Humanoid.h"

DYNAMIC_FASTFLAG(EnableClimbingDirection)


namespace RBX {
namespace HUMAN {

const char* const sRunning =		"Running";
const char* const sRunningSlave =	"RunningSlave";
const char* const sLanded =			"Landed";
const char* const sClimbing =		"Climbing";

Running::Running(Humanoid* humanoid, StateType priorState) : Named<RunningBase, sRunning>(humanoid, priorState)
{
}

void Running::fireEvents()
{
	Super::fireEvents();

	fireMovementSignal(getHumanoid()->runningSignal, getRelativeMovementVelocity().xz().length() );
}

// STUB: PLAYER 0x00992850
// STUB: STUDIO 0x00a53190
void Running::onComputeForceImpl()
{
	const Humanoid* humanoid = getHumanoidConst();

	if (humanoid->getTouchedHard())
		return;

	float criteria = humanoid->getRagdollCriteria() * 6000.0f;

	if ((lastForce.squaredMagnitude() > criteria * criteria || lastTorque.squaredMagnitude() > criteria * criteria)
		&& computeHitByHighImpactObject())
	{
		const_cast<Humanoid*>(humanoid)->setTouchedHard(true);
		return;
	}

	RunningBase::onComputeForceImpl();
}

RunningSlave::RunningSlave(Humanoid* humanoid, StateType priorState) : Named<Running, sRunningSlave>(humanoid, priorState)
{
}

// FUNCTION: PLAYER 0x00992a90
// FUNCTION: STUDIO 0x00a533c0
Landed::Landed(Humanoid* humanoid, StateType priorState)
	: Named<RunningBase, sLanded>(humanoid, priorState, 7500.0f, 50.0f)
{
	setTimer(0.05f);			// time until finished landing after last jump
}

// STUB: PLAYER 0x00992910
// STUB: STUDIO 0x00a53250
void Climbing::fireEvents()
{
	Super::fireEvents();
	{
		fireMovementSignal(getHumanoid()->climbingSignal, std::abs(getRelativeMovementVelocity().y));
	}
}


} // namespace HUMAN
} // namespace RBX
