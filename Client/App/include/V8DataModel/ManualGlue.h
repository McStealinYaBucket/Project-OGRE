/* ManualGlue.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8DataModel/ManualSurfaceJointInstance.h"

namespace RBX {

	extern const char* const sManualGlue;

	class ManualGlue
		: public DescribedCreatable<ManualGlue, ManualSurfaceJointInstance, sManualGlue>
	{
	public:
		ManualGlue();
	};

} // namespace RBX
