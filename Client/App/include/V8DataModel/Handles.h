/* V8DataModel/Handles.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Handles, HandlesBase> 0x3E48C8;
     sHandles = "Handles".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Handles.h */

#pragma once

#include "V8DataModel/HandlesBase.h"
#include "Util/Faces.h"

namespace RBX {

	extern const char* const sHandles;

	class Handles
		: public DescribedCreatable<Handles, HandlesBase, sHandles>
	{
	public:
		enum VisualStyle
		{
			RESIZE_HANDLES = 0,
			MOVEMENT_HANDLES = 1,
		};

		Handles() {}
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_88[0x18];
		rbx::remote_signal<void (RBX::NormalId)> mouseEnterSignal;	// +0xa0
		char unk_a4[0x4];
		rbx::remote_signal<void (RBX::NormalId)> mouseLeaveSignal;	// +0xa8
		char unk_ac[0x4];
		rbx::remote_signal<void (RBX::NormalId, float)> mouseDragSignal;	// +0xb0
		char unk_b4[0x4];
		rbx::remote_signal<void (RBX::NormalId)> mouseButton1DownSignal;	// +0xb8
		char unk_bc[0x4];
		rbx::remote_signal<void (RBX::NormalId)> mouseButton1UpSignal;	// +0xc0
		char unk_c4[0x4];
		int mouseEnterConnectionCount;	// +0xc8
		char unk_cc[0x1c];
		int mouseLeaveConnectionCount;	// +0xe8
		char unk_ec[0x1c];
		int mouseDragConnectionCount;	// +0x108
		char unk_10c[0x1c];
		int mouseButton1DownConnectionCount;	// +0x128
		char unk_12c[0x1c];
		int mouseButton1UpConnectionCount;	// +0x148
		char unk_14c[0x1c];
		RBX::Handles::VisualStyle visualStyle;	// +0x168
		char unk_16c[0x4];

	public:
		RBX::Handles::VisualStyle getVisualStyle() const;
		void setVisualStyle(RBX::Handles::VisualStyle value);
		RBX::Faces getFaces() const;
		void setFaces(RBX::Faces value);
	};

} // namespace RBX
