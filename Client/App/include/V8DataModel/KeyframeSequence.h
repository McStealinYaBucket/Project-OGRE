/* KeyframeSequence.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sKeyframeSequence;

	class KeyframeSequence
		: public DescribedCreatable<KeyframeSequence, Instance, sKeyframeSequence>
	{
	public:
		// Names and values: EnumDesc ctor STUDIO 0x00968510.
		enum Priority { IDLE_PRIORITY = 0, MOVEMENT_PRIORITY = 1, ACTION_PRIORITY = 2, CORE_PRIORITY = 1000 };
		KeyframeSequence();
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x4c];
		bool loop;	// +0xac
		char unk_ad[0x3];
		RBX::KeyframeSequence::Priority priority;	// +0xb0

	public:
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getKeyframes();
		void addKeyframe(boost::shared_ptr<RBX::Instance> arg1);
		void removeKeyframe(boost::shared_ptr<RBX::Instance> arg1);
		bool getLoop() const;
		void setLoop(bool value);
		RBX::KeyframeSequence::Priority getPriority() const;
		void setPriority(RBX::KeyframeSequence::Priority value);
	};

} // namespace RBX
