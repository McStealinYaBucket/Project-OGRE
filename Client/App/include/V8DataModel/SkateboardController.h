/* SkateboardController.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8DataModel/Controller.h"

namespace RBX {

	extern const char* const sSkateboardController;

	class SkateboardController
		: public DescribedCreatable<SkateboardController, Controller, sSkateboardController>
	{
	public:
		SkateboardController();

	public:
		float getThrottle() const;
		float getSteer() const;
	};

} // namespace RBX
