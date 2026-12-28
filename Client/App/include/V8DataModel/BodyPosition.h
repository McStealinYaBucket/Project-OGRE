/* V8DataModel/BodyPosition.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<BodyPosition, BodyMover> 0x3DA78A;
     sBodyPosition = "BodyPosition".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/BodyPosition.h */

#pragma once

#include "V8DataModel/BodyMover.h"

namespace RBX {

	extern const char* const sBodyPosition;

	class BodyPosition
		: public DescribedCreatable<BodyPosition, BodyMover, sBodyPosition>
	{
	public:
		BodyPosition();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0xdc];
		float kP;	// +0x13c
		float kD;	// +0x140
		G3D::Vector3 getMaxForce;	// +0x144
		G3D::Vector3 getPosition;	// +0x150
		char unk_15c[0x18];

	public:
		void setPosition(const Reflection::PropertyDescriptor&);
		G3D::Vector3 lastForce();
		G3D::Vector3 getLastForce();
	};

} // namespace RBX
