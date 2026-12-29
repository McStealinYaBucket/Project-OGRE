/* Animation.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/ContentIdProperty.h"
#include "V8DataModel/Animation.h"
#include "V8DataModel/KeyframeSequenceProvider.h"
#include "V8DataModel/AnimationTrackState.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/JointInstance.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}

namespace RBX {

const char* const sAnimation = "Animation";

static const Reflection::PropDescriptor<Animation, AnimationId> prop_AnimationId("AnimationId", category_Data, &Animation::getAssetId, &Animation::setAssetId);

// FUNCTION: PLAYER 0x0081ef20
//const Reflection::PropDescriptor<Animation, bool> prop_Loop("Loop", category_Data, &Animation::getLoop, &Animation::setLoop);
//const Reflection::EnumPropDescriptor<Animation, Animation::Priority> prop_Priority("Priority", category_Data, &Animation::getPriority, &Animation::setPriority);

  ////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//
// FRONTEND AND BACKEND

Animation::Animation() 
: DescribedCreatable<Animation, Instance, sAnimation>()
{
	setName(sAnimation);
}

// FUNCTION: PLAYER 0x0081e6d0
// FUNCTION: STUDIO 0x007fa340
bool Animation::isEmbeddedAsset() const
{
	return !assetId.isHttp() && !assetId.isAsset();
}

shared_ptr<const KeyframeSequence> Animation::getKeyframeSequence() const
{
	return getKeyframeSequence(this);
}

shared_ptr<const KeyframeSequence> Animation::getKeyframeSequence(const Instance* context) const
{
	if(assetId.isNull()){
		return shared_ptr<KeyframeSequence>();
	}

	if(KeyframeSequenceProvider* keyframeSequenceProvider = ServiceProvider::create<KeyframeSequenceProvider>(context)){
		return keyframeSequenceProvider->getKeyframeSequence(assetId, this);
	}
	return shared_ptr<KeyframeSequence>();
}

void Animation::setAssetId(AnimationId value)
{
	if (assetId != value)
	{
		assetId = value;
		raisePropertyChanged(prop_AnimationId);
	}
}

} // RBX
