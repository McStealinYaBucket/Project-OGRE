/* V8DataModel/Motor.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Motor, JointInstance> 0x4151B6;
     sMotor = "Motor".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Motor.h */

#pragma once

#include "V8DataModel/JointInstance.h"

namespace RBX {

	extern const char* const sMotor;

	class Motor
		: public DescribedCreatable<Motor, JointInstance, sMotor>
	{
	public:
		Motor();
	private:
		char unk_88[0x8];	// 2013 size 0x90 (create<Motor>, PLAYER 0x596120); fields not decompiled

	public:
		float getMaxVelocity() const;
		void setMaxVelocity(float value);
		float getDesiredAngle() const;
		void setDesiredAngle(float value);
		void setDesiredAngle_2013(float arg1);
		float getCurrentAngle() const;
		void setCurrentAngle(float value);
	};

} // namespace RBX
