/* App/v8datamodel/AnimationTrackState.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/AnimationTrackState.h"

namespace RBX {
	const char* const sAnimationTrackState = "AnimationTrackState";
	AnimationTrackState::AnimationTrackState() {}

AnimationTrackState::~AnimationTrackState()
{
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::RemoteEventDesc<AnimationTrackState, void (float, float, float, float)> event_play(&AnimationTrackState::internalPlaySignal, "PlayAnimation", "gameTime", "fadeTime", "weight", "speed", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<AnimationTrackState, void (float, float)> event_stop(&AnimationTrackState::internalStopSignal, "StopAnimation", "gameTime", "fadeTime", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<AnimationTrackState, void (float, float, float)> event_adjustSpeed2(&AnimationTrackState::internalAdjustSpeedSignal, "AdjustAnimation", "gameTime", "weight", "fadeTime", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<AnimationTrackState, void (float, float)> event_adjustSpeed(&AnimationTrackState::adjustAnimation_Signal, "AdjustAnimation", "gameTime", "speed", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<AnimationTrackState, void (std::string)> event_Keyframe(&AnimationTrackState::keyframeReachedSignal, "KeyframeReached", "keyframeName", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);

}
