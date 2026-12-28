/* V8DataModel/BodyVelocity.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<BodyVelocity, BodyMover> 0x3D9F7A;
     sBodyVelocity = "BodyVelocity".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/BodyVelocity.h */

#pragma once

#include "V8DataModel/BodyMover.h"

namespace RBX {

	extern const char* const sBodyVelocity;

	class BodyVelocity
		: public DescribedCreatable<BodyVelocity, BodyMover, sBodyVelocity>
	{
	public:
		BodyVelocity();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0xd0];
		float kP;	// +0x130
		G3D::Vector3 getMaxForce;	// +0x134
		G3D::Vector3 getVelocity;	// +0x140
		char unk_14c[0xc];

	public:
		G3D::Vector3 lastForce();
		G3D::Vector3 getLastForce();
	};

} // namespace RBX
