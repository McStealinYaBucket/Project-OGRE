/* App/v8datamodel/Animator.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/Animator.h"

namespace RBX {
	const char* const sAnimator = "Animator";
	Animator::Animator() {}
}

#include "V8DataModel/Animation.h"
#include "V8DataModel/AnimationTrack.h"
#include "V8DataModel/AnimationTrackState.h"
#include "V8DataModel/KeyframeSequence.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Animator, boost::shared_ptr<RBX::Instance>(boost::shared_ptr<RBX::Instance>)> desc_LoadAnimation(&Animator::loadAnimation, "LoadAnimation", "animation", Security::None);

// STUB: PLAYER 0x008c5da0
// STUB: STUDIO 0x0099bcd0
boost::shared_ptr<RBX::Instance> Animator::loadAnimation(boost::shared_ptr<RBX::Instance> arg1)
{
	STUB(0x99bcd0);
	return boost::shared_ptr<RBX::Instance>();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

// FUNCTION: PLAYER 0x008c5a00
// FUNCTION: STUDIO 0x0099b930
bool Animator::askAddChild(const Instance* instance) const
{

	return Instance::fastDynamicCast<AnimationTrackState>(instance)  != NULL;
}
}
