/* V8DataModel/ArcHandles.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<ArcHandles, HandlesBase> 0x273DBC;
     sArcHandles = "ArcHandles".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ArcHandles.h */

#pragma once

#include "V8DataModel/HandlesBase.h"
#include "Util/Axes.h"

namespace RBX {

	extern const char* const sArcHandles;

	class ArcHandles
		: public DescribedCreatable<ArcHandles, HandlesBase, sArcHandles>
	{
	public:
		ArcHandles();
		~ArcHandles();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_88[0x18];
		rbx::remote_signal<void (G3D::Vector3::Axis)> mouseEnterSignal;	// +0xa0
		char unk_a4[0x4];
		rbx::remote_signal<void (G3D::Vector3::Axis)> mouseLeaveSignal;	// +0xa8
		char unk_ac[0x4];
		rbx::remote_signal<void (G3D::Vector3::Axis, float, float)> mouseDragSignal;	// +0xb0
		char unk_b4[0x4];
		rbx::remote_signal<void (G3D::Vector3::Axis)> mouseButton1DownSignal;	// +0xb8
		char unk_bc[0x4];
		rbx::remote_signal<void (G3D::Vector3::Axis)> mouseButton1UpSignal;	// +0xc0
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
		char unk_14c[0x20];

	public:
		RBX::Axes getAxes() const;
		void setAxes(RBX::Axes value);
	};

} // namespace RBX
