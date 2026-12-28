/* AnimationTrackState.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sAnimationTrackState;

	class AnimationTrackState
		: public DescribedNonCreatable<AnimationTrackState, Instance, sAnimationTrackState>
	{
	public:
		AnimationTrackState();
		~AnimationTrackState();
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x50];
		rbx::remote_signal<void (float, float, float, float)> internalPlaySignal;	// +0xb0
		char unk_b4[0x4];
		rbx::remote_signal<void (float, float)> internalStopSignal;	// +0xb8
		char unk_bc[0x4];
		rbx::remote_signal<void (float, float, float)> internalAdjustSpeedSignal;	// +0xc0
		char unk_c4[0x4];
		rbx::remote_signal<void (float, float)> adjustAnimation_Signal;	// +0xc8
		char unk_cc[0x4];
		rbx::remote_signal<void (std::string)> keyframeReachedSignal;	// +0xd0
	};

} // namespace RBX
