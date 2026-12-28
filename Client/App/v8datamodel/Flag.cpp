/* Flag.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Flag.h"
#include "V8DataModel/FlagStand.h"
#include "V8DataModel/Workspace.h"
#include "V8Tree/Instance.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include "FastLog.h"
LOGGROUP(TouchedSignal)
#include "Humanoid/Humanoid.h"
#include "V8World/Primitive.h"
#include "V8World/RigidJoint.h"
#include "V8DataModel/RunService.h"
#include "V8DataModel/TimerService.h"
#include "Util/BrickColor.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<Flag, RBX::BrickColor> prop_Color("TeamColor", "Data", &Flag::getTeamColor, &Flag::setTeamColor);
}

namespace RBX {

using namespace RBX::Network;

const char* const sFlag = "Flag";


// STUB: PLAYER 0x008da910
// STUB: STUDIO 0x009466d0
////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//
// FRONTEND AND BACKEND

Flag::Flag() 
: DescribedCreatable<Flag, Tool, sFlag>(),
	flagTouched(FLog::TouchedSignal)
{
	setName(sFlag);
}


Flag::~Flag()
{
}


// FUNCTION: PLAYER 0x008d99c0
// FUNCTION: STUDIO 0x009456e0
RBX::BrickColor Flag::getTeamColor() const
{
	return teamColor;
}

// STUB: PLAYER 0x008d99d0
// STUB: STUDIO 0x009456f0
void Flag::setTeamColor(BrickColor color) 
{
	this->teamColor = color;
	raisePropertyChanged(prop_Color);
}

// STUB: PLAYER 0x008da700
// STUB: STUDIO 0x009464e0
void Flag::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if (oldProvider == NULL) {
		if (Network::Players::backendProcessing(this)) {
			if (PartInstance *part = this->getHandle()) {
				flagTouched = part->onDemandWrite()->touchedSignal.connect(boost::bind(&Flag::onEvent_flagTouched, this, _1));
				FASTLOG3(FLog::TouchedSignal, "Connecting Flag to touched signal, instance: %p, part: %p, part signal: %p", 
					this, part, &(part->onDemandWrite()->touchedSignal));
			}
		}
	}

	Super::onServiceProvider(oldProvider, newProvider);

	if (newProvider == NULL) {
		flagTouched.disconnect();
	}
}


// FUNCTION: PLAYER 0x008d99f0
// FUNCTION: STUDIO 0x00945710
bool Flag::canBePickedUpByPlayer(Player *p)
{
	if (p->getNeutral()) return false; // neutral players can't interfere

	if (p->getTeamColor() == this->getTeamColor()) return false;

	return true;
}


void Flag::onEvent_flagTouched(shared_ptr<Instance> other)
{
	STUB(0x7d000091);
}

FlagStand *Flag::getJoinedStand()
{
	if (PartInstance* handle = this->getHandle())
	{
		Primitive *handlePrim = handle->getPartPrimitive();
		RigidJoint *r = handlePrim->getFirstRigid();
		while(r != NULL)
		{
			PartInstance *p = PartInstance::fromPrimitive(r->otherPrimitive(handlePrim));
			FlagStand *fs = Instance::fastDynamicCast<FlagStand>(p); // ASSUME: A part's parent will be the flag, if this is a flag.
			if (fs) return fs;
			r = handlePrim->getNextRigid(r);
		}
	}
	return NULL;
}


} // namespace
