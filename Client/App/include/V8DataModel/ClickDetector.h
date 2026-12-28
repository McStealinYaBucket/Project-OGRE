/* V8DataModel/ClickDetector.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<ClickDetector, Instance>;
     sClickDetector = "ClickDetector" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ClickDetector.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sClickDetector;

	class ClickDetector
		: public DescribedCreatable<ClickDetector, Instance, sClickDetector>
	{
	public:
		ClickDetector();
		~ClickDetector();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x1c];
		float maxActivationDistance;	// +0x7c
		char unk_80[0x8];
		rbx::remote_signal<void (boost::shared_ptr<RBX::Instance>)> mouseClickSignal;	// +0x88
		char unk_8c[0x4];
		rbx::remote_signal<void (boost::shared_ptr<RBX::Instance>)> mouseHoverSignal;	// +0x90
		char unk_94[0x4];
		rbx::remote_signal<void (boost::shared_ptr<RBX::Instance>)> mouseHoverLeaveSignal;	// +0x98
		char unk_9c[0x4];
	};

} // namespace RBX
