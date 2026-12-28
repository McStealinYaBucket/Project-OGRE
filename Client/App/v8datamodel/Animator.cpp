/* App/v8datamodel/Animator.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/Animator.h"

namespace RBX {
	const char* const sAnimator = "Animator";
	Animator::Animator() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Animator, boost::shared_ptr<RBX::Instance>(boost::shared_ptr<RBX::Instance>)> func_LoadAnimation(&Animator::loadAnimation, "LoadAnimation", "animation", Security::None);

// STUB: STUDIO 0x0099bcd0
boost::shared_ptr<RBX::Instance> Animator::loadAnimation(boost::shared_ptr<RBX::Instance> arg1)
{
	return boost::shared_ptr<RBX::Instance>();
}
}
