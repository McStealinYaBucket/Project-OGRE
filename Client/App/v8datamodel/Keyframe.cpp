/* Keyframe.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/KeyframeSequence.h"
#include "V8DataModel/Keyframe.h"
#include "V8DataModel/Workspace.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<Keyframe, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_getPoses(&Keyframe::getPoses, "GetPoses", Security::None);
static Reflection::BoundFuncDesc<Keyframe, void(boost::shared_ptr<RBX::Instance>)> func_addPose(&Keyframe::addPose, "AddPose", "pose", Security::None);
static Reflection::BoundFuncDesc<Keyframe, void(boost::shared_ptr<RBX::Instance>)> func_removePose(&Keyframe::removePose, "RemovePose", "pose", Security::None);
static Reflection::PropDescriptor<Keyframe, float> prop_Time("Time", "Data", &Keyframe::getTime, &Keyframe::setTime);
}

namespace RBX {

const char* const sKeyframe = "Keyframe";



// FUNCTION: PLAYER 0x008bb680
// FUNCTION: STUDIO 0x009662d0
Keyframe::Keyframe()
	: time(0.0f)
{
	setName(sKeyframe);
}

shared_ptr<const Instances> Keyframe::getPoses()
{
	return getChildren2();
}
void Keyframe::addPose(shared_ptr<Instance> pose)
{
	if (pose != NULL) {
		pose->setParent(this);
	}
}
void Keyframe::removePose(shared_ptr<Instance> pose)
{
	if (pose != NULL) {
		if(pose->getParent() == this){
			pose->setParent(NULL);
		}
	}
}
// FUNCTION: PLAYER 0x008bb510
// FUNCTION: STUDIO 0x00966090
void Keyframe::setTime(float value)
{
	if(time != value){
		time = value;
		raisePropertyChanged(prop_Time);
		invalidate();
	}
}

void Keyframe::invalidate()
{
	KeyframeSequence* keyframeSequence = Instance::fastDynamicCast<KeyframeSequence>(getParent());
	if(keyframeSequence)
	{
		keyframeSequence->invalidateCache();
	}
}

// STUB: PLAYER 0x008bb350
// STUB: STUDIO 0x00965ed0
void Keyframe::verifySetAncestor(const Instance* const newParent, const Instance* const instanceGettingNewParent) const
{
	Super::verifySetAncestor(newParent, instanceGettingNewParent);
}

}

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x008baf70
// FUNCTION: STUDIO 0x00965b40
//- float Keyframe::getTime() const
//- {
//- STUB(0x7d0000d9);
//- }
}
