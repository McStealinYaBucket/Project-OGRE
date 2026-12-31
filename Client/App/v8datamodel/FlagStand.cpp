/* FlagStand.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/FlagStand.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include "V8DataModel/Team.h"
#include "Humanoid/Humanoid.h"
#include "V8DataModel/PartInstance.h"
#include "FastLog.h"
LOGGROUP(ISteppedLifetime)
#include "FastLog.h"
LOGGROUP(TouchedSignal)
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/Flag.h"
#include "V8DataModel/Workspace.h"
#include "V8World/Primitive.h"
#include "V8World/Joint.h"
#include "V8World/RigidJoint.h"
#include "Util/BrickColor.h"
#include "V8Tree/Instance.h"
#include "V8DataModel/FlagStandService.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<FlagStand, RBX::BrickColor> prop_Color("TeamColor", "Data", &FlagStand::getTeamColor, &FlagStand::setTeamColor);
static Reflection::EventDesc<FlagStand, void (boost::shared_ptr<RBX::Instance>)> event_FlagCaptured(&FlagStand::flagCapturedSignal, "FlagCaptured", "player", Security::None);
}

namespace RBX {

using namespace RBX::Network;

const char* const sFlagStand = "FlagStand";



// STUB: PLAYER 0x00920100
// STUB: STUDIO 0x009479b0
FlagStand::FlagStand() :
	standTouched(FLog::TouchedSignal)
{
	setName(sFlagStand);
}

// FUNCTION: PLAYER 0x0091efb0
// FUNCTION: STUDIO 0x00946820
BrickColor FlagStand::getTeamColor() const { return teamColor; }
// FUNCTION: PLAYER 0x0091efc0
// FUNCTION: STUDIO 0x00946830
void FlagStand::setTeamColor(BrickColor color) {
	this->teamColor = color;
	raisePropertyChanged(prop_Color);
}

// STUB: PLAYER 0x009206f0
// STUB: STUDIO 0x00947fa0
void FlagStand::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	// either entering or leaving the world
	if(oldProvider == NULL) {
		if (Network::Players::backendProcessing(this)) {
			FlagStandService *fss = ServiceProvider::create<FlagStandService>(newProvider);
			fss->RegisterFlagStand(this);
			standTouched = this->onDemandWrite()->touchedSignal.connect(boost::bind(&FlagStand::onEvent_standTouched, this, _1));
			FASTLOG2(FLog::TouchedSignal, "Connecting Flagstand to touched signal, instance: %p, part signal: %p", 
				this, &onDemandRead()->touchedSignal);
		}
	}

	Super::onServiceProvider(oldProvider, newProvider);




























	if(newProvider == NULL) {
		if (Network::Players::backendProcessing(this)) {
			FlagStandService *fss = ServiceProvider::create<FlagStandService>(oldProvider);
			fss->UnregisterFlagStand(this);
			standTouched.disconnect();
		}
	}
}
// Note - using onStepped means this will only happen/function while running, not while editing
void FlagStand::onStepped()
{
	// If we have a joined flag, then reset the watching flag and clone it;
	if (Flag* joinedFlag = getJoinedFlag()) {
		if (watchingFlag.get() != joinedFlag) {
			watchingFlag = shared_from<Flag>(joinedFlag);
			clonedReplacementFlag = shared_polymorphic_downcast<Flag>(joinedFlag->clone(EngineCreator));	// clone flag + handle etc.
		}
	}
	// If we don't have a flag, check to see if we have lost a watching flag and still have a cloned flag - if so attach it.
	else if (watchingFlag.get()) {
		if (watchingFlag->getJoinedStand()) {		// joined somewhere else - I no longer watch
			watchingFlag.reset();
			clonedReplacementFlag.reset();
		}
		else if (!watchingFlag->getParent())  {		// destroyed or deleted while game running
			watchingFlag.reset();
			FlagStandService *fss = ServiceProvider::create<FlagStandService>(this);
			fss->affixFlagToRandomEmptyStand(clonedReplacementFlag.get());
			clonedReplacementFlag.reset();
		}
	}
}
void FlagStand::onEvent_standTouched(shared_ptr<Instance> other)
{
	STUB(0x7d000093);
}
// STUB: PLAYER 0x0091fbd0
// STUB: STUDIO 0x00947520
void FlagStand::affixFlag(Flag *flag) 
{
	STUB(0x7d000012);
}
// FUNCTION: PLAYER 0x0091f730
// FUNCTION: STUDIO 0x00947080
Flag *FlagStand::getJoinedFlag()
{
	RBXASSERT(Network::Players::backendProcessing(this));

	// Return true iff the flag stand prim is directly jointed to an object of type Flag
	Primitive *stand_prim = this->getPartPrimitive();
	RigidJoint *r = stand_prim->getFirstRigid();
	while(r != NULL)
	{
		PartInstance *p = PartInstance::fromPrimitive(r->otherPrimitive(stand_prim));
		Flag *f = Instance::fastDynamicCast<Flag>(p->getParent()); // ASSUME: A part's parent will be the flag, if this is a flag.
		if (f) return f;
		r = stand_prim->getNextRigid(r);
	}

	return NULL;
}



//////////////////////////////////////////////////////////////////////////////////////////////////////

const char *const sFlagStandService = "FlagStandService";

// STUB: PLAYER 0x0091f7f0
// STUB: STUDIO 0x00947140
FlagStandService::FlagStandService()
{
	setName(sFlagStandService);
	Instance::propArchivable.setValue(this, false); // archivable(false) in cstor def. doesn't work for this.
	FASTLOG1(FLog::ISteppedLifetime, "FlagStandService created - %p", this);
}

// STUB: PLAYER 0x0091f3a0
// STUB: STUDIO 0x00946cf0
FlagStandService::~FlagStandService() 
{
	FASTLOG1(FLog::ISteppedLifetime, "FlagStandService destroyed - %p", this);
}

void FlagStandService::onStepped(const Stepped& event)
{
	std::list<FlagStand *>::iterator iter;
	for(iter = flagStands.begin(); iter != flagStands.end(); iter++)
	{
		(*iter)->onStepped();
	}
}

void FlagStandService::RegisterFlagStand(FlagStand *fs)
{
	flagStands.push_back(fs);
}

void FlagStandService::UnregisterFlagStand(FlagStand *fs)
{
	flagStands.remove(fs);
}

void FlagStandService::affixFlagToRandomEmptyStand(Flag* flag)
{
	if (FlagStand *stand = findRandomEmptyStandForFlag(flag)) {
		stand->affixFlag(flag);
	}
}


FlagStand *FlagStandService::findRandomEmptyStandForFlag(Flag *f)
{
	// Pick a random flag stand of the same color as the flag
	// Check to make sure that stand is not occupied.
	
	if (flagStands.empty()) return NULL;
	
	std::vector<FlagStand *> possibleLocations;
	std::list<FlagStand *>::iterator iter;
	
	for(iter = flagStands.begin(); iter != flagStands.end(); iter++)
	{
		FlagStand* flagStand = *iter;

		if (	(flagStand->getTeamColor() == f->getTeamColor()) 
			&&	!flagStand->getJoinedFlag()	)
		{
			possibleLocations.push_back(*iter);
		}
	}
	
	if (possibleLocations.empty()) return NULL; // no possible locations, return default

	int i = rand() % possibleLocations.size();

	return possibleLocations[i];
}

FlagStand *FlagStandService::FindStandWithFlag(Flag *f)
{
	// Determines if the given flag is in any flag stand
	if (flagStands.empty()) return NULL;

	std::list<FlagStand *>::iterator iter;
	
	for(iter = flagStands.begin(); iter != flagStands.end(); iter++)
	{
		if ((*iter)->getJoinedFlag() == f)
		{
			return *iter;
		}
	}
	
	return NULL;
}


} // namespace
