/* AnimationTrack.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/AnimationTrack.h"
#include "V8DataModel/Animator.h"
#include "V8DataModel/AnimationTrackState.h"
#include "v8datamodel/Animation.h"
#include "V8DataModel/Workspace.h"
#include "decomp.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::EventDesc<AnimationTrack, void(std::string)> event_KeyframeReached(&AnimationTrack::keyframeReachedSignal, "KeyframeReached", "keyframeName", Security::None);
static Reflection::EventDesc<AnimationTrack, void()> event_Stopped(&AnimationTrack::stoppedSignal, "Stopped", Security::None);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<AnimationTrack, void(float, float, float)> desc_Play(&AnimationTrack::play, "Play", "fadeTime", 0.10000000149011612f, "weight", 1.0f, "speed", 1.0f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float)> desc_Stop(&AnimationTrack::stop, "Stop", "fadeTime", 0.10000000149011612f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float, float)> desc_AdjustWeight(&AnimationTrack::adjustWeight, "AdjustWeight", "weight", 1.0f, "fadeTime", 0.10000000149011612f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float)> desc_AdjustSpeed(&AnimationTrack::adjustSpeed, "AdjustSpeed", "speed", 1.0f, Security::None);
}

namespace RBX {

namespace Reflection
{
	template<>
	const Type& Type::getSingleton<shared_ptr<AnimationTrack> >()
	{
		static TType<shared_ptr<AnimationTrack> > type("AnimationTrack");
		return type;
	}
}

const char* const sAnimationTrack = "AnimationTrack";






////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//
// FRONTEND AND BACKEND

AnimationTrack::AnimationTrack(shared_ptr<AnimationTrackState> animationTrackState, weak_ptr<Animator> animator, shared_ptr<Animation> anim) 
: DescribedNonCreatable<AnimationTrack, Instance, sAnimationTrack>()
, animationTrackState(animationTrackState)
, animator(animator)
, animation(anim)
{
	setName(sAnimationTrack);

	keyframeReachedConnection = animationTrackState->keyframeReachedSignal.connect(boost::bind(&AnimationTrack::forwardKeyframeReached, this, _1));
	stoppedConnection = animationTrackState->stoppedSignal.connect(boost::bind(&AnimationTrack::forwardStopped, this));

	lockParent();
}
AnimationTrack::~AnimationTrack()
{
	if(keyframeReachedConnection.connected())
		keyframeReachedConnection.disconnect();

	if(stoppedConnection.connected())
		stoppedConnection.disconnect();
}

Animation* AnimationTrack::getAnimation() const
{
	return animation.get();
}

float AnimationTrack::getLength() const
{
	return animationTrackState->getDuration();
}

bool AnimationTrack::getIsPlaying() const
{
	return animationTrackState->getIsPlaying();
}

KeyframeSequence::Priority AnimationTrack::getPriority() const
{
	return animationTrackState->getPriority();
}

void AnimationTrack::setPriority(KeyframeSequence::Priority priority)
{
	animationTrackState->setPriority(priority);
}

void AnimationTrack::forwardKeyframeReached(std::string keyFrame)
{
	keyframeReachedSignal(keyFrame);
}

void AnimationTrack::forwardStopped()
{
	stoppedSignal();
}

// STUB: PLAYER 0x009578a0
// STUB: STUDIO 0x00994990
void AnimationTrack::play(float fadeTime, float weight, float speed)
{
    localPlay(fadeTime, weight, speed);

    if(shared_ptr<Animator> safeAnimator = animator.lock())
    {
		shared_ptr<Instance> me = shared_from<Instance>(this);
        safeAnimator->replicateAnimationPlay(animation->getAssetId(), fadeTime, weight, speed, me);
    }
}

void AnimationTrack::localPlay(float fadeTime, float weight, float speed)
{
    if(shared_ptr<Animator> safeAnimator = animator.lock()){
        safeAnimator->reloadAnimation(animationTrackState);
        animationTrackState->play(fadeTime, weight, speed);
    }
}

// STUB: PLAYER 0x00957640
// STUB: STUDIO 0x00994730
void AnimationTrack::stop(float fadeTime)
{
	localStop(fadeTime);

    if(shared_ptr<Animator> safeAnimator = animator.lock())
    {
        safeAnimator->replicateAnimationStop(animation->getAssetId(), fadeTime);
    }
}

void AnimationTrack::localStop(float fadeTime)
{
    animationTrackState->stop(fadeTime);
}

// FUNCTION: PLAYER 0x00957970
// FUNCTION: STUDIO 0x00994a60
void AnimationTrack::adjustWeight(float weight, float fadeTime)
{
	if(shared_ptr<Animator> safeAnimator = animator.lock()){
		safeAnimator->reloadAnimation(animationTrackState);
		animationTrackState->adjustWeight(weight, fadeTime);
	}
}
// STUB: PLAYER 0x00957a40
// STUB: STUDIO 0x00994b30
void AnimationTrack::adjustSpeed(float speed)
{
	double oldSpeed = animationTrackState->getSpeed();
	localAdjustSpeed(speed);

	if (oldSpeed != animationTrackState->getSpeed())
	{
		if(shared_ptr<Animator> safeAnimator = animator.lock())
		{
			safeAnimator->replicateAnimationSpeed(animation->getAssetId(), speed);
		}
	}
}

void AnimationTrack::localAdjustSpeed(float speed)
{
	if(shared_ptr<Animator> safeAnimator = animator.lock())
	{
		safeAnimator->reloadAnimation(animationTrackState);
		animationTrackState->adjustSpeed(speed);
	}
}

const std::string AnimationTrack::getAnimationName() const
{
    if (animation)
    {
        return animation->getName();
    }
    else
    {
        return "";
    }
}

double AnimationTrack::getGameTime() const
{
	shared_ptr<Animator> safeAnimator = animator.lock();
	if (safeAnimator)
	{
		return safeAnimator->getGameTime();
	}
	else
	{
		return 0.0f;
	}
}

double AnimationTrack::getTimePosition() const
{
	return animationTrackState->getDurationClampedKeyframeTime(animationTrackState->getKeyframeAtTime(getGameTime()));
}

void AnimationTrack::setTimePosition(double timePosition)
{
	STUB(0x7d000057);
}

void AnimationTrack::localSetTimePosition(double timePosition)
{
	double clampedKeyframeTime = animationTrackState->getDurationClampedKeyframeTime(timePosition);
	animationTrackState->setKeyframeAtTime(getGameTime(), clampedKeyframeTime);
	animationTrackState->resetKeyframeReachedDetection(clampedKeyframeTime);
}

double AnimationTrack::getTimeOfKeyframe(std::string keyframeName)
{
	const KeyframeSequence* kfs = animationTrackState->getKeyframeSequence();
	for (unsigned int index = 0; index < kfs->numChildren(); index++)
	{
		if (kfs->getChild(index)->getName() == keyframeName)
		{
			const Keyframe* keyframe = Instance::fastDynamicCast<const Keyframe>(kfs->getChild(index));
			RBXASSERT(keyframe);
			return keyframe->getTime();
		}
	}
	throw RBX::runtime_error("Could not find a keyframe by that name!");
}

}
