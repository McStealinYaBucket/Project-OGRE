/* App/v8datamodel/AnimationTrack.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/AnimationTrack.h"

namespace RBX {
	const char* const sAnimationTrack = "AnimationTrack";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<AnimationTrack, void(float, float, float)> func_Play(&AnimationTrack::play, "Play", "fadeTime", 0.10000000149011612f, "weight", 1.0f, "speed", 1.0f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float)> func_Stop(&AnimationTrack::stop, "Stop", "fadeTime", 0.10000000149011612f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float, float)> func_AdjustWeight(&AnimationTrack::adjustWeight, "AdjustWeight", "weight", 1.0f, "fadeTime", 0.10000000149011612f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float)> func_AdjustSpeed(&AnimationTrack::adjustSpeed, "AdjustSpeed", "speed", 1.0f, Security::None);

// STUB: STUDIO 0x00994990
void AnimationTrack::play(float arg1, float arg2, float arg3)
{
}

// STUB: STUDIO 0x00994730
void AnimationTrack::stop(float arg1)
{
}

// STUB: STUDIO 0x00994a60
void AnimationTrack::adjustWeight(float arg1, float arg2)
{
}

// STUB: STUDIO 0x00994b30
void AnimationTrack::adjustSpeed(float arg1)
{
}
}
