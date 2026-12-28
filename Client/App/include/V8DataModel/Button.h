/* Button.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sButton;

	class Button
		: public DescribedCreatable<Button, Instance, sButton>
	{
	public:
		Button();

	public:
		void setActive(bool arg1);
	};

} // namespace RBX
