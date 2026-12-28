/* App/v8datamodel/KeyframeSequence.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/KeyframeSequence.h"

namespace RBX {
	const char* const sKeyframeSequence = "KeyframeSequence";
	KeyframeSequence::KeyframeSequence() {}
}

#include "reflection/EnumConverter.h"

namespace RBX {
namespace Reflection {
template<>
EnumDesc<KeyframeSequence::Priority>::EnumDesc()
	: EnumDescriptor("AnimationPriority", typeid(KeyframeSequence::Priority))
{
	addPair(KeyframeSequence::IDLE_PRIORITY, "Idle");
	addPair(KeyframeSequence::MOVEMENT_PRIORITY, "Movement");
	addPair(KeyframeSequence::ACTION_PRIORITY, "Action");
	addPair(KeyframeSequence::CORE_PRIORITY, "Core");
}

template<>
const Type& Type::getSingleton<KeyframeSequence::Priority>()
{
	return EnumDesc<KeyframeSequence::Priority>::singleton();
}

template<> EnumRegistrar<KeyframeSequence::Priority> EnumRegistrar<KeyframeSequence::Priority>::registrar(0);
template<> TypeRegistrar<KeyframeSequence::Priority> TypeRegistrar<KeyframeSequence::Priority>::registrar(0);
} // namespace Reflection
} // namespace RBX

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<KeyframeSequence, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_getKeyframes(&KeyframeSequence::getKeyframes, "GetKeyframes", Security::None);
static Reflection::BoundFuncDesc<KeyframeSequence, void(boost::shared_ptr<RBX::Instance>)> func_addKeyframe(&KeyframeSequence::addKeyframe, "AddKeyframe", "keyframe", Security::None);
static Reflection::BoundFuncDesc<KeyframeSequence, void(boost::shared_ptr<RBX::Instance>)> func_removeKeyframe(&KeyframeSequence::removeKeyframe, "RemoveKeyframe", "keyframe", Security::None);
static Reflection::PropDescriptor<KeyframeSequence, bool> prop_Loop("Loop", "Data", &KeyframeSequence::getLoop, &KeyframeSequence::setLoop);
static Reflection::EnumPropDescriptor<KeyframeSequence, RBX::KeyframeSequence::Priority> prop_Priority("Priority", "Data", &KeyframeSequence::getPriority, &KeyframeSequence::setPriority);

boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> KeyframeSequence::getKeyframes()
{
	STUB(0x7f0000c3);
	return getChildren2();
}

void KeyframeSequence::addKeyframe(boost::shared_ptr<RBX::Instance> keyframe)
{
	if (keyframe != NULL) {
		keyframe->setParent(this);
	}
}

void KeyframeSequence::removeKeyframe(boost::shared_ptr<RBX::Instance> keyframe)
{
	if (keyframe != NULL) {
		if(keyframe->getParent() == this){
			keyframe->setParent(NULL);
		}
	}
}

// FUNCTION: PLAYER 0x008bb750
// FUNCTION: STUDIO 0x00966450
bool KeyframeSequence::getLoop() const
{
	return loop;
}

// FUNCTION: PLAYER 0x008bb770
// FUNCTION: STUDIO 0x00966470
void KeyframeSequence::setLoop(bool value)
{
	if(loop != value){
		loop = value;
		raisePropertyChanged(prop_Loop);
	}
}

RBX::KeyframeSequence::Priority KeyframeSequence::getPriority() const
{
	return priority;
}

// FUNCTION: PLAYER 0x008bb7a0
// FUNCTION: STUDIO 0x009664a0
void KeyframeSequence::setPriority(RBX::KeyframeSequence::Priority value)
{
	if(priority != value){
		priority = value;
		raisePropertyChanged(prop_Priority);
	}
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
