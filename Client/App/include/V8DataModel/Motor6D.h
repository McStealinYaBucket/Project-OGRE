/* Motor6D.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8DataModel/Motor.h"

namespace RBX {

	extern const char* const sMotor6D;

	class Motor6D
		: public DescribedCreatable<Motor6D, Motor, sMotor6D>
	{
	public:
		Motor6D();
	};

} // namespace RBX
