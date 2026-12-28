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

#include "V8DataModel/Animator.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<AnimationTrack, void(float, float, float)> desc_Play(&AnimationTrack::play, "Play", "fadeTime", 0.10000000149011612f, "weight", 1.0f, "speed", 1.0f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float)> desc_Stop(&AnimationTrack::stop, "Stop", "fadeTime", 0.10000000149011612f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float, float)> desc_AdjustWeight(&AnimationTrack::adjustWeight, "AdjustWeight", "weight", 1.0f, "fadeTime", 0.10000000149011612f, Security::None);
static Reflection::BoundFuncDesc<AnimationTrack, void(float)> desc_AdjustSpeed(&AnimationTrack::adjustSpeed, "AdjustSpeed", "speed", 1.0f, Security::None);

// STUB: PLAYER 0x009578a0
// STUB: STUDIO 0x00994990
void AnimationTrack::play(float arg1, float arg2, float arg3)
{
	STUB(0x994990);
}

// STUB: PLAYER 0x00957640
// STUB: STUDIO 0x00994730
void AnimationTrack::stop(float arg1)
{
	STUB(0x994730);
}

// STUB: PLAYER 0x00957970
// STUB: STUDIO 0x00994a60
void AnimationTrack::adjustWeight(float arg1, float arg2)
{
	STUB(0x994a60);
}

// STUB: PLAYER 0x00957a40
// STUB: STUDIO 0x00994b30
void AnimationTrack::adjustSpeed(float arg1)
{
	STUB(0x994b30);
}
}
