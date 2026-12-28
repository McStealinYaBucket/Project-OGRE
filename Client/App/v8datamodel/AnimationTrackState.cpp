/* App/v8datamodel/AnimationTrackState.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/AnimationTrackState.h"

namespace RBX {
	const char* const sAnimationTrackState = "AnimationTrackState";
	AnimationTrackState::AnimationTrackState() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::RemoteEventDesc<AnimationTrackState, void (float, float, float, float)> event_PlayAnimation(&AnimationTrackState::playAnimationSignal, "PlayAnimation", "gameTime", "fadeTime", "weight", "speed", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<AnimationTrackState, void (float, float)> event_StopAnimation(&AnimationTrackState::stopAnimationSignal, "StopAnimation", "gameTime", "fadeTime", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<AnimationTrackState, void (float, float, float)> event_AdjustAnimation(&AnimationTrackState::adjustAnimationSignal, "AdjustAnimation", "gameTime", "weight", "fadeTime", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<AnimationTrackState, void (float, float)> event_AdjustAnimation_(&AnimationTrackState::adjustAnimation_Signal, "AdjustAnimation", "gameTime", "speed", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);
static Reflection::RemoteEventDesc<AnimationTrackState, void (std::string)> event_KeyframeReached(&AnimationTrackState::keyframeReachedSignal, "KeyframeReached", "keyframeName", Security::None, (Reflection::RemoteEventCommon::Functionality)1, (Reflection::RemoteEventCommon::Behavior)0);

}
