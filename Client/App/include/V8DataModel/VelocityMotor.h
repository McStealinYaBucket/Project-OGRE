/* V8DataModel/VelocityMotor.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<VelocityMotor, JointInstance> 0x371970;
     sVelocityMotor = "VelocityMotor".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/VelocityMotor.h */

#pragma once

#include "V8DataModel/JointInstance.h"
#include "V8DataModel/Hole.h"

namespace RBX {

	extern const char* const sVelocityMotor;

	class VelocityMotor
		: public DescribedCreatable<VelocityMotor, JointInstance, sVelocityMotor>
	{
	public:
		VelocityMotor();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		float maxVelocity;	// +0x88
		char unk_8c[0xc];

	public:
		RBX::Hole* getHole() const;
		void setHole(RBX::Hole* value);
		float getMaxVelocity() const;
		void setMaxVelocity(float value);
		float getDesiredAngle() const;
		void setDesiredAngle(float value);
		float getCurrentAngle() const;
		void setCurrentAngle(float value);
	};

} // namespace RBX
